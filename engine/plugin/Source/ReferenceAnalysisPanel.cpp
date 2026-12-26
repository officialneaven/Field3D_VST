#include "ReferenceAnalysisPanel.h"

#include <algorithm>

ReferenceAnalysisPanel::ReferenceAnalysisPanel (WavetableAudioProcessor& p)
    : processor (p)
{
    browseButton.onClick = [this] { chooseFile(); };
    analysisButton.onClick = [this]
    {
        patchMessage.clear();
        processor.analyzeReferenceFileAsync();
    };
    generatePatchButton.onClick = [this]
    {
        patchMessage = processor.applyReferenceAnalysisPatch();
        repaint();
    };
    referencePreviewButton.onClick = [this]
    {
        if (processor.isReferencePreviewPlaying())
        {
            processor.stopReferencePreview();
            patchMessage = "Reference preview stopped; MIDI now plays the current synth sound.";
        }
        else if (processor.startReferencePreview())
        {
            const auto info = processor.getReferenceFileInfo();
            const auto duration = info.preview != nullptr && info.preview->sampleRate > 0.0
                                ? double (info.preview->samples.getNumSamples()) / info.preview->sampleRate : 0.0;
            patchMessage = "Playing " + juce::String (duration, 1)
                         + " s of trimmed reference dry; it replaces synth output until the clip ends.";
        }
        else
            patchMessage = "Reference preview is unavailable; re-run analysis to load the audition clip.";
        repaint();
    };
    viewButton.onClick = [this]
    {
        viewMode = (viewMode + 1) % 3;
        updateTrimControls (processor.getReferenceFileInfo());
        updateAnalysisControls (processor.getReferenceFileInfo());
        updateFxControls();
        repaint();
    };
    cancelButton.onClick = [this] { processor.cancelReferenceFileLoad(); };
    closeButton.onClick = [this]
    {
        setVisible (false);
        if (onClose != nullptr)
            onClose();
    };

    addAndMakeVisible (browseButton);
    addAndMakeVisible (analysisButton);
    addAndMakeVisible (generatePatchButton);
    addAndMakeVisible (referencePreviewButton);
    generatePatchButton.setVisible (false);
    referencePreviewButton.setVisible (false);
    referencePreviewButton.setTooltip ("Audition a memory-capped preview of the trimmed source; it replaces synth output.");
    addAndMakeVisible (viewButton);
    analysisButton.setVisible (false);
    viewButton.setVisible (false);
    addAndMakeVisible (cancelButton);
    cancelButton.setVisible (false);
    addAndMakeVisible (closeButton);
    addAndMakeVisible (sidechainEnableButton);
    sidechainEnableButton.onClick = [this]
    {
        processor.sidechainParams.enable->setUserValueAsUserAction (sidechainEnableButton.getToggleState() ? 1.0f : 0.0f);
    };
    fxControlParameters = { processor.eqParams.low, processor.eqParams.mid, processor.eqParams.high,
                            processor.sidechainParams.amount, processor.sidechainParams.threshold,
                            processor.sidechainParams.release };
    const std::array<double, 6> fxMinimum { -12.0, -12.0, -12.0, 0.0, -60.0, 10.0 };
    const std::array<double, 6> fxMaximum { 12.0, 12.0, 12.0, 100.0, 0.0, 2000.0 };
    const std::array<juce::String, 6> fxNames { "EQ low · 120 Hz", "EQ mid · 1 kHz", "EQ high · 8 kHz",
                                                "Duck amount", "Duck threshold", "Duck release" };
    for (size_t i = 0; i < fxSliders.size(); ++i)
    {
        fxLabels[i].setText (fxNames[i], juce::dontSendNotification);
        fxLabels[i].setColour (juce::Label::textColourId, juce::Colour (0xffaab3c2));
        fxSliders[i].setSliderStyle (juce::Slider::LinearHorizontal);
        fxSliders[i].setTextBoxStyle (juce::Slider::TextBoxRight, false, 62, 20);
        fxSliders[i].setRange (fxMinimum[i], fxMaximum[i], i < 3 ? 0.1 : 1.0);
        addAndMakeVisible (fxLabels[i]);
        addAndMakeVisible (fxSliders[i]);
        fxSliders[i].onValueChange = [this, i]
        {
            fxControlParameters[i]->setUserValueAsUserAction (float (fxSliders[i].getValue()));
        };
    }
    trimStartLabel.setColour (juce::Label::textColourId, juce::Colour (0xffaab3c2));
    trimEndLabel.setColour (juce::Label::textColourId, juce::Colour (0xffaab3c2));
    rootNoteLabel.setColour (juce::Label::textColourId, juce::Colour (0xffaab3c2));
    layerCountLabel.setColour (juce::Label::textColourId, juce::Colour (0xffaab3c2));
    layerCountSlider.setTooltip ("Choose how many editable PatchLab oscillators to generate. The engine currently supports two; spectral peak groups cannot prove the original source OSC count.");
    trimStartSlider.setRange (0.0, 1.0, 0.01);
    trimEndSlider.setRange (0.0, 1.0, 0.01);
    trimStartSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 64, 18);
    trimEndSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 64, 18);
    trimStartSlider.setTextValueSuffix (" s");
    trimEndSlider.setTextValueSuffix (" s");
    trimStartSlider.setNumDecimalPlacesToDisplay (2);
    trimEndSlider.setNumDecimalPlacesToDisplay (2);
    addAndMakeVisible (trimStartLabel);
    addAndMakeVisible (trimEndLabel);
    addAndMakeVisible (trimStartSlider);
    addAndMakeVisible (trimEndSlider);
    rootNoteSlider.setRange (0.0, 127.0, 1.0);
    rootNoteSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 64, 18);
    layerCountSlider.setRange (1.0, double (Cfg::numOSCs), 1.0);
    layerCountSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 64, 18);
    addAndMakeVisible (rootNoteLabel);
    addAndMakeVisible (layerCountLabel);
    addAndMakeVisible (rootNoteSlider);
    addAndMakeVisible (layerCountSlider);

    trimStartSlider.onValueChange = [this]
    {
        patchMessage.clear();
        auto start = trimStartSlider.getValue();
        auto end = trimEndSlider.getValue();
        if (start > end)
        {
            end = start;
            trimEndSlider.setValue (end, juce::dontSendNotification);
        }
        processor.setReferenceTrimPoints (start, end);
        repaint();
    };
    trimEndSlider.onValueChange = [this]
    {
        patchMessage.clear();
        auto start = trimStartSlider.getValue();
        auto end = trimEndSlider.getValue();
        if (end < start)
        {
            start = end;
            trimStartSlider.setValue (start, juce::dontSendNotification);
        }
        processor.setReferenceTrimPoints (start, end);
        repaint();
    };
    rootNoteSlider.onValueChange = [this]
    {
        patchMessage.clear();
        processor.setReferenceAnalysisOverrides (int (rootNoteSlider.getValue()), -1);
    };
    layerCountSlider.onValueChange = [this]
    {
        patchMessage.clear();
        processor.setReferenceAnalysisOverrides (-1, int (layerCountSlider.getValue()));
    };

    lastInfo = processor.getReferenceFileInfo();
    updateTrimControls (lastInfo);
    updateAnalysisControls (lastInfo);
    updateFxControls();
    startTimerHz (4);
}

