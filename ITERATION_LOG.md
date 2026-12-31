# Six improvement passes

## Pass 1 — VST3 foundation and two plugin targets — complete

**Changes**

- Checked out the FigBug/Wavetable engine into the nested `engine` repository on branch `codex/patchlab-vst3` and limited its product format to VST3.
- Renamed the instrument product metadata to PatchLab (`com.audiotools.patchlab`, version 0.1.0) and moved its user preset/resource folder to `AudioTools/PatchLab`.
- Added a separate Field3D VST3 effect shell with stable XYZ, spread, center-level, pan, and stereo-width parameters.
- Added separate build folders and ignored build output.

**Verification**

- Configured with Visual Studio 2022 / MSVC x64 / Windows SDK 10.0.26100.
- Relocated the project to `E:/Work Hold/VSTSynthReplix`; configured clean build trees at `engine/Builds-VSTSynthReplix` and `field3d/Builds-VSTSynthReplix` so CMake caches point at the final source location.
- Built Release `PatchLab_VST3` to `engine/Builds-VSTSynthReplix/PatchLab_artefacts/Release/VST3/PatchLab.vst3` (SHA-256 `16E11F5593B1B51D12434EDACFCDE1B2416B7BD5D2CAA99FF432C8B176339DA0`).
- Built Release `Field3D_VST3` to `field3d/Builds-VSTSynthReplix/Field3D_artefacts/Release/VST3/Field3D.vst3` (SHA-256 `6AAA5FDC9D5C3D5AA9A8C89CC6C3E7CABC61946B019A981D8C6A764E983A4F7B`).
- Field3D's first link found JUCE's VST2-replacement/parameter-ID guard; disabled the VST2 replacement macro for this VST3-only product and rebuilt successfully. Updated the float parameter construction to JUCE's non-deprecated attributes API.
- First PatchLab link after adding the new editor panel did not include its `.cpp` in the old generated project; fresh configure at the final path included the new source and linked both targets successfully.

## Pass 2 — WAV import, trim, and analysis-safe UI — code/build complete; host check pending

**Changes**

- Added a dedicated `Analyze WAV` panel accepting file drop and Browse, with visible loading/ready/error messages.
- Added background WAV opening and block-based sample scanning; no WAV read is performed by `processBlock`.
- Added a 128-point stereo/mono peak waveform preview, editable trim start/end, duration/sample-rate/channel metadata, progress, near-silence percentage and near-full-scale sample percentage.
- Added a visible cancel button. Cancellation invalidates the active request ID under the same lock the result publisher uses, so a cancelled scan cannot restore stale progress/results.
- Rejected unreadable/non-finite sample data, invalid/non-finite sample rates, unsupported channel counts, and files over ten minutes. Stale queued scans are ignored when a newer file is selected.
- Used the user-provided isolated `4 Synth_DROP.wav` stem to create `demo/CuMai-Synth-Drop-7s.wav`, cropped from 97.5 to 104.5 seconds as 48 kHz stereo float WAV. Source stem is untouched.
- Recorded a single source-of-truth requirement contract and a draw.io workflow with happy path and failure paths in `docs/plan/BAData/round01.md` and `docs/diagrams/patchlab-wav-analysis.drawio` after reading the local build process. These records distinguish implemented from planned analysis.

**Verification**

- Rebuilt Release `PatchLab_VST3` from `engine/Builds-VSTSynthReplix`; MSBuild compiled `ReferenceAnalysisPanel.cpp` and linked the VST3 successfully after the cancel change (SHA-256 `F537AE1A4D61D6A20FC651270447F3EFED8EFE82FA2428A880EABAF482C8EF5E`).
- WAV fixture header verified with FFprobe: stereo float PCM, 48 kHz, 7.0 seconds. Source stem metadata: stereo float PCM, 48 kHz, 294.181125 seconds.
- Independent QC pass 1 found missing waveform/trim/silence/clipping, same-name path refresh, finite sample-rate validation, user cancel, and Field3D DSP. QC rechecked and confirmed all importer source/build findings closed; it did not run the host. Field3D DSP is scheduled for pass 5.
- **Not verified yet:** Browse/drop interaction, invalid-file recovery, and playback responsiveness in FL Studio. Import acceptance remains open until final host validation.

## Pass 3 — deep pitch, envelope, spectrum, and layer analysis — code/build complete; analysis output review pending

**Changes**

