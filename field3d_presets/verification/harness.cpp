/*
  Field3D preset verification harness (headless).

  Compiles Field3DProcessor against juce_audio_processors_headless (no GUI
  dependency) in order to capture and reload real AudioProcessorValueTreeState
  binary state, so that .vstpreset files can be generated and validated
  without a full plugin build.

  Subcommands:
    dump   [overrides.txt] <out.bin>   set parameter overrides (id=value lines),
                                       call getStateInformation(), write blob.
    load   <blob.bin>                  call setStateInformation(blob) on a fresh
                                       processor and print id=actual values.
    classid                            print the VST3 component class FUID ASCII
                                       for this build (non-COM layout).
*/
#define JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED 1

#include <juce_core/juce_core.h>
#include <juce_events/juce_events.h>
#include <juce_data_structures/juce_data_structures.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>
#include <juce_audio_processors_headless/juce_audio_processors_headless.h>

#include "Field3DProcessor_headless.h"
#include "Field3DProcessor_headless.cpp"

#include <pluginterfaces/base/funknown.h>
#include <juce_VST3Interface.h>

#include <cstdio>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>

namespace
{
    std::map<juce::String, double> readOverrides (const juce::String& path)
    {
        std::map<juce::String, double> result;
        std::ifstream file (path.toStdString());
        std::string line;
        while (std::getline (file, line))
        {
            if (line.empty() || line[0] == '#')
                continue;
            const auto eq = line.find ('=');
            if (eq == std::string::npos)
                continue;
            result[juce::String (line.substr (0, eq))] = std::stod (line.substr (eq + 1));
        }
        return result;
    }
}

int main (int argc, char** argv)
{
    if (argc < 2)
    {
        std::cerr << "usage: harness dump|load|classid ...\n";
        return 2;
    }

    const std::string mode = argv[1];

    if (mode == "classid")
    {
        const auto iid = juce::VST3Interface::jucePluginId (JucePlugin_ManufacturerCode,
                                                            JucePlugin_PluginCode,
                                                            juce::VST3Interface::Type::component);
        const Steinberg::FUID fuid = Steinberg::FUID::fromTUID ((const char*) iid.data());
        char text[64] {};
        fuid.toString (text);
        std::cout << text << "\n";
        return 0;
    }

    if (mode == "dump")
    {
        juce::ScopedJuceInitialiser_GUI libraryInitialiser;

        Field3DProcessor processor;
        processor.prepareToPlay (48000.0, 512);

        std::vector<std::string> args (argv + 2, argv + argc);
        if (! args.empty())
        {
            const auto overrides = readOverrides (juce::String (args.front()));
            for (auto* base : processor.getParameters())
            {
                if (auto* ranged = dynamic_cast<juce::RangedAudioParameter*> (base))
                {
                    const auto it = overrides.find (ranged->getParameterID());
                    if (it != overrides.end())
                        ranged->setValueNotifyingHost (
                            ranged->getNormalisableRange().convertTo0to1 ((float) it->second));
                }
            }
        }

        // Exercise the DSP once so meters/buffers are in a realistic state.
        juce::AudioBuffer<float> buffer (2, 512);
        for (int ch = 0; ch < 2; ++ch)
            for (int i = 0; i < 512; ++i)
                buffer.setSample (ch, i, 0.25f * std::sin ((float) i * 0.05f));
        juce::MidiBuffer midi;
        processor.processBlock (buffer, midi);

        juce::MemoryBlock state;
        processor.getStateInformation (state);

        std::ofstream out (args.size() > 1 ? args[1] : "state.bin", std::ios::binary);
        out.write ((const char*) state.getData(), (std::streamsize) state.getSize());
        std::cout << "bytes=" << state.getSize() << "\n";

        if (auto xml = processor.getXmlFromBinary (state.getData(), (int) state.getSize()))
            std::cout << "xml=" << xml->toString (juce::XmlElement::TextFormat().withoutHeader()) << "\n";
        return 0;
    }

    if (mode == "load")
    {
        juce::ScopedJuceInitialiser_GUI libraryInitialiser;

        std::vector<std::string> args (argv + 2, argv + argc);
        if (args.empty())
        {
            std::cerr << "load: missing blob path\n";
            return 2;
        }

        std::ifstream in (args.front(), std::ios::binary);
        std::vector<char> bytes ((std::istreambuf_iterator<char> (in)),
                                 std::istreambuf_iterator<char>());

        Field3DProcessor processor;
        processor.prepareToPlay (48000.0, 512);
        processor.setStateInformation (bytes.data(), (int) bytes.size());

        for (auto* base : processor.getParameters())
            if (auto* ranged = dynamic_cast<juce::RangedAudioParameter*> (base))
                std::cout << ranged->getParameterID() << "="
                          << juce::String (ranged->getNormalisableRange().convertFrom0to1 (ranged->getValue()), 6)
                          << "\n";
        return 0;
    }

    std::cerr << "unknown mode: " << mode << "\n";
    return 2;
}
