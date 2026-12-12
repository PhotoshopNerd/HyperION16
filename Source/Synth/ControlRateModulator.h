#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace Redtails::Synth {

// =========================================================================
// Phase 5: 32-Sample Control-Rate Modulation Decimation Engine
// Decimates slow Mod Matrix evaluation (LFOs, Envelopes, Soft Knobs, Arp Step)
// to 32-sample sub-blocks with zipper-free linear per-sample interpolation,
// while leaving audio-rate PolyModMatrix sample-accurate.
// =========================================================================

struct ControlRateTargets {
    float cutoff1Hz = 12000.0f;
    float cutoff2Hz = 12000.0f;
    float resonance1 = 0.0f;
    float resonance2 = 0.0f;
    float wavetablePos1 = 0.0f;
    float wavetablePos2 = 0.0f;
    float ampGain = 1.0f;
    float pan = 0.0f;
    float satDrive = 0.0f;
};

class ControlRateModulator {
public:
    static constexpr int kControlBlockSize = 32;

    void reset(const ControlRateTargets& initial) noexcept {
        current = initial;
        stepInc = ControlRateTargets {};
    }

    // Computes per-sample linear ramp increments from `current` to `nextTarget` over `subBlockSamples`
    void setNextSubBlockTarget(const ControlRateTargets& nextTarget, int subBlockSamples) noexcept {
        const float invN = 1.0f / static_cast<float>(std::max(1, subBlockSamples));
        stepInc.cutoff1Hz     = (nextTarget.cutoff1Hz     - current.cutoff1Hz)     * invN;
        stepInc.cutoff2Hz     = (nextTarget.cutoff2Hz     - current.cutoff2Hz)     * invN;
        stepInc.resonance1    = (nextTarget.resonance1    - current.resonance1)    * invN;
        stepInc.resonance2    = (nextTarget.resonance2    - current.resonance2)    * invN;
        stepInc.wavetablePos1 = (nextTarget.wavetablePos1 - current.wavetablePos1) * invN;
        stepInc.wavetablePos2 = (nextTarget.wavetablePos2 - current.wavetablePos2) * invN;
        stepInc.ampGain       = (nextTarget.ampGain       - current.ampGain)       * invN;
        stepInc.pan           = (nextTarget.pan           - current.pan)           * invN;
        stepInc.satDrive      = (nextTarget.satDrive      - current.satDrive)      * invN;
    }

    // Call once per sample inside the inner audio loop for zipper-free interpolated targets
    inline const ControlRateTargets& advanceSample() noexcept {
        current.cutoff1Hz     += stepInc.cutoff1Hz;
        current.cutoff2Hz     += stepInc.cutoff2Hz;
        current.resonance1    += stepInc.resonance1;
        current.resonance2    += stepInc.resonance2;
        current.wavetablePos1 += stepInc.wavetablePos1;
        current.wavetablePos2 += stepInc.wavetablePos2;
        current.ampGain       += stepInc.ampGain;
        current.pan           += stepInc.pan;
        current.satDrive      += stepInc.satDrive;
        return current;
    }

    const ControlRateTargets& getCurrent() const noexcept { return current; }

    // Helper: Splits an arbitrary block of `numSamples` into <= 32-sample control sub-blocks.
    // `onControlTick(int subBlockOffset, int subBlockLen)` evaluates slow LFO/Env/ModMatrix once per sub-block.
    // `onAudioSubBlock(int subBlockOffset, int subBlockLen)` runs the tight inner audio loop.
    template <typename ControlFn, typename AudioFn>
    static inline void processSubBlocks(int numSamples, ControlFn&& onControlTick, AudioFn&& onAudioSubBlock) noexcept {
        int offset = 0;
        while (offset < numSamples) {
            const int chunk = std::min(kControlBlockSize, numSamples - offset);
            onControlTick(offset, chunk);
            onAudioSubBlock(offset, chunk);
            offset += chunk;
        }
    }

private:
    ControlRateTargets current {};
    ControlRateTargets stepInc {};
};

} // namespace Redtails::Synth