void ReferenceAnalysisPanel::paint (juce::Graphics& g)
{
    const auto panel = getLocalBounds().toFloat();
    g.setColour (juce::Colour (0xff151922));
    g.fillRoundedRectangle (panel, 12.0f);

    g.setColour (dragHover ? juce::Colour (0xff58d6bd) : juce::Colour (0xff343b48));
    g.drawRoundedRectangle (panel.reduced (1.0f), 12.0f, dragHover ? 2.0f : 1.0f);

    const auto title = viewMode == 2 ? "PatchLab FX"
                    : (viewMode == 1 ? "Analysis and patch generation" : "Reference WAV");
    const auto subtitle = viewMode == 2
                        ? "Shape the generated synth with EQ, then duck it from a routed kick input."
                        : (viewMode == 1
                           ? "Inspect estimated pitch, envelope and spectral layers, then generate an editable patch."
                           : "Drop an isolated synth or instrument stem here, or browse for a WAV.");

    g.setColour (juce::Colours::white);
    g.setFont (juce::Font (22.0f, juce::Font::bold));
    g.drawText (title, 24, 20, getWidth() - 48, 30, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xffaab3c2));
    g.setFont (juce::Font (13.0f));
    g.drawFittedText (subtitle, 24, 55, getWidth() - 48, 22,
                      juce::Justification::centredLeft, 1);

    const auto content = getLocalBounds().reduced (24).withTrimmedTop (92).withTrimmedBottom (64);
    g.setColour (dragHover ? juce::Colour (0x3358d6bd) : juce::Colour (0xff202630));
    g.fillRoundedRectangle (content.toFloat(), 8.0f);
    g.setColour (juce::Colour (0xff303846));
    g.drawRoundedRectangle (content.toFloat(), 8.0f, 1.0f);

    auto info = processor.getReferenceFileInfo();
    auto textArea = content.reduced (16);
    g.setColour (juce::Colours::white);
    g.setFont (juce::Font (15.0f, juce::Font::bold));
    g.drawFittedText (info.fileName.isNotEmpty() ? info.fileName : "No WAV selected",
                      textArea.removeFromTop (24), juce::Justification::centredLeft, 1);

    g.setColour (juce::Colour (0xffb8c2d1));
    g.setFont (juce::Font (13.0f));
    if (info.state == WavetableAudioProcessor::ReferenceFileInfo::LoadState::ready)
    {
        const auto duration = juce::String (info.getDurationSeconds(), 2) + " s";
        const auto format = juce::String (info.sampleRate / 1000.0, 1) + " kHz  ·  "
                          + juce::String (info.channels) + (info.channels == 1 ? " channel" : " channels");
        g.drawText (duration + "   |   " + format, textArea.removeFromTop (22), juce::Justification::centredLeft);
        g.setColour (juce::Colour (0xff8d98a9));
        g.drawFittedText (info.fullPath, textArea.removeFromTop (26), juce::Justification::centredLeft, 1);
    }

    if (viewMode == 1)
    {
        const auto state = info.analysisState;
        const auto status = state == WavetableAudioProcessor::ReferenceFileInfo::AnalysisState::running
                          ? info.analysisMessage + " " + juce::String (int (info.analysisProgress * 100.0)) + "%"
                          : (state == WavetableAudioProcessor::ReferenceFileInfo::AnalysisState::ready
                             || state == WavetableAudioProcessor::ReferenceFileInfo::AnalysisState::failed
                             ? info.analysisMessage : "Run deep analysis on the current trim range.");
        g.setColour (state == WavetableAudioProcessor::ReferenceFileInfo::AnalysisState::failed
                     ? juce::Colour (0xffff8282) : juce::Colour (0xff72dec4));
        g.drawFittedText (status, textArea.removeFromTop (20), juce::Justification::centredLeft, 1);

        if (state == WavetableAudioProcessor::ReferenceFileInfo::AnalysisState::ready && info.analysis.valid)
        {
            g.setColour (juce::Colour (0xffd5dbe5));
            const auto rootNote = info.confirmedRootMidiNote >= 0
                                ? info.confirmedRootMidiNote : info.analysis.rootMidiNote;
            const auto pitch = juce::MidiMessage::getMidiNoteName (rootNote, true, true, 3);
            const auto rootSource = info.confirmedRootMidiNote >= 0 ? "confirmed" : "candidate";
            const auto layersConfirmed = info.confirmedOscillatorLayers > 0;
            const auto layersLabel = layersConfirmed ? "Requested OSCs (confirmed) "
                                                     : "Spectral-group estimate (one OSC until selected) ";
            const auto line1 = "Root note " + pitch + " (" + rootSource + ")  ·  pitch-band peak candidate "
                             + juce::String (info.analysis.dominantFrequencyHz, 1) + " Hz  ·  pitch vote share "
                             + juce::String (info.analysis.pitchConfidence * 100.0, 0) + "% (heuristic)  ·  onsets "
                             + juce::String (info.analysis.onsetCount) + "  ·  " + layersLabel
                             + juce::String (info.confirmedOscillatorLayers > 0
                                               ? info.confirmedOscillatorLayers : info.analysis.candidateOscillatorLayers)
                             + " (spectral group agreement "
                             + juce::String (info.analysis.layerConfidence * 100.0, 0) + "%, heuristic)";
            g.drawFittedText (line1, textArea.removeFromTop (22), juce::Justification::centredLeft, 2);

            const auto releaseText = info.analysis.releaseTailObserved
                ? juce::String (info.analysis.releaseSeconds, 2) + " s (tail observed)"
                : juce::String ("unknown (no isolated tail)");
            const auto line2 = "Macro ADSR candidate: A " + juce::String (info.analysis.attackSeconds, 2) + " s  ·  D "
                             + juce::String (info.analysis.decaySeconds, 2) + " s  ·  S "
                             + juce::String (info.analysis.sustainPercent, 0) + "%  ·  R " + releaseText
                             + "  ·  " + juce::String (info.analysis.envelopeConfidence * 100.0, 0)
                             + "% heuristic confidence; WAV does not encode MIDI note-off  ·  harmonic "
                             + juce::String (info.analysis.harmonicPercent, 0) + "% harmonic-bin heuristic  ·  centroid "
                             + juce::String (info.analysis.spectralCentroidHz / 1000.0, 2) + " kHz  ·  width "
                             + juce::String (info.analysis.stereoWidth * 100.0, 0) + "%";
            g.drawFittedText (line2, textArea.removeFromTop (42), juce::Justification::centredLeft, 2);

        }

        if (patchMessage.isNotEmpty())
        {
            g.setColour (juce::Colour (0xff72dec4));
            g.drawFittedText (patchMessage, textArea.removeFromTop (38), juce::Justification::centredLeft, 2);
        }

        auto spectrumArea = textArea.removeFromTop (64).reduced (1, 3);
        g.setColour (juce::Colour (0xff394352));
        g.fillRect (spectrumArea);
        if (state == WavetableAudioProcessor::ReferenceFileInfo::AnalysisState::ready && info.analysis.valid)
        {
            const auto cellWidth = float (spectrumArea.getWidth()) / float (ReferenceAnalysis::spectrumBands);
            const auto cellHeight = float (spectrumArea.getHeight()) / float (ReferenceAnalysis::spectrumRows);
            for (int row = 0; row < ReferenceAnalysis::spectrumRows; ++row)
                for (int band = 0; band < ReferenceAnalysis::spectrumBands; ++band)
                {
                    const auto value = info.analysis.spectrum[size_t (row * ReferenceAnalysis::spectrumBands + band)];
                    const auto colour = juce::Colour::fromHSV (0.68f - value * 0.55f, 0.84f,
                                                               0.12f + value * 0.88f, 1.0f);
                    g.setColour (colour);
                    g.fillRect (float (spectrumArea.getX()) + float (band) * cellWidth,
                                float (spectrumArea.getY()) + float (row) * cellHeight,
                                juce::jmax (1.0f, cellWidth), juce::jmax (1.0f, cellHeight));
                }
        }
    }
    else if (viewMode == 2)
    {
        g.setColour (juce::Colour (0xffd5dbe5));
        g.setFont (juce::Font (15.0f, juce::Font::bold));
        g.drawText ("EQ and sidechain", textArea.removeFromTop (24), juce::Justification::centredLeft);
        g.setFont (juce::Font (13.0f));
        g.setColour (juce::Colour (0xffaab3c2));
        g.drawFittedText ("Three-band EQ follows the FX chain. Route a kick mixer track to the optional sidechain input for level ducking;\n"
                          "a kick WAV file cannot be used as a trigger in this build.",
                          textArea.withHeight (42), juce::Justification::topLeft, 2);
    }
    else
    {
        const auto messageColour = info.state == WavetableAudioProcessor::ReferenceFileInfo::LoadState::failed
                                 ? juce::Colour (0xffff8282)
                                 : (info.state == WavetableAudioProcessor::ReferenceFileInfo::LoadState::ready
                                    ? juce::Colour (0xff72dec4) : juce::Colour (0xffd0d6df));
        g.setColour (messageColour);
        const auto message = info.state == WavetableAudioProcessor::ReferenceFileInfo::LoadState::ready
                           ? info.message : info.message;
        g.drawFittedText (message.isNotEmpty() ? message : "Drop an isolated WAV or browse for one.",
                          textArea.removeFromTop (38), juce::Justification::centredLeft, 2);

        if (info.state == WavetableAudioProcessor::ReferenceFileInfo::LoadState::ready)
        {
            g.setColour (juce::Colour (0xffaab3c2));
            g.setFont (juce::Font (12.0f));
            const auto stats = "Peak " + juce::String (info.peakDb, 1) + " dBFS  ·  near-silence "
                             + juce::String (info.silentPercent, 1) + "%  ·  near-full-scale "
                             + juce::String (info.clippedPercent, 3) + "%";
            g.drawText (stats, textArea.removeFromTop (18), juce::Justification::centredLeft);
        }

        auto waveformArea = textArea.removeFromTop (82).reduced (2, 6);
        g.setColour (juce::Colour (0xff4c5668));
        g.drawHorizontalLine (waveformArea.getCentreY(), float (waveformArea.getX()), float (waveformArea.getRight()));
        if (info.state == WavetableAudioProcessor::ReferenceFileInfo::LoadState::ready)
        {
            g.setColour (juce::Colour (0xff58d6bd));
            const auto pointCount = int (info.waveform.size());
            const auto pointWidth = float (waveformArea.getWidth()) / float (pointCount);
            for (int i = 0; i < pointCount; ++i)
            {
                const auto amplitude = juce::jlimit (0.0f, 1.0f, info.waveform[size_t (i)]);
                const auto x = float (waveformArea.getX()) + float (i) * pointWidth;
                const auto height = amplitude * float (waveformArea.getHeight()) * 0.9f;
                g.drawLine (x, float (waveformArea.getCentreY()) - height * 0.5f,
                            x, float (waveformArea.getCentreY()) + height * 0.5f,
                            juce::jmax (1.0f, pointWidth * 0.7f));
            }
        }

        if (info.state == WavetableAudioProcessor::ReferenceFileInfo::LoadState::loading)
        {
            g.setColour (juce::Colour (0xff58d6bd));
            auto progress = waveformArea.withHeight (3).withY (waveformArea.getBottom() - 3);
            g.fillRect (progress.withWidth (int (float (progress.getWidth()) * juce::jlimit (0.0, 1.0, info.progress))));
        }
    }
}

