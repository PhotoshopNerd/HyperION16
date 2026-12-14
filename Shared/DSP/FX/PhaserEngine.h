#pragma once
#include <JuceHeader.h>
#include <algorithm>
#include <cmath>
#include "../AllPassChain.h"
#include "../QuadratureLFO.h"

namespace SingleSuite::FX {

class PhaserEngine {
public:
    struct Parameters {
        float sweep = 0.70f;         // 0.0 - 1.0
        float feedback = 0.45f;      // 0.0 - 0.88
        float mix = 0.50f;           // 0.0 - 1.0
        int numStages = 6;           // 4, 6, or 8
        float rateHz = 0.45f;        // 0.05 - 6.0 Hz
        float centerFreqHz = 750.0f; // 150 - 3500 Hz
        bool sustainBoost = false;
    };

    struct Telemetry {
        float blockPeak = 0.0f;
        float lastMod = 0.5f;
    };

    void prepare(double sampleRate) {
        lfo.prepare(sampleRate);
        apL.prepare(sampleRate);
        apR.prepare(sampleRate);
        fbL = fbR = 0.0f;

        smoothSweep.reset(sampleRate, 0.025);
        smoothFeedback.reset(sampleRate, 0.025);
        smoothMix.reset(sampleRate, 0.020);
        smoothRate.reset(sampleRate, 0.025);
        smoothCenter.reset(sampleRate, 0.030);

        smoothSweep.setCurrentAndTargetValue(params.sweep);
        smoothFeedback.setCurrentAndTargetValue(params.feedback);
        smoothMix.setCurrentAndTargetValue(params.mix);
        smoothRate.setCurrentAndTargetValue(params.rateHz);
        smoothCenter.setCurrentAndTargetValue(params.centerFreqHz);
    }

    void reset() {
        lfo.reset();
        apL.reset();
        apR.reset();
        fbL = fbR = 0.0f;
    }

    void setParameters(const Parameters& newParams) {
        params = newParams;
        const float clampedFb = std::clamp(params.feedback, -0.95f, 0.95f);
        const float targetFb = params.sustainBoost
            ? (clampedFb < 0.0f
                ? std::max(-0.95f, clampedFb - 0.28f)
                : std::min(0.95f, clampedFb + 0.28f))
            : clampedFb;

        smoothSweep.setTargetValue(params.sweep);
        smoothFeedback.setTargetValue(targetFb);
        smoothMix.setTargetValue(params.mix);
        smoothRate.setTargetValue(params.rateHz);
        smoothCenter.setTargetValue(params.centerFreqHz);
    }

    Telemetry process(juce::AudioBuffer<float>& buffer, int numInputChannels = 2) {
        Telemetry out;
        const int numSamples = buffer.getNumSamples();
        if (buffer.getNumChannels() < 2 || numSamples == 0)
            return out;

        const int stages = std::clamp(params.numStages, 2, 12);

        float* chL = buffer.getWritePointer(0);
        float* chR = buffer.getWritePointer(1);

        for (int i = 0; i < numSamples; ++i) {
            const float dryL = chL[i];
            const float dryR = (numInputChannels > 1) ? chR[i] : dryL;

            lfo.setRateHz(smoothRate.getNextValue());
            const float sweep  = smoothSweep.getNextValue();
            const float fb     = smoothFeedback.getNextValue();
            const float center = smoothCenter.getNextValue();
            const float mix    = smoothMix.getNextValue();

            float sL = 0.0f, sR = 1.0f;
            lfo.nextQuadSine(sL, sR);

            // Update all-pass notch coefficients at control rate (every 16 samples)
            if ((i & 15) == 0) {
                const float modL = 0.5f + 0.5f * sL;
                const float modR = 0.5f + 0.5f * sR;
                out.lastMod = 0.5f + (modL - 0.5f) * sweep;

                const float freqL = center * std::pow(2.0f, (modL - 0.5f) * 4.4f * sweep);
                const float freqR = center * std::pow(2.0f, (modR - 0.5f) * 4.4f * sweep);
                apL.setNotchFrequency(freqL);
                apR.setNotchFrequency(freqR);
            }

            constexpr float wetGain = 1.5f;
            const float wetL = apL.processCached(fastTanh(dryL + fbL * fb), stages);
            const float wetR = apR.processCached(fastTanh(dryR + fbR * fb), stages);
            fbL = wetL;
            fbR = wetR;

            const float boostedWetL = wetL * wetGain;
            const float boostedWetR = wetR * wetGain;
            chL[i] = dryL + (boostedWetL - dryL) * mix;
            chR[i] = dryR + (boostedWetR - dryR) * mix;

            out.blockPeak = std::max(out.blockPeak, std::max(std::abs(chL[i]), std::abs(chR[i])));
        }

        return out;
    }

private:
    static inline float fastTanh(float x) noexcept {
        if (x < -3.0f) return -1.0f;
        if (x >  3.0f) return  1.0f;
        const float x2 = x * x;
        return x * (27.0f + x2) / (27.0f + 9.0f * x2);
    }

    Parameters params;
    SingleSuite::QuadratureLFO lfo;
    SingleSuite::AllPassChain apL, apR;

    juce::SmoothedValue<float> smoothSweep;
    juce::SmoothedValue<float> smoothFeedback;
    juce::SmoothedValue<float> smoothMix;
    juce::SmoothedValue<float> smoothRate;
    juce::SmoothedValue<float> smoothCenter;

    float fbL = 0.0f, fbR = 0.0f;
};

} // namespace SingleSuite::FX
