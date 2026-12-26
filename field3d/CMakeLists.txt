cmake_minimum_required(VERSION 3.24)
project(Field3D VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(
    "${CMAKE_CURRENT_SOURCE_DIR}/../engine/modules/juce"
    "${CMAKE_CURRENT_BINARY_DIR}/JUCE"
)

# Field3D uses only JUCE. Its editor draws its own theme and controls.
juce_add_plugin(Field3D
    COMPANY_NAME "Audio Tools"
    BUNDLE_ID "com.audiotools.field3d"
    PLUGIN_MANUFACTURER_CODE ATls
    PLUGIN_CODE F3D1
    PRODUCT_NAME "Field3D"
    FORMATS VST3
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_CATEGORIES Fx
)

juce_generate_juce_header(Field3D)

target_sources(Field3D PRIVATE
    Field3DEditor.cpp
    Field3DEditor.h
    Field3DProcessor.cpp
    Field3DProcessor.h
)

target_compile_definitions(Field3D PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(Field3D PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