void ReferenceAnalysisPanel::resized()
{
    auto bottom = getLocalBounds().reduced (24).removeFromBottom (36);
    closeButton.setBounds (bottom.removeFromRight (60));
    bottom.removeFromRight (5);
    cancelButton.setBounds (bottom.removeFromRight (70));
    bottom.removeFromRight (5);
    referencePreviewButton.setBounds (bottom.removeFromRight (84));
    bottom.removeFromRight (5);
    generatePatchButton.setBounds (bottom.removeFromRight (90));
    bottom.removeFromRight (5);
    viewButton.setBounds (bottom.removeFromRight (92));
    bottom.removeFromRight (5);
    analysisButton.setBounds (bottom.removeFromRight (82));
    bottom.removeFromRight (5);
    browseButton.setBounds (bottom.removeFromLeft (100));

    const auto content = getLocalBounds().reduced (24).withTrimmedTop (92).withTrimmedBottom (64);
    const auto labelY = content.getBottom() - 82;
    const auto sliderY = labelY + 18;
    const auto halfWidth = (content.getWidth() - 48) / 2;
    trimStartLabel.setBounds (content.getX() + 16, labelY, halfWidth, 18);
    trimEndLabel.setBounds (content.getX() + 32 + halfWidth, labelY, halfWidth, 18);
    trimStartSlider.setBounds (content.getX() + 16, sliderY, halfWidth, 56);
    trimEndSlider.setBounds (content.getX() + 32 + halfWidth, sliderY, halfWidth, 56);
    rootNoteLabel.setBounds (content.getX() + 16, labelY, halfWidth, 18);
    layerCountLabel.setBounds (content.getX() + 32 + halfWidth, labelY, halfWidth, 18);
    rootNoteSlider.setBounds (content.getX() + 16, sliderY, halfWidth, 56);
    layerCountSlider.setBounds (content.getX() + 32 + halfWidth, sliderY, halfWidth, 56);

    sidechainEnableButton.setBounds (content.getX() + 16, content.getY() + 84, 240, 24);
    const auto fxColumnWidth = (content.getWidth() - 64) / 3;
    for (size_t i = 0; i < fxSliders.size(); ++i)
    {
        const auto column = int (i % 3);
        const auto row = int (i / 3);
        const auto x = content.getX() + 16 + column * fxColumnWidth;
        const auto y = content.getY() + 114 + row * 96;
        fxLabels[i].setBounds (x, y, fxColumnWidth - 8, 18);
        fxSliders[i].setBounds (x, y + 18, fxColumnWidth - 8, 36);
    }
}

