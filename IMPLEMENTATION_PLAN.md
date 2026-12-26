# Audio Plugins — implementation plan

**Target:** Windows x64, VST3, FL Studio 21  
**Workspace:** `E:/Work Hold/VSTSynthReplix/`  
**Status:** passes 1–5 code/build recorded; ten QC/evidence rounds complete; pass 6 FL Studio validation remains open, as do user-facing product acceptance gaps

## Deliverables

1. **PatchLab** — a MIDI instrument plugin that accepts a reference WAV by drag-and-drop or Browse, analyzes it off the audio thread, proposes an editable multi-oscillator patch with ADSR/filter parameters, and allows A/B comparison against the reference.
2. **Field3D** — an audio effect/mix view for per-source X/Y/Z, spread, center level, pan, and stereo width. First target is FL Studio's multichannel plugin routing; every source must be routed to an input.
3. Windows VST3 build artifacts and a reproducible build/install note.

## Starting point

- Use FigBug/Wavetable as the initial synth-engine candidate because it already has an editable two-oscillator VST3 instrument, envelopes, modulation, and effects. Keep our analyzer and patch fitting in new modules.
- Pin the exact upstream revision. Preserve BSD-3-Clause notices. Audit JUCE licensing and bundled wavetable asset terms before redistributing a build.
- Do not import Vital/Surge GPL code into the plugin. Use them as design references only.
- If the upstream project cannot build reliably in the available toolchain, switch to a clean JUCE plugin shell based on the reviewed ZLTemplate structure and preserve the same six-pass scope.

## Six improvement passes

### Pass 1 — project and plugin foundation

- Keep the selected engine in this project folder, pin dependencies, and define stable VST3 IDs/names for PatchLab and Field3D.
- Configure an x64 Release build with the installed MSVC/CMake toolchain.
- Keep unrelated Football files untouched.
- **Done:** both plugin targets configure and compile, and artifact paths are recorded in `ITERATION_LOG.md`.

### Pass 2 — WAV import and analysis-safe UI

- Add a reference drop zone and Browse button; show file name, duration, channels, sample rate, waveform, and trim points.
- Parse WAVs safely, detect silence/clipping, keep file loading and analysis off the audio callback, and report progress/cancel/error state.
- **Code/build:** asynchronous header/sample scan, waveform preview, trim controls, silence/clipping indicators, and visible failure states compile. **Acceptance remains open** until drag and Browse, error handling, and responsiveness are confirmed in FL Studio.

### Pass 3 — deep analysis and editable findings

- Analyze pitch/fundamental, onset, attack/sustain/release envelope, time-varying spectrum, harmonic/noise balance, stereo width/phase, and candidate oscillator-layer count.
- Show estimated ADSR and layer count with confidence; let the user confirm root note, trim, and number of layers.
- Keep “single note/one-shot” separate from “phrase/polyphonic/full mix”; guide full-mix users toward an isolated stem.
- **Code/build:** background analysis now reports pitch candidate, macro ADSR, onset count, harmonic energy, centroid, stereo width and candidate OSC layers with confidence, plus editable root/layer corrections. **Acceptance remains open** until the report is run on the demo clip in the host and its values/limitations are reviewed.

### Pass 4 — generated synth patch and comparison loop

- Convert analysis results into editable oscillator/wavetable layers with per-layer level/tuning/unison/ADSR and filter settings.
- Render from MIDI, audition, compare to the reference, and refine with envelope and multi-resolution spectral error.
- Save/restore the generated patch and analysis settings in the plugin state.
- **Code/build done:** analysis can generate a MIDI-playable editable patch, apply macro ADSR/root/layer controls, load a preloaded dry reference clip for A/B, and build up to eight phase-aligned wavetable frames from a contiguous stable-pitch run. If the analyzer cannot find one, it keeps a single-frame snapshot. OSC 2 remains off until the user confirms multiple layers. See pass 6 in `ITERATION_LOG.md`.
- **Acceptance remains open:** similarity, wavetable Position/modulation morphing, saved-project recall and UI/audio behavior have not been observed in FL Studio. The generated bank is mono, frames are normalized independently, and shared OSC tables are not source-separated; iterative spectral fitting and exact source ADSR/layer recovery remain unimplemented.

### Pass 5 — effects, sidechain, and Field3D

- Complete PatchLab EQ, modulation, and reverb; add an external kick sidechain bus with level-controlled ducking. Add kick-WAV trigger mode if host sync can be handled reliably.
- Build Field3D with named multichannel inputs, per-input XYZ/spread/level/pan/stereo controls, and a live level/spread display.
- **Code/build:** optional input-bus ducking, 3-band EQ and Field3D single-stereo-stream DSP/editor compile in Release. Source-level state and callback paths received independent QC. Field3D does not yet implement named multichannel/per-input controls or an output meter.
- **Acceptance remains open:** FL Studio bus routing, audible effect changes and project state restoration are unverified. Field3D is one stereo stream per instance, has only an input RMS meter, and is approximate stereo placement rather than HRTF or a multi-object 3D renderer. Resolve whether multiple per-track instances satisfy the full-mix workflow or whether one multichannel instance is required.

### Pass 6 — final refinement and FL Studio readiness

- Refine layout/readability, parameter naming, scaling, drag-and-drop feedback, state recovery, CPU use, and failure messages.
- Build Release VST3s and use an FL Studio 21-supported default Windows VST3 location. The first scan showed that copying to the user VST3 folder and adding it as a custom path does not make these VST3s visible to this host.
- In FL Studio, confirm PatchLab opens, plays MIDI, retains an imported/generated patch after project save/reopen, and processes an external sidechain. Confirm Field3D opens and receives routed mixer inputs.
- **Pending:** install both pinned builds into a documented default VST3 location with suitable Windows permissions, rescan FL Studio, load both plugins, exercise import/generation/Position/MIDI/A-B and sidechain/Field3D routes, save/reopen the project, and capture evidence. The 2026-11-15 probe saved a Drum & Bass Template-based host-check FLP but found 0 results for either plugin from the user path. Ten source/evidence rounds are complete; do not call this pass or DAW acceptance complete before host observations. Latest PatchLab build is `62F48001B2960E106A8EA5B97ACD43772322F4F46BE323FAD19271B77B2F959B`; system installation remains unrun.

## Iteration record

Each pass must leave a code or product improvement and a short entry in `ITERATION_LOG.md` with changes, verification, and any remaining limitation. Do not count the initial plan as an improvement pass. The local instruction process also requires a separate ten-round evidence/review log; it complements the six product passes. Load the plugins into FL Studio only after all six product passes are recorded; that is the final host validation step.

## Known constraints

- A WAV cannot uniquely disclose the original synth's internal oscillator count or exact ADSR. The result is a best-fit editable patch with user-correctable estimates.
- A full mixed Suno song is not a single synth patch. For best results, analyze an isolated note or instrument stem; full-mix support requires source separation/transcription.
- Drag-and-drop may be intercepted by a DAW wrapper, so Browse remains a required import path.