- Added `ReferenceAnalyzer` as a separate offline module. It streams 10 ms envelope blocks from the selected trim, runs a 4096-point Hann-window FFT at about 10 frames/second, and builds a 16×64 log-frequency spectral map without loading the entire WAV into memory.
- Reports a dominant pitch/note candidate and vote confidence, onset count, macro attack/decay/sustain/release estimates and confidence, candidate independent spectral peak groups as OSC layer candidates and confidence, harmonic-energy percentage, spectral centroid and stereo width.
- Added an Analysis view with the time-varying spectrum map. Root-note and OSC-layer controls let the user correct the estimates. Changing trim invalidates stale analysis; run/cancel/progress stay on a worker thread.
- Wording marks the output as a candidate/macro estimate, particularly when the stem looks like a phrase/polyphonic source. It does not claim to recover the original exact patch.

**Verification**

- Reconfigured CMake at the final project path to include the new `ReferenceAnalyzer.cpp` source.
- Built Release `PatchLab_VST3` from `engine/Builds-VSTSynthReplix` after adding an anti-phase stereo fallback for pitch analysis (SHA-256 `925CAD10613C37D8F223D6D3FD96ED69084720D021BC620BCA0CC011A8F74B76`).
- **Not verified yet:** values for `demo/CuMai-Synth-Drop-7s.wav`, numerical confidence calibration, root/layer slider behavior and host playback. Independent source QC is in progress; host observation stays scheduled for pass 6.

## Pass 4 — editable patch generation and A/B comparison — code/build complete; host comparison pending

**Changes**

- Added `Generate patch` to the analysis view. It uses the user-confirmed or estimated MIDI root, transposes within the engine's ±36-semitone OSC range, and reports the actual audition key when the requested root falls outside that range.
- Applies estimated macro ADSR to host-notifying engine parameters, enables one or two of the engine's two OSC slots, and balances their levels.
- Extracts one stable source cycle into a band-limited user wavetable for each active OSC. The two slots currently receive the same cycle; this is a timbral snapshot, not independent source-layer recovery or time-varying spectral fitting.
- Added memory-capped A/B playback of up to 30 seconds/32 MB. WAV decode happens on the analysis worker; `processBlock` reads the preloaded buffer and returns to MIDI synth output when playback ends. The reference preview is dry and replaces the synth output.
- Patch state serializes the generated table bytes with oscillator settings. Wavetable edits, selection and state reload update serialized state and live tables under ordered state/audio locks; restore invalidates the active-table cache before reloading.
- The oscillator's separate WAV wavetable drop/chooser now reads one bounded (32 MB max) file in the worker, handles missing metadata on the UI thread without rereading, rejects stale queued imports when the user selects another table, and reports conversion errors.

**Verification**

- Release `PatchLab_VST3` built successfully with the generator, analyzer safeguards, editor, sidechain/EQ, async wavetable import and state synchronization. Latest SHA-256: `009111A678037D1456D5C4476E6B2F42D44A4B331C093B7480DDC15EE7040DE5`.
- Independent source QC required a valid zero-crossing pair before claiming a wavetable and explicit disclosure that active OSCs duplicate that cycle. Both fixes are in the final build.
- **Not verified yet:** audible MIDI/A-B similarity, generated patch save/reopen, and host UI behavior. A generated patch is a best-fit starting point, not a 1:1 recovery.

## Pass 5 — EQ, sidechain, and Field3D spatial processing — code/build complete; host routing pending

**Changes**

- Added an optional mono/stereo PatchLab VST3 sidechain input. Level-based ducking exposes enable, amount, threshold and release controls; invalid detector samples are ignored and non-finite envelope state recovers safely.
- Added three realtime peaking EQ bands centered at 120 Hz, 1 kHz and 8 kHz with ±12 dB controls. The upper frequency clamps below Nyquist at low sample rates.
- Field3D processes stereo input with smoothed X/pan, depth attenuation, below-horizon high-frequency damping, center level and mid/side spread/width. The editor plots effective X+pan position and rendered spread formula alongside the input meter.
- Fixed independent QC findings around cycle extraction, table save/update transactions, navigation text, non-finite sidechain samples, EQ Nyquist behavior and Field3D marker mismatch.

**Verification**

- Release PatchLab built at the final path and hash recorded above.
- Release `Field3D_VST3` built successfully; current SHA-256: `76B1266396B590C9BDB70B1BB772467C43328253259426AF094806F05FEE8A2A`.
- Read-only QC confirmed the sidechain bus/layout, DSP processing, EQ placement and Field3D formulas at source level. The latest recheck of the final table-lock transaction is in progress.
- **Not verified yet:** FL Studio bus connection, audible duck/EQ behavior and project state restoration. Sidechain WAV-trigger mode is not implemented. Field3D is approximate stereo processing, not HRTF/binaural rendering or a multi-source 3D mixer.

## Pass 6 — final refinement and FL Studio validation — in progress

