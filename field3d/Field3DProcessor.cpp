#include "Field3DProcessor.h"
#include "Field3DEditor.h"

#include <cmath>

namespace
{
    std::unique_ptr<juce::AudioParameterFloat> makeFloatParameter(
        const juce::String& id,
        const juce::String& name,
        float minimum,
        float maximum,
        float defaultValue,
        const juce::String& label = {})
    {
        return std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{id, 1},
            name,
            juce::NormalisableRange<float>{minimum, maximum},
            defaultValue,
            juce::AudioParameterFloatAttributes().withLabel(label));
    }
}

Field3DProcessor::Field3DProcessor()
    : AudioProcessor(BusesProperties()
          .withInput("Input", juce::AudioChannelSet::stereo(), true)
          .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout Field3DProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add(makeFloatParameter("x", "X", -1.0f, 1.0f, 0.0f));
    layout.add(makeFloatParameter("y", "Y", -1.0f, 1.0f, 0.0f));
    layout.add(makeFloatParameter("z", "Z", -1.0f, 1.0f, 0.0f));
    layout.add(makeFloatParameter("spread", "Spread", 0.0f, 1.0f, 0.5f));
    layout.add(makeFloatParameter("center", "Center Level", 0.0f, 1.0f, 1.0f));
    layout.add(makeFloatParameter("pan", "Pan", -1.0f, 1.0f, 0.0f));
    layout.add(makeFloatParameter("width", "Stereo Width", 0.0f, 2.0f, 1.0f));
    layout.add(makeFloatParameter("room", "Room Size", 0.0f, 1.0f, 0.35f));
    layout.add(makeFloatParameter("ceiling", "Ceiling", -24.0f, 0.0f, 0.0f, "dB"));
    layout.add(makeFloatParameter("saturation", "Saturation", 0.0f, 1.0f, 0.0f));
    layout.add(makeFloatParameter("compress", "Compress", 0.0f, 1.0f, 0.0f));
    return layout;
}

