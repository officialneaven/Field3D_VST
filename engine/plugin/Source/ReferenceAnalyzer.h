#pragma once

#include <JuceHeader.h>

#include <array>
#include <functional>

struct ReferenceAnalysis
{
    static constexpr int spectrumRows = 16;
    static constexpr int spectrumBands = 64;
    static constexpr int wavetableSize = 2048;
    static constexpr int maxSourceFrames = 8;

    bool valid = false;
    juce::String message;
    double dominantFrequencyHz = 0.0;
    int rootMidiNote = 60;
    double pitchConfidence = 0.0;
    double attackSeconds = 0.0;
    double decaySeconds = 0.0;
    double sustainPercent = 0.0;
    double releaseSeconds = 0.0;
    bool releaseTailObserved = false;
    double envelopeConfidence = 0.0;
    int onsetCount = 0;
    int candidateOscillatorLayers = 1;
    double layerConfidence = 0.0;
    double harmonicPercent = 0.0;
    double spectralCentroidHz = 0.0;
    double stereoWidth = 0.0;
    bool hasSourceFrames = false;
    int sourceFrameCount = 0;
    double sourceCycleFrequencyHz = 0.0;
    std::array<float, maxSourceFrames * wavetableSize> sourceFrames {};
    std::array<float, spectrumRows * spectrumBands> spectrum {};
};

class ReferenceAnalyzer
{
public:
    using ProgressCallback = std::function<void (double)>;
    using CancelCallback = std::function<bool()>;

    static ReferenceAnalysis analyze (juce::AudioFormatReader& reader,
                                     double trimStartSeconds,
                                     double trimEndSeconds,
                                     ProgressCallback reportProgress,
                                     CancelCallback shouldCancel);
};
