/*
  Compiles juce_AudioProcessorValueTreeState against the headless audio
  processors module plus juce_data_structures (no GUI dependency).

  GUI attachment implementations (Slider/ComboBox/ButtonAttachment) are
  trimmed out via shim/apvts_headless.cpp; they are not needed for state
  serialization and are never instantiated by the harness or the plugin's
  state code.
*/
#define JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED 1

#include <juce_core/juce_core.h>
#include <juce_events/juce_events.h>
#include <juce_data_structures/juce_data_structures.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>
#include <juce_audio_processors_headless/juce_audio_processors_headless.h>

// Forward declarations standing in for juce_gui_basics types that the APVTS
// header only needs for its (unused here) attachment classes.
namespace juce
{
    class Component;
    class Slider;
    class ComboBox;
    class Button;
    class SliderParameterAttachment;
    class ComboBoxParameterAttachment;
    class ButtonParameterAttachment;
}

#include <juce_AudioProcessorValueTreeState.h>
#include "apvts_headless.cpp"
