#pragma once

#include <JuceHeader.h>

#include "WavetableVoice.h"
#include "ReferenceAnalyzer.h"
#include "FX/DeRez2.h"
#include "FX/FireAmp.h"
#include "FX/GrindAmp.h"

#include <array>
#include <functional>

constexpr auto fxGate       = 0;
constexpr auto fxChorus     = 1;
constexpr auto fxDistort    = 2;
constexpr auto fxDelay      = 3;
constexpr auto fxReverb     = 4;

//==============================================================================
class WavetableAudioProcessor : public gin::Processor,
                                public gin::Synthesiser
{
public:
    struct ReferenceFileInfo
    {
        struct Preview
        {
            juce::AudioBuffer<float> samples;
            double sampleRate = 0.0;
        };

        static constexpr int waveformPointCount = 128;
        enum class LoadState { empty, loading, ready, failed };
        enum class AnalysisState { notRun, running, ready, failed };

        LoadState state = LoadState::empty;
        juce::String fileName;
        juce::String fullPath;
        juce::String message;
        double sampleRate = 0.0;
        int64_t lengthInSamples = 0;
        int channels = 0;
        double trimStartSeconds = 0.0;
        double trimEndSeconds = 0.0;
        double silentPercent = 0.0;
        double clippedPercent = 0.0;
        double peakDb = -100.0;
        double progress = 0.0;
        std::array<float, waveformPointCount> waveform {};
        AnalysisState analysisState = AnalysisState::notRun;
        double analysisProgress = 0.0;
        juce::String analysisMessage;
        ReferenceAnalysis analysis;
        int confirmedRootMidiNote = -1;
        int confirmedOscillatorLayers = 0;
        std::shared_ptr<const Preview> preview;

        double getDurationSeconds() const
        {
            return sampleRate > 0.0 ? double (lengthInSamples) / sampleRate : 0.0;
        }
    };

    //==============================================================================
    WavetableAudioProcessor();
    ~WavetableAudioProcessor() override;

    bool supportsMPE() const override { return true; }

    juce::File getProgramDirectory() override;
    juce::Array<juce::File> getFactoryProgramDirectories() override;

    void stateUpdated() override;
    void updateState() override;

    //==============================================================================
    void reset() override;
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout&) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    void updateParams (int blockSize);
    void setupModMatrix();

    //==============================================================================
    void handleMidiEvent (const juce::MidiMessage& m) override;
    void handleController (int ch, int num, int val) override;
    //==============================================================================
    juce::Array<float> getLiveFilterCutoff();
    gin::WTOscillator::Params getLiveWTParams (int osc);

    void reloadWavetables();
    void incWavetable (int osc, int delta);
    void selectWavetable (int osc, const juce::String& tableName);
    using WavetableInspectionCallback = std::function<void (uint64_t, juce::MemoryBlock, int, juce::String)>;
    using WavetableImportCallback = std::function<void (bool, juce::String)>;
    void inspectUserWavetableAsync (int osc, const juce::File& file, WavetableInspectionCallback callback);
    void loadUserWavetableAsync (int osc, uint64_t requestId, juce::MemoryBlock wavData,
                                 juce::String tableName, int size, WavetableImportCallback callback);
    bool isUserWavetableRequestCurrent (int osc, uint64_t requestId) const;
    juce::StringArray getWavetableNames() const;
    juce::Array<juce::File> getWavetableFiles() const;

    void loadReferenceFileAsync (const juce::File& file);
    void analyzeReferenceFileAsync();
    void cancelReferenceFileLoad();
    ReferenceFileInfo getReferenceFileInfo() const;
    void setReferenceTrimPoints (double startSeconds, double endSeconds);
    void setReferenceAnalysisOverrides (int rootMidiNote, int oscillatorLayers);
    juce::String applyReferenceAnalysisPatch();
    bool startReferencePreview();
    void stopReferencePreview();
    bool isReferencePreviewPlaying() const { return referencePreviewPlaying.load (std::memory_order_relaxed); }
    juce::String getWavetableRestoreStatus() const;

    void applyEffects (juce::AudioSampleBuffer& buffer);
    void applyEffect (juce::AudioSampleBuffer& buffer, int fxId);
    void applyEqualizer (juce::AudioSampleBuffer& buffer);

    bool loadWaveTable (gin::Wavetable& table, double sr, const juce::MemoryBlock& wav,
                        const juce::String& format, int size, int maximumTableCount = 0);

    // Voice Params
    struct OSCParams
    {
        OSCParams() = default;

        gin::Parameter::Ptr enable, voices, tune, finetune, level, pos, detune, spread, pan, bend, formant, retrig;

        void setup (WavetableAudioProcessor& p, int idx);

        JUCE_DECLARE_NON_COPYABLE (OSCParams)
    };

    struct SubParams
    {
        SubParams() = default;

        gin::Parameter::Ptr enable, wave, tune, level, pan, retrig;

        void setup (WavetableAudioProcessor& p);

        JUCE_DECLARE_NON_COPYABLE (SubParams)
    };

    struct NoiseParams
    {
        NoiseParams() = default;

        gin::Parameter::Ptr enable, type, level, pan;

        void setup (WavetableAudioProcessor& p);

        JUCE_DECLARE_NON_COPYABLE (NoiseParams)
    };

    struct FilterParams
    {
        FilterParams() = default;

        gin::Parameter::Ptr enable, type, keyTracking, velocityTracking,
                            frequency, resonance, amount, retrig,
                            attack, decay, sustain, release, wt1, wt2, sub, noise;

        void setup (WavetableAudioProcessor& p);

        JUCE_DECLARE_NON_COPYABLE (FilterParams)
    };

    struct EnvParams
    {
        EnvParams() = default;

        gin::Parameter::Ptr enable, attack, decay, sustain, release, retrig;

        void setup (WavetableAudioProcessor& p, int idx);

        JUCE_DECLARE_NON_COPYABLE (EnvParams)
    };

    struct LFOParams
    {
        LFOParams() = default;

        gin::Parameter::Ptr enable, sync, retrig, wave, rate, beat, depth, phase, offset, fade, delay, xgrid, ygrid;

        void setup (WavetableAudioProcessor& p, int idx);

        JUCE_DECLARE_NON_COPYABLE (LFOParams)
    };

    struct StepLFOParams
    {
        StepLFOParams() = default;

        gin::Parameter::Ptr enable, beat, length, retrig;
        gin::Parameter::Ptr level[Cfg::numStepLFOSteps] = { nullptr };

        void setup (WavetableAudioProcessor& p);

        JUCE_DECLARE_NON_COPYABLE (StepLFOParams)
    };

    struct ADSRParams
    {
        ADSRParams() = default;

        gin::Parameter::Ptr attack, decay, sustain, release, velocityTracking, retrig;

        void setup (WavetableAudioProcessor& p);

        JUCE_DECLARE_NON_COPYABLE (ADSRParams)
    };

    // Global Params
    struct GlobalParams
    {
        GlobalParams() = default;

        gin::Parameter::Ptr mono, glideMode, glideRate, legato, level, voices, mpe, pitchBend;

        void setup (WavetableAudioProcessor& p);

        JUCE_DECLARE_NON_COPYABLE (GlobalParams)
    };

    // UI Params
    struct UIParams
    {
        UIParams() = default;

        gin::Parameter::Ptr activeLFO, activeENV, activeMOD;

        void setup (WavetableAudioProcessor& p);

        JUCE_DECLARE_NON_COPYABLE (UIParams)
    };

    struct GateParams
    {
        GateParams() = default;

        gin::Parameter::Ptr enable, beat, length, attack, release;
        gin::Parameter::Ptr l[Cfg::numGateSteps] = { nullptr };
        gin::Parameter::Ptr r[Cfg::numGateSteps] = { nullptr };

        void setup (WavetableAudioProcessor& p);

        JUCE_DECLARE_NON_COPYABLE (GateParams)
    };

    struct ChorusParams
    {
        ChorusParams() = default;

        gin::Parameter::Ptr enable, delay, rate, depth, width, mix;

        void setup (WavetableAudioProcessor& p);

        JUCE_DECLARE_NON_COPYABLE (ChorusParams)
    };

    struct DistortionParams
    {
        DistortionParams() = default;

        gin::Parameter::Ptr enable, amount;

        void setup (WavetableAudioProcessor& p);

        JUCE_DECLARE_NON_COPYABLE (DistortionParams)
    };

    struct DelayParams
    {
        DelayParams() = default;

        gin::Parameter::Ptr enable, sync, time, beat, fb, cf, mix, delay;

        void setup (WavetableAudioProcessor& p);

        JUCE_DECLARE_NON_COPYABLE (DelayParams)
    };

    struct ReverbParams
    {
        ReverbParams() = default;

        gin::Parameter::Ptr enable, size, decay, lowpass, damping, predelay, mix;

        void setup (WavetableAudioProcessor& p);

        JUCE_DECLARE_NON_COPYABLE (ReverbParams)
    };

    struct EQParams
    {
        EQParams() = default;
        gin::Parameter::Ptr low, mid, high;
        void setup (WavetableAudioProcessor& p);
        JUCE_DECLARE_NON_COPYABLE (EQParams)
    };

    struct SidechainParams
    {
        SidechainParams() = default;
        gin::Parameter::Ptr enable, amount, threshold, release;
        void setup (WavetableAudioProcessor& p);
        JUCE_DECLARE_NON_COPYABLE (SidechainParams)
    };

    struct RealtimeBiquad
    {
        float b0 = 1.0f, b1 = 0.0f, b2 = 0.0f, a1 = 0.0f, a2 = 0.0f;
        float z1 = 0.0f, z2 = 0.0f;
        void setCoefficients (float newB0, float newB1, float newB2, float newA1, float newA2)
        {
            b0 = newB0; b1 = newB1; b2 = newB2; a1 = newA1; a2 = newA2;
        }
        float process (float input)
        {
            const auto output = b0 * input + z1;
            z1 = b1 * input - a1 * output + z2;
            z2 = b2 * input - a2 * output;
            return output;
        }
        void reset() { z1 = z2 = 0.0f; }
    };

    struct FXParams
    {
        FXParams() = default;

        gin::Parameter::Ptr fx1, fx2, fx3, fx4, fx5, distMode;

        void setup (WavetableAudioProcessor& p);

        JUCE_DECLARE_NON_COPYABLE (FXParams)
    };

    struct BitCrusherParams
    {
        BitCrusherParams() = default;

        gin::Parameter::Ptr rate, rez, hard, mix;

        void setup (WavetableAudioProcessor& p);

        JUCE_DECLARE_NON_COPYABLE (BitCrusherParams)
    };

    struct FireAmpParams
    {
        FireAmpParams() = default;

        gin::Parameter::Ptr gain, tone, output, mix;

        void setup (WavetableAudioProcessor& p);

        JUCE_DECLARE_NON_COPYABLE (FireAmpParams)
    };

    struct GrindAmpParams
    {
        GrindAmpParams() = default;

        gin::Parameter::Ptr gain, tone, output, mix;

        void setup (WavetableAudioProcessor& p);

        JUCE_DECLARE_NON_COPYABLE (GrindAmpParams)
    };

    //==============================================================================
    gin::ModSrcId modSrcPressure, modSrcTimbre, modSrcPitchbend, modScrPitchBend,
                  modSrcFilter, modSrcNote, modSrcVelocity, modSrcStep, modSrcMonoStep;

    juce::Array<gin::ModSrcId> modSrcCC, modSrcMonoLFO, modSrcLFO, modSrcEnv;

    //==============================================================================

    OSCParams oscParams[Cfg::numOSCs];
    SubParams subParams;
    NoiseParams noiseParams;
    FilterParams filterParams;
    EnvParams envParams[Cfg::numENVs];
    LFOParams lfoParams[Cfg::numLFOs];
    StepLFOParams stepLfoParams;
    FXParams fxParams;

    ADSRParams adsrParams;

    GlobalParams globalParams;
    GateParams gateParams;
    ChorusParams chorusParams;
    DistortionParams distortionParams;
    DelayParams delayParams;
    ReverbParams reverbParams;
    EQParams eqParams;
    SidechainParams sidechainParams;
    BitCrusherParams bitcrusherParams;
    FireAmpParams fireAmpParams;
    GrindAmpParams grindAmpParams;
    UIParams uiParams;

    //==============================================================================
    gin::GateEffect gate;
    gin::Modulation chorus { 0.5f };
    gin::StereoDelay stereoDelay { 120.1 };
    gin::PlateReverb<float, int> reverb;
    gin::GainProcessor outputGain;
    gin::AudioFifo scopeFifo { 2, 44100 };
    float distortionVal = 0.0f;
    DeRez2  bitcrusher;
    FireAmp fireAmp;
    GrindAmp grindAmp;

    gin::Wavetable osc1Tables;
    gin::Wavetable osc2Tables;

    gin::BandLimitedLookupTables analogTables;

    juce::Value osc1Table, osc2Table;
    juce::MemoryBlock userTable1, userTable2;
    int osc1Size = -1, osc2Size = -1;

    //==============================================================================
    gin::ModMatrix modMatrix;

    gin::LFO modLFOs[Cfg::numLFOs];
    gin::StepLFO modStepLFO;

    juce::AudioPlayHead* playhead = nullptr;
    bool blockMissed = false;
    bool presetLoaded = false;
    bool lastMono = false;

    struct CurTable
    {
        juce::String name;
        double sampleRate = 0.0;
    };

    CurTable curTables[Cfg::numOSCs];

    juce::CriticalSection dspLock;
    juce::Random rng;
    RealtimeBiquad eqFilters[3][2];
    float sidechainEnvelope = 0.0f;

	MTSClient* mtsClient = nullptr;

private:
    void setReferenceFileInfo (const ReferenceFileInfo& info, uint64_t requestId);
    void setReferenceAnalysisProgress (double progress, uint64_t requestId);
    void renderReferencePreview (juce::AudioBuffer<float>& buffer);
    bool loadUserWavetable (int osc, const juce::MemoryBlock& raw, const juce::String& tableName,
                            int size, const std::function<bool()>& shouldCancel,
                            juce::String& errorMessage);

    juce::ThreadPool referenceFileJobs { 1 };
    std::atomic<uint64_t> referenceLoadRequestId { 0 };
    std::array<std::atomic<uint64_t>, Cfg::numOSCs> wavetableImportRequestIds {};
    mutable juce::CriticalSection referenceFileInfoLock;
    mutable juce::CriticalSection generatedTableStateLock;
    juce::String wavetableRestoreStatus;
    ReferenceFileInfo referenceFileInfo;
    std::shared_ptr<const ReferenceFileInfo::Preview> referencePreview;
    int64_t referencePreviewPosition = 0;
    std::atomic<bool> referencePreviewPlaying { false };

    bool isParamLocked (gin::Parameter* p) override;
    float getSmoothingTime (gin::Parameter*);

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WavetableAudioProcessor)
};
