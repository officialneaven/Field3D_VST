# Field3D Blueprint Presets — QA Report

Generated: 2026-12-31 · Toolchain: headless verification harness (real Field3DProcessor state code) + SDK-exact `.vstpreset` writer.

## Automated checks (executed)

| Check | Method | Result |
|---|---|---|
| `.vstpreset` structure | parsed header, class ID, chunk list against bundled VST3 SDK `PresetFile` layout | PASS |
| Class ID | harness `classid` (real JUCE `jucePluginId` code) vs preset header | PASS (`ABCDEF019182FAEB41546C7346334431`) |
| State round-trip | `harness load` on extracted Comp chunk; 11 params compared (tol 1e-4) | PASS |
| Static parameter QA | ranges, low-end mono discipline, naming schema | PASS |

## Per-preset results

| Blueprint | Preset name | Side gain (w·2·s) | Status | Issues |
|---|---|---|---|---|
| BP-001 | F3D_DREAM_DREAM-001_GUITAR_ETHEREAL_NATURAL_0001 | 1.88 | PASS | — |
| BP-002 | F3D_DREAM_DREAM-002_GUITAR_IMMERSIVE_WIDE_0002 | 3.04 | PASS | — |
| BP-003 | F3D_CITY_CITY-001_EPIANO_INTIMATE_SUBTLE_0003 | 0.50 | PASS | — |
| BP-004 | F3D_CITY_CITY-001_EBASS_INTIMATE_SUBTLE_0004 | 0.12 | PASS | — |
| BP-005 | F3D_SYNTH_SYNTH-005_SYNTH_PANORAMIC_STANDARD_0005 | 1.38 | PASS | — |
| BP-006 | F3D_SYNTH_SYNTH-001_VOX_INTIMATE_SUBTLE_0006 | 0.37 | PASS | — |
| BP-007 | F3D_ROCK_ROCK-004_GUITAR_ROOM_NATURAL_0007 | 0.95 | PASS | — |
| BP-008 | F3D_ROCK_ROCK-011_GUITAR_CINEMATIC_WIDE_0008 | 1.82 | PASS | — |
| BP-009 | F3D_ROCK_ROCK-010_GUITAR_ORBITAL_WIDE_0009 | 2.46 | PASS | — |
| BP-010 | F3D_RNB_RNB-002_VOX_FLOATING_NATURAL_0010 | 0.70 | PASS | — |
| BP-011 | F3D_RAP_RAP-001_B808_UNDERGROUND_SUBTLE_0011 | 0.08 | PASS | — |
| BP-012 | F3D_BASS_BASS-002_PAD_FLUID_STANDARD_0012 | 2.16 | PASS | — |
| BP-013 | F3D_EDM_EDM-001_SYNTH_ELEVATED_STANDARD_0013 | 1.21 | PASS | — |
| BP-014 | F3D_CIN_CIN-001_BRASS_CINEMATIC_STANDARD_0014 | 1.62 | PASS | — |
| BP-015 | F3D_AMB_AMB-001_TEXTURE_DEEP_WIDE_0015 | 2.21 | PASS | — |
| BP-016 | F3D_MET_MET-009_GUITAR_PANORAMIC_EXTREME_0016 | 3.06 | PASS | — |
| BP-017 | F3D_JAZZ_JAZZ-005_EPIANO_ROOM_NATURAL_0017 | 0.70 | PASS | — |
| BP-018 | F3D_ACO_ACO-002_GUITAR_INTIMATE_NATURAL_0018 | 0.47 | PASS | — |
| BP-019 | F3D_RNB_RNB-010_EBASS_FOCUSED_SUBTLE_0019 | 0.17 | PASS | — |
| BP-020 | F3D_SYNTH_SYNTH-003_SYNTH_PANORAMIC_STANDARD_0020 | 1.76 | PASS | — |

## Pending host QA (requires FL Studio / host listening tests, taxonomy §11.4)

- Level match against bypass.
- Mono fold-down, phase correlation and cancellation listening checks.
- Transient integrity, low-frequency stability, stereo image stability.
- CPU and latency measurement.
- Headphone / speaker translation and full-mix context tests.

Note: Field3D has no HRTF/height/head-tracking/convolution features (taxonomy §13); every spatial impression here is expressed through the 11 verified parameters only.
