#pragma once
#include <array>
#include <cmath>
#include <algorithm>

namespace Redtails::Synth {

// =========================================================================
// Audio-Rate Poly-Mod / Cross-Modulation Parameters (Prophet-5 / OB-6 / Peak)
// =========================================================================
struct PolyModSettings {
    float osc3ToOsc1Pitch = 0.0f; // 0..1 -> up to +/- 24 semitones audio-rate FM
    float osc3ToWavePos   = 0.0f; // 0..1 -> audio-rate wavetable frame modulation
    float osc3ToF1Cutoff  = 0.0f; // 0..1 -> up to +/- 3.5 octaves audio-rate Filter 1 FM
    float env2ToOsc1Pitch = 0.0f; // -1..+1 -> up to +/- 24 semitones pitch sweep
};

// =========================================================================
// 32-Slot Polyphonic & Global Modulation Matrix
// =========================================================================
enum class ModSource : int {
    None = 0,
    Env1Amp = 1,
    Env2Filter = 2,
    Env3Mod = 3,
    LFO1 = 4,
    LFO2 = 5,
    LFO3 = 6,
    Velocity = 7,
    ModWheel = 8,
    Aftertouch = 9,
    KeyTrack = 10,
    Animate1 = 11,
    Animate2 = 12,
    Env4Mod = 13,
    NumSources = 14
};

enum class ModDest : int {
    None = 0,
    Osc1Pitch = 1,      // +/- 24 semitones
    Osc1WavePos = 2,    // +/- 1.0 normalized morph
    Osc2Pitch = 3,      // +/- 24 semitones
    Osc3Pitch = 4,      // +/- 24 semitones
    UnisonDetune = 5,   // +/- 1.0 normalized
    Osc2Mix = 6,        // +/- 1.0 normalized
    Osc3Mix = 7,        // +/- 1.0 normalized
    SubMix = 8,         // +/- 1.0 normalized
    Filter1Cutoff = 9,  // +/- 5.0 octaves
    Filter1Res = 10,    // +/- 1.0 normalized
    Filter1Drive = 11,  // +/- 1.0 normalized
    SEMMorph = 12,      // +/- 1.0 normalized
    Filter2Cutoff = 13, // +/- 5.0 octaves
    Filter2Res = 14,    // +/- 1.0 normalized
    VoiceSpread = 15,   // +/- 1.0 normalized
    LFO1Rate = 16,      // +/- 3.0 octaves
    LFO2Rate = 17,      // +/- 3.0 octaves
    ChorusMix = 18,     // +/- 1.0 normalized
    DelayMix = 19,      // +/- 1.0 normalized
    PhaserMix = 20,     // +/- 1.0 normalized
    ReverbMix = 21,     // +/- 1.0 normalized
    MasterGain = 22,    // +/- 1.0 normalized
    NumDests = 23
};

struct ModSlot {
    ModSource source = ModSource::None;
    ModDest   dest   = ModDest::None;
    float     amount = 0.0f; // Bipolar [-1.0 .. +1.0]
};

class ModMatrixEngine {
public:
    static constexpr int kNumSlots = 32;

    struct SourceValues {
        std::array<float, static_cast<size_t>(ModSource::NumSources)> values{};

        void set(ModSource src, float v) noexcept {
            values[static_cast<size_t>(src)] = v;
        }

        float get(ModSource src) const noexcept {
            return values[static_cast<size_t>(src)];
        }
    };

    struct DestOffsets {
        std::array<float, static_cast<size_t>(ModDest::NumDests)> offsets{};

        void clear() noexcept {
            offsets.fill(0.0f);
        }

        float get(ModDest dst) const noexcept {
            return offsets[static_cast<size_t>(dst)];
        }
    };

    struct CompactSlotList {
        std::array<ModSlot, kNumSlots> activeSlots{};
        int count = 0;

        void buildFrom(const std::array<ModSlot, kNumSlots>& slots) noexcept {
            count = 0;
            for (int i = 0; i < kNumSlots; ++i) {
                const auto& slot = slots[static_cast<size_t>(i)];
                if (slot.source == ModSource::None || slot.dest == ModDest::None || std::abs(slot.amount) < 1.0e-5f)
                    continue;
                activeSlots[static_cast<size_t>(count++)] = slot;
            }
        }
    };

    static inline void evaluateCompact(const CompactSlotList& compact,
                                       const SourceValues& sources,
                                       DestOffsets& outDests) noexcept
    {
        outDests.clear();
        for (int i = 0; i < compact.count; ++i) {
            const auto& slot = compact.activeSlots[static_cast<size_t>(i)];
            const float srcVal = sources.get(slot.source);
            outDests.offsets[static_cast<size_t>(slot.dest)] += srcVal * slot.amount;
        }
    }

    static inline void evaluate(const std::array<ModSlot, kNumSlots>& slots,
                                const SourceValues& sources,
                                DestOffsets& outDests) noexcept
    {
        outDests.clear();
        for (int i = 0; i < kNumSlots; ++i) {
            const auto& slot = slots[static_cast<size_t>(i)];
            if (slot.source == ModSource::None || slot.dest == ModDest::None || std::abs(slot.amount) < 1.0e-5f)
                continue;

            const float srcVal = sources.get(slot.source);
            outDests.offsets[static_cast<size_t>(slot.dest)] += srcVal * slot.amount;
        }
    }
};

} // namespace Redtails::Synth