bool ReferenceAnalysisPanel::isInterestedInFileDrag (const juce::StringArray& files)
{
    return std::any_of (files.begin(), files.end(), [] (const juce::String& path)
    {
        const juce::File file (path);
        return file.hasFileExtension ("wav") || file.hasFileExtension ("wave");
    });
}

void ReferenceAnalysisPanel::fileDragEnter (const juce::StringArray&, int, int)
{
    dragHover = true;
    repaint();
}

void ReferenceAnalysisPanel::fileDragExit (const juce::StringArray&)
{
    dragHover = false;
    repaint();
}

void ReferenceAnalysisPanel::filesDropped (const juce::StringArray& files, int, int)
{
    dragHover = false;
    for (const auto& path : files)
    {
        const juce::File file (path);
        if (file.hasFileExtension ("wav") || file.hasFileExtension ("wave"))
        {
            loadFile (file);
            break;
        }
    }
    repaint();
}

void ReferenceAnalysisPanel::timerCallback()
{
    const auto info = processor.getReferenceFileInfo();
    const auto loading = info.state == WavetableAudioProcessor::ReferenceFileInfo::LoadState::loading;
    const auto analysisRunning = info.analysisState == WavetableAudioProcessor::ReferenceFileInfo::AnalysisState::running;
    const auto previewPlaying = processor.isReferencePreviewPlaying();
    if (wasReferencePreviewPlaying && ! previewPlaying
        && patchMessage.startsWith ("Playing "))
    {
        patchMessage = "Reference preview ended; MIDI now plays the current synth sound.";
        repaint();
    }
    wasReferencePreviewPlaying = previewPlaying;
    const auto analysisReady = info.analysisState == WavetableAudioProcessor::ReferenceFileInfo::AnalysisState::ready
                            && info.analysis.valid;
    cancelButton.setVisible (loading || analysisRunning);
    cancelButton.setButtonText (loading ? "Cancel scan" : "Cancel analysis");
    analysisButton.setEnabled (! analysisRunning);
    analysisButton.setButtonText (analysisRunning ? "Analyzing…"
                                  : (info.analysisState == WavetableAudioProcessor::ReferenceFileInfo::AnalysisState::ready
                                     ? "Re-analyze" : "Run analysis"));
    viewButton.setVisible (info.state == WavetableAudioProcessor::ReferenceFileInfo::LoadState::ready);
    viewButton.setVisible (true);
    viewButton.setButtonText (viewMode == 0 ? "Open analysis" : (viewMode == 1 ? "Open FX" : "Open WAV"));
    analysisButton.setVisible (info.state == WavetableAudioProcessor::ReferenceFileInfo::LoadState::ready
                            && viewMode != 2);
    generatePatchButton.setVisible (analysisReady && viewMode == 1);
    generatePatchButton.setEnabled (analysisReady && viewMode == 1);
    const auto previewReady = analysisReady && viewMode == 1 && info.preview != nullptr;
    referencePreviewButton.setVisible (previewReady);
    referencePreviewButton.setEnabled (previewReady);
    referencePreviewButton.setButtonText (previewPlaying ? "Stop reference" : "Play reference");
    updateFxControls();

    const auto newReference = info.fullPath != lastInfo.fullPath
                           || (info.getDurationSeconds() > 0.0 && lastInfo.getDurationSeconds() <= 0.0);
    if (info.fullPath != lastInfo.fullPath)
    {
        viewMode = 0;
        patchMessage.clear();
    }
    if (newReference || info.state != lastInfo.state)
        updateTrimControls (info);
    if (info.analysisState != lastInfo.analysisState
        || info.confirmedRootMidiNote != lastInfo.confirmedRootMidiNote
        || info.confirmedOscillatorLayers != lastInfo.confirmedOscillatorLayers)
        updateAnalysisControls (info);

    if (info.state != lastInfo.state || info.fileName != lastInfo.fileName || info.fullPath != lastInfo.fullPath
        || info.message != lastInfo.message || info.progress != lastInfo.progress
        || info.sampleRate != lastInfo.sampleRate || info.lengthInSamples != lastInfo.lengthInSamples
        || info.channels != lastInfo.channels || info.silentPercent != lastInfo.silentPercent
        || info.clippedPercent != lastInfo.clippedPercent || info.peakDb != lastInfo.peakDb
        || info.trimStartSeconds != lastInfo.trimStartSeconds || info.trimEndSeconds != lastInfo.trimEndSeconds
        || info.analysisState != lastInfo.analysisState || info.analysisProgress != lastInfo.analysisProgress
        || info.analysisMessage != lastInfo.analysisMessage
        || info.confirmedRootMidiNote != lastInfo.confirmedRootMidiNote
        || info.confirmedOscillatorLayers != lastInfo.confirmedOscillatorLayers)
    {
        lastInfo = info;
        repaint();
    }
}