void Field3DProcessor::prepareToPlay(double sampleRate, int)
{
    currentSampleRate = sampleRate > 0.0 ? sampleRate : 44100.0;
    scopeWriteIndex.store (0, std::memory_order_relaxed);
    scopeDecimationCounter = 0;
    inputRms.store (0.0f, std::memory_order_relaxed);
    outputRms.store (0.0f, std::memory_order_relaxed);
    outputCorrelation.store (0.0f, std::memory_order_relaxed);
    outputWidth.store (0.0f, std::memory_order_relaxed);
    outputPan.store (0.0f, std::memory_order_relaxed);
    outputMidRms.store (0.0f, std::memory_order_relaxed);
    outputSideRms.store (0.0f, std::memory_order_relaxed);

    xSmoother.reset (currentSampleRate, 0.02);
    ySmoother.reset (currentSampleRate, 0.02);
    zSmoother.reset (currentSampleRate, 0.02);
    spreadSmoother.reset (currentSampleRate, 0.02);
    centerSmoother.reset (currentSampleRate, 0.02);
    panSmoother.reset (currentSampleRate, 0.02);
    widthSmoother.reset (currentSampleRate, 0.02);
    roomSmoother.reset (currentSampleRate, 0.05);
    ceilingSmoother.reset (currentSampleRate, 0.02);
    saturationSmoother.reset (currentSampleRate, 0.02);
    compressSmoother.reset (currentSampleRate, 0.02);
    xSmoother.setCurrentAndTargetValue (parameters.getRawParameterValue ("x")->load());
    ySmoother.setCurrentAndTargetValue (parameters.getRawParameterValue ("y")->load());
    zSmoother.setCurrentAndTargetValue (parameters.getRawParameterValue ("z")->load());
    spreadSmoother.setCurrentAndTargetValue (parameters.getRawParameterValue ("spread")->load());
    centerSmoother.setCurrentAndTargetValue (parameters.getRawParameterValue ("center")->load());
    panSmoother.setCurrentAndTargetValue (parameters.getRawParameterValue ("pan")->load());
    widthSmoother.setCurrentAndTargetValue (parameters.getRawParameterValue ("width")->load());
    roomSmoother.setCurrentAndTargetValue (parameters.getRawParameterValue ("room")->load());
    ceilingSmoother.setCurrentAndTargetValue (parameters.getRawParameterValue ("ceiling")->load());
    saturationSmoother.setCurrentAndTargetValue (parameters.getRawParameterValue ("saturation")->load());
    compressSmoother.setCurrentAndTargetValue (parameters.getRawParameterValue ("compress")->load());
    elevationFilterState[0] = elevationFilterState[1] = 0.0f;

    // Room reflections: two cross-fed delay lines up to 60 ms each.
    roomBufferSize = juce::jmax (16, static_cast<int> (std::ceil (currentSampleRate * 0.125)) + 8);
    roomDelayLeft.assign (static_cast<size_t> (roomBufferSize), 0.0f);
    roomDelayRight.assign (static_cast<size_t> (roomBufferSize), 0.0f);
    roomDelayWrite = 0;
    compressorEnvelope = 0.0f;

    // Spectrogram setup: Hann window and log-spaced band bins.
    for (int i = 0; i < spectrumFftSize; ++i)
        hannWindow[static_cast<size_t> (i)] = 0.5f - 0.5f
            * std::cos (juce::MathConstants<float>::twoPi * static_cast<float> (i)
                        / static_cast<float> (spectrumFftSize - 1));
    spectrumRing.fill (0.0f);
    spectrumFftBuffer.fill (0.0f);
    spectrumFill = 0;
    for (auto& cell : spectrumData)
        cell.store (0.0f, std::memory_order_relaxed);
    spectrumWriteIndex.store (0, std::memory_order_release);

    const auto sr = static_cast<float> (currentSampleRate);
    for (int b = 0; b < spectrumBands; ++b)
    {
        const auto t0 = static_cast<float> (b) / static_cast<float> (spectrumBands);
        const auto t1 = static_cast<float> (b + 1) / static_cast<float> (spectrumBands);
        const auto f0 = 40.0f * std::pow (18000.0f / 40.0f, t0);
        const auto f1 = 40.0f * std::pow (18000.0f / 40.0f, t1);
        const auto lo = juce::jlimit (1, spectrumFftSize / 2 - 1,
                                      static_cast<int> (f0 * static_cast<float> (spectrumFftSize) / sr));
        const auto hi = juce::jlimit (lo + 1, spectrumFftSize / 2,
                                      static_cast<int> (std::ceil (f1 * static_cast<float> (spectrumFftSize) / sr)));
        bandLowBin[static_cast<size_t> (b)] = lo;
        bandHighBin[static_cast<size_t> (b)] = hi;
    }
}

void Field3DProcessor::pushSpectrumColumn()
{
    std::copy (spectrumRing.begin(), spectrumRing.end(), spectrumFftBuffer.begin());
    std::fill (spectrumFftBuffer.begin() + spectrumFftSize, spectrumFftBuffer.end(), 0.0f);
    spectrumFft.performFrequencyOnlyForwardTransform (spectrumFftBuffer.data(), true);

    // Normalise so a full-scale sine reads about 0 dB on the display.
    const auto magnitudeScale = 1.0f / (0.25f * static_cast<float> (spectrumFftSize));
    const auto write = spectrumWriteIndex.load (std::memory_order_relaxed);
    const auto column = static_cast<size_t> (write % static_cast<uint64_t> (spectrumColumns));

    for (int b = 0; b < spectrumBands; ++b)
    {
        auto magnitude = 0.0f;
        for (int bin = bandLowBin[static_cast<size_t> (b)]; bin < bandHighBin[static_cast<size_t> (b)]; ++bin)
            magnitude = juce::jmax (magnitude, spectrumFftBuffer[static_cast<size_t> (bin)]);
        const auto db = juce::Decibels::gainToDecibels (juce::jmax (magnitude * magnitudeScale, 1.0e-6f));
        const auto level = juce::jmap (juce::jlimit (-72.0f, 0.0f, db), -72.0f, 0.0f, 0.0f, 1.0f);
        spectrumData[column * static_cast<size_t> (spectrumBands) + static_cast<size_t> (b)]
            .store (level, std::memory_order_relaxed);
    }

    spectrumWriteIndex.store (write + 1, std::memory_order_release);
    spectrumFill = 0;
}

