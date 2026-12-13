#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include "Phase3ParameterDefs.h"

namespace Redtails::Synth {

/**
 * Phase 4 Audio-Thread 32-Destination Modulation Matrix Engine.
 * Evaluates 6 Slots x 3 Independent Targets (18 simultaneous bipolar routes)
 * into 32 normalized destination accumulators (ModDestination32).
 *
 * Zero heap allocations; designed for per-voice or 32-sample control-rate evaluation.
 */
class PolyModMatrix32
{
public:
    static constexpr int kNumSlots       = ParamIDs::kModMatrixSlots;     // 6
    static constexpr int kTargetsPerSlot = ParamIDs::kModTargetsPerSlot;  // 3
    static constexpr int kNumSources     = 16;
    static constexpr int kNumDests       = static_cast<int>(ModDestination32::Count); // 33 (0=None, 1..32 active)

    struct TargetRoute
    {
        ModDestination32 destination = ModDestination32::None;
        float amount = 0.0f; // [-1.0, +1.0]
    };

    struct SlotConfig
    {
        int sourceIndex = 0; // 0 = Off, 1..15 = source
        bool muted = false;
        std::array<TargetRoute, kTargetsPerSlot> targets {};
    };

    void reset() noexcept
    {
        accumulators.fill(0.0f);
    }

    void setSlot(int slotIndex, const SlotConfig& cfg) noexcept
    {
        if (slotIndex >= 0 && slotIndex < kNumSlots)
            slots[static_cast<size_t>(slotIndex)] = cfg;
    }

    const SlotConfig& getSlot(int slotIndex) const noexcept
    {
        return slots[static_cast<size_t>(std::clamp(slotIndex, 0, kNumSlots - 1))];
    }

    /**
     * Evaluates all 6 slots x 3 targets against the current source vector.
     * sources[0] is always 0.0f (Off); sources[1..15] match getModSourceNames().
     */
    void process(const std::array<float, kNumSources>& sources) noexcept
    {
        accumulators.fill(0.0f);

        for (int s = 0; s < kNumSlots; ++s)
        {
            const auto& slot = slots[static_cast<size_t>(s)];
            if (slot.muted || slot.sourceIndex <= 0 || slot.sourceIndex >= kNumSources)
                continue;

            const float srcVal = sources[static_cast<size_t>(slot.sourceIndex)];
            if (std::abs(srcVal) < 1.0e-6f)
                continue;

            for (int t = 0; t < kTargetsPerSlot; ++t)
            {
                const auto& tgt = slot.targets[static_cast<size_t>(t)];
                const int dstIdx = static_cast<int>(tgt.destination);
                if (dstIdx > 0 && dstIdx < kNumDests && std::abs(tgt.amount) > 1.0e-6f)
                {
                    accumulators[static_cast<size_t>(dstIdx)] += srcVal * tgt.amount;
                }
            }
        }
    }

    float getDestinationMod(ModDestination32 dest) const noexcept
    {
        const int idx = static_cast<int>(dest);
        if (idx <= 0 || idx >= kNumDests)
            return 0.0f;
        return std::clamp(accumulators[static_cast<size_t>(idx)], -2.0f, 2.0f);
    }

private:
    std::array<SlotConfig, kNumSlots> slots {};
    std::array<float, kNumDests> accumulators {};
};

} // namespace Redtails::Synth
