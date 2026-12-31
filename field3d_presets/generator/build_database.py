"""Generate FIELD3D_ARTIST_RESEARCH_DATABASE.md from the structured research data."""
from __future__ import annotations

import json
from pathlib import Path

from field3d_presets.data.artists_part1 import ARTISTS_PART1, PARAM_ORDER
from field3d_presets.data.artists_part2 import ARTISTS_PART2
from field3d_presets.data.sources import SOURCES

ROOT = Path(__file__).resolve().parents[2]
ARTISTS = ARTISTS_PART1 + ARTISTS_PART2

CONFIDENCE_MEANING = {
    "A": "First-party: official product, artist interview, or direct technical walkthrough",
    "B": "Strong secondary: established engineering publication or detailed credited breakdown",
    "C": "Indicative: tutorial, overview essay, or community discussion",
    "U": "Unverified: hypothesis only; never presented as fact",
}

CONF_RANK = {"A": 4, "B": 3, "C": 2, "U": 1}

SPACE_NAMES = {
    "SPACE-01": "Intimate", "SPACE-02": "Panoramic", "SPACE-03": "Deep", "SPACE-04": "Floating",
    "SPACE-05": "Immersive", "SPACE-06": "Hall", "SPACE-07": "Room", "SPACE-08": "Cathedral",
    "SPACE-09": "Elevated", "SPACE-10": "Underground", "SPACE-11": "Orbital", "SPACE-12": "Fluid",
    "SPACE-13": "Metallic", "SPACE-14": "Ethereal", "SPACE-15": "Cinematic", "SPACE-16": "Experimental",
}


def param_direction(name: str, value: float) -> str:
    if name in ("x", "pan"):
        if abs(value) < 0.01:
            return "centered (0.00)"
        return f"{value:+.2f} ({'right' if value > 0 else 'left'})"
    if name == "y":
        return f"{value:+.2f} ({'rear/diffuse' if value > 0.05 else 'front/direct' if value < -0.05 else 'neutral'})"
    if name == "z":
        return f"{value:+.2f} ({'elevated / no air LP' if value > 0.05 else 'low / darkened air' if value < -0.05 else 'neutral'})"
    if name == "spread":
        return f"{value:.2f} (side gain factor {value * 2:.2f} at width=1)"
    if name == "center":
        return f"{value:.2f} (mid/dry-core gain)"
    if name == "width":
        return f"{value:.2f} (side multiplier)"
    if name == "room":
        return f"{value:.2f} (cross-fed 9–39 ms L / 11–48 ms R reflections)"
    if name == "ceiling":
        return f"{value:.1f} dB (soft ceiling)"
    if name == "saturation":
        return f"{value:.2f} (tanh drive)"
    if name == "compress":
        return f"{value:.2f} (peak compressor)"
    return f"{value:.2f}"


