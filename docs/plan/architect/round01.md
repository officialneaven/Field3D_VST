# Architect round 01 — VSTSynthReplix

- **Cycle/task:** VSR-01, six-pass VST3 prototype and FL Studio readiness
- **Instruction mirror:** `E:/Work Hold/.instruction/instructions-main/instructions-main`, read on 2026-11-15 (UTC+07:00). Applicable sources: `AGENTS.md`, build cycle, eight-role handoff, LAP-10X, role ownership, Architect/BA/QC skills, status tracker requirements.
- **Contract owner:** Codex as Architect and implementation owner; user is product owner. Separate read-only QC reviewer is assigned for pass 2.
- **Version:** project 0.1.0; engine commit is pinned by nested Git checkout (record `git -C engine rev-parse HEAD` before release).

## Goal and boundaries

- **Goal:** build PatchLab (WAV-to-best-fit editable synth) and Field3D (spatial mix effect) as Windows x64 VST3s that load and operate in FL Studio 21.
- **In scope:** isolated-stem import; offline analysis; editable OSC/ADSR/filter approximation; MIDI audition/A-B; synth FX and sidechain; live spatial parameters and stereo processing; FL Studio save/reopen/routing checks.
- **Out of scope:** exact inverse recovery of an arbitrary rendered patch; arbitrary full-mix source separation; cloud/AI service; web UI, API, database, tenant/billing and SaaS production deployment.
- **ERD:** not applicable because no database is present. DAW-hosted state is the persistence boundary.
- **Caution:** oscillator count/ADSR cannot be uniquely recovered from a rendered polyphonic stem. Report candidate estimates and confidence, expose user correction, and never label an estimate “exact.”

## Task contract

| Task | Owner / files | Acceptance | Evidence / dependency |
|---|---|---|---|
| VSR-P1 build foundations | Architect/implementation; `engine/CMakeLists.txt`, product metadata, `field3d/` | Both Release VST3 targets compile from the final project path and use distinct stable IDs. | MSVC 19.44, CMake VS 2022, Windows SDK 10.0.26100; logs and binary hashes in `ITERATION_LOG.md`. |
| VSR-P2 reference import | PatchLab implementation; `engine/plugin/Source/PluginProcessor.*`, `PluginEditor.*`, `ReferenceAnalysisPanel.*` | Drop and Browse accept valid mono/stereo WAV; worker scan reports waveform, trim, duration/rate/channels, silence/clipping/progress/cancel; corrupt/unsupported input yields visible error; audio callback remains free from file I/O. | User-provided 7 s demo WAV. Build at `engine/Builds-VSTSynthReplix`; actual DAW interaction remains a later host gate. |
| VSR-P3 analysis | PatchLab implementation | Pitch/onset/envelope/time-varying spectrum/harmonic balance/stereo/layer candidates shown with confidence; root note/trim/layer count user-correctable. | Depends on P2; test against isolated stem and report the phrase/polyphonic limitation. |
| VSR-P4 patch generation | PatchLab implementation | Analysis drives editable OSC/ADSR/filter parameters; MIDI playback and A/B are available; state survives DAW save/reopen. | Depends on P3; final evidence in FL Studio. |
| VSR-P5 processing | PatchLab + Field3D implementation | EQ/modulation/reverb/level-controlled sidechain; Field3D changes spatial/stereo output and reports live level. | Depends on engine FX and host mixer routing; no file I/O in `processBlock`. |
| VSR-P6 host gate | Architect + independent QC | Both VST3 scan/open in FL Studio 21; MIDI, import, generated patch, state recovery, sidechain and spatial routing work in saved project. | Depends on P1–P5 and ten documented review/evidence rounds. Only load plugins after six product passes. |

## Current implementation evidence and holes

- **Observed:** PatchLab and Field3D both build in the final location. PatchLab imports WAV asynchronously, computes pitch/envelope/spectral/layer heuristics, and now generates a bank of up to eight phase-aligned wavetable frames from a stable pitch run. The layer slider defaults to one unless the user confirms more. The latest PatchLab Release binary is `62F48001B2960E106A8EA5B97ACD43772322F4F46BE323FAD19271B77B2F959B`; Field3D remains `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`.
- **User-approved fixture:** stereo float PCM at 48 kHz, 7 seconds, cropped from 97.5–104.5 s of the isolated `4 Synth_DROP.wav` stem. Original source stays outside the project and unchanged.
- **Holes:** the analyzer is heuristic; the generated wavetable bank is mono, normalized per frame, and requires user Position/modulation movement; no independent source-layer separation or iterative spectral fitting exists. Field3D remains one stereo stream per instance without named per-source inputs/output meter. FL Studio host validation and licensing/asset redistribution audit remain open.
- **Local process applicability:** no API/schema/DB/SaaS deployment. Security review is limited to local file reading, thread lifetime/races, plugin state and bundled code/assets. Platform review is local build/install/FL scan and recovery.

## Checkpoint

- **Done:** passes 1–5 and the pass-6 fidelity refinement compile; ten earlier evidence/review rounds are recorded. A host-check FLP exists, but it contains neither target plugin.
- **Doing:** final PatchLab/Field3D validation in FL Studio remains open. The scan from the user VST3 directory returned zero plugins; the latest system installer points to the new project Release bundles and verifies hashes.
- **Next:** install into Windows' default VST3 folder from elevated PowerShell, rescan FL Studio, load the pinned binaries, test PatchLab import/analysis/Position/MIDI/A-B/state/sidechain and Field3D routing, then save and reopen the host project.
- **Blockers:** system VST3 installation needs an elevated session; it has not been run. The user's requested 19:00 Asia/Saigon work window had already elapsed when this continuation resumed at 20:12; code/build work continued, while host install remains pending.