- Latest source refinement: user wavetable import and state restore cap generation at 64 complete cycles of 256/512/1024/2048 samples, reject a partial trailing cycle and non-finite or greater-than-±16 samples, check the WAV reader result, and suppress stale conversion error alerts after a newer import. This bounds user-table decode to at most 131,072 samples before band-limited table creation. The existing 32 MiB file cap and chunked worker read remain.
- Round 7 source refinement moved FX controls below their instructions; made the Field3D scene marker draggable (X/depth, Shift+drag height); corrected preview, layer-source and generation-race messages; clears stale patch status when inputs change; and makes root/layer confirmation independent. Final generation-race wording says a newer request superseded generation without claiming its table is already loaded. Follow-up adds a top-level editor WAV drop target that opens the analysis panel and begins async loading. Historical Round 7 drop-follow-up candidate SHA-256: `A823DA594FD2147FC603DEE0DBE61580DE08B7D4B201E8C3AC56273EC946655D` (superseded by later QC fixes); Field3D SHA-256: `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`.
- Independent QC round 6 passed these exact hashes and confirmed the decoded-sample bounds, state-restore guard, complete-cycle validation, checked reader result, finite/range validation and stale-request error suppression. QC recorded that cancellation is not interruptible inside a single table-build call and teardown joins without timeout.
- Independent QC round 7 passed the prior exact hashes; full-window WAV-drop follow-up passes at PatchLab `3D991F9…`. Next gated action: after documenting the ten-round inventory, load both builds in FL Studio 21 and observe import, analysis, MIDI/A-B, sidechain routing, Field3D input and project state restoration.
- Until those host observations exist, neither plugin is marked DAW-accepted or ready for release. The six-pass goal is not complete yet.

## Latest QC update — Round 7 follow-up and Round 8

- Round 7's full-window WAV drag follow-up passes independent source/artifact QC at PatchLab SHA-256 `3D991F9820A083599EA63067627EF432B894CB10D46E4044CED927F55F5E43FA`; reviewer verified the overlay renders above children and dropped WAV/WAVE reaches the asynchronous analyzer. Field3D remains `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`.
- Round 8 passes on the same PatchLab hash: serialized table bytes are size-capped before Base64 decode; malformed/oversized state is reset and reported; invalid/missing table data loads the factory fallback or clears the oscillator rather than retaining old DSP data. Existing supported-size, cycle-count, read-result and sample-range guards remain.
- No FL Studio observation has occurred. Rounds 9–10 have now been documented complete; host gate remains open. Similarity fit, exact source ADSR/OSC count recovery, and sidechain WAV-trigger mode are not established.

## Round 9 adversarial review — PASS

- Independent QC checked initial PatchLab `3D991F9820A083599EA63067627EF432B894CB10D46E4044CED927F55F5E43FA` and Field3D `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`; found P2 import cancellation when generation failed before publishing tables.
- Moved invalidation to the successful table-commit section; failed/no-cycle generation preserves imports, and a newer concurrent user import still wins.
- Release PatchLab build `1EE6D25FFDAB807922858D5D80EC46572D7F3928A3D1ABEFD8FD62121BBC05DC` passes independent exact-hash recheck. Remaining scoped source checks found no additional actionable issue. FL Studio host observation remains open; Round 10 inventory is complete.


## Round 10 final evidence inventory — PASS; DAW acceptance open

- Independent QC confirmed final Release hashes: PatchLab `1EE6D25FFDAB807922858D5D80EC46572D7F3928A3D1ABEFD8FD62121BBC05DC` and Field3D `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`. Ten rounds have review/evidence records; round 10 inventory and final writeback recheck PASS, not product or DAW acceptance.
- BA acceptance explanations and the hand-authored status tracker now distinguish code/build from host evidence. Field3D remains narrower than its written requirement: one stereo input stream per instance and input RMS meter; named multichannel/per-input controls and output meter are absent. The routing choice is pending user input.
- FL Studio 21 scan/open, WAV analysis, MIDI/A-B, project recall, external sidechain, Field3D routing and audible behavior remain unobserved. Synth analyzer remains heuristic and both OSCs share one extracted cycle.

## Host-check probe — 2026-11-15

- FL Studio 21 launched; a test project based on the default Drum & Bass Template, with neither target plugin inserted, was saved to E:/Work Hold/VSTSynthReplix/demo/VSTSynthReplixHostCheck/VSTSynthReplixHostCheck.flp.
- Plugin Manager v1.7.0.3914 completed a scan with the user VST3 directory added as an extra path. Searching for PatchLab and Field3D returned 0 plugins for each; neither bundle was loaded.
- Image-Line documents Windows VST3 default system locations and states that Plugin Manager custom paths are for VST 1/2. The user folder was treated as a VST path; the attempt to use C:/Program Files/Common Files/VST3 was previously denied by Windows. The unsuccessful extra path was removed. See docs/FL-STUDIO-HOST-CHECK-2026-11-15.md.
- Prepared install-vst3-system.ps1 to validate the two pinned hashes, refuse overwrites, stage both bundles, and verify installed hashes; execution requires an elevated PowerShell session.
- DAW acceptance remains blocked before plugin load. This is separate from the core fidelity gap: source ADSR/OSC count recovery and iterative spectral fitting are absent; both oscillators currently share the same extracted cycle.

