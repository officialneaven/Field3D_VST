#include "ReferenceAnalyzer.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <vector>

namespace
{
    constexpr int fftSize = 4096;
    constexpr int fftOrder = 12;
    constexpr double minimumPitchHz = 45.0;
    constexpr double maximumPitchHz = 2000.0;
    constexpr double maximumSpectrumHz = 18000.0;

    struct PitchFrame
    {
        int64_t samplePosition = 0;
        int midiNote = 60;
        double frequencyHz = 0.0;
        double rms = 0.0;
    };

    int midiNoteForFrequency (double frequency)
    {
        if (frequency <= 0.0)
            return 60;

        return juce::jlimit (0, 127, int (std::lround (69.0 + 12.0 * std::log2 (frequency / 440.0))));
    }

    bool isHarmonicOf (double frequency, double lowerFrequency)
    {
        if (lowerFrequency <= 0.0 || frequency <= lowerFrequency)
            return false;

        const auto harmonic = std::round (frequency / lowerFrequency);
        if (harmonic < 2.0 || harmonic > 12.0)
            return false;

        return std::abs (frequency - lowerFrequency * harmonic) <= juce::jmax (3.0, frequency * 0.018);
    }
}

ReferenceAnalysis ReferenceAnalyzer::analyze (juce::AudioFormatReader& reader,
                                              double trimStartSeconds,
                                              double trimEndSeconds,
                                              ProgressCallback reportProgress,
                                              CancelCallback shouldCancel)
{
    ReferenceAnalysis result;
    const auto sampleRate = reader.sampleRate;
    const auto fileLength = reader.lengthInSamples;
    if (! std::isfinite (sampleRate) || sampleRate < 8000.0 || sampleRate > 384000.0
        || fileLength <= 0 || ! std::isfinite (trimStartSeconds) || ! std::isfinite (trimEndSeconds))
    {
        result.message = "The WAV metadata or trim points are invalid.";
        return result;
    }

    const auto channels = int (reader.numChannels);
    if (channels < 1 || channels > 2)
    {
        result.message = "Analysis currently accepts mono or stereo WAV files.";
        return result;
    }

    const auto fileDuration = double (fileLength) / sampleRate;
    if (! std::isfinite (fileDuration) || fileDuration <= 0.0)
    {
        result.message = "The WAV duration is invalid.";
        return result;
    }

    const auto safeTrimStart = juce::jlimit (0.0, fileDuration, trimStartSeconds);
    const auto safeTrimEnd = juce::jlimit (safeTrimStart, fileDuration, trimEndSeconds);
    const auto start = juce::jlimit<int64_t> (0, fileLength, int64_t (std::floor (safeTrimStart * sampleRate)));
    const auto end = juce::jlimit<int64_t> (start, fileLength, int64_t (std::floor (safeTrimEnd * sampleRate)));
    const auto selectedLength = end - start;
    if (selectedLength < int64_t (sampleRate * 0.12) || double (selectedLength) / sampleRate > 600.0)
    {
        result.message = "Select a valid WAV segment of at least 120 ms and no more than 10 minutes.";
        return result;
    }

    const auto envelopeBlockSize = juce::jmax (32, int (std::round (sampleRate * 0.01)));
    juce::AudioBuffer<float> envelopeBuffer (channels, envelopeBlockSize);
    juce::AudioBuffer<float> fftBuffer (channels, fftSize);
    juce::dsp::FFT fft (fftOrder);
    juce::dsp::WindowingFunction<float> window (size_t (fftSize), juce::dsp::WindowingFunction<float>::hann, false);

    std::vector<float> envelope;
    envelope.reserve (size_t (selectedLength / envelopeBlockSize + 2));
    std::array<double, ReferenceAnalysis::spectrumRows * ReferenceAnalysis::spectrumBands> spectrumEnergy {};
    std::array<int, 128> noteVotes {};
    std::array<double, 128> noteFrequencySums {};
    std::vector<int> peakCounts;
    std::vector<PitchFrame> pitchFrames;
    int framesWithMultipleIndependentPeaks = 0;

    double midEnergy = 0.0;
    double sideEnergy = 0.0;
    int64_t samplePosition = start;
    int blockIndex = 0;
    int spectrumFrames = 0;
    int64_t nextSpectrumSample = start;
    const auto spectrumHop = int64_t (std::round (sampleRate * 0.1));

    while (samplePosition < end)
    {
        if (shouldCancel && shouldCancel())
        {
            result.message = "Analysis cancelled.";
            return result;
        }

        const auto frames = int (std::min<int64_t> (envelopeBlockSize, end - samplePosition));
        envelopeBuffer.clear();
        if (! reader.read (&envelopeBuffer, 0, frames, samplePosition, true, channels > 1))
        {
            result.message = "Could not read samples from the selected WAV segment.";
            return result;
        }

        double blockEnergy = 0.0;
        for (int frame = 0; frame < frames; ++frame)
        {
            for (int channel = 0; channel < channels; ++channel)
            {
                const auto sample = envelopeBuffer.getSample (channel, frame);
                if (! std::isfinite (sample))
                {
                    result.message = "The selected segment contains non-finite audio samples.";
                    return result;
                }
                if (std::abs (sample) > 16.0f)
                {
                    result.message = "The selected segment exceeds the safe analysis range; normalize or repair the WAV first.";
                    return result;
                }
                blockEnergy += double (sample) * double (sample);
            }

            if (channels == 2)
            {
                const auto mid = 0.5 * (double (envelopeBuffer.getSample (0, frame)) + double (envelopeBuffer.getSample (1, frame)));
                const auto side = 0.5 * (double (envelopeBuffer.getSample (0, frame)) - double (envelopeBuffer.getSample (1, frame)));
                midEnergy += mid * mid;
                sideEnergy += side * side;
            }
        }

        const auto rms = std::sqrt (blockEnergy / double (frames * channels));
        envelope.push_back (float (rms));

        if (samplePosition >= nextSpectrumSample && samplePosition + fftSize <= end)
        {
            fftBuffer.clear();
            if (! reader.read (&fftBuffer, 0, fftSize, samplePosition, true, channels > 1))
            {
                result.message = "Could not read an analysis frame from the selected WAV.";
                return result;
            }

            double frameMidEnergy = 0.0;
            double frameSideEnergy = 0.0;
            if (channels == 2)
                for (int i = 0; i < fftSize; ++i)
                {
                    const auto left = double (fftBuffer.getSample (0, i));
                    const auto right = double (fftBuffer.getSample (1, i));
                    const auto mid = 0.5 * (left + right);
                    const auto side = 0.5 * (left - right);
                    frameMidEnergy += mid * mid;
                    frameSideEnergy += side * side;
                }

            const auto useLeftForAntiPhase = channels == 2 && frameMidEnergy < frameSideEnergy * 0.1;
            std::vector<float> transformData (size_t (fftSize * 2), 0.0f);
            double pitchFrameEnergy = 0.0;
            for (int i = 0; i < fftSize; ++i)
            {
                double monoSample = 0.0;
                if (useLeftForAntiPhase)
                    monoSample = fftBuffer.getSample (0, i);
                else
                    for (int channel = 0; channel < channels; ++channel)
                        monoSample += fftBuffer.getSample (channel, i);
                if (! useLeftForAntiPhase)
                    monoSample /= double (channels);
                transformData[size_t (i)] = float (monoSample);
                pitchFrameEnergy += monoSample * monoSample;
            }

            window.multiplyWithWindowingTable (transformData.data(), size_t (fftSize));
            fft.performFrequencyOnlyForwardTransform (transformData.data(), true);
            for (int bin = 0; bin <= fftSize / 2; ++bin)
                if (! std::isfinite (transformData[size_t (bin)]))
                {
                    result.message = "The WAV produced unsafe spectral values; normalize or repair the audio.";
                    return result;
                }

            const auto row = juce::jlimit (0, ReferenceAnalysis::spectrumRows - 1,
                int (double (samplePosition - start) / double (selectedLength) * ReferenceAnalysis::spectrumRows));
            const auto binHz = sampleRate / double (fftSize);
            double totalSpectralEnergy = 0.0;
            double harmonicEnergy = 0.0;
            double weightedFrequency = 0.0;
            float strongestMagnitude = 0.0f;

            for (int bin = 1; bin <= fftSize / 2; ++bin)
            {
                const auto frequency = double (bin) * binHz;
                const auto magnitude = transformData[size_t (bin)];
                const auto power = double (magnitude) * double (magnitude);
                totalSpectralEnergy += power;
                weightedFrequency += frequency * double (magnitude);
                if (magnitude > strongestMagnitude)
                    strongestMagnitude = magnitude;
                if (frequency >= 30.0 && frequency <= maximumSpectrumHz)
                {
                    const auto band = juce::jlimit (0, ReferenceAnalysis::spectrumBands - 1,
                        int (std::log (frequency / 30.0) / std::log (maximumSpectrumHz / 30.0)
                             * ReferenceAnalysis::spectrumBands));
                    spectrumEnergy[size_t (row * ReferenceAnalysis::spectrumBands + band)] += power;
                }
            }

            if (strongestMagnitude > 0.0f)
            {
                const auto minBin = juce::jmax (1, int (minimumPitchHz / binHz));
                const auto maxBin = juce::jmin (fftSize / 2, int (maximumPitchHz / binHz));
                auto pitchBin = minBin;
                auto bestHarmonicScore = 0.0;
                for (int bin = minBin; bin <= maxBin; ++bin)
                {
                    double harmonicScore = 0.0;
                    for (int harmonic = 1; harmonic <= 8; ++harmonic)
                    {
                        const auto harmonicBin = bin * harmonic;
                        if (harmonicBin > fftSize / 2)
                            break;
                        harmonicScore += double (transformData[size_t (harmonicBin)]) / double (harmonic);
                    }
                    if (harmonicScore > bestHarmonicScore)
                    {
                        bestHarmonicScore = harmonicScore;
                        pitchBin = bin;
                    }
                }

                auto subBinOffset = 0.0;
                if (pitchBin > 1 && pitchBin < fftSize / 2)
                {
                    const auto left = std::log (double (juce::jmax (1.0e-12f, transformData[size_t (pitchBin - 1)])));
                    const auto centre = std::log (double (juce::jmax (1.0e-12f, transformData[size_t (pitchBin)])));
                    const auto right = std::log (double (juce::jmax (1.0e-12f, transformData[size_t (pitchBin + 1)])));
                    const auto denominator = left - 2.0 * centre + right;
                    if (std::abs (denominator) > 1.0e-12)
                        subBinOffset = juce::jlimit (-0.5, 0.5, 0.5 * (left - right) / denominator);
                }
                const auto dominantHz = (double (pitchBin) + subBinOffset) * binHz;
                if (bestHarmonicScore > 0.0)
                {
                    const auto note = size_t (midiNoteForFrequency (dominantHz));
                    noteFrequencySums[note] += dominantHz;
                    ++noteVotes[note];
                    pitchFrames.push_back ({ samplePosition, int (note), dominantHz,
                                             std::sqrt (pitchFrameEnergy / double (fftSize)) });
                }

                for (int harmonic = 1; harmonic <= 12; ++harmonic)
                {
                    const auto harmonicBin = int (std::lround (dominantHz * double (harmonic) / binHz));
                    if (harmonicBin > 0 && harmonicBin <= fftSize / 2)
                    {
                        const auto first = juce::jmax (1, harmonicBin - 1);
                        const auto last = juce::jmin (fftSize / 2, harmonicBin + 1);
                        for (int bin = first; bin <= last; ++bin)
                            harmonicEnergy += double (transformData[size_t (bin)]) * double (transformData[size_t (bin)]);
                    }
                }

                std::vector<std::pair<double, float>> peaks;
                const auto threshold = strongestMagnitude * 0.12f;
                for (int bin = minBin + 1; bin < maxBin; ++bin)
                {
                    const auto magnitude = transformData[size_t (bin)];
                    if (magnitude >= threshold && magnitude >= transformData[size_t (bin - 1)]
                        && magnitude > transformData[size_t (bin + 1)])
                        peaks.emplace_back (double (bin) * binHz, magnitude);
                }

                std::sort (peaks.begin(), peaks.end(), [] (const auto& a, const auto& b) { return a.first < b.first; });
                std::vector<double> independentPeaks;
                for (const auto& peak : peaks)
                {
                    const auto explainedByHarmonic = std::any_of (independentPeaks.begin(), independentPeaks.end(),
                        [&peak] (double lowerFrequency) { return isHarmonicOf (peak.first, lowerFrequency); });
                    if (! explainedByHarmonic)
                        independentPeaks.push_back (peak.first);
                }
                if (independentPeaks.size() > 1)
                    ++framesWithMultipleIndependentPeaks;
                peakCounts.push_back (juce::jlimit (1, 8, int (independentPeaks.size())));
            }

            if (totalSpectralEnergy > 0.0)
            {
                result.harmonicPercent += 100.0 * juce::jmin (1.0, harmonicEnergy / totalSpectralEnergy);
                result.spectralCentroidHz += weightedFrequency / double (std::accumulate (
                    transformData.begin() + 1, transformData.begin() + fftSize / 2 + 1, 0.0));
            }

            ++spectrumFrames;
            nextSpectrumSample += spectrumHop;
        }

        samplePosition += frames;
        ++blockIndex;
        if (reportProgress && (blockIndex % 16 == 0 || samplePosition >= end))
            reportProgress (0.8 * double (samplePosition - start) / double (selectedLength));
    }

    if (spectrumFrames == 0 || envelope.empty())
    {
        result.message = "The selected trim is too short for spectral analysis.";
        return result;
    }

    const auto activePeak = *std::max_element (envelope.begin(), envelope.end());
    if (activePeak <= 1.0e-8f)
    {
        result.message = "The selected segment is silent; choose an active note or phrase.";
        return result;
    }

    const auto activeThreshold = activePeak * 0.08f;
    auto firstActive = std::find_if (envelope.begin(), envelope.end(), [activeThreshold] (float v) { return v >= activeThreshold; });
    auto lastActive = std::find_if (envelope.rbegin(), envelope.rend(), [activeThreshold] (float v) { return v >= activeThreshold; });
    const auto firstActiveIndex = int (std::distance (envelope.begin(), firstActive));
    const auto lastActiveIndex = int (envelope.size()) - 1 - int (std::distance (envelope.rbegin(), lastActive));
    const auto blockSeconds = double (envelopeBlockSize) / sampleRate;

    int peakIndex = int (std::distance (envelope.begin(), std::max_element (envelope.begin(), envelope.end())));
    const auto crossingTime = [&] (double target) -> double
    {
        for (auto i = firstActiveIndex; i <= peakIndex; ++i)
        {
            const auto current = double (envelope[size_t (i)]);
            if (current >= target)
            {
                if (i == firstActiveIndex)
                    return double (i) * blockSeconds;

                const auto previous = double (envelope[size_t (i - 1)]);
                const auto fraction = current > previous
                    ? juce::jlimit (0.0, 1.0, (target - previous) / (current - previous)) : 0.0;
                return (double (i - 1) + fraction) * blockSeconds;
            }
        }
        return double (peakIndex) * blockSeconds;
    };

    const auto attackRiseSeconds = juce::jmax (0.0,
        crossingTime (double (activePeak) * 0.9) - crossingTime (double (activePeak) * 0.1));
    const auto attackTco = std::exp (-0.5);
    const auto attackShapeConstant = std::log ((1.0 + attackTco) / attackTco);
    const auto attackTimeFraction =
        (-std::log (1.0 - 0.9 / (1.0 + attackTco))
         + std::log (1.0 - 0.1 / (1.0 + attackTco))) / attackShapeConstant;
    result.attackSeconds = juce::jlimit (0.0, 60.0, attackRiseSeconds / attackTimeFraction);

    const auto stableWindowFrames = juce::jmax (5, int (std::round (0.15 / blockSeconds)));
    auto sustainStart = -1;
    auto sustainEnd = -1;
    auto sustainLevel = double (activePeak);
    for (auto candidate = peakIndex; candidate + stableWindowFrames <= lastActiveIndex + 1; ++candidate)
    {
        auto sum = 0.0;
        auto squareSum = 0.0;
        for (auto i = candidate; i < candidate + stableWindowFrames; ++i)
        {
            const auto value = double (envelope[size_t (i)]);
            sum += value;
            squareSum += value * value;
        }
        const auto mean = sum / double (stableWindowFrames);
        const auto variance = juce::jmax (0.0, squareSum / double (stableWindowFrames) - mean * mean);
        const auto relativeVariation = mean > 1.0e-12 ? std::sqrt (variance) / mean : 1.0;
        const auto drift = mean > 1.0e-12
            ? std::abs (double (envelope[size_t (candidate + stableWindowFrames - 1)])
                        - double (envelope[size_t (candidate)])) / mean : 1.0;
        if (mean >= double (activePeak) * 0.08 && mean <= double (activePeak) * 1.05
            && relativeVariation <= 0.06 && drift <= 0.02)
        {
            sustainStart = candidate;
            sustainEnd = candidate + stableWindowFrames - 1;
            sustainLevel = mean;
            break;
        }
    }

    if (sustainStart >= 0)
    {
        result.decaySeconds = double (juce::jmax (0, sustainStart - peakIndex)) * blockSeconds;
        result.sustainPercent = 100.0 * sustainLevel / double (activePeak);

        auto releaseStart = -1;
        for (auto i = sustainEnd + 1; i + 3 <= lastActiveIndex; ++i)
        {
            const auto candidateIsBelowHold = double (envelope[size_t (i)]) < sustainLevel * 0.9;
            const auto continuesDown = envelope[size_t (i + 1)] <= envelope[size_t (i)] * 1.05f
                                    && envelope[size_t (i + 2)] <= envelope[size_t (i + 1)] * 1.05f
                                    && envelope[size_t (i + 3)] <= envelope[size_t (i + 2)] * 1.05f;
            if (candidateIsBelowHold && continuesDown)
            {
                releaseStart = juce::jmax (sustainEnd, i - 1);
                break;
            }
        }

        const auto tailReachesSilence = lastActiveIndex < int (envelope.size()) - 1
                                     && envelope[size_t (lastActiveIndex + 1)] < activePeak * 0.08f;
        if (releaseStart >= 0 && tailReachesSilence)
        {
            const auto releaseTco = std::exp (-5.0);
            const auto releaseShapeConstant = std::log ((1.0 + releaseTco) / releaseTco);
            auto sumTime = 0.0;
            auto sumLogLevel = 0.0;
            auto sumTimeSquared = 0.0;
            auto sumTimeLogLevel = 0.0;
            auto fitPoints = 0;
            for (auto i = releaseStart; i <= lastActiveIndex; ++i)
            {
                const auto level = double (envelope[size_t (i)]) / double (activePeak);
                if (level < 0.025 || level > 1.05)
                    continue;

                const auto time = double (i - releaseStart) * blockSeconds;
                const auto logLevel = std::log (level + releaseTco);
                sumTime += time;
                sumLogLevel += logLevel;
                sumTimeSquared += time * time;
                sumTimeLogLevel += time * logLevel;
                ++fitPoints;
            }

            const auto denominator = double (fitPoints) * sumTimeSquared - sumTime * sumTime;
            if (fitPoints >= 5 && denominator > 1.0e-12)
            {
                const auto slope = (double (fitPoints) * sumTimeLogLevel - sumTime * sumLogLevel) / denominator;
                if (slope < -0.01)
                {
                    result.releaseSeconds = juce::jlimit (0.0, 60.0, releaseShapeConstant / -slope);
                    result.releaseTailObserved = true;
                }
            }
        }
    }
    else
    {
        auto decayIndex = peakIndex;
        while (decayIndex <= lastActiveIndex && envelope[size_t (decayIndex)] > activePeak * 0.65f)
            ++decayIndex;
        result.decaySeconds = double (juce::jmax (0, decayIndex - peakIndex)) * blockSeconds;

        std::vector<float> sustainWindow;
        const auto fallbackSustainStart = juce::jlimit (firstActiveIndex, lastActiveIndex,
                                                        juce::jmax (peakIndex, decayIndex));
        for (auto i = fallbackSustainStart; i <= lastActiveIndex; ++i)
            sustainWindow.push_back (envelope[size_t (i)]);
        if (sustainWindow.empty())
            sustainWindow.push_back (envelope[size_t (peakIndex)]);
        const auto middle = sustainWindow.begin() + sustainWindow.size() / 2;
        std::nth_element (sustainWindow.begin(), middle, sustainWindow.end());
        result.sustainPercent = 100.0 * double (*middle) / double (activePeak);
    }

    result.onsetCount = 1;
    for (size_t i = 1; i < envelope.size(); ++i)
        if (envelope[i] > envelope[i - 1] * 1.65f && envelope[i] > activePeak * 0.1f)
            ++result.onsetCount;

    int totalPitchVotes = 0;
    int strongestVoteCount = 0;
    for (int note = 0; note < int (noteVotes.size()); ++note)
    {
        totalPitchVotes += noteVotes[size_t (note)];
        if (noteVotes[size_t (note)] > strongestVoteCount)
        {
            strongestVoteCount = noteVotes[size_t (note)];
            result.rootMidiNote = note;
        }
    }

    if (totalPitchVotes > 0)
    {
        result.pitchConfidence = double (strongestVoteCount) / double (totalPitchVotes);
        result.dominantFrequencyHz = noteFrequencySums[size_t (result.rootMidiNote)]
                                   / double (strongestVoteCount);
    }

    if (! peakCounts.empty())
    {
        std::sort (peakCounts.begin(), peakCounts.end());
        const auto medianPeakCount = peakCounts[peakCounts.size() / 2];
        std::array<int, 9> layerVotes {};
        for (const auto count : peakCounts)
            ++layerVotes[size_t (juce::jlimit (1, 8, count))];

        int modalLayerCount = 1;
        for (int count = 1; count <= 8; ++count)
            if (layerVotes[size_t (count)] > layerVotes[size_t (modalLayerCount)])
                modalLayerCount = count;

        result.candidateOscillatorLayers = juce::jlimit (1, 4, medianPeakCount);
        result.layerConfidence = double (layerVotes[size_t (result.candidateOscillatorLayers)])
                               / double (peakCounts.size());
    }

    result.harmonicPercent = juce::jlimit (0.0, 100.0, result.harmonicPercent / double (spectrumFrames));
    result.spectralCentroidHz /= double (spectrumFrames);
    if (channels == 2 && midEnergy + sideEnergy > 0.0)
        result.stereoWidth = std::sqrt (sideEnergy) / (std::sqrt (midEnergy) + std::sqrt (sideEnergy));

    if (result.dominantFrequencyHz >= minimumPitchHz && result.dominantFrequencyHz <= maximumPitchHz)
    {
        if (shouldCancel && shouldCancel())
        {
            result.message = "Analysis cancelled.";
            return result;
        }
        if (reportProgress)
            reportProgress (0.9);

        // Find the longest contiguous run of voiced analysis frames matching
        // the candidate root. A stable run can safely become a multi-frame WT;
        // otherwise preserve the previous single-snapshot fallback.
        const auto voicedFloor = double (activePeak) * 0.08;
        const auto maxPitchFrameGap = int64_t (sampleRate * 0.15);
        auto bestRunStart = -1;
        auto bestRunEnd = -1;
        auto currentRunStart = -1;
        auto currentRunCount = 0;
        int64_t previousPitchSample = 0;
        for (int i = 0; i < int (pitchFrames.size()); ++i)
        {
            const auto& frame = pitchFrames[size_t (i)];
            const auto voicedRoot = frame.midiNote == result.rootMidiNote
                                 && frame.rms >= voicedFloor
                                 && frame.frequencyHz >= minimumPitchHz
                                 && frame.frequencyHz <= maximumPitchHz;
            const auto contiguous = currentRunCount > 0
                                 && frame.samplePosition - previousPitchSample <= maxPitchFrameGap;
            if (voicedRoot)
            {
                if (! contiguous)
                {
                    currentRunStart = i;
                    currentRunCount = 1;
                }
                else
                    ++currentRunCount;

                previousPitchSample = frame.samplePosition;
                const auto bestRunCount = bestRunStart >= 0 ? bestRunEnd - bestRunStart + 1 : 0;
                if (currentRunCount > bestRunCount)
                {
                    bestRunStart = currentRunStart;
                    bestRunEnd = i;
                }
            }
            else
            {
                currentRunStart = -1;
                currentRunCount = 0;
            }
        }

        double tableFrequencyHz = result.dominantFrequencyHz;
        std::vector<int64_t> frameAnchors;
        const auto hasStablePitchRun = bestRunStart >= 0 && bestRunEnd > bestRunStart;
        if (hasStablePitchRun)
        {
            std::vector<double> stableFrequencies;
            for (int i = bestRunStart; i <= bestRunEnd; ++i)
                stableFrequencies.push_back (pitchFrames[size_t (i)].frequencyHz);
            const auto middle = stableFrequencies.begin() + stableFrequencies.size() / 2;
            std::nth_element (stableFrequencies.begin(), middle, stableFrequencies.end());
            tableFrequencyHz = *middle;

            const auto frameCount = juce::jmin (ReferenceAnalysis::maxSourceFrames,
                                                bestRunEnd - bestRunStart + 1);
            frameAnchors.reserve (size_t (frameCount));
            for (int i = 0; i < frameCount; ++i)
            {
                const auto fraction = frameCount > 1 ? double (i) / double (frameCount - 1) : 0.0;
                const auto first = pitchFrames[size_t (bestRunStart)].samplePosition;
                const auto last = pitchFrames[size_t (bestRunEnd)].samplePosition;
                frameAnchors.push_back (first + int64_t (std::llround (fraction * double (last - first))));
            }
        }
        else
        {
            const auto preferredSample = start + int64_t (peakIndex) * envelopeBlockSize
                                       + int64_t (sampleRate * 0.02);
            frameAnchors.push_back (preferredSample);
        }

        result.sourceCycleFrequencyHz = tableFrequencyHz;
        const auto expectedPeriod = sampleRate / tableFrequencyHz;
        const auto searchLength = juce::jlimit<int64_t> (4, selectedLength,
            int64_t (std::ceil (expectedPeriod * 3.0)) + 2);

        for (const auto anchor : frameAnchors)
        {
            if (shouldCancel && shouldCancel())
            {
                result.message = "Analysis cancelled.";
                return result;
            }

            const auto preferredStart = anchor - searchLength / 2;
            const auto cycleSearchStart = juce::jlimit<int64_t> (start, end - searchLength, preferredStart);
            juce::AudioBuffer<float> cycleSearch (channels, int (searchLength));
            if (! reader.read (&cycleSearch, 0, int (searchLength), cycleSearchStart, true, channels > 1))
                continue;

            std::vector<float> mono (size_t (searchLength), 0.0f);
            double cycleMidEnergy = 0.0;
            double cycleSideEnergy = 0.0;
            std::vector<float> leftChannel;
            if (channels == 2)
                leftChannel.resize (size_t (searchLength));
            for (int i = 0; i < int (searchLength); ++i)
            {
                if (channels == 2)
                {
                    const auto left = double (cycleSearch.getSample (0, i));
                    const auto right = double (cycleSearch.getSample (1, i));
                    if (! std::isfinite (left) || ! std::isfinite (right)
                        || std::abs (left) > 16.0 || std::abs (right) > 16.0)
                    {
                        result.message = "The selected source frame contains unsafe audio samples.";
                        return result;
                    }
                    const auto mid = 0.5 * (left + right);
                    const auto side = 0.5 * (left - right);
                    cycleMidEnergy += mid * mid;
                    cycleSideEnergy += side * side;
                    mono[size_t (i)] = float (mid);
                    leftChannel[size_t (i)] = float (left);
                }
                else
                {
                    const auto sample = cycleSearch.getSample (0, i);
                    if (! std::isfinite (sample) || std::abs (sample) > 16.0f)
                    {
                        result.message = "The selected source frame contains unsafe audio samples.";
                        return result;
                    }
                    mono[size_t (i)] = sample;
                }
            }

            if (channels == 2 && cycleMidEnergy < cycleSideEnergy * 0.1)
                mono = std::move (leftChannel);

            const auto mean = std::accumulate (mono.begin(), mono.end(), 0.0) / double (mono.size());
            for (auto& sample : mono)
                sample = float (double (sample) - mean);

            auto cycleStart = 0;
            auto period = expectedPeriod;
            auto bestPeriodError = expectedPeriod * 0.25;
            auto foundCyclePair = false;
            std::vector<int> positiveCrossings;
            for (int i = 0; i + 1 < int (searchLength); ++i)
                if (mono[size_t (i)] <= 0.0f && mono[size_t (i + 1)] > 0.0f)
                    positiveCrossings.push_back (i);

            for (size_t first = 0; first < positiveCrossings.size(); ++first)
            {
                const auto expectedCrossing = double (positiveCrossings[first]) + expectedPeriod;
                const auto target = int (std::lround (expectedCrossing));
                const auto nextIt = std::lower_bound (positiveCrossings.begin() + std::ptrdiff_t (first + 1),
                                                      positiveCrossings.end(), target);
                const auto consider = [&] (std::vector<int>::const_iterator candidate)
                {
                    if (candidate == positiveCrossings.end())
                        return;
                    const auto candidatePeriod = *candidate - positiveCrossings[first];
                    if (double (candidatePeriod) < expectedPeriod * 0.75
                        || double (candidatePeriod) > expectedPeriod * 1.25)
                        return;
                    const auto error = std::abs (double (candidatePeriod) - expectedPeriod);
                    if (error < bestPeriodError)
                    {
                        cycleStart = positiveCrossings[first];
                        period = double (candidatePeriod);
                        bestPeriodError = error;
                        foundCyclePair = true;
                    }
                };
                consider (nextIt);
                if (nextIt != positiveCrossings.begin() + std::ptrdiff_t (first + 1))
                    consider (std::prev (nextIt));
            }

            if (! foundCyclePair || cycleStart + period > double (searchLength) || period < 4.0)
                continue;

            auto* destination = result.sourceFrames.data()
                              + size_t (result.sourceFrameCount * ReferenceAnalysis::wavetableSize);
            for (int i = 0; i < ReferenceAnalysis::wavetableSize; ++i)
            {
                const auto position = double (i) * period / double (ReferenceAnalysis::wavetableSize);
                const auto index = juce::jlimit (0, int (searchLength) - 1, int (position));
                const auto next = juce::jmin (int (searchLength) - 1, index + 1);
                const auto fraction = float (position - double (index));
                destination[i] = mono[size_t (cycleStart + index)]
                               + fraction * (mono[size_t (cycleStart + next)] - mono[size_t (cycleStart + index)]);
            }

            const auto cycleMean = std::accumulate (destination, destination + ReferenceAnalysis::wavetableSize, 0.0)
                                 / double (ReferenceAnalysis::wavetableSize);
            auto cyclePeak = 0.0;
            for (int i = 0; i < ReferenceAnalysis::wavetableSize; ++i)
            {
                destination[i] = float (double (destination[i]) - cycleMean);
                cyclePeak = juce::jmax (cyclePeak, std::abs (double (destination[i])));
            }
            if (cyclePeak > 1.0e-8)
            {
                const auto scale = 0.8 / cyclePeak;
                for (int i = 0; i < ReferenceAnalysis::wavetableSize; ++i)
                    destination[i] = float (double (destination[i]) * scale);
                ++result.sourceFrameCount;
                if (! hasStablePitchRun)
                    result.sourceCycleFrequencyHz = sampleRate / period;
            }
        }

        result.hasSourceFrames = result.sourceFrameCount > 0;
    }

    auto envelopeEvidence = sustainStart >= 0 ? 0.30 : 0.15;
    if (result.releaseTailObserved)
        envelopeEvidence += 0.25;
    result.envelopeConfidence = juce::jlimit (0.05, 0.60,
        envelopeEvidence / (1.0 + 0.3 * double (juce::jmax (0, result.onsetCount - 1))));
    if (! result.releaseTailObserved || lastActiveIndex >= int (envelope.size()) - 1
        || result.candidateOscillatorLayers > 1)
        result.envelopeConfidence = juce::jmin (result.envelopeConfidence, 0.12);

    double maxCell = 0.0;
    for (size_t i = 0; i < spectrumEnergy.size(); ++i)
        maxCell = juce::jmax (maxCell, spectrumEnergy[i]);
    const auto maxDb = maxCell > 0.0 ? 10.0 * std::log10 (maxCell) : 0.0;
    for (size_t i = 0; i < spectrumEnergy.size(); ++i)
    {
        const auto db = spectrumEnergy[i] > 0.0 ? 10.0 * std::log10 (spectrumEnergy[i]) : maxDb - 80.0;
        result.spectrum[i] = float (juce::jlimit (0.0, 1.0, 1.0 + (db - maxDb) / 80.0));
    }

    const std::array<double, 12> metrics { result.dominantFrequencyHz, result.pitchConfidence,
        result.attackSeconds, result.decaySeconds, result.sustainPercent, result.releaseSeconds,
        result.envelopeConfidence, result.layerConfidence, result.harmonicPercent,
        result.spectralCentroidHz, result.stereoWidth, result.sourceCycleFrequencyHz };
    if (! std::all_of (metrics.begin(), metrics.end(), [] (double value) { return std::isfinite (value); })
        || ! std::all_of (result.spectrum.begin(), result.spectrum.end(), [] (float value) { return std::isfinite (value); })
        || result.sourceFrameCount < 0 || result.sourceFrameCount > ReferenceAnalysis::maxSourceFrames
        || (result.hasSourceFrames && ! std::all_of (result.sourceFrames.begin(),
                                                    result.sourceFrames.begin() + result.sourceFrameCount * ReferenceAnalysis::wavetableSize,
                                                    [] (float value) { return std::isfinite (value); })))
    {
        result.message = "The analysis produced non-finite metrics; normalize or repair the WAV.";
        return result;
    }

    result.valid = true;
    const auto repeatedPolyphonicEvidence = framesWithMultipleIndependentPeaks >= 2
        && double (framesWithMultipleIndependentPeaks) / double (spectrumFrames) >= 0.15;
    const auto ambiguousMaterial = result.onsetCount > 4 || result.pitchConfidence < 0.55
                                || result.candidateOscillatorLayers > 1 || repeatedPolyphonicEvidence;
    result.message = ambiguousMaterial
                   ? "Uncalibrated heuristic: phrase, chord or layered source is ambiguous; ADSR/layers are macro candidates."
                   : "Uncalibrated heuristic: single-pitch candidate; WAV does not expose MIDI note-off or exact source layers.";
    if (reportProgress)
        reportProgress (1.0);
    return result;
}
