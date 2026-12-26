#pragma once

#include <JuceHeader.h>

#include "PluginProcessor.h"

class ReferenceAnalysisPanel final : public juce::Component,
                                     private juce::FileDragAndDropTarget,
                                     private juce::Timer
{
public:
    explicit ReferenceAnalysisPanel (WavetableAudioProcessor& processor);

    std::function<void()> onClose;
    void loadReferenceFile (const juce::File& file);

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    bool isInterestedInFileDrag (const juce::StringArray& files) override;
    void fileDragEnter (const juce::StringArray& files, int x, int y) override;
    void fileDragExit (const juce::StringArray& files) override;
    void filesDropped (const juce::StringArray& files, int x, int y) override;
    void timerCallback() override;
    void chooseFile();
    void loadFile (const juce::File& file);
    void updateTrimControls (const WavetableAudioProcessor::ReferenceFileInfo& info);
    void updateAnalysisControls (const WavetableAudioProcessor::ReferenceFileInfo& info);
    void updateFxControls();

    WavetableAudioProcessor& processor;
    juce::TextButton browseButton { "Browse WAV…" };
    juce::TextButton analysisButton { "Run analysis" };
    juce::TextButton generatePatchButton { "Generate patch" };
    juce::TextButton referencePreviewButton { "Play reference" };
    juce::TextButton viewButton { "Analysis view" };
    juce::TextButton cancelButton { "Cancel scan" };
    juce::TextButton closeButton { "Close" };
    juce::ToggleButton sidechainEnableButton { "Sidechain ducking" };
    juce::Label trimStartLabel { "trimStart", "Trim start" };
    juce::Label trimEndLabel { "trimEnd", "Trim end" };
    juce::Label rootNoteLabel { "rootNote", "Reference root MIDI note" };
    juce::Label layerCountLabel { "layerCount", "Requested OSC layers (engine max 2)" };
    juce::Slider trimStartSlider;
    juce::Slider trimEndSlider;
    juce::Slider rootNoteSlider;
    juce::Slider layerCountSlider;
    std::array<juce::Slider, 6> fxSliders;
    std::array<juce::Label, 6> fxLabels;
    std::array<gin::Parameter::Ptr, 6> fxControlParameters;
    std::unique_ptr<juce::FileChooser> chooser;
    WavetableAudioProcessor::ReferenceFileInfo lastInfo;
    juce::String patchMessage;
    bool dragHover = false;
    int viewMode = 0;
    bool wasReferencePreviewPlaying = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ReferenceAnalysisPanel)
};