## Pass 6 fidelity refinement — Release build complete; FL acceptance open

- Replaced the single-cycle snapshot generator with a pitch-stability-aware wavetable bank. When analysis finds a contiguous run of at least two voiced frames matching the dominant MIDI note, it extracts up to eight cycles from spaced points in that run, aligns each at a positive-going zero crossing, removes DC, and normalizes each frame. If no stable run exists, generation falls back to one snapshot.
- Patch generation writes the frames as complete 2048-sample wavetable slices; GIN already interprets those slices as morphable table frames. The bank is available through each OSC's existing Position control and modulation routing. The plugin does not auto-route an envelope/LFO, so frame scanning must be set by the user.
- OSC 2 now stays disabled when its only evidence is the peak-group heuristic. The patch defaults to one active OSC; changing the requested layer control is required before generation activates additional OSC slots. This avoids presenting duplicated tables as recovered independent source layers.
- PatchLab Release rebuilt successfully after the layer-slider and fallback-frequency refinements with Visual Studio 2022/MSVC and the bundled CMake executable. Binary SHA-256: `62F48001B2960E106A8EA5B97ACD43772322F4F46BE323FAD19271B77B2F959B`. Field3D remains `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`.
- Demo diagnostic: FFprobe confirms the fixture is 7.0 s, 48 kHz stereo float. A separate Python approximation of the pitch-window selection saw 70 windows, dominant MIDI 81, and a 3-window/0.2 s stable run, suggesting about three candidate frames. This is not a run of the compiled C++ analyzer and not FL Studio evidence.
- **Still open:** exact source ADSR/note-off and source OSC count cannot be inferred from an arbitrary rendered stem; this work does not perform source separation or iterative spectral-error fitting. Per-frame normalization drops the original amplitude changes, and the generated wavetable is mono. OSC Position morphing, MIDI/A-B, save/reopen, sidechain and Field3D routing still need actual FL Studio observation.
- Updated the guarded system installer to stage the just-built project artifact by verified hash. It still refuses to overwrite existing system bundles and requires an elevated PowerShell session; it has not been run.


## Field3D stereo-image correction — 2026-11-15

- User reported that the Field3D stereo image did not look right. Source inspection confirmed the old display drew a spread-sized halo from knob values and did not visualize audio samples.
- Replaced that halo with a vectorscope driven by 256 decimated L/R samples from each processed audio block. The plot shows the actual post-effect signal, peak-normalized for visibility, with live input/output dBFS, correlation, and Side/Mid ratio. The 3D panel now draws separate L/R endpoints and only accepts drag edits within the spatial plot.
- Spread now maps 0.0 to mono, 0.5 to unchanged side level, and 1.0 to 2x side level before the separate Stereo Width multiplier. Pan uses a stereo crossfeed toward the chosen side so the opposite input channel is not discarded at hard pan.
- Field3D Release rebuilt successfully with Visual Studio 2022/MSVC and the project CMake cache; final binary SHA-256: `707B1DCD647AEE33DF1CD1EDF307C1449C2F57E1A4E2F213F39D90FC7F5349DC`. The final incremental build reported no compiler warnings.
- Saved a separate FL Studio host-check copy at `demo/VSTSynthReplixHostCheck/VSTSynthReplixField3DStereoScope.flp`; the previous host-check file was left intact. The prior Field3D build was observed loaded on the Master insert before closing FL Studio to release the binary.
- The system VST3 folder still held the prior Field3D binary (`81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`). Updating it through the hash-guarded installer is pending Windows elevation; the new vectorscope has not yet been observed in FL Studio or verified during playback.

## Field3D stereo-image follow-up — source/build verified; FL playback pending

- The last plot was still too short and unstable: it showed only the newest 256 samples from one audio block and connected L/R coordinates directly. Field3D now keeps a rolling 2,048-point audio-thread snapshot (one point per four frames, about 171 ms at 48 kHz) and plots Mid horizontally against Side vertically; mono therefore collapses onto the center horizontal axis.
- The 3D image now derives its center from measured output channel balance and its width from measured output Side/Mid energy, tempered by left/right channel presence so hard-panned mono does not appear wide. A mono input collapses to one point; the center halo responds to output level. Depth and height remain user-controlled virtual-scene coordinates with approximate depth/elevation processing.
- Release build completed with Visual Studio 2022/MSVC using `cmake --build field3d/Builds-VSTSynthReplix --config Release --target Field3D_VST3`; no compiler warnings were reported. Final binary SHA-256: `14DE58EFD25D709260D7606AD423A21E84361D4EABD574F2CB8C82D9DD24BF87`.
- **Still not confirmed in FL Studio:** the installed system bundle remains at the earlier hash `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`. Windows elevation was canceled on the prior install attempt, so this build has not been loaded or observed during playback. The new build is source/build verified only, not DAW accepted.