int Field3DProcessor::getStereoScopeSnapshot (std::array<float, scopePointCapacity>& left,
                                              std::array<float, scopePointCapacity>& right) const
{
    const auto end = scopeWriteIndex.load (std::memory_order_acquire);
    const auto count = int (juce::jmin (uint64_t (scopePointCapacity), end));
    const auto start = end - uint64_t (count);
    for (int i = 0; i < count; ++i)
    {
        const auto sequence = start + uint64_t (i);
        const auto index = size_t (sequence & uint64_t (scopePointCapacity - 1));
        left[static_cast<size_t> (i)] = scopeLeft[index].load (std::memory_order_relaxed);
        right[static_cast<size_t> (i)] = scopeRight[index].load (std::memory_order_relaxed);
    }
    return count;
}

void Field3DProcessor::getSpectrumSnapshot (std::array<float, spectrumBands * spectrumColumns>& destination) const
{
    const auto total = static_cast<int64_t> (spectrumWriteIndex.load (std::memory_order_acquire));
    for (int column = 0; column < spectrumColumns; ++column)
    {
        const auto sequence = total - int64_t (spectrumColumns) + int64_t (column);
        const auto destinationOffset = static_cast<size_t> (column * spectrumBands);
        if (sequence < 0)
        {
            for (int b = 0; b < spectrumBands; ++b)
                destination[destinationOffset + static_cast<size_t> (b)] = 0.0f;
            continue;
        }
        const auto sourceColumn = static_cast<size_t> (static_cast<uint64_t> (sequence) % static_cast<uint64_t> (spectrumColumns));
        for (int b = 0; b < spectrumBands; ++b)
            destination[destinationOffset + static_cast<size_t> (b)] =
                spectrumData[sourceColumn * static_cast<size_t> (spectrumBands) + static_cast<size_t> (b)]
                    .load (std::memory_order_relaxed);
    }
}

void Field3DProcessor::releaseResources()
{
}

