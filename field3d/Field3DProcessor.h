#pragma once

#include <JuceHeader.h>

#include <array>
#include <cstdint>
#include <vector>

class Field3DProcessor final : public juce::AudioProcessor
{
public:
    // About 170 ms of display history at 48 kHz when sampling every fourth frame.
    static constexpr int scopePointCapacity = 2048;
    static constexpr int spectrumBands = 48;
    static constexpr int spectrumColumns = 64;
    static constexpr int spectrumFftOrder = 10;
    static constexpr int spectrumFftSize = 1 << spectrumFftOrder;

    Field3DProcessor();

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;
    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& name) override;
    void getStateInformation(juce::MemoryBlock& destinationData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState parameters;
    float getInputRms() const { return inputRms.load(std::memory_order_relaxed); }
    float getOutputRms() const { return outputRms.load(std::memory_order_relaxed); }
    float getOutputCorrelation() const { return outputCorrelation.load(std::memory_order_relaxed); }
    float getOutputWidth() const { return outputWidth.load(std::memory_order_relaxed); }
    float getOutputPan() const { return outputPan.load(std::memory_order_relaxed); }
    float getOutputMidRms() const { return outputMidRms.load(std::memory_order_relaxed); }
    float getOutputSideRms() const { return outputSideRms.load(std::memory_order_relaxed); }
    int getStereoScopeSnapshot (std::array<float, scopePointCapacity>& left,
                                std::array<float, scopePointCapacity>& right) const;
    void getSpectrumSnapshot (std::array<float, spectrumBands * spectrumColumns>& destination) const;

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    void pushSpectrumColumn();

    std::atomic<float> inputRms { 0.0f };
    std::atomic<float> outputRms { 0.0f };
    std::atomic<float> outputCorrelation { 0.0f };
    std::atomic<float> outputWidth { 0.0f };
    std::atomic<float> outputPan { 0.0f };
    std::atomic<float> outputMidRms { 0.0f };
    std::atomic<float> outputSideRms { 0.0f };
    std::array<std::atomic<float>, scopePointCapacity> scopeLeft {};
    std::array<std::atomic<float>, scopePointCapacity> scopeRight {};
    std::atomic<uint64_t> scopeWriteIndex { 0 };
    uint32_t scopeDecimationCounter = 0;
    double currentSampleRate = 44100.0;
    float elevationFilterState[2] { 0.0f, 0.0f };

    std::array<std::atomic<float>, spectrumBands * spectrumColumns> spectrumData {};
    std::atomic<uint64_t> spectrumWriteIndex { 0 };
    std::array<float, spectrumFftSize> spectrumRing {};
    std::array<float, 2 * spectrumFftSize> spectrumFftBuffer {};
    std::array<float, spectrumFftSize> hannWindow {};
    std::array<int, spectrumBands> bandLowBin {};
    std::array<int, spectrumBands> bandHighBin {};
    int spectrumFill = 0;
    juce::dsp::FFT spectrumFft { spectrumFftOrder };

    std::vector<float> roomDelayLeft;
    std::vector<float> roomDelayRight;
    int roomDelayWrite = 0;
    int roomBufferSize = 1;
    float compressorEnvelope = 0.0f;

    juce::SmoothedValue<float> xSmoother, ySmoother, zSmoother, spreadSmoother,
                               centerSmoother, panSmoother, widthSmoother,
                               roomSmoother, ceilingSmoother, saturationSmoother, compressSmoother;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Field3DProcessor)
};