## Pass 6 ADSR estimation refinement — Release build complete; host verification open

- Replaced the attack threshold duration with an interpolated 10–90% rise, converted to the `gin::AnalogADSR` attack-time curve used by PatchLab. Sustain is now reported only when a low-variation hold region is found; otherwise the value remains a low-confidence macro candidate.
- When a stable hold and a decaying tail are both present, the analyzer fits the tail in log space to `gin::AnalogADSR`'s exponential release law. The panel labels release as unknown when the WAV has no isolated tail, and patch generation uses a 100 ms fallback instead of silently generating a zero-length release. A WAV still cannot reveal the original MIDI note-off or prove original synth ADSR settings.
- The layer control now exposes only the engine's two real OSC slots; the spectral-group estimate is labeled separately and warns that it is not proof of the source patch's OSC count. This removes the old UI path that accepted three or four layers even though generation could activate only two.
- Updated `install-vst3-system.ps1` to pin the current Release hashes and accept only the verified installed predecessors for replacement. It still requires explicit elevated execution with `-UpdateExisting`; it has not been run.
- PatchLab Release rebuilt successfully with Visual Studio 2022/MSVC. Final binary SHA-256: `DF6B5C2C1B2D9D311605700150C615E6FC91675CEE7F2180A81B74F636B19FC5`. Field3D Release remains `14DE58EFD25D709260D7606AD423A21E84361D4EABD574F2CB8C82D9DD24BF87`.
- **Still open:** neither updated build has been loaded for playback in FL Studio. The system bundles remain PatchLab `62F48001B2960E106A8EA5B97ACD43772322F4F46BE323FAD19271B77B2F959B` and Field3D `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`.

## Field3D visual redesign — FigBug GIN theme reused; DAW check pending

- Field3D now links the same GIN modules used by FigBug Wavetable and uses the upstream `gin::CopperLookAndFeel` class for its controls. This reuses Wavetable's Inter typeface, rotary drawing and copper/charcoal palette rather than approximating them with JUCE defaults.
- Rebuilt the editor as a compact control bank beside two dedicated panels: a draggable XYZ field and a stereo vectorscope. The vectorscope now uses conventional L/R XY coordinates, where mono content lies on the diagonal; live correlation, input/output level and Side/Mid energy remain available below it. The scene rendering and stereo data behavior remain approximate rather than HRTF or a full multi-source spatial mixer.
- Release `Field3D_VST3` rebuilt successfully with Visual Studio 2022/MSVC. The clean incremental build emitted no compiler warnings. Binary SHA-256: `2018771275DB68B6BCCDFF05DAFADA0B95672F9344C8E43A94B52921904C73DC`.
- Updated the guarded installer hash pin. FL Studio still has the previous system bundle `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`; the new editor has not yet been opened in the DAW, and the prior elevated install attempt was canceled.

## Field3D FigBug layout follow-up — local editor opened; FL check pending

- User pointed out that matching only FigBug's Copper theme was too shallow. Removed the rounded floating cards and boxed numeric fields; rebuilt the control bank as flat source-position and stereo-image modules with Wavetable-style graphite headers, fine separators, copper accents, compact value readouts, and the same GIN rotary drawing.
- Kept the draggable XYZ field and audio-backed L/R vectorscope as Field3D-specific displays instead of copying synth-only panels.
- Built `Field3D_VST3` successfully with Visual Studio 2022/MSVC and opened the rebuilt local VST3 in JUCE AudioPluginHost. The interface instantiated; the scope showed `NO SIGNAL` because the helper host had no routed audio input. This is UI-only evidence, not DSP or FL Studio acceptance.
- Release binary SHA-256: `1D108619ACC3E5EC7DF81D5E91EB5FA76C4DE1BA74D8FE141EA3470A759614F9`. Updated the hash-guarded installer to pin this bundle and recognize the prior project build hash.
- FL Studio has not loaded this bundle. The prior elevated system install was canceled; system VST3 contents remain unchanged. The helper host's temporary scan path is stored in its settings; its original file is preserved at `demo/AudioPluginHost-original.settings`, and restore-on-exit has not been confirmed because the host stayed open.

## PatchLab reference analysis and generation — JUCE host observed; FL Studio pending

