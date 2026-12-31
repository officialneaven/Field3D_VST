"""Field3D preset blueprint definitions BP-001..BP-020 (taxonomy §10).

All parameter values are original Field3D design interpretations expressed in
the plugin's actual 11-parameter space (verified ranges):

  x          -1..1   lateral position (combinedPan = clamp(pan + x))
  y          -1..1   FRONT = -y (direct, depthGain = 1 - 0.35*max(0,y)), REAR = +y
  z          -1..1   DOWN darkens air (one-pole LP), UP = unfiltered air
  spread      0..1   side gain factor (sideGain = width * 2 * spread)
  center      0..1   dry/mid core gain
  pan        -1..1   hard pan offset
  width       0..2   side multiplier
  room        0..1   cross-fed early reflections (9-39 ms L / 11-48 ms R)
  ceiling  -24..0    soft ceiling (dB)
  saturation  0..1   tanh drive
  compress    0..1   peak compressor amount

Design rules enforced by QA (taxonomy §11.4):
  * Low-end sources (sub bass / 808) stay centered: x = 0, pan = 0,
    sideGain = width * 2 * spread <= 0.8.
  * No negative-correlation trickery or Haas delays (DSP has none; values keep
    side content well below mid content for bass stems).
  * Shoegaze/dream density concentrates above 200 Hz; z stays >= 0 or slightly
    negative only for the wet path, never to darken the low foundation.
"""
from __future__ import annotations

from dataclasses import dataclass, field

PARAM_ORDER = ("x", "y", "z", "spread", "center", "pan", "width",
               "room", "ceiling", "saturation", "compress")

# Stem family IDs (taxonomy §4)
STEM_GUITAR = ("STEM-20", "Guitar")
STEM_EPIANO = ("STEM-18", "Keys (Electric Piano)")
STEM_EBASS = ("STEM-15", "Acoustic Bass (Electric)")
STEM_SYNTHLEAD = ("STEM-16", "Synth Lead")
STEM_VOCAL = ("STEM-01", "Main Vocal")
STEM_808 = ("STEM-13", "Sub Bass (808)")
STEM_PAD = ("STEM-22", "Pad")
STEM_BRASS = ("STEM-21", "Brass / Winds")
STEM_TEXTURE = ("STEM-24", "FX / Texture")
STEM_SYNTH = ("STEM-16", "Synth Lead")


@dataclass
class Blueprint:
    bid: str                 # BP-001
    genre_family: str        # taxonomy family ID
    subgenre: tuple          # (id, name)
    stem: tuple              # (STEM-id, name)
    character: str           # spatial character label (§10 wording)
    variant: str             # NATURAL / SUBTLE / STANDARD / WIDE / EXTREME
    design_intent: str
    params: dict             # 11-param dict in PARAM_ORDER
    artist_refs: list        # AR-xxx ids (stylistic research leads)
    reference_note: str
    serial: str = "0000"
    quality: str = "PENDING_HOST_QA"
    notes: list = field(default_factory=list)

    @property
    def preset_name(self) -> str:
        genre, sub_id, stem_token = (self.genre_family, self.subgenre[0],
                                     self.stem[1].split(" ")[0])
        stem_token = {
            "STEM-20": "GUITAR", "STEM-18": "EPIANO", "STEM-15": "EBASS",
            "STEM-16": "SYNTH", "STEM-01": "VOX", "STEM-13": "B808",
            "STEM-22": "PAD", "STEM-21": "BRASS", "STEM-24": "TEXTURE",
        }[self.stem[0]]
        character = self.character.upper().replace(" ", "")
        return (f"F3D_{genre}_{sub_id}_{stem_token}_{character}_"
                f"{self.variant.upper()}_{self.serial}")


def p(x=0.0, y=0.0, z=0.0, spread=0.5, center=1.0, pan=0.0, width=1.0,
      room=0.35, ceiling=0.0, saturation=0.0, compress=0.0) -> dict:
    return {"x": x, "y": y, "z": z, "spread": spread, "center": center,
            "pan": pan, "width": width, "room": room, "ceiling": ceiling,
            "saturation": saturation, "compress": compress}