void ReferenceAnalysisPanel::updateTrimControls (const WavetableAudioProcessor::ReferenceFileInfo& info)
{
    const auto duration = juce::jmax (0.01, info.getDurationSeconds());
    trimStartSlider.setRange (0.0, duration, 0.01);
    trimEndSlider.setRange (0.0, duration, 0.01);
    trimStartSlider.setValue (info.trimStartSeconds, juce::dontSendNotification);
    trimEndSlider.setValue (info.trimEndSeconds > 0.0 ? info.trimEndSeconds : duration, juce::dontSendNotification);
    const auto enabled = info.state == WavetableAudioProcessor::ReferenceFileInfo::LoadState::ready
                      && info.analysisState != WavetableAudioProcessor::ReferenceFileInfo::AnalysisState::running;
    trimStartSlider.setEnabled (enabled);
    trimEndSlider.setEnabled (enabled);
    trimStartLabel.setVisible (viewMode == 0);
    trimEndLabel.setVisible (viewMode == 0);
    trimStartSlider.setVisible (viewMode == 0);
    trimEndSlider.setVisible (viewMode == 0);
}

void ReferenceAnalysisPanel::updateAnalysisControls (const WavetableAudioProcessor::ReferenceFileInfo& info)
{
    const auto visible = viewMode == 1;
    rootNoteLabel.setVisible (visible);
    layerCountLabel.setVisible (visible);
    rootNoteSlider.setVisible (visible);
    layerCountSlider.setVisible (visible);

    const auto rootNote = info.confirmedRootMidiNote >= 0 ? info.confirmedRootMidiNote : info.analysis.rootMidiNote;
    const auto layerCount = info.confirmedOscillatorLayers > 0
                          ? info.confirmedOscillatorLayers : 1;
    rootNoteSlider.setValue (rootNote, juce::dontSendNotification);
    layerCountSlider.setValue (layerCount, juce::dontSendNotification);
    const auto enabled = info.analysisState == WavetableAudioProcessor::ReferenceFileInfo::AnalysisState::ready;
    rootNoteSlider.setEnabled (enabled);
    layerCountSlider.setEnabled (enabled);
}

