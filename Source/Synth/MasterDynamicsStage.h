#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <juce_audio_basics/juce_audio_basics.h>
#include "DSP/DynamicsCore.h"

namespace Redtails::Synth
{

class MasterDynamicsStage
{
public:
    struct Parameters
    {
        float glueThresholdDb   = -10.0f; // [-30.0, 0.0] dB
        float glueRatio         = 3.0f;   // [1.5, 10.0] : 1
        float glueMakeupDb      = 1.5f;   // [0.0, 12.0] dB
        float limiterCeilingDb  = -0.3f;  // [-6.0, -0.1] dB
        bool  bypassed          = false;
    };

    MasterDynamicsStage() = default;

    void prepare(double newSampleRate, int maxBlockSize)
    {
        sampleRate = (newSampleRate > 0.0) ? newSampleRate : 44100.0;
        const float srFloat = static_cast<float>(sampleRate);

        // SSL-style glue compressor: fixed 10 ms attack, program-dependent auto-release
        crestRelease.prepare(srFloat);
        compEnvelope.prepare(srFloat);
        compEnvelope.setAttackMs(kGlueAttackMs);
        compEnvelope.setReleaseMs(kGlueBaseReleaseMs);

        // Subtle Class-A harmonic stage
        saturatorL.prepare(srFloat);
        saturatorR.prepare(srFloat);
        saturatorL.setDrive(kClassADrive);
        saturatorR.setDrive(kClassADrive);

        // 4x True-Peak Lookahead Brickwall Limiter
        truePeakL.prepare(srFloat);
        truePeakR.prepare(srFloat);

        lookaheadSamples = std::max(1, static_cast<int>(std::ceil(sampleRate * (static_cast<double>(kLimiterLookaheadMs) * 0.001))));
        lookaheadDelay.prepare(srFloat, lookaheadSamples, maxBlockSize);

        limiterEnvelope.prepare(srFloat);
        limiterEnvelope.setAttackMs(kLimiterAttackMs);
        limiterEnvelope.setReleaseMs(kLimiterReleaseMs);

        reset();
    }

    void reset() noexcept
    {
        crestRelease.reset();
        compEnvelope.reset();
        saturatorL.reset();
        saturatorR.reset();
        truePeakL.reset();
        truePeakR.reset();
        lookaheadDelay.reset();
        limiterEnvelope.reset();
        lastGainReductionDb = 0.0f;
    }

    void setParameters(const Parameters& newParams) noexcept
    {
        params.glueThresholdDb  = std::clamp(newParams.glueThresholdDb, -30.0f, 0.0f);
        params.glueRatio        = std::clamp(newParams.glueRatio, 1.5f, 10.0f);
        params.glueMakeupDb     = std::clamp(newParams.glueMakeupDb, 0.0f, 12.0f);
        params.limiterCeilingDb = std::clamp(newParams.limiterCeilingDb, -6.0f, -0.1f);
        params.bypassed         = newParams.bypassed;
    }

