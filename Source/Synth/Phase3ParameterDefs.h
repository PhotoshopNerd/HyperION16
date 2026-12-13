#pragma once
#include <JuceHeader.h>
#include <array>

namespace Redtails::Synth {

/**
 * Expanded 32-Destination Modulation Target Registry for HyperION16.
 * Destinations 0..15 cover core voice synthesis targets;
 * Destinations 16..31 extend into Per-Voice Saturation, Unison, Analog Drift,
 * Part EQ/Character, Frequency Shifter, and Per-Part FX.
 */
enum class ModDestination32 : int
{
    None = 0,
    Osc1Pitch,          // 1
    Osc1WavePos,        // 2
    Osc1Detune,         // 3
    Osc2Pitch,          // 4
    Osc2WavePos,        // 5
    Osc2Detune,         // 6
    OscMix,             // 7
    SubLevel,           // 8
    NoiseLevel,         // 9
    RingModMix,         // 10
    F1Cutoff,           // 11
    F1Resonance,        // 12
    F2Cutoff,           // 13
    F2Resonance,        // 14
    FilterBalance,      // 15
    AmpLevel,           // 16
    // --- Expanded Destinations (17..32) ---
    AmpPan,             // 17
    VoiceSatDrive,      // 18 (VoiceSaturation.h)
    UnisonDetune,       // 19 (HyperionUnisonEngine.h)
    UnisonSpread,       // 20 (HyperionUnisonEngine.h)
    UnisonCenterMix,    // 21 (HyperionUnisonEngine.h)
    AnalogDriftAmt,     // 22 (AnalogDriftEngine.h)
    GlideTime,          // 23 (PortamentoGlide.h)
    AmpDecay,           // 24
    FltEnvAmount,       // 25
    Lfo1Rate,           // 26
    Lfo2Rate,           // 27
    PartEqMidFreq,      // 28 (PartEQCharacter.h)
    PartEqMidGain,      // 29 (PartEQCharacter.h)
    PartCharIntensity,  // 30 (PartEQCharacter.h)
    FreqShifterHz,      // 31 (FrequencyShifter)
    FxDelayReverbMix,   // 32 (DelayEngine / ReverbEngines)
    Count               // 33 entries including None (32 active destinations)
};

inline juce::StringArray getModDestination32Names()
{
    return {
        "-- Off --",
        "01: Osc 1 Pitch",
        "02: Osc 1 Wave Pos",
        "03: Osc 1 Detune",
        "04: Osc 2 Pitch",
        "05: Osc 2 Wave Pos",
        "06: Osc 2 Detune",
        "07: Osc 1/2 Mix",
        "08: Sub Osc Level",
        "09: Noise Level",
        "10: Ring Mod Mix",
        "11: Filter 1 Cutoff",
        "12: Filter 1 Reso",
        "13: Filter 2 Cutoff",
        "14: Filter 2 Reso",
        "15: Filter Balance",
        "16: Amp Level",
        "17: Amp Pan",
        "18: Voice Sat Drive",
        "19: Unison Detune",
        "20: Unison Spread",
        "21: Unison Center",
        "22: Analog Drift",
        "23: Glide Time",
        "24: Amp Decay",
        "25: Filter Env Amt",
        "26: LFO 1 Rate",
        "27: LFO 2 Rate",
        "28: Part EQ Mid Freq",
        "29: Part EQ Mid Gain",
        "30: Character Amt",
        "31: Freq Shifter Hz",
        "32: Delay/Verb Mix"
    };
}

inline juce::StringArray getModSourceNames()
{
    return {
        "-- Off --",
        "LFO 1",
        "LFO 2",
        "LFO 3",
        "Filter Env",
        "Amp Env",
        "Velocity",
        "Keytrack",
        "Mod Wheel (CC1)",
        "Aftertouch",
        "Pitch Bend",
        "Expression (CC11)",
        "Soft Knob 1",
        "Soft Knob 2",
        "Soft Knob 3",
        "Voice Random"
    };
}

namespace ParamIDs {

// --- Part 3-Band EQ & Virus Character (PartEQCharacter.h) ---
inline constexpr const char* partEqEnable       = "part_eq_enable";
inline constexpr const char* partEqLowGain      = "part_eq_low_gain";
inline constexpr const char* partEqLowFreq      = "part_eq_low_freq";
inline constexpr const char* partEqMidGain      = "part_eq_mid_gain";
inline constexpr const char* partEqMidFreq      = "part_eq_mid_freq";
inline constexpr const char* partEqMidQ         = "part_eq_mid_q";
inline constexpr const char* partEqHighGain     = "part_eq_high_gain";
inline constexpr const char* partEqHighFreq     = "part_eq_high_freq";
inline constexpr const char* partCharMode       = "part_char_mode";
inline constexpr const char* partCharIntensity  = "part_char_intensity";

// --- Per-Part Frequency Shifter ---
inline constexpr const char* freqShiftEnable    = "fx_fshift_enable";
inline constexpr const char* freqShiftCoarse    = "fx_fshift_coarse";
inline constexpr const char* freqShiftFine      = "fx_fshift_fine";
inline constexpr const char* freqShiftSpread    = "fx_fshift_spread";
inline constexpr const char* freqShiftFeedback  = "fx_fshift_feedback";
inline constexpr const char* freqShiftMix       = "fx_fshift_mix";

// --- Per-Part Modulation & Time FX Rack ---
inline constexpr const char* phaserEnable       = "fx_phaser_enable";
inline constexpr const char* phaserRate         = "fx_phaser_rate";
inline constexpr const char* phaserDepth        = "fx_phaser_depth";
inline constexpr const char* phaserFeedback     = "fx_phaser_feedback";
inline constexpr const char* phaserMix          = "fx_phaser_mix";

inline constexpr const char* chorusEnable       = "fx_chorus_enable";
inline constexpr const char* chorusRate         = "fx_chorus_rate";
inline constexpr const char* chorusDepth        = "fx_chorus_depth";
inline constexpr const char* chorusDelayMs      = "fx_chorus_delay_ms";
inline constexpr const char* chorusMix          = "fx_chorus_mix";

inline constexpr const char* delayEnable        = "fx_delay_enable";
inline constexpr const char* delayTime          = "fx_delay_time";
inline constexpr const char* delayFeedback      = "fx_delay_feedback";
inline constexpr const char* delayColor         = "fx_delay_color";
inline constexpr const char* delayMix           = "fx_delay_mix";

inline constexpr const char* reverbEnable       = "fx_reverb_enable";
inline constexpr const char* reverbDecay        = "fx_reverb_decay";
inline constexpr const char* reverbDamping      = "fx_reverb_damping";
inline constexpr const char* reverbPreDelay     = "fx_reverb_predelay";
inline constexpr const char* reverbMix          = "fx_reverb_mix";

// --- 2D Mod Matrix (6 Slots x 3 Targets = 18 Routes across 32 Destinations) ---
inline constexpr int kModMatrixSlots = 6;
inline constexpr int kModTargetsPerSlot = 3;

inline juce::String modSlotSourceId(int slot)
{
    return "mod_s" + juce::String(slot + 1) + "_src";
}

inline juce::String modSlotMuteId(int slot)
{
    return "mod_s" + juce::String(slot + 1) + "_mute";
}

inline juce::String modSlotDestId(int slot, int target)
{
    return "mod_s" + juce::String(slot + 1) + "_t" + juce::String(target + 1) + "_dst";
}

inline juce::String modSlotAmtId(int slot, int target)
{
    return "mod_s" + juce::String(slot + 1) + "_t" + juce::String(target + 1) + "_amt";
}

/**
 * Helper: Call from createParameterLayout() in PluginProcessor.cpp to register
 * all Phase 3 FX, Character, Frequency Shifter, and 32-Destination Mod Matrix parameters.
 */
inline void addPhase3Parameters(juce::AudioProcessorValueTreeState::ParameterLayout& layout)
{
    using APF = juce::AudioParameterFloat;
    using APC = juce::AudioParameterChoice;
    using APB = juce::AudioParameterBool;
    using NR  = juce::NormalisableRange<float>;

    // Part 3-Band EQ & Character
    layout.add(std::make_unique<APB>(partEqEnable, "Part EQ Enable", true));
    layout.add(std::make_unique<APF>(partEqLowGain,  "EQ Low Gain",  NR(-12.0f, 12.0f, 0.1f), 0.0f));
    layout.add(std::make_unique<APF>(partEqLowFreq,  "EQ Low Freq",  NR(40.0f, 400.0f, 1.0f, 0.4f), 110.0f));
    layout.add(std::make_unique<APF>(partEqMidGain,  "EQ Mid Gain",  NR(-12.0f, 12.0f, 0.1f), 0.0f));
    layout.add(std::make_unique<APF>(partEqMidFreq,  "EQ Mid Freq",  NR(200.0f, 6000.0f, 1.0f, 0.35f), 1000.0f));
    layout.add(std::make_unique<APF>(partEqMidQ,     "EQ Mid Q",     NR(0.3f, 8.0f, 0.01f, 0.5f), 1.0f));
    layout.add(std::make_unique<APF>(partEqHighGain, "EQ High Gain", NR(-12.0f, 12.0f, 0.1f), 0.0f));
    layout.add(std::make_unique<APF>(partEqHighFreq, "EQ High Freq", NR(2000.0f, 16000.0f, 1.0f, 0.4f), 8000.0f));

    layout.add(std::make_unique<APC>(partCharMode, "Part Character Mode",
        juce::StringArray{ "Off", "Analog Boost", "Vintage 1", "Vintage 2", "Vintage 3",
                           "Pad Opener", "Lead Enhancer", "Bass Enhancer", "Stereo Widener" }, 0));
    layout.add(std::make_unique<APF>(partCharIntensity, "Part Character Intensity", NR(0.0f, 1.0f, 0.001f), 0.35f));

    // Frequency Shifter
    layout.add(std::make_unique<APB>(freqShiftEnable,   "Freq Shifter Enable", false));
    layout.add(std::make_unique<APF>(freqShiftCoarse,   "Freq Shift Coarse", NR(-1000.0f, 1000.0f, 0.1f), 0.0f));
    layout.add(std::make_unique<APF>(freqShiftFine,     "Freq Shift Fine",   NR(-25.0f, 25.0f, 0.01f), 0.0f));
    layout.add(std::make_unique<APF>(freqShiftSpread,   "Freq Shift Spread", NR(-1.0f, 1.0f, 0.001f), 0.0f));
    layout.add(std::make_unique<APF>(freqShiftFeedback, "Freq Shift Fdbk",   NR(0.0f, 0.95f, 0.001f), 0.0f));
    layout.add(std::make_unique<APF>(freqShiftMix,      "Freq Shift Mix",    NR(0.0f, 1.0f, 0.001f), 0.5f));

    // Phaser
    layout.add(std::make_unique<APB>(phaserEnable,   "Phaser Enable",   false));
    layout.add(std::make_unique<APF>(phaserRate,     "Phaser Rate",     NR(0.05f, 10.0f, 0.01f, 0.4f), 0.6f));
    layout.add(std::make_unique<APF>(phaserDepth,    "Phaser Depth",    NR(0.0f, 1.0f, 0.001f), 0.5f));
    layout.add(std::make_unique<APF>(phaserFeedback, "Phaser Feedback", NR(-0.95f, 0.95f, 0.001f), 0.3f));
    layout.add(std::make_unique<APF>(phaserMix,      "Phaser Mix",      NR(0.0f, 1.0f, 0.001f), 0.4f));

    // Chorus
    layout.add(std::make_unique<APB>(chorusEnable,  "Chorus Enable", false));
    layout.add(std::make_unique<APF>(chorusRate,    "Chorus Rate",   NR(0.05f, 8.0f, 0.01f, 0.4f), 0.45f));
    layout.add(std::make_unique<APF>(chorusDepth,   "Chorus Depth",  NR(0.0f, 1.0f, 0.001f), 0.45f));
    layout.add(std::make_unique<APF>(chorusDelayMs, "Chorus Delay",  NR(2.0f, 30.0f, 0.1f), 12.0f));
    layout.add(std::make_unique<APF>(chorusMix,     "Chorus Mix",    NR(0.0f, 1.0f, 0.001f), 0.4f));

    // Delay
    layout.add(std::make_unique<APB>(delayEnable,   "Delay Enable",   false));
    layout.add(std::make_unique<APF>(delayTime,     "Delay Time",     NR(10.0f, 2000.0f, 1.0f, 0.4f), 375.0f));
    layout.add(std::make_unique<APF>(delayFeedback, "Delay Feedback", NR(0.0f, 0.98f, 0.001f), 0.35f));
    layout.add(std::make_unique<APF>(delayColor,    "Delay Color",    NR(-1.0f, 1.0f, 0.001f), 0.0f));
    layout.add(std::make_unique<APF>(delayMix,      "Delay Mix",      NR(0.0f, 1.0f, 0.001f), 0.3f));

    // Reverb
    layout.add(std::make_unique<APB>(reverbEnable,   "Reverb Enable",    false));
    layout.add(std::make_unique<APF>(reverbDecay,    "Reverb Decay",     NR(0.2f, 15.0f, 0.01f, 0.4f), 2.6f));
    layout.add(std::make_unique<APF>(reverbDamping,  "Reverb Damping",   NR(0.0f, 1.0f, 0.001f), 0.4f));
    layout.add(std::make_unique<APF>(reverbPreDelay, "Reverb Pre-Delay", NR(0.0f, 150.0f, 0.5f), 18.0f));
    layout.add(std::make_unique<APF>(reverbMix,      "Reverb Mix",       NR(0.0f, 1.0f, 0.001f), 0.28f));

    // 2D Mod Matrix (6 Slots x 3 Targets -> 32 Destinations)
    const auto srcNames = getModSourceNames();
    const auto dstNames = getModDestination32Names();
    for (int s = 0; s < kModMatrixSlots; ++s)
    {
        layout.add(std::make_unique<APC>(modSlotSourceId(s), "Mod Slot " + juce::String(s + 1) + " Src", srcNames, 0));
        layout.add(std::make_unique<APB>(modSlotMuteId(s),   "Mod Slot " + juce::String(s + 1) + " Mute", false));
        for (int t = 0; t < kModTargetsPerSlot; ++t)
        {
            layout.add(std::make_unique<APC>(
                modSlotDestId(s, t),
                "Mod S" + juce::String(s + 1) + " T" + juce::String(t + 1) + " Dest",
                dstNames, 0));
            layout.add(std::make_unique<APF>(
                modSlotAmtId(s, t),
                "Mod S" + juce::String(s + 1) + " T" + juce::String(t + 1) + " Amt",
                NR(-1.0f, 1.0f, 0.001f), 0.0f));
        }
    }
}

} // namespace ParamIDs
} // namespace Redtails::Synth