- Imported demo/CuMai-Synth-Drop-7s.wav (7.0 s, 48 kHz, stereo) in the compiled local PatchLab Release editor hosted by JUCE AudioPluginHost. The plugin displayed its analysis and generated a patch.
- Readout: peak −6.0 dBFS; near-silence 0%; near-full-scale 0.000%; five onsets. Pitch vote share was 30% and marked uncalibrated/ambiguous. UI root MIDI 81 / 880 Hz candidate uses the plugin octave-label convention C3 = MIDI 60; keep MIDI/Hz as the unambiguous values.
- ADSR candidates: A 0.36 s, D 0.52 s, S 69.3%, about 12% heuristic confidence. Release was unknown without an isolated falling tail; generation used the 100 ms fallback. The audio render contains no MIDI note-off evidence.
- User-selected two OSC slots were generated; the host status confirmed three phase-aligned frames in each oscillator. The OSCs share one extracted bank, so this is an editable two-slot patch, not recovered source-layer separation or proof of the original oscillator count.
- A saved-wavetable-missing warning occurred on initial open; the current in-memory generation replaced that asset for this session. Patch state restore, MIDI audition, audio comparison, and FL Studio behavior remain unobserved.
- Local Release hashes at this observation: PatchLab DF6B5C2C1B2D9D311605700150C615E6FC91675CEE7F2180A81B74F636B19FC5; Field3D 1D108619ACC3E5EC7DF81D5E91EB5FA76C4DE1BA74D8FE141EA3470A759614F9. Neither current build has been loaded in FL Studio. Sidechain accepts a routed input bus; a kick WAV cannot trigger it directly in this build.
- **Why still not accepted:** heuristic pitch/ADSR/layer estimates, shared rather than source-separated OSC bank, release fallback, missing restored wavetable asset, no rendered A/B, and no FL Studio load/playback/save-reopen evidence.

## PatchLab installer resource-pack correction — source preflight verified; installation pending

- Rechecked PatchLab’s runtime resource root: Windows uses C:\ProgramData\AudioTools\PatchLab for factory wavetables and factory presets. That directory is absent on this machine, while the current system VST3 bundles are older than the project Release builds.
- The source set has 215 factory .wt2048 tables and 217 factory preset XML files. The two startup fallback tables (Analog PWM Square 01 and Analog PWM Saw 01) exist in the Analog category. Factory presets must be flattened into Presets; the wavetable hierarchy must retain category folders.
- Extended install-vst3-system.ps1 to preflight those resources, stage and verify per-file hashes, install them alongside the hash-pinned VST3 bundles, preserve conflicting files unless -UpdateExisting is supplied, and back up replaced resource files for rollback. The installer still requires elevation and has not been run.
- PowerShell parser reports no syntax errors. This is static syntax evidence only; no installer execution, system file change, FL Studio rescan, or DAW acceptance is claimed.
- **Why still not accepted:** the resource-pack fix is not installed, and FL Studio has not loaded the current PatchLab/Field3D Release. State restore, MIDI sound/A-B, routed sidechain, and Field3D live stereo behavior remain unverified.

## Legacy wavetable-state default — Release rebuilt; DAW verification pending

- The processor now supplies its normal default wavetable identifiers when loading a saved state without wt1/wt2 properties. This prevents older state formats from replacing valid constructor defaults with empty asset names.
- PatchLab_VST3 Release rebuilt successfully with Visual Studio 2022/MSVC using the configured CMake tree. SHA-256: 80401FA065E7F5400423DA01978FC532C0CA32FF46090FD3EB26E1F125132E02.
- Updated the guarded installer to pin this build and permit the known prior project Release hashes, including DF6B5C2. The ProgramData resource pack still must be installed.
- **Evidence limit:** the build succeeded, but the new hash has not been opened in JUCE AudioPluginHost or FL Studio and state save/reopen has not been observed. The earlier 7-second analysis/generation evidence applies to DF6B5C2, not this rebuilt binary.

## Local AudioPluginHost retry for PatchLab 8040 — observation incomplete

- Launched the existing local JUCE AudioPluginHost executable, but did not load the PatchLab 8040 build. The accessibility tree initially returned the host window; a screenshot request then failed with the exact message “foreground window did not report a process id.”
- Refreshed the app and window inventory as required; AudioPluginHost was no longer returned. A PowerShell process check confirmed AudioPluginHost and FL Studio were not running. No matching Windows Application Error/WER events (IDs 1000/1001) appeared in the last 15 minutes.
- This is an incomplete host observation, not evidence of a PatchLab crash. The new build remains build-verified only; restore behavior and FL Studio acceptance remain unverified.

## Field3D FigBug GUI reuse — Release rebuilt; FL Studio install pending