    void process(juce::AudioBuffer<float>& buffer) noexcept
    {
        const int numChannels = buffer.getNumChannels();
        const int numSamples  = buffer.getNumSamples();

        if (numChannels <= 0 || numSamples <= 0)
            return;

        if (params.bypassed)
        {
            lastGainReductionDb = 0.0f;
            return;
        }

        float* left  = buffer.getWritePointer(0);
        float* right = (numChannels > 1) ? buffer.getWritePointer(1) : nullptr;

        const float makeupLinear  = SingleSuite::dbToGain(params.glueMakeupDb);
        const float ceilingLinear = SingleSuite::dbToGain(params.limiterCeilingDb);

        float maxBlockGrDb = 0.0f;

        for (int i = 0; i < numSamples; ++i)
        {
            const float inL = left[i];
            const float inR = (right != nullptr) ? right[i] : inL;

            // 1. Stereo-linked level detection for SSL-style Output Glue Compressor
            const float linkedPeak = std::max(std::abs(inL), std::abs(inR));
            const float levelDb    = SingleSuite::gainToDb(std::max(linkedPeak, kMinLinearFloor));

            // Program-dependent auto-release from crest factor
            const float autoReleaseMs = crestRelease.processSample(inL, inR);
            compEnvelope.setReleaseMs(autoReleaseMs);

            // Compute static compressor gain reduction (<= 0 dB) and smooth via ballistics
            const float targetCompGainDb = SingleSuite::TransferCurves::compressorGainDb(
                levelDb,
                params.glueThresholdDb,
                params.glueRatio,
                kGlueKneeDb);

            const float targetCompGrDb   = std::max(0.0f, -targetCompGainDb);
            const float smoothedCompGrDb = compEnvelope.processSample(targetCompGrDb);
            const float compGainLinear   = SingleSuite::dbToGain(-smoothedCompGrDb) * makeupLinear;

            // Apply glue compression + makeup gain + subtle Class-A saturation
            const float gluedL = saturatorL.processSample(inL * compGainLinear);
            const float gluedR = saturatorR.processSample(inR * compGainLinear);

            // 2. 4x True-Peak Lookahead Brickwall Limiter
            const float tpL = truePeakL.processSample(gluedL);
            const float tpR = truePeakR.processSample(gluedR);
            const float truePeakMax = std::max(tpL, tpR);
            const float truePeakDb  = SingleSuite::gainToDb(std::max(truePeakMax, kMinLinearFloor));

            // Delay audio path by lookahead window so gain reduction catches transients cleanly
            float delayedL = gluedL;
            float delayedR = gluedR;
            lookaheadDelay.processSample(delayedL, delayedR);

            const float overshootDb     = std::max(0.0f, truePeakDb - params.limiterCeilingDb);
            const float smoothedLimGrDb = limiterEnvelope.processSample(overshootDb);
            const float limGainLinear   = SingleSuite::dbToGain(-smoothedLimGrDb);

            // Apply limiter gain and enforce strict brickwall ceiling guard
            const float outL = std::clamp(delayedL * limGainLinear, -ceilingLinear, ceilingLinear);
            const float outR = std::clamp(delayedR * limGainLinear, -ceilingLinear, ceilingLinear);

            left[i] = outL;
            if (right != nullptr)
                right[i] = outR;

            const float totalGrDb = smoothedCompGrDb + smoothedLimGrDb;
            if (totalGrDb > maxBlockGrDb)
                maxBlockGrDb = totalGrDb;
        }

        lastGainReductionDb = maxBlockGrDb;
    }

    float getLastGainReductionDb() const noexcept
    {
        return lastGainReductionDb;
    }

private:
    static constexpr float kGlueAttackMs       = 10.0f;
    static constexpr float kGlueBaseReleaseMs  = 250.0f;
    static constexpr float kGlueKneeDb         = 3.0f;
    static constexpr float kClassADrive        = 0.12f;

    static constexpr float kLimiterLookaheadMs = 1.5f;
    static constexpr float kLimiterAttackMs    = 0.05f;
    static constexpr float kLimiterReleaseMs   = 60.0f;
    static constexpr float kMinLinearFloor     = 1.0e-6f; // -120 dBFS

    double sampleRate       = 44100.0;
    int    lookaheadSamples = 66;

    Parameters params;
    float      lastGainReductionDb = 0.0f;

    SingleSuite::CrestAutoRelease      crestRelease;
    SingleSuite::BallisticsEnvelope    compEnvelope;
    SingleSuite::ClassASaturator       saturatorL;
    SingleSuite::ClassASaturator       saturatorR;

    SingleSuite::TruePeakOversampler4x truePeakL;
    SingleSuite::TruePeakOversampler4x truePeakR;
    SingleSuite::StereoLookaheadDelay  lookaheadDelay;
    SingleSuite::BallisticsEnvelope    limiterEnvelope;
};

} // namespace Redtails::Synth