void ReferenceAnalysisPanel::updateFxControls()
{
    const auto visible = viewMode == 2;
    sidechainEnableButton.setVisible (visible);
    sidechainEnableButton.setToggleState (processor.sidechainParams.enable->getUserValueBool(),
                                          juce::dontSendNotification);
    for (size_t i = 0; i < fxSliders.size(); ++i)
    {
        fxLabels[i].setVisible (visible);
        fxSliders[i].setVisible (visible);
        if (! fxSliders[i].isMouseButtonDown())
            fxSliders[i].setValue (fxControlParameters[i]->getUserValue(), juce::dontSendNotification);
    }
}

void ReferenceAnalysisPanel::chooseFile()
{
    chooser = std::make_unique<juce::FileChooser> ("Choose a reference WAV",
                                                   juce::File(), "*.wav;*.wave");
    juce::Component::SafePointer<ReferenceAnalysisPanel> safeThis (this);
    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                          [safeThis] (const juce::FileChooser& fileChooser)
    {
        if (safeThis != nullptr)
        {
            const auto file = fileChooser.getResult();
            if (file.existsAsFile())
                safeThis->loadFile (file);
        }
    });
}

void ReferenceAnalysisPanel::loadFile (const juce::File& file)
{
    patchMessage.clear();
    viewMode = 0;
    processor.loadReferenceFileAsync (file);
}

void ReferenceAnalysisPanel::loadReferenceFile (const juce::File& file)
{
    loadFile (file);
}
