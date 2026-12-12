#pragma once
#include <JuceHeader.h>
#include <array>
#include <cmath>
#include <algorithm>

namespace Redtails::FX {

struct VocoderParams {
    bool enabled = false;
    float formantShift = 0.0f;     // -12.0..+12.0 bands shift (robot/chipmunk/giant)
    float spectralSpread01 = 0.5f; // Bandwidth / Q sharpness (0 = wide, 1 = razor-sharp)
    float attackMs = 8.0f;         // Envelope follower attack (1..100 ms)
    float releaseMs = 45.0f;       // Envelope follower release (10..500 ms)
    float carrierModMix01 = 1.0f;  // 0 = raw carrier synth, 1 = full vocoded output
    float outputGain = 2.2f;       // Makeup gain for narrow bandpass summing
};

// 32-Band Virus TI2-Style Spectral Vocoder (Sidechain Modulator -> Synth Carrier)
class VocoderEngine {
public:
    static constexpr int kNumBands = 32;

    void prepare(double newSampleRate) noexcept {
        sampleRate = std::max(1.0, newSampleRate);
        // Log-spaced center frequencies from 85 Hz to 11.5 kHz
        constexpr float fMin = 85.0f;
        constexpr float fMax = 11500.0f;
        const float ratio = std::pow(fMax / fMin, 1.0f / static_cast<float>(kNumBands - 1));
        for (int b = 0; b < kNumBands; ++b) {
            bandFreqs[b] = fMin * std::pow(ratio, static_cast<float>(b));
        }
        reset();
        updateFilterCoeffs(0.5f);
    }

    void reset() noexcept {
        for (int b = 0; b < kNumBands; ++b) {
            modFilter[b].reset();
            carFilterL[b].reset();
            carFilterR[b].reset();
            envLevel[b] = 0.0f;
        }
    }

    // carrierBuffer: synth stereo audio (modified in-place)
    // modulatorBuffer: external sidechain audio (mono or stereo)
    void processBlock(juce::AudioBuffer<float>& carrierBuffer,
                      const juce::AudioBuffer<float>& modulatorBuffer,
                      const VocoderParams& p) noexcept
    {
        if (!p.enabled || modulatorBuffer.getNumChannels() == 0)
            return;

        updateFilterCoeffs(p.spectralSpread01);

        const int numSamples = std::min(carrierBuffer.getNumSamples(), modulatorBuffer.getNumSamples());
        const bool carStereo = (carrierBuffer.getNumChannels() >= 2);
        const bool modStereo = (modulatorBuffer.getNumChannels() >= 2);

        float* carL = carrierBuffer.getWritePointer(0);
        float* carR = carStereo ? carrierBuffer.getWritePointer(1) : nullptr;
        const float* modL = modulatorBuffer.getReadPointer(0);
        const float* modR = modStereo ? modulatorBuffer.getReadPointer(1) : nullptr;

        const float atkCoeff = 1.0f - std::exp(-1.0f / (std::max(0.5f, p.attackMs) * 0.001f * static_cast<float>(sampleRate)));
        const float relCoeff = 1.0f - std::exp(-1.0f / (std::max(5.0f, p.releaseMs) * 0.001f * static_cast<float>(sampleRate)));
        const float wet = std::clamp(p.carrierModMix01, 0.0f, 1.0f);
        const float dry = 1.0f - wet;
        const int shiftBands = static_cast<int>(std::round(std::clamp(p.formantShift, -12.0f, 12.0f)));

        for (int i = 0; i < numSamples; ++i) {
            const float mIn = modStereo ? 0.5f * (modL[i] + modR[i]) : modL[i];
            const float cInL = carL[i];
            const float cInR = carStereo ? carR[i] : cInL;

            // 1. Analyze modulator spectrum across 32 bands
            for (int b = 0; b < kNumBands; ++b) {
                const float bp = modFilter[b].processBandpass(mIn);
                const float rect = std::abs(bp);
                const float coeff = (rect > envLevel[b]) ? atkCoeff : relCoeff;
                envLevel[b] += coeff * (rect - envLevel[b]);
            }

            // 2. Synthesize modulated carrier with formant band-shift
            float sumL = 0.0f;
            float sumR = 0.0f;
            for (int b = 0; b < kNumBands; ++b) {
                const int srcBand = b - shiftBands;
                if (srcBand < 0 || srcBand >= kNumBands)
                    continue;

                const float env = envLevel[srcBand];
                sumL += carFilterL[b].processBandpass(cInL) * env;
                if (carStereo)
                    sumR += carFilterR[b].processBandpass(cInR) * env;
            }

            carL[i] = cInL * dry + (sumL * p.outputGain) * wet;
            if (carStereo)
                carR[i] = cInR * dry + (sumR * p.outputGain) * wet;
        }
    }

private:
    struct SVFBand {
        float a1 = 0.0f, a2 = 0.0f, a3 = 0.0f;
        float ic1 = 0.0f, ic2 = 0.0f;

        void reset() noexcept { ic1 = 0.0f; ic2 = 0.0f; }

        void setParams(float freqHz, float q, double sr) noexcept {
            const float f = std::clamp(freqHz, 30.0f, static_cast<float>(sr) * 0.44f);
            const float g = std::tan(3.14159265f * f / static_cast<float>(sr));
            const float k = 1.0f / std::max(0.5f, q);
            a1 = 1.0f / (1.0f + g * (g + k));
            a2 = g * a1;
            a3 = g * a2;
        }

        inline float processBandpass(float x) noexcept {
            const float v3 = x - ic2;
            const float v1 = a1 * ic1 + a2 * v3;
            const float v2 = ic2 + a2 * ic1 + a3 * v3;
            ic1 = 2.0f * v1 - ic1;
            ic2 = 2.0f * v2 - ic2;
            return v1;
        }
    };

    void updateFilterCoeffs(float spread01) noexcept {
        if (std::abs(spread01 - lastSpread) < 0.001f)
            return;
        lastSpread = spread01;
        const float q = 3.5f + std::clamp(spread01, 0.0f, 1.0f) * 14.5f;
        for (int b = 0; b < kNumBands; ++b) {
            modFilter[b].setParams(bandFreqs[b], q, sampleRate);
            carFilterL[b].setParams(bandFreqs[b], q, sampleRate);
            carFilterR[b].setParams(bandFreqs[b], q, sampleRate);
        }
    }

    double sampleRate = 44100.0;
    float lastSpread = -1.0f;
    std::array<float, kNumBands> bandFreqs {};
    std::array<float, kNumBands> envLevel {};
    std::array<SVFBand, kNumBands> modFilter {};
    std::array<SVFBand, kNumBands> carFilterL {};
    std::array<SVFBand, kNumBands> carFilterR {};
};

} // namespace Redtails::FX