bool Field3DProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainInputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void Field3DProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    midi.clear();

    const auto inputChannels = getTotalNumInputChannels();
    const auto outputChannels = getTotalNumOutputChannels();
    for (auto channel = inputChannels; channel < outputChannels; ++channel)
        buffer.clear(channel, 0, buffer.getNumSamples());

    xSmoother.setTargetValue (parameters.getRawParameterValue ("x")->load());
    ySmoother.setTargetValue (parameters.getRawParameterValue ("y")->load());
    zSmoother.setTargetValue (parameters.getRawParameterValue ("z")->load());
    spreadSmoother.setTargetValue (parameters.getRawParameterValue ("spread")->load());
    centerSmoother.setTargetValue (parameters.getRawParameterValue ("center")->load());
    panSmoother.setTargetValue (parameters.getRawParameterValue ("pan")->load());
    widthSmoother.setTargetValue (parameters.getRawParameterValue ("width")->load());
    roomSmoother.setTargetValue (parameters.getRawParameterValue ("room")->load());
    ceilingSmoother.setTargetValue (parameters.getRawParameterValue ("ceiling")->load());
    saturationSmoother.setTargetValue (parameters.getRawParameterValue ("saturation")->load());
    compressSmoother.setTargetValue (parameters.getRawParameterValue ("compress")->load());

    double inputEnergy = 0.0;
    double outputEnergy = 0.0;
    double outputLeftEnergy = 0.0;
    double outputRightEnergy = 0.0;
    double outputCrossEnergy = 0.0;
    double outputMidEnergy = 0.0;
    double outputSideEnergy = 0.0;
    const auto sampleCount = buffer.getNumSamples();
    const auto twoPi = juce::MathConstants<float>::twoPi;
    auto scopeWrite = scopeWriteIndex.load (std::memory_order_relaxed);
    const auto sampleRate = static_cast<float> (currentSampleRate);
    const auto bufferSize = roomBufferSize;
    const auto canUseRoom = bufferSize > 0
        && static_cast<int> (roomDelayLeft.size()) == bufferSize
        && static_cast<int> (roomDelayRight.size()) == bufferSize;
    const auto compressorAttack = std::exp (-1.0f / (0.010f * sampleRate));
    const auto compressorRelease = std::exp (-1.0f / (0.140f * sampleRate));

    for (int frame = 0; frame < sampleCount; ++frame)
    {
        const auto x = xSmoother.getNextValue();
        const auto y = ySmoother.getNextValue();
        const auto z = zSmoother.getNextValue();
        const auto spread = spreadSmoother.getNextValue();
        const auto center = centerSmoother.getNextValue();
        const auto pan = panSmoother.getNextValue();
        const auto width = widthSmoother.getNextValue();
        const auto room = roomSmoother.getNextValue();
        const auto ceilingDb = ceilingSmoother.getNextValue();
        const auto saturation = saturationSmoother.getNextValue();
        const auto compress = compressSmoother.getNextValue();

        const auto depthGain = 1.0f - 0.35f * juce::jmax (0.0f, y);
        const auto sideGain = width * 2.0f * spread;
        const auto combinedPan = juce::jlimit (-1.0f, 1.0f, pan + x);
        const auto elevationCutoff = sampleRate * (0.45f - 0.25f * juce::jmax (0.0f, -z));
        const auto lowpassAlpha = std::exp (-twoPi * juce::jmax (500.0f, elevationCutoff) / sampleRate);

        const auto rawLeft = inputChannels > 0 ? buffer.getSample (0, frame) : 0.0f;
        const auto rawRight = inputChannels > 1 ? buffer.getSample (1, frame) : rawLeft;
        const auto finiteLeft = std::isfinite (rawLeft) ? rawLeft : 0.0f;
        const auto finiteRight = std::isfinite (rawRight) ? rawRight : 0.0f;
        inputEnergy += double (finiteLeft) * double (finiteLeft) + double (finiteRight) * double (finiteRight);

        elevationFilterState[0] = (1.0f - lowpassAlpha) * finiteLeft + lowpassAlpha * elevationFilterState[0];
        elevationFilterState[1] = (1.0f - lowpassAlpha) * finiteRight + lowpassAlpha * elevationFilterState[1];
        const auto left = elevationFilterState[0];
        const auto right = elevationFilterState[1];
        const auto mid = 0.5f * (left + right) * center;
        const auto side = 0.5f * (left - right) * sideGain;
        const auto positionedLeft = (mid + side) * depthGain;
        const auto positionedRight = (mid - side) * depthGain;

        // Move a stereo image by cross-feeding its channels toward the chosen side.
        // At hard pan both channels sum into one output, so the image does not lose
        // whichever source channel happened to be on the opposite side.
        const auto panAmount = std::abs (combinedPan);
        const auto panPower = (1.0f - panAmount) * (1.0f - panAmount) + panAmount * panAmount;
        const auto panGain = panPower > 1.0e-6f ? 1.0f / std::sqrt (panPower) : 1.0f;
        auto outputLeft = combinedPan < 0.0f
            ? (positionedLeft + panAmount * positionedRight) * panGain
            : (1.0f - panAmount) * positionedLeft * panGain;
        auto outputRight = combinedPan > 0.0f
            ? (positionedRight + panAmount * positionedLeft) * panGain
            : (1.0f - panAmount) * positionedRight * panGain;

        // Room size drives two cross-fed reflection lines.
        if (canUseRoom)
        {
            const auto delayLeft = (0.009f + 0.030f * room) * sampleRate;
            const auto delayRightSamples = (0.011f + 0.037f * room) * sampleRate;

            auto readLine = [bufferSize] (const std::vector<float>& line, int writeIndex, float delay) -> float
            {
                auto readPos = static_cast<float> (writeIndex) - delay;
                while (readPos < 0.0f)
                    readPos += static_cast<float> (bufferSize);
                const auto index0 = static_cast<int> (readPos) % bufferSize;
                const auto index1 = (index0 + 1) % bufferSize;
                const auto fraction = readPos - std::floor (readPos);
                const auto sample0 = line[static_cast<size_t> (index0)];
                const auto sample1 = line[static_cast<size_t> (index1)];
                return sample0 + (sample1 - sample0) * fraction;
            };

            const auto reflectedLeft = readLine (roomDelayRight, roomDelayWrite, delayRightSamples);
            const auto reflectedRight = readLine (roomDelayLeft, roomDelayWrite, delayLeft);
            const auto feedback = 0.18f + 0.36f * room;
            roomDelayLeft[static_cast<size_t> (roomDelayWrite)] = positionedLeft + reflectedLeft * feedback;
            roomDelayRight[static_cast<size_t> (roomDelayWrite)] = positionedRight + reflectedRight * feedback;
            roomDelayWrite = (roomDelayWrite + 1) % bufferSize;

            const auto wetGain = 0.07f + 0.22f * room;
            outputLeft += reflectedLeft * wetGain;
            outputRight += reflectedRight * wetGain;
        }

        // Saturation: soft tanh drive, clean at 0 %.
        if (saturation > 0.0001f)
        {
            const auto drive = 1.0f + saturation * 7.0f;
            const auto normalise = 1.0f / std::tanh (drive);
            const auto mix = juce::jmin (1.0f, saturation * 1.15f);
            const auto shapedLeft = std::tanh (outputLeft * drive) * normalise;
            const auto shapedRight = std::tanh (outputRight * drive) * normalise;
            outputLeft += (shapedLeft - outputLeft) * mix;
            outputRight += (shapedRight - outputRight) * mix;
        }

        // One-knob compressor: lower threshold and higher ratio as amount rises.
        if (compress > 0.0001f)
        {
            const auto peak = juce::jmax (std::abs (outputLeft), std::abs (outputRight));
            const auto coefficient = peak > compressorEnvelope ? compressorAttack : compressorRelease;
            compressorEnvelope = coefficient * compressorEnvelope + (1.0f - coefficient) * peak;
            const auto thresholdDb = -6.0f - 26.0f * compress;
            const auto ratio = 1.0f + compress * 7.0f;
            const auto envelopeDb = juce::Decibels::gainToDecibels (juce::jmax (compressorEnvelope, 1.0e-6f));
            const auto over = juce::jmax (0.0f, envelopeDb - thresholdDb);
            const auto reductionDb = -over * (1.0f - 1.0f / ratio);
            const auto makeupDb = -thresholdDb * 0.30f * compress;
            const auto gain = juce::Decibels::decibelsToGain (reductionDb + makeupDb);
            outputLeft *= gain;
            outputRight *= gain;
        }

        // Ceiling: soft limiter. At 0 dB it only rounds peaks above -1.4 dBFS.
        {
            const auto ceiling = juce::Decibels::decibelsToGain (ceilingDb);
            const auto knee = ceiling * 0.85f;
            const auto span = juce::jmax (ceiling - knee, 1.0e-5f);
            auto limit = [knee, span] (float value)
            {
                const auto magnitude = std::abs (value);
                if (magnitude <= knee)
                    return value;
                const auto limited = knee + span * std::tanh ((magnitude - knee) / span);
                return value < 0.0f ? -limited : limited;
            };
            outputLeft = limit (outputLeft);
            outputRight = limit (outputRight);
        }

        outputEnergy += double (outputLeft) * double (outputLeft)
                      + double (outputRight) * double (outputRight);
        outputLeftEnergy += double (outputLeft) * double (outputLeft);
        outputRightEnergy += double (outputRight) * double (outputRight);
        outputCrossEnergy += double (outputLeft) * double (outputRight);
        const auto outputMid = 0.5 * (double (outputLeft) + double (outputRight));
        const auto outputSide = 0.5 * (double (outputLeft) - double (outputRight));
        outputMidEnergy += outputMid * outputMid;
        outputSideEnergy += outputSide * outputSide;

        if (outputChannels > 0)
            buffer.setSample (0, frame, outputLeft);
        if (outputChannels > 1)
            buffer.setSample (1, frame, outputRight);

        if (scopeDecimationCounter == 0)
        {
            const auto scopeIndex = size_t (scopeWrite & uint64_t (scopePointCapacity - 1));
            scopeLeft[scopeIndex].store (outputLeft, std::memory_order_relaxed);
            scopeRight[scopeIndex].store (outputRight, std::memory_order_relaxed);
            ++scopeWrite;
        }
        scopeDecimationCounter = (scopeDecimationCounter + 1) & 3u;

        // Spectrogram: windowed mono sum feeds a 1024-point FFT each hop.
        spectrumRing[static_cast<size_t> (spectrumFill)] =
            0.5f * (outputLeft + outputRight) * hannWindow[static_cast<size_t> (spectrumFill)];
        if (++spectrumFill >= spectrumFftSize)
            pushSpectrumColumn();
    }

    const auto rms = sampleCount > 0
        ? float (std::sqrt (inputEnergy / double (sampleCount * 2))) : 0.0f;
    inputRms.store (juce::jlimit (0.0f, 1.0f, rms), std::memory_order_relaxed);

    const auto outputLevel = sampleCount > 0
        ? float (std::sqrt (outputEnergy / double (sampleCount * 2))) : 0.0f;
    outputRms.store (juce::jlimit (0.0f, 1.0f, outputLevel), std::memory_order_relaxed);

    const auto correlationDenominator = std::sqrt (outputLeftEnergy * outputRightEnergy);
    const auto correlation = correlationDenominator > 1.0e-12
        ? float (outputCrossEnergy / correlationDenominator) : 0.0f;
    outputCorrelation.store (juce::jlimit (-1.0f, 1.0f, correlation), std::memory_order_relaxed);

    const auto widthRatio = outputMidEnergy > 1.0e-12
        ? float (std::sqrt (outputSideEnergy / outputMidEnergy)) : 0.0f;
    outputWidth.store (juce::jlimit (0.0f, 4.0f, widthRatio), std::memory_order_relaxed);
    const auto leftRms = sampleCount > 0 ? std::sqrt (outputLeftEnergy / double (sampleCount)) : 0.0;
    const auto rightRms = sampleCount > 0 ? std::sqrt (outputRightEnergy / double (sampleCount)) : 0.0;
    const auto panDenominator = leftRms + rightRms;
    const auto measuredPan = panDenominator > 1.0e-12
        ? float ((rightRms - leftRms) / panDenominator) : 0.0f;
    const auto midRms = sampleCount > 0
        ? float (std::sqrt (outputMidEnergy / double (sampleCount))) : 0.0f;
    const auto sideRms = sampleCount > 0
        ? float (std::sqrt (outputSideEnergy / double (sampleCount))) : 0.0f;
    outputPan.store (juce::jlimit (-1.0f, 1.0f, measuredPan), std::memory_order_relaxed);
    outputMidRms.store (midRms, std::memory_order_relaxed);
    outputSideRms.store (sideRms, std::memory_order_relaxed);
    scopeWriteIndex.store (scopeWrite, std::memory_order_release);
}

juce::AudioProcessorEditor* Field3DProcessor::createEditor()
{
    return new Field3DEditor (*this);
}

bool Field3DProcessor::hasEditor() const { return true; }
const juce::String Field3DProcessor::getName() const { return JucePlugin_Name; }
bool Field3DProcessor::acceptsMidi() const { return false; }
bool Field3DProcessor::producesMidi() const { return false; }
bool Field3DProcessor::isMidiEffect() const { return false; }
double Field3DProcessor::getTailLengthSeconds() const { return 0.0; }
int Field3DProcessor::getNumPrograms() { return 1; }
int Field3DProcessor::getCurrentProgram() { return 0; }
void Field3DProcessor::setCurrentProgram(int) {}
const juce::String Field3DProcessor::getProgramName(int) { return {}; }
void Field3DProcessor::changeProgramName(int, const juce::String&) {}

void Field3DProcessor::getStateInformation(juce::MemoryBlock& destinationData)
{
    if (auto xml = parameters.copyState().createXml())
        copyXmlToBinary(*xml, destinationData);
}

void Field3DProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary(data, sizeInBytes))
        if (xml->hasTagName(parameters.state.getType()))
            parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new Field3DProcessor();
}