BLUEPRINTS: list[Blueprint] = [
    Blueprint(
        bid="BP-001", genre_family="DREAM", subgenre=("DREAM-001", "Dream Pop"),
        stem=STEM_GUITAR, character="Ethereal", variant="NATURAL",
        design_intent="Soft, diffuse guitar field with a stable dry core",
        params=p(x=0, y=0.35, z=0.30, spread=0.75, center=0.55, pan=0,
                 width=1.25, room=0.70, ceiling=-1.5, saturation=0.10, compress=0.35),
        artist_refs=["AR-029", "AR-030", "AR-031"],
        reference_note=("Robin Guthrie's reverb-forward guitars, Slowdive's "
                        "\"a bit more... MORE\" reverb pass, Beach House's "
                        "movie-shot-in-a-room ambience: wet layer wide and high, "
                        "dry core kept stable."),
    ),
    Blueprint(
        bid="BP-002", genre_family="DREAM", subgenre=("DREAM-002", "Shoegaze"),
        stem=STEM_GUITAR, character="Immersive", variant="WIDE",
        design_intent="Layered wall-of-sound width while retaining center definition",
        params=p(x=0, y=0.15, z=0.15, spread=0.95, center=0.70, pan=0,
                 width=1.60, room=0.55, ceiling=-1.0, saturation=0.18, compress=0.40),
        artist_refs=["AR-025", "AR-026", "AR-030"],
        reference_note=("Kevin Shields' glide-guitar density with mono-centered "
                        "glue; Alan Moulder's disciplined lows: side energy lives "
                        "above the low band."),
    ),
    Blueprint(
        bid="BP-003", genre_family="CITY", subgenre=("CITY-001", "City Pop"),
        stem=STEM_EPIANO, character="Intimate", variant="SUBTLE",
        design_intent="Warm center with subtle room and restrained stereo spread",
        params=p(x=0, y=-0.25, z=0.05, spread=0.28, center=0.90, pan=0,
                 width=0.90, room=0.22, ceiling=-1.2, saturation=0.22, compress=0.30),
        artist_refs=["AR-037", "AR-038", "AR-039"],
        reference_note=("Yamashita-era interlocking keyboards with LA session "
                        "fidelity: warm tanh drive, small room, front placement."),
    ),
    Blueprint(
        bid="BP-004", genre_family="CITY", subgenre=("CITY-001", "City Pop"),
        stem=STEM_EBASS, character="Intimate", variant="SUBTLE",
        design_intent="Stable low end with natural midrange presence",
        params=p(x=0, y=-0.45, z=-0.10, spread=0.10, center=0.95, pan=0,
                 width=0.60, room=0.10, ceiling=-1.0, saturation=0.28, compress=0.35),
        artist_refs=["AR-037", "AR-040"],
        reference_note=("Fingered electric bass kept mono-centered (side gain "
                        "0.12), gentle saturation for midrange presence."),
    ),
    Blueprint(
        bid="BP-005", genre_family="SYNTH", subgenre=("SYNTH-005", "Synthwave"),
        stem=STEM_SYNTHLEAD, character="Panoramic", variant="STANDARD",
        design_intent="Bright retro lead with controlled lateral width",
        params=p(x=0, y=-0.30, z=0.45, spread=0.60, center=0.85, pan=0,
                 width=1.15, room=0.28, ceiling=-0.8, saturation=0.30, compress=0.25),
        artist_refs=["AR-035", "AR-039"],
        reference_note=("Kavinsky's lush-but-soft leads; Kadomatsu's bright "
                        "synth stacks: unfiltered air (z up), moderate side gain."),
    ),
    Blueprint(
        bid="BP-006", genre_family="SYNTH", subgenre=("SYNTH-001", "Synth-Pop"),
        stem=STEM_VOCAL, character="Intimate", variant="SUBTLE",
        design_intent="Forward vocal with controlled ambience",
        params=p(x=0, y=-0.85, z=0.10, spread=0.22, center=0.92, pan=0,
                 width=0.85, room=0.16, ceiling=-1.0, saturation=0.12, compress=0.45),
        artist_refs=["AR-013", "AR-033", "AR-034", "AR-038"],
        reference_note=("Max Martin's forward low-mid vocal balance; Depeche "
                        "Mode/Vince Clarke printed ambience kept short and controlled."),
    ),
    Blueprint(
        bid="BP-007", genre_family="ROCK", subgenre=("ROCK-004", "Indie Rock"),
        stem=STEM_GUITAR, character="Room", variant="NATURAL",
        design_intent="Natural amp-room impression and moderate width",
        params=p(x=0, y=0.05, z=0.05, spread=0.45, center=0.80, pan=0,
                 width=1.05, room=0.40, ceiling=-1.0, saturation=0.25, compress=0.30),
        artist_refs=["AR-026", "AR-027", "AR-052"],
        reference_note=("Alan Moulder amp-room depth; Aaron Dessner's natural "
                        "band space; mild tanh for crunch."),
    ),
    Blueprint(
        bid="BP-008", genre_family="ROCK", subgenre=("ROCK-011", "Post-Rock"),
        stem=STEM_GUITAR, character="Cinematic", variant="WIDE",
        design_intent="Long evolving depth with a clear direct signal",
        params=p(x=0, y=0.60, z=0.20, spread=0.70, center=0.75, pan=0,
                 width=1.30, room=0.75, ceiling=-1.2, saturation=0.10, compress=0.35),
        artist_refs=["AR-027", "AR-028", "AR-053", "AR-058", "AR-060"],
        reference_note=("Tool's volume-swelling depth, Radiohead's evolving "
                        "rear layers, Zimmer/Göransson worldising: deep rear "
                        "field with dry core preserved."),
    ),
    Blueprint(
        bid="BP-009", genre_family="ROCK", subgenre=("ROCK-010", "Psychedelic Rock"),
        stem=STEM_GUITAR, character="Orbital", variant="WIDE",
        design_intent="Slow modulation around a stable center (modulation comes from the source; Field3D holds the stable center)",
        params=p(x=0, y=0.10, z=0.10, spread=0.85, center=0.75, pan=0,
                 width=1.45, room=0.45, ceiling=-1.0, saturation=0.20, compress=0.30),
        artist_refs=["AR-028"],
        reference_note=("Radiohead's psychedelic layering: wide static field "
                        "with strong center; the source provides the movement."),
    ),
    Blueprint(
        bid="BP-010", genre_family="RNB", subgenre=("RNB-002", "Alternative R&B"),
        stem=STEM_VOCAL, character="Floating", variant="NATURAL",
        design_intent="Close dry core with soft diffuse layers",
        params=p(x=0, y=-0.60, z=0.15, spread=0.35, center=0.88, pan=0,
                 width=1.00, room=0.42, ceiling=-1.5, saturation=0.15, compress=0.45),
        artist_refs=["AR-010", "AR-014", "AR-019", "AR-049"],
        reference_note=("Fred again..'s floating intimacy, Antonoff's printed "
                        "doubles, Kaytranada's close vocal feel, Bon Iver's "
                        "tape-saturated space."),
    ),
    Blueprint(
        bid="BP-011", genre_family="RAP", subgenre=("RAP-001", "Trap"),
        stem=STEM_808, character="Underground", variant="SUBTLE",
        design_intent="Mono-compatible low end and restrained upper harmonics",
        params=p(x=0, y=-0.55, z=-0.15, spread=0.08, center=1.00, pan=0,
                 width=0.50, room=0.06, ceiling=-0.6, saturation=0.30, compress=0.30),
        artist_refs=["AR-005", "AR-009", "AR-021", "AR-022", "AR-010"],
        reference_note=("808 replacement discipline (Mike Dean / Metro Boomin): "
                        "dead-center sub (side gain 0.08), slightly darkened air "
                        "restrains harmonics, tight ceiling."),
    ),
    Blueprint(
        bid="BP-012", genre_family="BASS", subgenre=("BASS-002", "Liquid Drum and Bass"),
        stem=STEM_PAD, character="Fluid", variant="STANDARD",
        design_intent="Smooth evolving ambience with controlled movement",
        params=p(x=0, y=0.45, z=0.35, spread=0.80, center=0.65, pan=0,
                 width=1.35, room=0.62, ceiling=-1.5, saturation=0.08, compress=0.40),
        artist_refs=["AR-042"],
        reference_note=("Jon Hopkins' generative, layered ambience: rear-diffuse "
                        "pad with airy, unfiltered top."),
    ),
    Blueprint(
        bid="BP-013", genre_family="EDM", subgenre=("EDM-001", "Progressive House"),
        stem=STEM_SYNTHLEAD, character="Elevated", variant="STANDARD",
        design_intent="Forward lead with subtle height impression (unfiltered air via z > 0)",
        params=p(x=0, y=-0.50, z=0.40, spread=0.55, center=0.90, pan=0,
                 width=1.10, room=0.30, ceiling=-0.6, saturation=0.22, compress=0.30),
        artist_refs=["AR-001", "AR-002", "AR-003", "AR-004"],
        reference_note=("KSHMR's strong-mono-then-stereo-fill rule, Prydz's "
                        "elevated lead image, deadmau5's clean depth: centered "
                        "core, controlled side fill."),
    ),
    Blueprint(
        bid="BP-014", genre_family="CIN", subgenre=("CIN-001", "Orchestral Score"),
        stem=STEM_BRASS, character="Cinematic", variant="STANDARD",
        design_intent="Large-scale section depth and controlled early reflections",
        params=p(x=0, y=0.25, z=0.10, spread=0.65, center=0.82, pan=0,
                 width=1.25, room=0.58, ceiling=-1.0, saturation=0.20, compress=0.45),
        artist_refs=["AR-032", "AR-047", "AR-048", "AR-053", "AR-054", "AR-055", "AR-056", "AR-060"],
        reference_note=("Zimmer's invented-instrument weight, Holkenborg's "
                        "layered scale, Snarky Puppy's living-room depth: section "
                        "body forward, room reflections controlled."),
    ),
    Blueprint(
        bid="BP-015", genre_family="AMB", subgenre=("AMB-001", "Ambient"),
        stem=STEM_TEXTURE, character="Deep", variant="WIDE",
        design_intent="Slow, diffuse, low-motion environmental field",
        params=p(x=0, y=0.75, z=0.25, spread=0.85, center=0.55, pan=0,
                 width=1.30, room=0.85, ceiling=-2.0, saturation=0.06, compress=0.25),
        artist_refs=["AR-011", "AR-041", "AR-042", "AR-043", "AR-044"],
        reference_note=("Eno's \"as ignorable as it is interesting\", Burial's "
                        "rain-faded textures, BoC's tape nostalgia: deepest rear "
                        "placement, long room, gentle ceiling."),
    ),
    Blueprint(
        bid="BP-016", genre_family="MET", subgenre=("MET-009", "Metalcore"),
        stem=STEM_GUITAR, character="Panoramic", variant="EXTREME",
        design_intent="Wide rhythm guitars (kick and bass stems stay centered elsewhere); slight darkening of the wet path for disciplined lows",
        params=p(x=0, y=-0.10, z=-0.05, spread=0.90, center=0.85, pan=0,
                 width=1.70, room=0.25, ceiling=-0.8, saturation=0.28, compress=0.40),
        artist_refs=["AR-057", "AR-058", "AR-059", "AR-060"],
        reference_note=("Meshuggah's surgical width with centered foundation, "
                        "Tue Madsen's tight punch, Devin Townsend's maximalism "
                        "restrained by the ceiling."),
    ),
    Blueprint(
        bid="BP-017", genre_family="JAZZ", subgenre=("JAZZ-005", "Jazz Fusion"),
        stem=STEM_EPIANO, character="Room", variant="NATURAL",
        design_intent="Natural ensemble space and transient clarity",
        params=p(x=0, y=-0.10, z=0.05, spread=0.35, center=0.88, pan=0,
                 width=1.00, room=0.32, ceiling=-1.5, saturation=0.12, compress=0.25),
        artist_refs=["AR-023", "AR-024", "AR-037", "AR-045", "AR-046", "AR-048"],
        reference_note=("Herbie's sectional clarity, Glasper's room feel, "
                        "Snarky Puppy ensemble space; compression low to protect "
                        "transients."),
    ),
    Blueprint(
        bid="BP-018", genre_family="ACO", subgenre=("ACO-002", "Indie Folk"),
        stem=STEM_GUITAR, character="Intimate", variant="NATURAL",
        design_intent="Close, natural image with low processing density",
        params=p(x=0, y=-0.55, z=0.08, spread=0.25, center=0.92, pan=0,
                 width=0.95, room=0.14, ceiling=-1.5, saturation=0.10, compress=0.20),
        artist_refs=["AR-016", "AR-040", "AR-049", "AR-050", "AR-051", "AR-052"],
        reference_note=("Bon Iver's close Bus-A sound, Sufjan's headphone-close "
                        "acoustics, Fleet Foxes' choir placed in later stems; "
                        "density kept low."),
    ),
    Blueprint(
        bid="BP-019", genre_family="RNB", subgenre=("RNB-010", "Funk"),
        stem=STEM_EBASS, character="Focused", variant="SUBTLE",
        design_intent="Strong center and rhythmic definition",
        params=p(x=0, y=-0.40, z=-0.05, spread=0.12, center=1.00, pan=0,
                 width=0.70, room=0.10, ceiling=-0.8, saturation=0.35, compress=0.40),
        artist_refs=["AR-007", "AR-008", "AR-015", "AR-017", "AR-018", "AR-019", "AR-020"],
        reference_note=("Nile Rodgers' tightness, D'Angelo/Badu one-room pocket, "
                        "Kaytranada's swing bass: full center gain, punchy "
                        "saturation, steady compression."),
    ),
    Blueprint(
        bid="BP-020", genre_family="SYNTH", subgenre=("SYNTH-003", "New Wave"),
        stem=STEM_SYNTH, character="Panoramic", variant="STANDARD",
        design_intent="Layered stereo synth with stable mono foundation",
        params=p(x=0, y=-0.15, z=0.20, spread=0.65, center=0.85, pan=0,
                 width=1.35, room=0.30, ceiling=-1.0, saturation=0.25, compress=0.30),
        artist_refs=["AR-033", "AR-034"],
        reference_note=("Depeche Mode/Vince Clarke layered synthics: wide "
                        "lateral layer over a mono-stable core."),
    ),
]


def all_blueprints() -> list[Blueprint]:
    out = []
    for i, bp in enumerate(BLUEPRINTS, 1):
        bp.serial = f"{i:04d}"
        out.append(bp)
    return out