- Reused FigBug/Gin's actual `gin::ParamHeader` for the Source Position and Stereo Image modules, alongside `gin::CopperLookAndFeel` for its Inter typography and rotary rendering. Field3D retains its own spatial-field and L/R vectorscope displays because FigBug's oscillator/filter/envelope layout does not fit a spatial effect.
- Increased UI text scale and 3D grid contrast, restored Copper's default rotary track colours, corrected a non-ASCII separator that rendered incorrectly, and changed the no-input header from a misleading “LIVE ANALYSIS” to “WAITING FOR INPUT” / “SIGNAL ACTIVE”. Reduced the default editor height to 640 px so the full panel fits more host/screen combinations.
- Release `Field3D_VST3` rebuilt successfully with Visual Studio 2022/MSVC. SHA-256: `8714308FAD884A97964607C52451E743CC5F21A445C368F329E0007483BE0615`.
- The preceding local build (`644BBE1…`) opened in JUCE AudioPluginHost and showed the newer module design/status; the final `8714308…` editor has not been observed in the host after the last size/contrast/rotary pass because the helper's accessibility window lookup failed on restart. Build success is confirmed; final visual and audio-input behavior remain unverified.
- Updated `install-vst3-system.ps1` to pin this exact Field3D bundle and allow `1D108619…` as its recognized predecessor. The system VST3 copy remains at `81EB8ED4…`; the FL Studio copy therefore still shows the older UI until the elevated installer runs. No FL Studio load is claimed.

## Field3D standalone holographic UI rebuild - host observed; FL Studio pending

- Rebuilt `Field3DEditor` as a fully self-drawn JUCE interface with no gin/FigBug components, Copper theme or ParamHeader reuse. Removed the gin module and link dependencies from `field3d/CMakeLists.txt`; Field3D now depends only on JUCE.
- New look: dark navy holographic theme with cyan/magenta/lime accents, custom rotary look-and-feel (tick ring, glowing value arc, glass knob, active glow), card modules, header with live status pill and input chip, and a cached dot-grid background.
- The spatial field keeps drag-to-move and Shift-drag height, and adds a floor grid, sweet-spot rings, cage, axes, dashed height stem, L/R spread legs, pulsing orb ping and readout pills. The vectorscope adds a glowing L/R trace, stat chips (IN, OUT, CORR, SIDE/MID) and IN/OUT level meters.
- Release `Field3D_VST3` built with Visual Studio 2022/MSVC; no compiler warnings. Binary SHA-256: `CC83DEBF1A8FC61DA257BFD13A582377F9BD6BE457E8526FD6CFB2DEE4DAE382`.
- Observed in JUCE AudioPluginHost: the 1280x720 editor instantiated and rendered; dragging in the spatial field updated the X/Y knobs, orb position and PAN/DEPTH/HEIGHT readouts. No audio was routed, so live signal/meter behavior remains unobserved. FL Studio has not loaded this build.
- Updated `install-vst3-system.ps1` Field3D hash pin and kept `8714308F...` as a recognized predecessor. System VST3 copy is unchanged.

## Field3D UI supplements - neutral palette, room size, spectrogram, formats, presets, UI scale - host observed; live audio pending

- Reworked the Field3D editor palette to five neutrals (ink, graphite, slate, line, text) plus three status colours (ok, warn, alert) with gradient ramps; removed the cyan/magenta/lime multi-colour theme.
- Added four parameters and DSP: Room Size (3-20 m, cross-fed reflection delay lines), Ceiling (-24..0 dB, soft limiter), Saturation (tanh drive), Compress (one-knob peak compressor). Existing seven parameters keep their IDs.
- Spatial room now scales its cage/floor with Room Size, draws the listener head at the centre floor with an ear-level ring, shows monitor bus nodes for STEREO, M/S, L-C-R, 2.1, 5.1, 7.1 (virtual maps derived from the stereo output), and guide markers for the selected instrument category (always shown; the active preset is highlighted).
- Hover tooltips: custom hotspot map drawn over the editor (knobs, stat chips, bus/host chip, format chips, scene listener/nodes, preset cells). Verified in the host log that pointer movement over the Side/Mid chip produced the tooltip text and repaints; screenshots could not capture the bubble because the capture tool moved the pointer off the hotspot.
- Settings overlay (gear button): 100% / 75% / 50% UI scale. Verified in the host at 100%, 75% (960x540) and 50% (640x360); layout, hover coordinates and drag mapping use a logical 1280x720 space.
- Analysis panel: added monitor format chips and a virtual node map for non-stereo formats; added a 1024-point log-band spectrogram (48 bands x 64 columns, 40 Hz-18 kHz, about 1.4 s) in the new centre-bottom panel.
- Active parameter feedback: the affected room geometry (room walls, ceiling frame, axes, source orb/legs, orb ring) turns status amber with an "AFFECT <PARAMETER>" tag while a knob is hovered/dragged or the source is dragged. Verified for Room Size in the host (room geometry and ROOM pill turned amber, value 8.9 m -> 10.4 m).
- Instrument presets overlay: 14 categories (KICK, SNARE, HATS, BASS, PERC, SYNTH, NOTES, KEYS, PIANO, GUITAR, VOCAL, DRUM BUS, MIX BUS, MASTER) x 20 deterministic presets, applied through host-notifying parameter writes. Verified opening the overlay and applying a KICK preset in the host; the preset values changed the knobs.
- Host / bus chip reads the host description (JUCE AudioPluginHost in the test) and the bus layout (STEREO IN > STEREO OUT). VST3 does not send the mixer track name to plugins, so the mixer/bus name is not auto-detected; nodes follow the selected monitor format.
- Release `Field3D_VST3` built with Visual Studio 2022/MSVC; no compiler warnings. Final binary SHA-256: `7A62018A710E246F809413F09EA9D5CABDEDED915D7848D1FEF34009A6F1F064`.
- Observed in JUCE AudioPluginHost at 1280x720, 960x540 and 640x360: layout, scene drag (X/Y update), room-size drag, format chip switch, presets overlay, settings overlay. Audio was wired Input -> Field3D -> Output but the host input was silent, so live meters, vectorscope trace, spectrogram data, room reflections, saturation, compressor and ceiling were not observed with signal. FL Studio has not loaded this build.
- Updated `install-vst3-system.ps1` Field3D hash pin and kept `CC83DEBF...` as a recognized predecessor. System VST3 copy is unchanged. Host settings were restored and temporary check files were removed.

