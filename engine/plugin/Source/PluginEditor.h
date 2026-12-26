#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "Panels.h"
#include "Editor.h"
#include "ReferenceAnalysisPanel.h"

//==============================================================================
class WavetableAudioProcessorEditor : public gin::ProcessorEditor,
                                      public juce::DragAndDropContainer,
                                      private juce::FileDragAndDropTarget,
                                      private juce::Timer
{
public:
    WavetableAudioProcessorEditor (WavetableAudioProcessor&);
    ~WavetableAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void paintOverChildren (juce::Graphics&) override;
    void resized() override;
    void addMenuItems (juce::PopupMenu& m) override;
    bool isInterestedInFileDrag (const juce::StringArray& files) override;
    void fileDragEnter (const juce::StringArray& files, int x, int y) override;
    void fileDragExit (const juce::StringArray& files) override;
    void filesDropped (const juce::StringArray& files, int x, int y) override;
    void timerCallback() override;

    void showAboutInfo() override;

private:
    WavetableAudioProcessor& wtProc;

    gin::TriggeredScope scope { wtProc.scopeFifo };
    gin::SynthesiserUsage usage { wtProc };
    gin::ModulationOverview modOverview { wtProc.modMatrix };
    gin::ModOverlay modOverlay;

    Editor editor { wtProc };
    juce::TextButton referenceButton { "Analyze WAV" };
    ReferenceAnalysisPanel referencePanel { wtProc };
    bool referenceFileDragHover = false;
    juce::String lastWavetableRestoreStatus;

   #if JUCE_DEBUG
    std::unique_ptr<melatonin::Inspector> inspector;
   #endif

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WavetableAudioProcessorEditor)
};
