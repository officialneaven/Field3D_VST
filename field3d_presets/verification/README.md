# Field3D verification harness

Headless build of `Field3DProcessor` used to prove the preset/state pipeline
without a full plugin build (the sandbox lacks X11/freetype/alsa dev packages,
so the GUI plugin cannot be compiled here).

## What it proves

1. **Class ID** — `harness classid` runs the real JUCE
   `VST3Interface::jucePluginId(JucePlugin_ManufacturerCode='ATls',
   JucePlugin_PluginCode='F3D1', Type::component)` and prints
   `FUID::toString` output: `ABCDEF019182FAEB41546C7346334431`.
   (COM and non-COM layouts print the same ASCII string.)
2. **State framing** — `harness dump` calls the real
   `Field3DProcessor::getStateInformation()` and shows the blob framing:
   `0x21324356` LE magic + `uint32` LE XML length + single-line APVTS XML
   (`<PARAMETERS><PARAM id="..." value="..."/>...`) + trailing `0x00`.
3. **Round-trip** — `harness load` calls `setStateInformation()` on a fresh
   processor; the generator compares all 11 restored parameter values.
4. **End-to-end preset load** — `generate_presets.py` extracts the `Comp`
   chunk from each generated `.vstpreset` and loads it through `harness load`.

## Files

- `harness.cpp` — main() with `dump` / `load` / `classid` subcommands.
- `shim/apvts_state.cpp` — compiles `juce_AudioProcessorValueTreeState` against
  `juce_audio_processors_headless` + `juce_data_structures` (GUI attachment
  classes are trimmed out via `shim/apvts_headless.cpp`; the plugin itself is
  untouched).
- `shim/Field3DProcessor_headless.{h,cpp}` — **derived copies** of
  `field3d/Field3DProcessor.{h,cpp}` with `JuceHeader.h` replaced by explicit
  module includes and `createEditor()` returning `nullptr`. Any DSP change must
  be re-copied here before regenerating presets.
- `build_harness.sh` — compiles the required JUCE modules (core, events,
  data_structures, audio_basics, dsp, audio_formats, audio_processors_headless,
  plus SDK `funknown.cpp`, zlib and compilation-time helpers) into
  `build/harness`.

## Rebuild after modifying the processor or generator

```sh
bash field3d_presets/verification/build_harness.sh
python3 field3d_presets/generator/generate_presets.py
```

`cmake`/`ninja` are not needed for the harness (plain g++). CMake 4.x is
available via `pip install --break-system-packages cmake` if a full build is
attempted elsewhere; the full VST3 build additionally needs X11/freetype/alsa
dev headers that are absent in this sandbox.
