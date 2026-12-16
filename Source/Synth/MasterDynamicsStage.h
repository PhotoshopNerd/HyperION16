#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include "DSP/DynamicsCore.h"

namespace Redtails::Synth
{

class MasterDynamicsStage
{
public:
    struct Parameters
    {
        float glueThresholdDb  = -10.0f; // [-30.0, 0.0] dB
        float glueRatio        = 3.0f;   // [1.5, 10.0] : 1
        float glueMakeupDb     = 1.5f;   // [0.0, 12.0] dB
        float limiterCeilingDb = -0.3f;  // [-6.0, -0.1] dB
        bool  bypassed         = false;
    };

    MasterDynamicsStage() = default;

    void prepare(double newSampleRate, int maxBlockSize)
    {
        juce::ignoreUnused(maxBlockSize);
        sampleRate = (newSampleRate > 0.0) ? newSampleRate : 44100.0;

        // SSL-style stereo glue compressor: fixed 10 ms attack, program-dependent auto-release
        crestRelease.prepare(sampleRate);
        compEnvelope.prepare(sampleRate);
        compEnvelope.setTimesMs(kGlueAttackMs, kGlueBaseReleaseMs);

        // Subtle Class-A harmonic stage
        saturator.prepare(sampleRate);

        // 4x True-Peak Lookahead Brickwall Limiter
        lookaheadSamples = std::max(1, static_cast<int>(std::ceil(sampleRate * (static_cast<double>(kLimiterLookaheadMs) * 0.001))));
        lookaheadDelay.prepare(lookaheadSamples + 16);
        lookaheadDelay.setDelaySamples(lookaheadSamples);

        limiterEnvelope.prepare(sampleRate);
        limiterEnvelope.setTimesMs(kLimiterAttackMs, kLimiterReleaseMs);

        reset();
    }

    void reset() noexcept
    {
        crestRelease.reset();
        compEnvelope.reset(0.0f);
        saturator.reset();
        truePeakL.reset();
        truePeakR.reset();
        lookaheadDelay.reset();
        limiterEnvelope.reset(0.0f);
        lastGainReductionDb = 0.0f;
    }

    int getLatencySamples() const noexcept
    {
        return params.bypassed ? 0 : lookaheadSamples;
    }

    void setParameters(const Parameters& newParams) noexcept
    {
        const bool bypassChanged = (newParams.bypassed != params.bypassed);
        params.glueThresholdDb  = std::clamp(newParams.glueThresholdDb, -30.0f, 0.0f);
        params.glueRatio        = std::clamp(newParams.glueRatio, 1.5f, 10.0f);
        params.glueMakeupDb     = std::clamp(newParams.glueMakeupDb, 0.0f, 12.0f);
        params.limiterCeilingDb = std::clamp(newParams.limiterCeilingDb, -6.0f, -0.1f);
        params.bypassed         = newParams.bypassed;

        if (bypassChanged)
            reset();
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

            // 1. Stereo-linked peak detection for SSL-style Output Glue Compressor
            const float linkedPeak = std::max(std::abs(inL), std::abs(inR));
            const float levelDb    = SingleSuite::gainToDb(std::max(linkedPeak, kMinLinearFloor));

            // Step crest detectors at audio rate; update auto-release ballistics every 16 samples
            crestRelease.updateDetectors(linkedPeak);
            if ((i & 15) == 0)
            {
                const float autoReleaseMs = crestRelease.getEffectiveReleaseMs(kGlueBaseReleaseMs, 1.0f);
                compEnvelope.setTimesMs(kGlueAttackMs, autoReleaseMs);
            }

            // Soft-knee compression curve + smoothed envelope ballistics
            const float targetCompGainDb = SingleSuite::TransferCurves::compressorGainDb(
                levelDb,
                params.glueThresholdDb,
                params.glueRatio,
                kGlueKneeDb);

            const float targetCompGrDb   = std::max(0.0f, -targetCompGainDb);
            const float smoothedCompGrDb = compEnvelope.process(targetCompGrDb);
            const float compGainLinear   = (smoothedCompGrDb > 1.0e-5f)
                ? (SingleSuite::dbToGain(-smoothedCompGrDb) * makeupLinear)
                : makeupLinear;

            // Apply glue compression + makeup gain + subtle Class-A saturation
            float gluedL = inL * compGainLinear;
            float gluedR = inR * compGainLinear;
            saturator.processStereo(gluedL, gluedR, kClassADrive);

            // 2. 4x True-Peak Lookahead Brickwall Limiter
            float osL[4] {};
            float osR[4] {};
            truePeakL.upsample4x(gluedL, osL);
            truePeakR.upsample4x(gluedR, osR);

            const float tpL = std::max({ std::abs(osL[0]), std::abs(osL[1]), std::abs(osL[2]), std::abs(osL[3]) });
            const float tpR = std::max({ std::abs(osR[0]), std::abs(osR[1]), std::abs(osR[2]), std::abs(osR[3]) });
            const float truePeakMax = std::max(tpL, tpR);
            const float truePeakDb  = SingleSuite::gainToDb(std::max(truePeakMax, kMinLinearFloor));

            // Delay audio path by lookahead window so gain reduction catches transients cleanly
            float delayedL = gluedL;
            float delayedR = gluedR;
            lookaheadDelay.process(gluedL, gluedR, delayedL, delayedR);

            const float overshootDb     = std::max(0.0f, truePeakDb - params.limiterCeilingDb);
            const float smoothedLimGrDb = limiterEnvelope.process(overshootDb);
            const float limGainLinear   = (smoothedLimGrDb > 1.0e-5f)
                ? SingleSuite::dbToGain(-smoothedLimGrDb)
                : 1.0f;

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
    SingleSuite::ClassASaturator       saturator;

    SingleSuite::TruePeakOversampler4x truePeakL;
    SingleSuite::TruePeakOversampler4x truePeakR;
    SingleSuite::StereoLookaheadDelay  lookaheadDelay;
    SingleSuite::BallisticsEnvelope    limiterEnvelope;
};

} // namespace Redtails::Synth
