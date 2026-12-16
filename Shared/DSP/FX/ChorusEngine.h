#pragma once
#include <JuceHeader.h>
#include <algorithm>
#include <cmath>
#include "../ModDelayLine.h"
#include "../OnePoleFilter.h"
#include "../QuadratureLFO.h"

namespace SingleSuite::FX {

class ChorusEngine {
public:
    struct Parameters {
        float depth = 0.55f;       // 0.0 - 1.0
        float rateHz = 0.75f;      // 0.05 - 5.0 Hz
        float mix = 0.50f;         // 0.0 - 1.0
        bool fourVoices = true;    // false = 2 voices, true = 4 voices
        float spread = 0.85f;      // 0.0 - 1.0 stereo M/S width
        float highPassHz = 80.0f;  // 20 - 600 Hz
        float toneHz = 12000.0f;   // 1500 - 18000 Hz
        bool sustainBoost = false;
    };

    struct Telemetry {
        float blockPeak = 0.0f;
        float lastMod = 0.5f;
    };

    void prepare(double sampleRate) {
        currentSampleRate = sampleRate;
        lfo.prepare(sampleRate);
        delayL.prepare(static_cast<int>(sampleRate * 0.06));
        delayR.prepare(static_cast<int>(sampleRate * 0.06));
        hpL.prepare(sampleRate);
        hpR.prepare(sampleRate);
        lpL.prepare(sampleRate);
        lpR.prepare(sampleRate);

        smoothDepth.reset(sampleRate, 0.025);
        smoothRate.reset(sampleRate, 0.025);
        smoothMix.reset(sampleRate, 0.020);
        smoothSpread.reset(sampleRate, 0.025);

        smoothDepth.setCurrentAndTargetValue(params.depth);
        smoothRate.setCurrentAndTargetValue(params.rateHz);
        smoothMix.setCurrentAndTargetValue(params.mix);
        smoothSpread.setCurrentAndTargetValue(params.spread);
    }

    void reset() {
        lfo.reset();
        delayL.reset();
        delayR.reset();
        hpL.reset();
        hpR.reset();
        lpL.reset();
        lpR.reset();
    }

    void setParameters(const Parameters& newParams) {
        params = newParams;
        const float targetDepth = params.sustainBoost
            ? std::min(1.0f, params.depth * 1.35f + 0.15f)
            : params.depth;

        smoothDepth.setTargetValue(targetDepth);
        smoothRate.setTargetValue(params.rateHz);
        smoothMix.setTargetValue(params.mix);
        smoothSpread.setTargetValue(params.spread);

        hpL.setCutoffHz(params.highPassHz);
        hpR.setCutoffHz(params.highPassHz);
        lpL.setCutoffHz(params.toneHz);
        lpR.setCutoffHz(params.toneHz);
    }

    Telemetry process(juce::AudioBuffer<float>& buffer, int numInputChannels = 2) {
        Telemetry out;
        const int numSamples = buffer.getNumSamples();
        if (buffer.getNumChannels() < 2 || numSamples == 0)
            return out;

        const float srF = static_cast<float>(currentSampleRate);
        const float baseSamp0 = 0.0112f * srF;
        const float baseSamp1 = 0.0157f * srF;
        const float baseSamp2 = 0.0193f * srF;
        const float baseSamp3 = 0.0238f * srF;
        const float sweepSamp = 0.0045f * srF;

        float* chL = buffer.getWritePointer(0);
        float* chR = buffer.getWritePointer(1);

        for (int i = 0; i < numSamples; ++i) {
            const float dryL = chL[i];
            const float dryR = (numInputChannels > 1) ? chR[i] : dryL;

            lfo.setRateHz(smoothRate.getNextValue());
            const float depth  = smoothDepth.getNextValue();
            const float spread = smoothSpread.getNextValue();
            const float mix    = smoothMix.getNextValue();

            delayL.push(dryL);
            delayR.push(dryR);

            // Quadrature phases: 0 deg (s0), 180 deg (-s0), 90 deg (c0), 270 deg (-c0)
            float s0 = 0.0f, c0 = 1.0f;
            lfo.nextQuadSine(s0, c0);
            const float depthSweep = depth * sweepSamp;

            out.lastMod = 0.5f + 0.45f * s0 * depth;

            const float v0 = delayL.read(baseSamp0 + s0 * depthSweep);
            const float v1 = delayR.read(baseSamp1 - s0 * depthSweep);

            float wetL = v0;
            float wetR = v1;

            if (params.fourVoices) {
                const float v2 = delayL.read(baseSamp2 + c0 * depthSweep);
                const float v3 = delayR.read(baseSamp3 - c0 * depthSweep);
                wetL = 0.5f * (v0 + v2);
                wetR = 0.5f * (v1 + v3);
            }

            constexpr float wetGain = 1.10f;
            const float mid  = 0.5f * (wetL + wetR);
            const float side = 0.5f * (wetL - wetR) * spread;
            wetL = lpL.process(hpL.process(mid + side)) * wetGain;
            wetR = lpR.process(hpR.process(mid - side)) * wetGain;

            chL[i] = dryL + (wetL - dryL) * mix;
            chR[i] = dryR + (wetR - dryR) * mix;

            out.blockPeak = std::max(out.blockPeak, std::max(std::abs(chL[i]), std::abs(chR[i])));
        }

        return out;
    }

private:
    double currentSampleRate = 48000.0;
    Parameters params;

    SingleSuite::QuadratureLFO lfo;
    SingleSuite::ModDelayLine delayL, delayR;
    SingleSuite::OnePoleHP hpL, hpR;
    SingleSuite::OnePoleLP lpL, lpR;

    juce::SmoothedValue<float> smoothDepth, smoothRate, smoothMix, smoothSpread;
};

} // namespace SingleSuite::FX
