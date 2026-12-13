#pragma once
#include <JuceHeader.h>

namespace Redtails::Synth::ParamIDs {

// --- Oscillators & Wavetable ---
inline constexpr const char* osc1WavePos       = "osc1_wt_pos";
inline constexpr const char* osc1Semi          = "osc1_semi";
inline constexpr const char* osc1Detune        = "osc1_detune";
inline constexpr const char* osc2WavePos       = "osc2_wt_pos";
inline constexpr const char* osc2Semi          = "osc2_semi";
inline constexpr const char* osc2Detune        = "osc2_detune";
inline constexpr const char* oscMix            = "osc_mix";

// --- Sub / Noise / Ring Mod (SubNoiseRingMod.h) ---
inline constexpr const char* subLevel          = "sub_level";
inline constexpr const char* subShape          = "sub_shape";          // 0=Square, 1=Triangle
inline constexpr const char* noiseLevel        = "noise_level";
inline constexpr const char* noiseColor        = "noise_color";
inline constexpr const char* ringModMix        = "ring_mod_mix";

// --- Hyperion Unison Engine (HyperionUnisonEngine.h) ---
inline constexpr const char* unisonVoices      = "unison_voices";      // 1..7
inline constexpr const char* unisonDetune      = "unison_detune";
inline constexpr const char* unisonSpread      = "unison_spread";
inline constexpr const char* unisonCenterMix   = "unison_center_mix";

// --- Dual Filter Router & ZDF Filters (DualFilterRouter.h / ZDFFilter.h) ---
inline constexpr const char* filterRouting     = "filter_routing";     // Serial4, Serial6, Parallel, Split
inline constexpr const char* filterBalance     = "filter_balance";
inline constexpr const char* filterLink        = "filter_cutoff_link";
inline constexpr const char* f1Type            = "f1_type";
inline constexpr const char* f1Cutoff          = "f1_cutoff";
inline constexpr const char* f1Reso            = "f1_reso";
inline constexpr const char* f1EnvAmt          = "f1_env_amt";
inline constexpr const char* f1Keytrack        = "f1_keytrack";
inline constexpr const char* f2Type            = "f2_type";
inline constexpr const char* f2Cutoff          = "f2_cutoff";
inline constexpr const char* f2CutoffOffset    = "f2_cutoff_offset";
inline constexpr const char* f2Reso            = "f2_reso";
inline constexpr const char* f2EnvAmt          = "f2_env_amt";

// --- Per-Voice Saturation (VoiceSaturation.h) ---
inline constexpr const char* satCurve          = "voice_sat_curve";    // Off, SoftClip, HardClip, Tube, Fold, Rectify
inline constexpr const char* satDrive          = "voice_sat_drive";
inline constexpr const char* satRouting        = "voice_sat_routing";  // Pre-F1, Between F1-F2, Post-F2
inline constexpr const char* satAutoGain       = "voice_sat_autogain";

// --- Envelopes & LFOs ---
inline constexpr const char* ampAttack         = "amp_attack";
inline constexpr const char* ampDecay          = "amp_decay";
inline constexpr const char* ampSustain        = "amp_sustain";
inline constexpr const char* ampRelease        = "amp_release";
inline constexpr const char* fltAttack         = "flt_attack";
inline constexpr const char* fltDecay          = "flt_decay";
inline constexpr const char* fltSustain        = "flt_sustain";
inline constexpr const char* fltRelease        = "flt_release";
inline constexpr const char* lfo1Rate          = "lfo1_rate";
inline constexpr const char* lfo1Depth         = "lfo1_depth";
inline constexpr const char* lfo2Rate          = "lfo2_rate";
inline constexpr const char* lfo2Depth         = "lfo2_depth";

// --- Playability: PortamentoGlide.h & AnalogDriftEngine.h ---
inline constexpr const char* glideMode         = "glide_mode";         // Off, ConstTime, ConstRate, Legato
inline constexpr const char* glideTimeMs       = "glide_time_ms";
inline constexpr const char* analogDriftAmt    = "analog_drift_amt";
inline constexpr const char* analogDriftRate   = "analog_drift_rate";
inline constexpr const char* analogDriftVar    = "analog_drift_var";

// --- Master Glue Bus (MasterDynamicsStage.h) ---
inline constexpr const char* masterGlueEnable  = "master_glue_enable";
inline constexpr const char* masterGlueThresh  = "master_glue_thresh";
inline constexpr const char* masterGlueRatio   = "master_glue_ratio";
inline constexpr const char* masterGlueMix     = "master_glue_mix";

/**
 * Helper: Call from createParameterLayout() in PluginProcessor.cpp to register
 * any missing Phase 1 & Phase 2 parameters safely.
 */
inline void addPhase2Parameters(juce::AudioProcessorValueTreeState::ParameterLayout& layout)
{
    using APF = juce::AudioParameterFloat;
    using APC = juce::AudioParameterChoice;
    using APB = juce::AudioParameterBool;
    using API = juce::AudioParameterInt;
    using NR  = juce::NormalisableRange<float>;

    // Sub / Noise / Ring Mod
    layout.add(std::make_unique<APF>(subLevel,   "Sub Level",   NR(0.0f, 1.0f, 0.001f), 0.0f));
    layout.add(std::make_unique<APC>(subShape,   "Sub Shape",   juce::StringArray{ "Square", "Triangle" }, 0));
    layout.add(std::make_unique<APF>(noiseLevel, "Noise Level", NR(0.0f, 1.0f, 0.001f), 0.0f));
    layout.add(std::make_unique<APF>(noiseColor, "Noise Color", NR(-1.0f, 1.0f, 0.001f), 0.0f));
    layout.add(std::make_unique<APF>(ringModMix, "Ring Mod",    NR(0.0f, 1.0f, 0.001f), 0.0f));

    // Hyperion Unison Engine
    layout.add(std::make_unique<API>(unisonVoices,    "Unison Voices", 1, 7, 1));
    layout.add(std::make_unique<APF>(unisonDetune,    "Unison Detune", NR(0.0f, 1.0f, 0.001f), 0.25f));
    layout.add(std::make_unique<APF>(unisonSpread,    "Unison Spread", NR(0.0f, 1.0f, 0.001f), 0.65f));
    layout.add(std::make_unique<APF>(unisonCenterMix, "Unison Center", NR(0.0f, 1.0f, 0.001f), 0.5f));

    // Dual Filter Router
    layout.add(std::make_unique<APC>(filterRouting, "Filter Routing",
        juce::StringArray{ "Serial 4", "Serial 6", "Parallel", "Split" }, 0));
    layout.add(std::make_unique<APF>(filterBalance, "Filter Balance", NR(-1.0f, 1.0f, 0.001f), 0.0f));
    layout.add(std::make_unique<APB>(filterLink,    "Filter Link",    false));
    layout.add(std::make_unique<APF>(f2CutoffOffset,"F2 Offset",      NR(-60.0f, 60.0f, 0.1f), 0.0f));

    // Per-Voice Saturation
    layout.add(std::make_unique<APC>(satCurve, "Saturation Curve",
        juce::StringArray{ "Off", "SoftClip", "HardClip", "Tube", "Wavefold", "Rectify" }, 0));
    layout.add(std::make_unique<APF>(satDrive, "Saturation Drive", NR(0.0f, 1.0f, 0.001f), 0.2f));
    layout.add(std::make_unique<APC>(satRouting, "Saturation Routing",
        juce::StringArray{ "Pre-Filter 1", "Between F1-F2", "Post-Filter 2" }, 1));
    layout.add(std::make_unique<APB>(satAutoGain, "Saturation Auto-Gain", true));

    // Portamento Glide & Analog Drift
    layout.add(std::make_unique<APC>(glideMode, "Glide Mode",
        juce::StringArray{ "Off", "Const Time", "Const Rate", "Legato Only" }, 0));
    layout.add(std::make_unique<APF>(glideTimeMs, "Glide Time", NR(0.0f, 2000.0f, 1.0f, 0.35f), 60.0f));
    layout.add(std::make_unique<APF>(analogDriftAmt,  "Analog Drift",      NR(0.0f, 1.0f, 0.001f), 0.12f));
    layout.add(std::make_unique<APF>(analogDriftRate, "Analog Drift Rate", NR(0.05f, 4.0f, 0.01f), 0.45f));
    layout.add(std::make_unique<APF>(analogDriftVar,  "Voice Variance",    NR(0.0f, 1.0f, 0.001f), 0.35f));

    // Master Glue Bus
    layout.add(std::make_unique<APB>(masterGlueEnable, "Master Glue Enable", true));
    layout.add(std::make_unique<APF>(masterGlueThresh, "Master Glue Thresh", NR(-30.0f, 0.0f, 0.1f), -10.0f));
    layout.add(std::make_unique<APF>(masterGlueRatio,  "Master Glue Ratio",  NR(1.5f, 10.0f, 0.1f), 3.0f));
    layout.add(std::make_unique<APF>(masterGlueMix,    "Master Glue Mix",    NR(0.0f, 1.0f, 0.001f), 1.0f));
}

} // namespace Redtails::Synth::ParamIDs
