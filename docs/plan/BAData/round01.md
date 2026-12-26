# BA/Data round 01 — VSTSynthReplix

- **Cycle/task:** VSR-01 / PatchLab reference-WAV workflow and Field3D effect
- **Source:** user requests in this Codex conversation; repository review in `REPO_AND_PRODUCT_REVIEW.md`; local instruction mirror read 2026-11-15 from `E:/Work Hold/.instruction/instructions-main/instructions-main`.
- **Status:** working contract; confirm behavior against the final plugin build before calling it accepted.
- **File owner:** Architect/implementer maintains this single requirements source; independent QC reviews implementation against the IDs below.

## 5W + 3Q

- **What:** create Windows x64 VST3 products: PatchLab, which takes an isolated WAV and proposes an editable MIDI-playable synth patch; and Field3D, which exposes per-source XYZ/spread/center level/pan/stereo width for a mix.
- **Where:** project `E:/Work Hold/VSTSynthReplix`; host target FL Studio 21.
- **When:** six product improvement passes, followed by ten documented evidence/review rounds before the first FL Studio load (per the requested six passes and the local LAP-10X rule).
- **How:** use the existing two-oscillator JUCE synth as engine; keep file reads and analysis off the audio callback; show estimates/confidence; build Release VST3 and host-check it.
- **Who:** user is product owner; current Codex is Architect and implementation owner; a separate read-only QC reviewer reviews the first pass. No independent Data/BE role is needed for a native plugin with no database or network service.
- **Missing:** exact expected sonic target tolerances and final length/trim UI are not yet measured; layer count and ADSR are non-identifiable from arbitrary polyphonic stems and therefore need confidence ranges and user adjustment.
- **Bottleneck:** no FL Studio runtime check until all six product passes and the requested review gates are complete.
- **OK:** user authorized use of a local stem to create a short demo segment and specified `E:/Work Hold/VSTSynthReplix` as the project folder.

## Requirement decomposition (12 groups)

| # | Group | Contract / decision |
|---|---|---|
| 1 | User | Music producer importing a rendered sound or isolated stem into a DAW instrument. |
| 2 | Actions | Import by drop/Browse, inspect analysis, generate/edit patch, play via MIDI, compare to reference, save DAW project; insert Field3D on mixer inputs and adjust spatial controls. |
| 3 | Data | Local WAV path, header (sample rate/channels/length), later trimmed audio and analysis report; synth parameters are VST state. No database or account data. |
| 4 | Rules | Mono/stereo WAV; current importer caps duration at 10 minutes; parse asynchronously; reject corrupt/unsupported input visibly. Never block or read files from `processBlock`. Treat ADSR/OSC count as estimates, not facts. |
| 5 | Done | See measurable acceptance rows below; host load and interaction are required before final completion. |
| 6 | Not in initial scope | Exact recovery of a hidden commercial preset, source separation of a full mix, auto transcription of arbitrary Suno songs, multichannel ambisonics, cloud training, and plugin installation system. |
| 7 | Existing system | FigBug/Wavetable provides an editable two-OSC JUCE synthesizer and effect modules. Field3D begins as a stereo VST3 shell. |
| 8 | Failure/recovery | Empty/corrupt/unsupported WAV, >10-minute file, mono/stereo and sample-rate edge cases, stale async result after a newer file, cancel/close while chooser is open, host state save/reopen. Errors remain visible and the plugin stays responsive. |
| 9 | Quality | x64 VST3; real-time callback must not perform file I/O/blocking work; UI reports loading/error/ready states; analyzer output includes confidence and limitations. |
| 10 | Integration | MIDI instrument hosted by FL Studio; Field3D gets audio from explicit mixer routing; kick sidechain is a host input/bus, with optional WAV trigger only if later proved reliable. |
| 11 | Operations | Local Release artifacts; no production deploy. Build command and binary hashes are recorded. FL Studio scan/load/save/reopen is the final host gate. |
| 12 | Decisions | DEC-01: 10-minute mono/stereo WAV limit is a reversible implementation default, not a user-approved product limit. DEC-02: isolated `4 Synth_DROP.wav` is the demo source; only a 7-second derived clip is kept in this project. DEC-03: “1:1” means best-fit audible reconstruction with editable layers, not recovery of unknowable source internals. |

