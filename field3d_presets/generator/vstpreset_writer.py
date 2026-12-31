"""Writer for Steinberg .vstpreset files, replicating the verified PresetFile
serialization in the bundled VST3 SDK
(engine/modules/juce/modules/juce_audio_processors_headless/format_types/VST3_SDK/
public.sdk/source/vst/vstpresetfile.{h,cpp}).

File layout (verified against the SDK source):

  offset 0   : 'VST3'                     (kHeader chunk ID)
  offset 4   : int32 LE format version=1
  offset 8   : 32-byte ASCII class ID     (FUID::toString of the component class)
  offset 40  : int64 LE offset of the chunk list (patched by writeChunkList)
  offset 48  : chunk data blobs, concatenated, no per-chunk prologue
               (beginChunk records the stream position; data follows)
  listOffset : 'List' + int32 LE entryCount + per entry:
                 4-byte chunk ID + int64 LE absolute data offset + int64 LE size

Chunk order for a JUCE-style preset (savePreset flow):
  'Comp' (component state) -> 'Cont' (controller state) -> 'Info' (MetaInfo XML)
"""
from __future__ import annotations

import struct
from pathlib import Path

# VST3 component class ID of Field3D.
# JUCE: jucePluginId(JucePlugin_ManufacturerCode='ATls', JucePlugin_PluginCode='F3D1',
#                    VST3Interface::Type::component)
#   word0 = 0xABCDEF01, word1 = 0x9182FAEB, manufacturer 0x41546C73, plugin 0x46334431
# ASCII (FUID::toString, COM and non-COM layouts produce the same string):
#   ABCDEF019182FAEB41546C7346334431
# Verified against real JUCE code via field3d_presets/verification harness
# (`harness classid` printed exactly this string).
FIELD3D_CLASS_ID = b"ABCDEF019182FAEB41546C7346334431"

HEADER_ID = b"VST3"
LIST_ID = b"List"
K_HEADER_SIZE = 48
K_LIST_OFFSET_POS = 40

CHUNK_COMP = b"Comp"   # kComponentState
CHUNK_CONT = b"Cont"   # kControllerState
CHUNK_PROG = b"Prog"   # kProgramData
CHUNK_INFO = b"Info"   # kMetaInfo


def build_meta_info(name: str, vendor: str, category: str, version: str,
                    extra_attributes: dict[str, str] | None = None) -> str:
    """MetaInfo XML for the 'Info' chunk (PresetAttributes conventions:
    name / vendor / category / version; hosts expose these via IStreamAttributes)."""
    attrs: list[tuple[str, str]] = [
        ("name", name),
        ("vendor", vendor),
        ("category", category),
        ("version", version),
    ]
    if extra_attributes:
        attrs.extend(sorted(extra_attributes.items()))

    def esc(text: str) -> str:
        return (text.replace("&", "&amp;").replace("<", "&lt;")
                .replace(">", "&gt;").replace('"', "&quot;"))

    inner = "".join(f'<Attribute name="{esc(k)}" value="{esc(v)}"/>' for k, v in attrs)
    return f"<MetaInfo>{inner}</MetaInfo>"


def write_vstpreset(path: Path | str,
                    component_state: bytes,
                    controller_state: bytes | None = None,
                    class_id: bytes = FIELD3D_CLASS_ID,
                    meta_info_xml: str | None = None) -> Path:
    """Write a .vstpreset file. component_state is the APVTS binary blob
    produced by Field3DProcessor::getStateInformation (verified framing:
    0x21324356 LE + uint32 LE xml length + single-line XML + 0x00)."""
    path = Path(path)
    chunks: list[tuple[bytes, bytes]] = [(CHUNK_COMP, component_state)]
    if controller_state is not None:
        chunks.append((CHUNK_CONT, controller_state))
    if meta_info_xml:
        chunks.append((CHUNK_INFO, meta_info_xml.encode("utf-8")))

    body = bytearray()
    entries: list[tuple[bytes, int, int]] = []
    for cid, data in chunks:
        offset = K_HEADER_SIZE + len(body)
        entries.append((cid, offset, len(data)))
        body += data

    list_offset = K_HEADER_SIZE + len(body)

    header = bytearray()
    header += HEADER_ID
    header += struct.pack("<i", 1)
    header += class_id
    header += struct.pack("<q", 0)          # placeholder, patched below
    assert len(header) == K_HEADER_SIZE
    header[K_LIST_OFFSET_POS:K_LIST_OFFSET_POS + 8] = struct.pack("<q", list_offset)

    chunk_list = bytearray()
    chunk_list += LIST_ID
    chunk_list += struct.pack("<i", len(entries))
    for cid, offset, size in entries:
        chunk_list += cid + struct.pack("<q", offset) + struct.pack("<q", size)

    path.write_bytes(bytes(header) + bytes(body) + bytes(chunk_list))
    return path


def read_vstpreset(path: Path | str) -> dict:
    """Minimal reader used for QA: parses header + chunk list and returns the
    raw chunk blobs (this mirrors PresetFile::readChunkList)."""
    raw = Path(path).read_bytes()
    if raw[:4] != HEADER_ID:
        raise ValueError(f"{path}: bad magic {raw[:4]!r}")
    (version,) = struct.unpack_from("<i", raw, 4)
    if version != 1:
        raise ValueError(f"{path}: unsupported version {version}")
    class_id = raw[8:40].decode("ascii")
    (list_offset,) = struct.unpack_from("<q", raw, 40)
    if list_offset <= 0 or list_offset >= len(raw):
        raise ValueError(f"{path}: bad list offset {list_offset}")
    pos = list_offset
    if raw[pos:pos + 4] != LIST_ID:
        raise ValueError(f"{path}: missing List chunk at {list_offset}")
    (count,) = struct.unpack_from("<i", raw, pos + 4)
    pos += 8
    entries = {}
    for _ in range(count):
        cid = raw[pos:pos + 4]
        offset, size = struct.unpack_from("<q q", raw, pos + 4)
        pos += 20
        entries[cid.decode("ascii")] = raw[offset:offset + size]
    return {"class_id": class_id, "chunks": entries, "list_offset": list_offset,
            "size": len(raw)}
