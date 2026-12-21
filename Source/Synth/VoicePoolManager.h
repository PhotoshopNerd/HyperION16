#pragma once
#include <array>
#include <cstdint>
#include <algorithm>
#include <limits>

namespace Redtails::Synth {

enum class VoiceStealPolicy : int {
    OldestReleasingFirst = 0, // Virus TI2 default: steal quietest releasing voice, then oldest active
    QuietestFirst,
    OldestAlways
};

struct VoiceSlotState {
    bool active = false;
    bool releasing = false;
    int partIndex = 0;        // 0..15 (ready for Phase 4 multi-timbral)
    int midiNote = -1;
    uint64_t ageTimestamp = 0;
    float envelopeLevel = 0.0f;
};

// Dynamic 64..128 voice allocator with per-part voice limits and priority stealing
template <int MaxVoices = 128>
class VoicePoolManager {
public:
    static constexpr int kMaxVoices = MaxVoices;

    void setVoiceLimit(int newLimit) noexcept {
        activeVoiceLimit = std::clamp(newLimit, 1, kMaxVoices);
    }

    int getVoiceLimit() const noexcept { return activeVoiceLimit; }

    void setPartVoiceCap(int partIndex, int maxVoicesForPart) noexcept {
        if (partIndex >= 0 && partIndex < 16)
            partVoiceCaps[static_cast<size_t>(partIndex)] = std::clamp(maxVoicesForPart, 1, kMaxVoices);
    }

    void reset() noexcept {
        for (auto& s : slots) s = VoiceSlotState {};
        globalAgeCounter = 0;
    }

    // Selects a free slot or steals the best candidate according to policy
    int allocateVoiceSlot(int partIndex, int midiNote, VoiceStealPolicy policy) noexcept {
        const int limit = activeVoiceLimit;

        // 1. Retrigger same note on same part if already releasing
        for (int i = 0; i < limit; ++i) {
            const auto idx = static_cast<size_t>(i);
            if (slots[idx].active && slots[idx].partIndex == partIndex && slots[idx].midiNote == midiNote) {
                markAllocated(i, partIndex, midiNote);
                return i;
            }
        }

        // 2. Enforce per-part voice cap (if exceeded, steal within that part)
        const int partCap = (partIndex >= 0 && partIndex < 16)
            ? partVoiceCaps[static_cast<size_t>(partIndex)]
            : limit;
        if (countActiveForPart(partIndex) >= partCap) {
            const int victim = findStealCandidate(policy, partIndex);
            if (victim >= 0) {
                markAllocated(victim, partIndex, midiNote);
                return victim;
            }
        }

        // 3. Find an idle slot
        for (int i = 0; i < limit; ++i) {
            if (!slots[static_cast<size_t>(i)].active) {
                markAllocated(i, partIndex, midiNote);
                return i;
            }
        }

        // 4. Steal globally
        const int victim = findStealCandidate(policy, -1);
        if (victim < 0)
            return -1;
        markAllocated(victim, partIndex, midiNote);
        return victim;
    }

    void updateSlotTelemetry(int slotIndex, bool isActive, bool isReleasing, float envLevel) noexcept {
        if (slotIndex < 0 || slotIndex >= kMaxVoices) return;
        slots[slotIndex].active = isActive;
        slots[slotIndex].releasing = isReleasing;
        slots[slotIndex].envelopeLevel = envLevel;
    }

    int countActiveForPart(int partIndex) const noexcept {
        int count = 0;
        for (int i = 0; i < activeVoiceLimit; ++i) {
            const auto idx = static_cast<size_t>(i);
            if (slots[idx].active && slots[idx].partIndex == partIndex)
                ++count;
        }
        return count;
    }

private:
    void markAllocated(int slotIndex, int partIndex, int midiNote) noexcept {
        slots[slotIndex].active = true;
        slots[slotIndex].releasing = false;
        slots[slotIndex].partIndex = partIndex;
        slots[slotIndex].midiNote = midiNote;
        slots[slotIndex].ageTimestamp = ++globalAgeCounter;
        slots[slotIndex].envelopeLevel = 1.0f;
    }

    int findStealCandidate(VoiceStealPolicy policy, int restrictToPart) const noexcept {
        int bestIdx = -1;
        float bestScore = std::numeric_limits<float>::max();

        for (int i = 0; i < activeVoiceLimit; ++i) {
            if (restrictToPart >= 0 && slots[i].partIndex != restrictToPart)
                continue;

            float score = 0.0f;
            if (policy == VoiceStealPolicy::OldestReleasingFirst) {
                // Strongly prefer releasing voices, then lowest envelope level, then oldest
                score = (slots[i].releasing ? 0.0f : 1000.0f)
                      + slots[i].envelopeLevel * 100.0f
                      + static_cast<float>(slots[i].ageTimestamp) * 1.0e-6f;
            } else if (policy == VoiceStealPolicy::QuietestFirst) {
                score = slots[i].envelopeLevel;
            } else {
                score = static_cast<float>(slots[i].ageTimestamp);
            }

            if (bestIdx < 0 || score < bestScore) {
                bestScore = score;
                bestIdx = i;
            }
        }
        return bestIdx;
    }

    int activeVoiceLimit = 64;
    uint64_t globalAgeCounter = 0;
    std::array<VoiceSlotState, static_cast<size_t>(kMaxVoices)> slots {};
    std::array<int, 16> partVoiceCaps { 64,64,64,64,64,64,64,64,64,64,64,64,64,64,64,64 };
};

} // namespace Redtails::Synth