## Acceptance / traceability

| ID | Acceptance criterion | Evidence required | Status |
|---|---|---|---|
| VSR-IMP-01 | User can load a valid WAV by drag or Browse; UI shows filename, duration, channels, sample rate and clear loading/ready/error state. | Build-pinned FL interaction with project stem clip; malformed/unsupported input has visible error; evidence captured in QC rounds. | ☐ Not done — compiled only; host interaction pending. |
| VSR-IMP-02 | Analyzer produces pitch/onset/envelope/spectral/harmonic-noise/layer-count estimates with confidence and lets user correct root note/trim/layer count. A stable pitch run may supply up to eight phase-aligned wavetable frames. | Analysis report from the demo clip plus editable generated patch parameters; compare estimated frames against the selected segment in the host. | ☐ Not done — source/build updated; Python diagnostic approximates a 3-window stable run on the demo, but compiled analyzer output and confidence calibration remain unobserved. |
| VSR-IMP-03 | Generated patch responds to MIDI, exposes OSC and ADSR parameters, and supports A/B against the reference without blocking audio. Generated frames form a wavetable bank; additional OSC slots activate only when the user confirms a layer count. | PatchLab VST3 in FL Studio; MIDI playback, Position/modulation scan, A/B and save/reopen evidence. | ☐ Not done — Release hash `62F48001B2960E106A8EA5B97ACD43772322F4F46BE323FAD19271B77B2F959B` builds; MIDI response, morphing, A/B and save/reopen still need FL evidence. |
| VSR-FX-01 | EQ/reverb/modulation and a level-controlled sidechain input can be set and restored. | FL mixer routing and sidechain behavior, state save/reopen. | ☐ Not done — DSP/build complete; mixer routing, audible duck/EQ and state restore remain unverified in FL. |
| VSR-3D-01 | Field3D changes spread/center level/pan/stereo width from its displayed controls and has a live input/output indication. | DSP signal comparison and FL mixer routing evidence. | ☐ Partial — current build is one stereo stream per instance with controls and an input RMS meter; no output meter or multi-input per-source control yet; FL routing/audible behavior remains unverified. |
| VSR-HOST-01 | Both VST3s scan, open, process, save/reopen in FL Studio 21; no load/scan/runtime errors. | Observed FL Studio 21 scan/open and playback for both pinned binaries; PatchLab WAV drop/Browse, analysis, MIDI/A-B, state save/reopen and sidechain routing; Field3D routed input and audible parameter changes; QC report includes FL version and exact hashes. | ☐ Not done — FL Studio 21 started and a Drum & Bass Template-based host-check FLP was saved, but Plugin Manager found 0 results for both plugins from the user VST3 directory. Image-Line requires VST3 in default system locations; loading/playback remains unverified. See docs/FL-STUDIO-HOST-CHECK-2026-11-15.md. |

## Product flow and data model

- User flow and failure branches: [`docs/diagrams/patchlab-wav-analysis.drawio`](../diagrams/patchlab-wav-analysis.drawio). The diagram labels currently implemented steps separately from planned ones.
- ERD: **not applicable** — plugin stores parameter/state blobs in the host project and uses no database, server, account, or cross-user data.

## Demo input fixture

- Original user file: `C:/Users/Lenovo LOQ 15/OneDrive/Documents/Image-Line/FL Studio/Projects/[FINAL]Cu Mai The Thoi/source/Cu Mai The Thoi v7.3B/4 Synth_DROP.wav` (stereo, float PCM, 48 kHz, 294.181125 s).
- Derived project fixture: `demo/CuMai-Synth-Drop-7s.wav`, crop 97.5–104.5 s, stereo float PCM, 48 kHz. The original is unchanged and remains outside this project.


