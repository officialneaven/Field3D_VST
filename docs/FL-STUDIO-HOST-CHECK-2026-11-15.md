# FL Studio host-check probe — 2026-11-15

## Result

FL Studio 21 launched, and a host-check project based on FL's default Drum & Bass Template was saved at. Neither target plugin was inserted:

E:/Work Hold/VSTSynthReplix/demo/VSTSynthReplixHostCheck/VSTSynthReplixHostCheck.flp

FL Studio Plugin Manager v1.7.0.3914 completed a scan after the user VST3 folder was added as an extra search path. Searching the results for PatchLab and Field3D returned 0 plugins for each. Neither plugin was opened or loaded, so MIDI, WAV import, sound, sidechain, Field3D routing, and plugin-state save/reopen behavior were not tested.

## Why the scan did not find them

The bundles exist under:

C:/Users/Lenovo LOQ 15/AppData/Local/Programs/Common/VST3/PatchLab.vst3
C:/Users/Lenovo LOQ 15/AppData/Local/Programs/Common/VST3/Field3D.vst3

The Plugin Manager recorded that user directory as a VST custom search path. Image-Line documents that custom search paths are for VST 1/2; Windows VST3 plugins must be installed in the listed default system directories. The previous attempt to copy to C:/Program Files/Common Files/VST3 was denied by Windows, so a scan from the current user location is not sufficient. See [Image-Line's Windows plugin installation locations](https://www.image-line.com/fl-studio-learning/fl-studio-online-manual/html/basics_externalplugins.htm) and [Plugin Manager path limitations](https://www.image-line.com/fl-studio-learning-content/fl-studio-online-manual/html/envsettings_files.htm).

The extra user path was removed from Plugin Manager after confirming it did not expose these VST3s.

## Pinned Release bundles

- PatchLab at the time of the host probe: 1EE6D25FFDAB807922858D5D80EC46572D7F3928A3D1ABEFD8FD62121BBC05DC
- Field3D: 81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8

## Subsequent PatchLab Release build

- Pass-6 fidelity changes rebuilt PatchLab as `62F48001B2960E106A8EA5B97ACD43772322F4F46BE323FAD19271B77B2F959B`; Field3D is unchanged at the hash above.
- The system installer now stages the Release bundles directly from this project and validates their hashes. The new PatchLab binary has not been loaded in FL Studio; all host behavior remains open.

## Acceptance state

VSR-HOST-01 remains open. This probe confirms only that FL Studio 21 starts, a project can be saved in the requested demo folder, and the user-location scan does not discover the VST3 bundles. The installer script at install-vst3-system.ps1 validates both project Release bundles and staged/destination hashes, refuses unapproved bundle overwrites, and requires an elevated PowerShell session. It now also stages the PatchLab factory wavetable and preset resources into the ProgramData resource root with per-file hash checks, keeping wavetable categories and flattening factory presets. It has not been run. The current FL default path contains known older bundles, so run the installer elevated with -UpdateExisting.

The current PatchLab build extracts up to eight phase-aligned frames from a stable pitch run, falling back to a single cycle when none is found. Its OSC banks still share those frames; OSC 2 stays disabled until the user confirms another layer. Estimates remain heuristic, the bank is mono and independently normalized, and exact source ADSR/oscillator-layer recovery and iterative spectral fitting are not implemented.

## Field3D stereo-image follow-up — 2026-11-15

- The first FL Studio load showed Field3D in the Master effects chain. The previous UI showed a fixed spread halo based on parameter values, not the live stereo signal; this is why the stereo image was not representative.
- Rebuilt Field3D with an audio-backed L/R vectorscope and live IN/OUT levels, correlation, Side/Mid ratio, and separate L/R markers in the XYZ scene. Final local Release binary SHA-256: `707B1DCD647AEE33DF1CD1EDF307C1449C2F57E1A4E2F213F39D90FC7F5349DC`.
- Saved the updated host-check project separately as `E:/Work Hold/VSTSynthReplix/demo/VSTSynthReplixHostCheck/VSTSynthReplixField3DStereoScope.flp`.
- **Still pending:** the system VST3 directory contained the prior hash `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`; FL Studio was closed before replacement. The updated binary is awaiting elevation. The live vectorscope has not been confirmed in FL Studio playback.

## Field3D stereo-image follow-up

- Release Field3D was rebuilt with a rolling 2,048-point Mid/Side vectorscope and 3D pan/spread driven by measured output audio; hard-panned mono collapses to a point at the measured edge. Build hash: `14DE58EFD25D709260D7606AD423A21E84361D4EABD574F2CB8C82D9DD24BF87`.
- The system VST3 bundle is still the previous build at hash `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`; the attempted elevated install was canceled. No FL Studio playback verification has occurred for the new vectorscope.
- Status: source and Release build verified; FL Studio load/playback remains open.

## PatchLab envelope-analysis follow-up

- Attack estimation now uses an interpolated 10–90% rise mapped to the engine's exponential attack law. Release is fit only when the analyzer finds both a stable hold and a falling tail; otherwise the UI reports unknown and patch generation uses a 100 ms default.
- The layer control now matches the engine's two OSC slots and labels the spectral-group count as a heuristic, separate from the generated OSC count.
- PatchLab Release hash: `DF6B5C2C1B2D9D311605700150C615E6FC91675CEE7F2180A81B74F636B19FC5`. Current system-installed PatchLab remains `62F48001B2960E106A8EA5B97ACD43772322F4F46BE323FAD19271B77B2F959B` and Field3D remains `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`.
- The installer hash pins now point to both current project builds. FL Studio has not loaded these new bundles; their host behavior remains unverified.

## Field3D editor redesign — 2026-11-15

- Reused FigBug Wavetable's actual GIN `CopperLookAndFeel` and its Inter/copper/charcoal styling in Field3D.
- Reworked the editor into a two-column spatial control bank beside dedicated 3D-field and L/R vectorscope panels. The vectorscope uses conventional L/R XY axes, with mono content on the diagonal; live level, correlation and Side/Mid measurements remain visible.
- Release binary SHA-256: `2018771275DB68B6BCCDFF05DAFADA0B95672F9344C8E43A94B52921904C73DC`. The clean incremental build emitted no compiler warnings.
- FL Studio has not loaded this updated bundle. The system copy remains at `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`; the previously canceled elevated installer is still the only path to installing the new build for the FL Studio test.

## Local JUCE host UI check — 2026-11-15

- The rebuilt Field3D bundle was discovered by JUCE AudioPluginHost from the project's local Release VST3 folder and its editor opened successfully.
- This confirmed UI instantiation only. The helper host had no routed audio source, so its vectorscope showed no signal; this did not verify Field3D DSP or stereo response. FL Studio remains the required acceptance host and the new bundle has not been installed there.
- The helper host's temporary VST3 scan path was written to its settings file for this check. The original settings backup is `demo/AudioPluginHost-original.settings`; the host process remained open after the editor preview was closed, so restore-on-exit has not been verified.

## PatchLab WAV analysis and patch generation in JUCE AudioPluginHost — 2026-11-15

- Opened the local Release PatchLab VST3 in JUCE AudioPluginHost and imported demo/CuMai-Synth-Drop-7s.wav (7.0 seconds, 48 kHz, stereo). The compiled plugin UI completed analysis and enabled patch generation.
- The analyzer reported peak −6.0 dBFS, near-silence 0%, near-full-scale 0.000%, and five onsets. The pitch candidate had 30% vote share and was explicitly marked uncalibrated/ambiguous. The UI displayed root MIDI 81 with its own octave labels (C3 = MIDI 60) and a pitch-band candidate at 880 Hz; preserve MIDI and Hz values because the displayed note name does not follow the common scientific-octave convention.
- ADSR output was a low-confidence macro candidate (about 12%): attack 0.36 s, decay 0.52 s, sustain 69.3%; release was unknown because the clip has no isolated note-off tail. Generation applied a 100 ms release fallback. A rendered WAV cannot reveal the original MIDI note-off.
- Selected two generated OSC slots. The generation status confirmed two active engine OSCs and three phase-aligned source frames loaded into each. Both OSCs use the same extracted bank; this does not establish that the source contained two independent oscillators or layers. No spectral-error fitting or source separation was performed.
- A missing saved-wavetable asset warning appeared when the plugin first opened. Generating from the imported reference replaced the unavailable saved asset for this live session. Patch state was not saved/reopened, and no MIDI audition or source-vs-synth audio comparison was performed.
- This is compiled analyzer/generator UI evidence in JUCE AudioPluginHost only. It is not FL Studio acceptance. At that observation, local PatchLab Release SHA-256 was DF6B5C2C1B2D9D311605700150C615E6FC91675CEE7F2180A81B74F636B19FC5 and local Field3D Release was 1D108619ACC3E5EC7DF81D5E91EB5FA76C4DE1BA74D8FE141EA3470A759614F9. The user-local AppData VST3 copies rehashed to PatchLab 1EE6D25FFDAB807922858D5D80EC46572D7F3928A3D1ABEFD8FD62121BBC05DC and Field3D 81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8. The FL default Program Files VST3 copies are PatchLab 62F48001B2960E106A8EA5B97ACD43772322F4F46BE323FAD19271B77B2F959B and Field3D 81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8; these default-path bundles are older than the local Release builds.
- The FX panel states that a kick must be routed to the optional sidechain input; direct kick-WAV triggering is not implemented in this build. Sidechain routing and audible behavior were not exercised in this host session.
- **Still open:** install/scan the current Release bundles in FL Studio 21, audition MIDI, compare against the reference at matched level, save/reopen state, route an external kick mixer input, and verify Field3D with live stereo playback. Until then, do not call the synth a 1:1 reconstruction or the VSTs DAW-accepted.

## PatchLab factory-resource packaging gap — installer updated; FL Studio pending

- Confirmed the PatchLab code resolves factory tables and factory presets under C:/ProgramData/AudioTools/PatchLab. That directory does not currently exist on this machine, so the installed builds cannot find the default resource pack. Both required fallback files are present in the project source under Resources/WavetablesFLAC/Analog.
- The Release source contains 215 .wt2048 factory wavetable files and 217 preset XML files. The engine’s installation recipe flattens preset XML into Presets because its preset loader does not recurse; the wavetable loader does recurse and uses subfolder names as categories.
- Updated install-vst3-system.ps1 to stage both resource sets to the exact ProgramData path used by PatchLab, preserve wavetable categories, flatten preset XML, and verify every source/staged/installed SHA-256. Existing changed resources are only replaced with -UpdateExisting and are retained in a rollback directory; failures roll back newly copied resources alongside VST3 bundles.
- Parsed the updated PowerShell installer successfully. It has not been executed; no system files were changed. The earlier wavetable warning may have resulted from unavailable factory resources, but generated-patch state save/reopen is still unverified.
- **Still open:** install the packages, scan both current VST3 bundles in FL Studio 21, open PatchLab and Field3D, then test patch restore, MIDI/A-B, routed sidechain, and live stereo response. FL Studio acceptance remains open.

## PatchLab legacy wavetable-state default — Release rebuilt; host restore pending

- Updated state restoration so older plugin states with no wt1/wt2 names retain the processor’s standard Analog PWM Square 01 and Analog PWM Saw 01 selections instead of replacing them with empty names.
- Rebuilt PatchLab_VST3 Release successfully with Visual Studio 2022/MSVC and the existing CMake configuration. New local binary SHA-256: 80401FA065E7F5400423DA01978FC532C0CA32FF46090FD3EB26E1F125132E02. The installer now pins this build and recognizes the prior 62F480 and DF6B5C2 builds for controlled replacement.
- This fix and the resource-pack installer change have not been installed or reopened in a plugin host. The earlier missing-asset warning is not yet considered resolved. The previous analyzer/generator observation was on build DF6B5C2; this rebuilt binary has only build evidence so far.
- The FL default destination currently contains PatchLab 62F48001B2960E106A8EA5B97ACD43772322F4F46BE323FAD19271B77B2F959B and Field3D 81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8, both recognized predecessors in the installer; use -UpdateExisting when running it elevated.
- **Still open:** install the new bundle and factory assets, then check fresh-state and legacy-state restore plus MIDI and audio behavior in FL Studio 21.

## Local AudioPluginHost retry for PatchLab 8040 — observation incomplete

- Launched the existing local JUCE AudioPluginHost executable, but did not load the PatchLab 8040 build. The accessibility tree initially returned the host window; a screenshot request then failed with the exact message “foreground window did not report a process id.”
- Refreshed the app and window inventory as required; AudioPluginHost was no longer returned. A PowerShell process check confirmed AudioPluginHost and FL Studio were not running. No matching Windows Application Error/WER events (IDs 1000/1001) appeared in the last 15 minutes.
- This is an incomplete host observation, not evidence of a PatchLab crash. The new build remains build-verified only; restore behavior and FL Studio acceptance remain unverified.

## Field3D FigBug GUI follow-up — 2026-11-16

- The user pointed out that Field3D should use the FigBug/Wavetable interface more fully. Field3D now uses GIN's actual `gin::ParamHeader` for its source-position and stereo-image modules, and retains the upstream `gin::CopperLookAndFeel` rotary drawing, Inter font and copper/charcoal palette. Its 3D field and L/R vectorscope stay purpose-built because the upstream oscillator/filter/envelope layout does not represent a spatial effect.
- Improved label scale and grid contrast, restored the default Copper rotary colours, replaced a separator that rendered incorrectly, made the top status reflect input presence, and reduced the default editor height to 640 px.
- Release `Field3D_VST3` rebuilt successfully; SHA-256: `8714308FAD884A97964607C52451E743CC5F21A445C368F329E0007483BE0615`. The previous local build `644BBE1…` opened in JUCE AudioPluginHost and showed the module headers/status. The final `8714308…` build did not get a host screenshot after the last visual pass because the Windows accessibility lookup failed on restart; only its build is verified.
- `install-vst3-system.ps1` now pins the `8714308…` build and recognizes `1D108619…` as its predecessor. The FL Studio system bundle remains `81EB8ED4F02E3C59A7BBF811F12CB0EC54CDE8A7E7B01B3EE297371C94B1F2B8`, so FL still loads the older interface until the installer is run elevated with `-UpdateExisting`. No FL Studio load or audio-input behavior is claimed for the new build.
