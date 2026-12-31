#!/usr/bin/env bash
# Build the headless Field3D verification harness (state round-trip / class-id proof).
# Usage: bash build_harness.sh [output_dir]
set -euo pipefail
cd "$(dirname "$0")/../.."   # repo root

OUT="${1:-field3d_presets/verification/build}"
mkdir -p "$OUT"

MODS=engine/modules/juce/modules
INC="-Imodules_root_stub"
INC="-I$MODS"
INC="$INC -I$MODS/juce_core -I$MODS/juce_events -I$MODS/juce_data_structures -I$MODS/juce_audio_basics -I$MODS/juce_dsp -I$MODS/juce_audio_processors_headless -I$MODS/juce_audio_processors/utilities -Ifield3d_presets/verification/shim -I$MODS/juce_audio_processors/utilities -I$MODS/juce_audio_processors_headless/utilities -I$MODS/juce_audio_processors_headless/format_types/VST3_SDK"

CXXFLAGS="-std=c++20 -O1 -g -fno-omit-frame-pointer -Wno-unknown-pragmas -Wno-unused-parameter"
DEFS="-DJUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1 -DJUCE_USE_CURL=0 -DJUCE_WEB_BROWSER=0 -DJUCE_USE_FLAC=0 -DJUCE_USE_OGGVORBIS=0 -DJUCE_USE_WINDOWS_MEDIA_FORMAT=0 -DJUCE_USE_LAME_AUDIO_FORMAT=0 -DJUCE_MODULE_AVAILABLE_juce_core=1 -DJUCE_MODULE_AVAILABLE_juce_events=1 -DJUCE_MODULE_AVAILABLE_juce_data_structures=1 -DJUCE_MODULE_AVAILABLE_juce_audio_basics=1 -DJUCE_MODULE_AVAILABLE_juce_dsp=1 -DJUCE_MODULE_AVAILABLE_juce_audio_formats=1 -DJUCE_MODULE_AVAILABLE_juce_audio_processors_headless=1 -DJUCE_DONT_DECLARE_PROJECTUNUSED_MACROS=1"
DEFS="$DEFS -DJucePlugin_Name=\"Field3D\" -DJucePlugin_Desc=\"Field3D\" -DJucePlugin_ManufacturerCode=0x41546C73 -DJucePlugin_PluginCode=0x46334431 -DJucePlugin_WantsMidiInput=0 -DJucePlugin_ProducesMidiOutput=0 -DJucePlugin_IsSynth=0 -DJucePlugin_IsMidiEffect=0 -DJucePlugin_EditorRequiresKeyboardFocus=0 -DJucePlugin_VersionCode=0x100 -DJucePlugin_VersionString=\"0.1.0\" -DJucePlugin_Vst3Category=\"Fx\" -DJucePlugin_VSTUniqueID=JucePlugin_PluginCode"

compile_module () {
    local name="$1"; local src="$2"
    echo "  compile $name"
    g++ $CXXFLAGS $DEFS $INC -c "$src" -o "$OUT/$name.o"
}

compile_module juce_core                "$MODS/juce_core/juce_core.cpp"
compile_module juce_events              "$MODS/juce_events/juce_events.cpp"
compile_module juce_data_structures     "$MODS/juce_data_structures/juce_data_structures.cpp"
compile_module juce_audio_basics        "$MODS/juce_audio_basics/juce_audio_basics.cpp"
compile_module juce_dsp                 "$MODS/juce_dsp/juce_dsp.cpp"
compile_module juce_audio_formats          "$MODS/juce_audio_formats/juce_audio_formats.cpp"
compile_module juce_core_zlib              "$MODS/juce_core/juce_core_zlib.c"
compile_module juce_core_time              "$MODS/juce_core/juce_core_CompilationTime.cpp"
compile_module juce_audio_processors_headless "$MODS/juce_audio_processors_headless/juce_audio_processors_headless.cpp"
compile_module sdk_funknown "$MODS/juce_audio_processors_headless/format_types/VST3_SDK/pluginterfaces/base/funknown.cpp"

echo "  compile apvts_state"
g++ $CXXFLAGS $DEFS $INC -I$MODS/juce_audio_processors/utilities \
    -c field3d_presets/verification/shim/apvts_state.cpp -o "$OUT/apvts_state.o"

echo "  compile harness"
g++ $CXXFLAGS $DEFS $INC \
    -c field3d_presets/verification/harness.cpp -o "$OUT/harness.o"

echo "  link"
g++ -o "$OUT/harness" $OUT/juce_core.o $OUT/juce_events.o $OUT/juce_data_structures.o \
    $OUT/juce_audio_basics.o $OUT/juce_dsp.o $OUT/juce_core_zlib.o $OUT/juce_core_time.o $OUT/juce_audio_formats.o $OUT/juce_audio_processors_headless.o $OUT/sdk_funknown.o \
    $OUT/apvts_state.o $OUT/harness.o \
    -lpthread -ldl

echo "done: $OUT/harness"
