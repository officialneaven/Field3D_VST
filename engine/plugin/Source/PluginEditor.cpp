#include "PluginProcessor.h"
#include "PluginEditor.h"

#include <algorithm>

//==============================================================================
WavetableAudioProcessorEditor::WavetableAudioProcessorEditor (WavetableAudioProcessor& p)
    : ProcessorEditor (p), wtProc (p)
{
    scope.setName ("scope");
    scope.setNumChannels (2);
    scope.setTriggerMode (gin::TriggeredScope::TriggerMode::Up);
    scope.setColour (gin::TriggeredScope::traceColourId + 0, findColour(gin::PluginLookAndFeel::accentColourId, true).withAlpha (0.7f));
    scope.setColour (gin::TriggeredScope::traceColourId + 1, findColour(gin::PluginLookAndFeel::accentColourId, true).withAlpha (0.7f));
    scope.setColour (gin::TriggeredScope::lineColourId, juce::Colours::transparentBlack);

    addAndMakeVisible (editor);
    addAndMakeVisible (scope);
    addAndMakeVisible (referenceButton);
    addChildComponent (referencePanel);

    referenceButton.setTooltip ("Import a reference WAV for analysis");
    referenceButton.onClick = [this]
    {
        referencePanel.setVisible (! referencePanel.isVisible());
        if (referencePanel.isVisible())
            referencePanel.toFront (true);
    };
    
    usage.panic.onClick = [this]
    {
        wtProc.presetLoaded = true;
    };
    addAndMakeVisible (usage);
    
    addChildComponent (modOverview);
    addAndMakeVisible (modOverlay);

    usage.setBounds (45, 12, 80, 16);
    modOverview.setBounds (usage.getRight() + 10, 12, 150, 16);
    scope.setBounds (704, 5, 187, 30);
    referenceButton.setBounds (535, 7, 128, 25);

    setSize (943, 671);
    startTimerHz (4);
}

WavetableAudioProcessorEditor::~WavetableAudioProcessorEditor()
{
}

//==============================================================================
void WavetableAudioProcessorEditor::showAboutInfo()
{
   #if JUCE_DEBUG
    if (inspector == nullptr)
    {
        inspector = std::make_unique<melatonin::Inspector> (*this);
        inspector->setVisible(true);
    }
    else
    {
        inspector = nullptr;
    }
   #else
    ProcessorEditor::showAboutInfo();
   #endif
}

void WavetableAudioProcessorEditor::paint (juce::Graphics& g)
{
    ProcessorEditor::paint (g);

    if (titleBar != nullptr)
        titleBar->setShowBrowser (true);

    g.fillAll (findColour (gin::PluginLookAndFeel::blackColourId));

}

void WavetableAudioProcessorEditor::paintOverChildren (juce::Graphics& g)
{
    gin::ProcessorEditor::paintOverChildren (g);
    if (! referenceFileDragHover)
        return;

    const auto dropArea = getLocalBounds().reduced (12).toFloat();
    g.setColour (juce::Colour (0x3358d6bd));
    g.fillRoundedRectangle (dropArea, 12.0f);
    g.setColour (juce::Colour (0xff58d6bd));
    g.drawRoundedRectangle (dropArea, 12.0f, 3.0f);
    g.drawFittedText ("Drop WAV to analyze", getLocalBounds().reduced (32),
                      juce::Justification::centred, 1);
}

bool WavetableAudioProcessorEditor::isInterestedInFileDrag (const juce::StringArray& files)
{
    return std::any_of (files.begin(), files.end(), [] (const juce::String& path)
    {
        const juce::File file (path);
        return file.hasFileExtension ("wav") || file.hasFileExtension ("wave");
    });
}

void WavetableAudioProcessorEditor::fileDragEnter (const juce::StringArray&, int, int)
{
    referenceFileDragHover = true;
    repaint();
}

void WavetableAudioProcessorEditor::fileDragExit (const juce::StringArray&)
{
    referenceFileDragHover = false;
    repaint();
}

void WavetableAudioProcessorEditor::filesDropped (const juce::StringArray& files, int, int)
{
    referenceFileDragHover = false;
    for (const auto& path : files)
    {
        const juce::File file (path);
        if (file.hasFileExtension ("wav") || file.hasFileExtension ("wave"))
        {
            referencePanel.loadReferenceFile (file);
            referencePanel.setVisible (true);
            referencePanel.toFront (true);
            repaint();
            break;
        }
    }
}

void WavetableAudioProcessorEditor::timerCallback()
{
    const auto status = wtProc.getWavetableRestoreStatus();
    if (status == lastWavetableRestoreStatus)
        return;

    lastWavetableRestoreStatus = status;
    if (status.isNotEmpty())
        juce::AlertWindow::showMessageBoxAsync (juce::MessageBoxIconType::WarningIcon,
            "Wavetable Restore", "A saved wavetable could not be restored. A fallback table was loaded when available.\n\n"
                                 + status);
}

void WavetableAudioProcessorEditor::resized()
{
    ProcessorEditor::resized ();

    auto rc = getLocalBounds().reduced (1);
    rc.removeFromTop (40);

    editor.setBounds (rc);
    patchBrowser.setBounds (rc);
    modOverlay.setBounds (getLocalBounds());

    referencePanel.setBounds (getLocalBounds().reduced (100, 72));
}

void WavetableAudioProcessorEditor::addMenuItems (juce::PopupMenu& m)
{
    m.addSeparator();
    m.addItem ("MPE", true, wtProc.globalParams.mpe->getUserValueBool(), [this]
    {
        wtProc.globalParams.mpe->setUserValue (wtProc.globalParams.mpe->getUserValueBool() ? 0.0f : 1.0f);

		if (auto props = wtProc.getSettings())
			props->setValue ("mpe", wtProc.globalParams.mpe->getUserValueBool());
    });

    auto setSize = [this] (float scale)
    {
        if (auto p = findParentComponentOfClass<gin::ScaledPluginEditor>())
            p->setScale (scale);
    };

    juce::PopupMenu um;
    um.addItem ("50%",  [setSize] { setSize (0.50f); });
    um.addItem ("75%",  [setSize] { setSize (0.75f); });
    um.addItem ("100%", [setSize] { setSize (1.00f); });
    um.addItem ("150%", [setSize] { setSize (1.50f); });
    um.addItem ("200%", [setSize] { setSize (2.00f); });

    m.addSubMenu ("UI Size", um);

    m.addSeparator();

    m.addItem ("Manual", [] { juce::URL ("https://github.com/FigBug/Wavetable/blob/master/Manual.md").launchInDefaultBrowser(); });
}
