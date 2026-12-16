#pragma once
#include <JuceHeader.h>
#include <algorithm>
#include <cmath>
#include "../ModDelayLine.h"
#include "../OnePoleFilter.h"

namespace SingleSuite::FX {

class DelayEngine {
public:
    struct Parameters {
        float timeMs = 350.0f;       // 20 - 1200 ms
        float feedback = 0.45f;      // 0.0 - 0.92
        float mix = 0.35f;           // 0.0 - 1.0
        bool pingPong = false;
        float lowCutHz = 100.0f;     // 20 - 1000 Hz
        float highCutHz = 9000.0f;   // 1000 - 18000 Hz
        bool sustainHold = false;
        int tapeMode = 0;            // 0=Classic, 1=Tape Clocked, 2=Tape Free, 3=Tape Doppler
        bool feedback200 = false;    // Allows up to 2.0x feedback with soft-clip saturation
    };

    struct Telemetry {
        float blockPeak = 0.0f;
        float activeFeedback = 0.45f;
    };

    void prepare(double sampleRate) {
        currentSampleRate = sampleRate;
        delayL.prepare(static_cast<int>(sampleRate * 3.0));
        delayR.prepare(static_cast<int>(sampleRate * 3.0));

        const float initSamp = params.timeMs * 0.001f * static_cast<float>(sampleRate);
        tapL.prepare(sampleRate, 35.0f);
        tapR.prepare(sampleRate, 35.0f);
        tapL.reset(initSamp);
        tapR.reset(initSamp);

        hpL.prepare(sampleRate);
        hpR.prepare(sampleRate);
        lpL.prepare(sampleRate);
        lpR.prepare(sampleRate);

        smoothFeedback.reset(sampleRate, 0.025);
        smoothMix.reset(sampleRate, 0.020);
        smoothFeedback.setCurrentAndTargetValue(params.feedback);
        smoothMix.setCurrentAndTargetValue(params.mix);
    }

    void reset() {
        delayL.reset();
        delayR.reset();
        const float initSamp = params.timeMs * 0.001f * static_cast<float>(currentSampleRate);
        tapL.reset(initSamp);
        tapR.reset(initSamp);
        hpL.reset();
        hpR.reset();
        lpL.reset();
        lpR.reset();
    }

    void setParameters(const Parameters& newParams) {
        params = newParams;
        const float maxFb = params.feedback200 ? 2.0f : 0.96f;
        const float targetFb = params.sustainHold ? 0.96f : std::clamp(params.feedback, 0.0f, maxFb);
        const float delaySamp = params.timeMs * 0.001f * static_cast<float>(currentSampleRate);

        tapL.setTarget(delaySamp);
        tapR.setTarget(delaySamp);

        smoothFeedback.setTargetValue(targetFb);
        smoothMix.setTargetValue(params.mix);

        hpL.setCutoffHz(params.lowCutHz);
        hpR.setCutoffHz(params.lowCutHz);
        lpL.setCutoffHz(params.highCutHz);
        lpR.setCutoffHz(params.highCutHz);
    }

    Telemetry process(juce::AudioBuffer<float>& buffer, int numInputChannels = 2) {
        Telemetry out;
        out.activeFeedback = params.sustainHold ? 0.96f : params.feedback;

        const int numSamples = buffer.getNumSamples();
        if (buffer.getNumChannels() < 2 || numSamples == 0)
            return out;

        float* chL = buffer.getWritePointer(0);
        float* chR = buffer.getWritePointer(1);

        constexpr float wetBoost = 1.15f;
        const bool mixSmoothing = smoothMix.isSmoothing();
        float dryGain = 1.0f;
        float wetGain = 0.0f;
        if (!mixSmoothing) {
            const float mix = smoothMix.getCurrentValue();
            dryGain = std::cos(mix * juce::MathConstants<float>::halfPi);
            wetGain = std::sin(mix * juce::MathConstants<float>::halfPi) * wetBoost;
        }

        for (int i = 0; i < numSamples; ++i) {
            const float dryL = chL[i];
            const float dryR = (numInputChannels > 1) ? chR[i] : dryL;

            const float fb = smoothFeedback.getNextValue();

            float readL = lpL.process(hpL.process(tapL.read(delayL)));
            float readR = lpR.process(hpR.process(tapR.read(delayR)));

            // Tape saturation character when Tape Mode is active (1=Clocked, 2=Free, 3=Doppler)
            const float tapeDrive = (params.tapeMode > 0) ? (1.15f + 0.12f * static_cast<float>(params.tapeMode)) : 1.0f;
            if (params.tapeMode > 0) {
                readL = fastTanh(readL * tapeDrive);
                readR = fastTanh(readR * tapeDrive);
            }

            if (params.pingPong) {
                const float monoIn = 0.5f * (dryL + dryR);
                delayL.push(fastTanh((monoIn + readR * fb) * tapeDrive));
                delayR.push(fastTanh((readL * fb) * tapeDrive));
            } else {
                delayL.push(fastTanh((dryL + readL * fb) * tapeDrive));
                delayR.push(fastTanh((dryR + readR * fb) * tapeDrive));
            }

            if (mixSmoothing) {
                const float mix = smoothMix.getNextValue();
                dryGain = std::cos(mix * juce::MathConstants<float>::halfPi);
                wetGain = std::sin(mix * juce::MathConstants<float>::halfPi) * wetBoost;
            }

            const float outL = dryL * dryGain + readL * wetGain;
            const float outR = dryR * dryGain + readR * wetGain;
            chL[i] = outL;
            chR[i] = outR;

            out.blockPeak = std::max(out.blockPeak, std::max(std::abs(outL), std::abs(outR)));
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

    double currentSampleRate = 48000.0;
    Parameters params;

    SingleSuite::ModDelayLine delayL, delayR;
    SingleSuite::PitchFreeDelayTap tapL, tapR;
    SingleSuite::OnePoleHP hpL, hpR;
    SingleSuite::OnePoleLP lpL, lpR;

    juce::SmoothedValue<float> smoothFeedback, smoothMix;
};

} // namespace SingleSuite::FX