def build() -> None:
    # 1. Structured JSON mirror for tooling / metadata pipelines
    out_json = ROOT / "field3d_presets" / "data" / "artists.json"
    out_json.write_text(json.dumps({"schema_version": "1.0.0", "sources": SOURCES, "artists": ARTISTS},
                                   ensure_ascii=False, indent=2), encoding="utf-8")

    lines: list[str] = []
    w = lines.append
    w("# FIELD3D ARTIST RESEARCH DATABASE — v1.0")
    w("")
    w("Research date: **2026-12-31** · Scope: **60 artist / producer / engineer profiles** covering all 15 genre families "
      "in `FIELD3D_MASTER_GENRE_TAXONOMY.md` (4 profiles per family).")
    w("")
    w("> **Legal and epistemic boundary.** Every preset idea in this database is an **original Field3D design "
      "interpretation** derived from publicly observable aesthetic traits. No commercial preset file was copied, "
      "no private session, chain, or artist-authentic preset is claimed, and artist names are never used as preset titles. "
      "Artist references in metadata point to *stylistic research leads* only.")
    w("")
    w("## 0. Research protocol and confidence")
    w("")
    w("Evidence was collected in the taxonomy §9 order: (1) official artist/producer site → "
      "(2) official sample/preset products → (3) first-party interviews and walkthroughs → "
      "(4) credible engineering publications → (5) credits/collaborators → (6) clearly labeled secondary tutorials.")
    w("")
    w("| Grade | Meaning |")
    w("|---|---|")
    for grade in "ABCU":
        w(f"| **{grade}** | {CONFIDENCE_MEANING[grade]} |")
    w("")
    w("**Important limitation.** Field3D is a single stereo-input / stereo-output effect with 11 parameters "
      "(`x, y, z, spread, center, pan, width, room, ceiling, saturation, compress`). It has **no HRTF/binaural "
      "renderer, no true height localization, no head tracking, no frequency-dependent XYZ, no room convolution, "
      "no inter-instance scene sync, and no automatic genre/source classification** (taxonomy §13). "
      "Consequently every spatial character below is *design intent* expressed through gain, stereo M/S balance, "
      "cross-fed early reflections, one-pole air absorption, soft saturation, peak compression and a soft ceiling — "
      "not a physical 3D room model.")
    w("")
    w("**Coordinate convention:** X −1…+1 L/R; Y −1…+1 with FRONT = −Y, REAR = +Y; Z −1…+1 Down/Up. "
      "In the current DSP, `y > 0` attenuates depth gain (`1 − 0.35·y`) and `z < 0` lowers a one-pole low-pass "
      "cutoff (`sampleRate·(0.45 − 0.25·|z|)`, 500 Hz floor).")
    w("")
    w("### Summary index (60 profiles)")
    w("")
    w("| ID | Artist / team | Family | Subgenre IDs | Primary stems | Space | Max conf. | Sources | Blueprint links |")
    w("|---|---|---|---|---|---|---|---:|---|")
    for a in ARTISTS:
        conf = max((f["confidence"] for f in a["facts"]), key=lambda c: CONF_RANK[c])
        srcs = ", ".join(sorted({f["source_key"] for f in a["facts"]}))
        w(f"| {a['id']} | {a['name']} | {a['family']} | {', '.join(a['subgenres'])} | "
          f"{', '.join(a['field3d_interpretation']['stems'])} | {a['field3d_interpretation']['space']} "
          f"({SPACE_NAMES[a['field3d_interpretation']['space']]}) | {conf} | {len(a['facts'])} | "
          f"{', '.join(a['blueprint_links']) or '—'} |")
        _ = srcs
    w("")
    w("---")
    w("")

    for a in ARTISTS:
        di = a["field3d_interpretation"]
        w(f"## {a['id']} — {a['name']}")
        w("")
        w("### 1. Identity and context")
        w(f"- **Artist / producer:** {a['name']} — {a['role']}")
        w(f"- **Genre family:** {a['family']} · **Subgenres:** {', '.join(a['subgenres'])}")
        w("- **Research date:** 2026-12-31")
        w("")
        w("### 2. Evidence inventory")
        w("")
        w("| Source | Type | What it confirms | Confidence |")
        w("|---|---|---|---|")
        for f in a["facts"]:
            label, url = SOURCES[f["source_key"]]
            w(f"| [{label}]({url}) | {'First-party' if f['confidence'] == 'A' else 'Secondary'} | "
              f"{f['text']} | **{f['confidence']}** |")
        w("")
        w("### 3. Observable sound signature")
        for trait in a["observable_traits"]:
            w(f"- {trait}")
        w("")
        w("### 4. Stem observations")
        w("Priority stem families in the taxonomy registry: " + ", ".join(di["stems"]) + ".")
        w("")
        w("### 5. Publicly documented tools / products")
        tool_facts = [f["text"] for f in a["facts"]
                      if any(k in f["text"].lower() for k in
                             ("plugin", "synth", "sampler", "mxp", "pro tools", "ableton", "cubase", "sound forge",
                              "m pc", "mpc", "sp-303", "reverb", "compressor", "doubler", "chorus", "tremolator",
                              "sie-q", "mixer", "console", "microphone", "mic", "euro", "synthesizer", "dx-7",
                              "juno", "linndrum", "rectifier", "fuzz", "delay", "clavinet", "rhodes"))]
        if tool_facts:
            for t in tool_facts:
                w(f"- Documented in evidence: {t}")
        else:
            w("- No specific plugin/signal chain verified in the consulted sources; do not infer one.")
        w("- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.")
        w("")
        w("### 6. Field3D translation (original design interpretation)")
        w(f"- **Target stem families:** {', '.join(di['stems'])}")
        w(f"- **Spatial character:** `{di['space']}` — {SPACE_NAMES[di['space']]} (design intent, not physical localization)")
        w(f"- **Macro rationale:** {di['rationale']}")
        w(f"- **Blueprint links:** {', '.join(a['blueprint_links']) or '—'}")
        w("")
        w("Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):")
        w("")
        w("| Parameter | Value | Field3D meaning |")
        w("|---|---:|---|")
        for p in PARAM_ORDER:
            w(f"| `{p}` | {di['params'][p]:.2f} | {param_direction(p, di['params'][p])} |")
        w("")
        w("### 7. Boundaries")
        w("- **Verified:** the statements in section 2 at the stated confidence grade only.")
        w("- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, "
          "not a reproduction of this artist's chain.")
        w("- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.")
        w("")
        w("---")
        w("")

    w("## Source ledger")
    w("")
    w("All URLs below are public pages consulted during this research pass; each is cited above by key.")
    w("")
    for idx, (key, (label, url)) in enumerate(sorted(SOURCES.items()), 1):
        w(f"{idx}. `{key}` — {label}: {url}")
    w("")
    w("## Companion technical references (stereo / mono QA)")
    w("")
    for key in ("sonible_mono", "sos_correlation"):
        label, url = SOURCES[key]
        w(f"- {label}: {url}")
    w("")

    out_md = ROOT / "FIELD3D_ARTIST_RESEARCH_DATABASE.md"
    out_md.write_text("\n".join(lines), encoding="utf-8")
    print(f"wrote {out_md} ({out_md.stat().st_size} bytes) and {out_json}")


if __name__ == "__main__":
    build()