## Field3D preset library research, verification harness and .vstpreset generation - round-trip verified; host listening QA pending

- Generated `FIELD3D_ARTIST_RESEARCH_DATABASE.md` (197 KB) from structured data: 60 artist/producer/engineer profiles (AR-001..AR-060, 4 per genre family), each with an evidence inventory (source key -> public URL ledger in `field3d_presets/data/sources.py`), A/B/C confidence grades (64 A / 35 B / 6 C facts), observable traits, and an original 11-parameter Field3D interpretation explicitly labeled as design interpretation, not artist presets. Machine-readable mirror at `field3d_presets/data/artists.json`. Fixed the three known data issues (AR-003 typo, AR-019 Mixmag citation, AR-039 Notes/Takumi citation) before generation; added `note.com` and `mixmag_kaytranada` source entries.
- Built a headless verification harness (`field3d_presets/verification/`, plain g++, no CMake/X11 needed) that compiles the real `Field3DProcessor` against `juce_audio_processors_headless` with an APVTS shim. Proof outputs:
  - VST3 component class ID verified against real JUCE code (`harness classid`): `ABCDEF019182FAEB41546C7346334431` (identical ASCII for COM and non-COM FUID layouts).
  - State blob framing captured from the real `getStateInformation()`: `[0x21324356 LE][uint32 LE xml length][single-line <PARAMETERS> XML][0x00]`; default XML is 417 bytes / 426-byte blob.
  - Override round-trip PASS: 11 parameter values set via setValueNotifyingHost, dumped, reloaded through `setStateInformation`, restored values match (tol 1e-4).
- Verified the `.vstpreset` container format line-by-line against the bundled VST3 SDK `vstpresetfile.{h,cpp}`: 48-byte header (`VST3` + version 1 + 32-ASCII class ID + int64 list offset), chunk data concatenated with no per-chunk prologue, `List` chunk at the patched offset carrying absolute offsets/sizes; JUCE wrappers accept a bare APVTS blob in `Comp`/`Cont` (private bypass tail is optional, stripped by the wrapper when absent).
- Implemented `field3d_presets/generator/vstpreset_writer.py` (SDK-exact writer + parser) and `blueprints.py` (BP-001..BP-020 from taxonomy §10, each mapped to taxonomy subgenre/stem IDs, a naming-schema preset name, artist references from the research DB, and QA-aware parameter values).
- Generated 20 concrete `.vstpreset` files under `field3d_presets/vstpresets/` (Comp + Cont + Info MetaInfo XML chunks) plus `presets.json` (§7 metadata schema) and `QA_REPORT.md`. Automated results: 20/20 PASS — file structure, class ID, Comp-blob byte-equality with the harness state dump, 11-parameter round-trip, static QA (ranges, low-end mono discipline: x=0/pan=0 and side gain = width*2*spread <= 0.8 for sub/electric bass stems, naming schema).
- Honest limits: the sandbox lacks X11/freetype/alsa dev packages, so the GUI VST3 bundle itself cannot be compiled here (CMake 4.5.2 + ninja were installed via pip; configuration stops at missing pkg-config/X11). The processor state code, class ID and container format are verified through the headless harness instead. Host-side listening QA (level match, mono fold-down, correlation, transient/LF stability, CPU/latency, headphone/speaker/full-mix translation per taxonomy §11.4) remains pending in FL Studio/AudioPluginHost.
