#pragma once
#include <JuceHeader.h>

namespace Redtails::Synth::ParamIDs {

// --- Oscillator 3 & TI2 Oscillator Parity ---
inline constexpr const char* osc3Mode            = "osc3_mode";            // Off, Slave, Saw, Pulse, Tri, Sine
inline constexpr const char* osc3Semi            = "osc3_semi";
inline constexpr const char* osc3Detune          = "osc3_detune";
inline constexpr const char* osc3Level           = "osc3_level";

inline constexpr const char* oscBalance          = "osc_balance";          // -1.0 (Osc1) .. +1.0 (Osc2)
inline constexpr const char* oscFmMode           = "osc_fm_mode";          // Pos-Tri, Wave, Noise, In L/R
inline constexpr const char* oscFmAmount         = "osc_fm_amount";
inline constexpr const char* oscPhaseInit        = "osc_phase_init";       // Free vs Locked phase reset
inline constexpr const char* oscPunch            = "osc_punch";            // Note-on transient boost
inline constexpr const char* wtInterpolation     = "wt_interpolation";     // Smooth vs Stepped morph
inline constexpr const char* wtFormantShift      = "wt_formant_shift";     // Formant Shift (-1..+1)

// --- HyperSaw Parity ---
inline constexpr const char* hypersawEnable      = "hypersaw_enable";
inline constexpr const char* hypersawDensity     = "hypersaw_density";     // 1..9 saws
inline constexpr const char* hypersawDetune      = "hypersaw_detune";
inline constexpr const char* hypersawSubMix      = "hypersaw_sub_mix";
inline constexpr const char* hypersawSync        = "hypersaw_sync";

// --- 5-Stage ADSTR Envelopes & Extended LFOs ---
inline constexpr const char* ampSustainSlope     = "amp_sustain_slope";    // -1 (fall) .. 0 (flat) .. +1 (rise)
inline constexpr const char* fltSustainSlope     = "flt_sustain_slope";
inline constexpr const char* lfo1Mode            = "lfo1_mode";            // Poly, Mono, Env (One-Shot)
inline constexpr const char* lfo1Contour         = "lfo1_contour";         // Waveshaping contour
inline constexpr const char* lfo1Sync            = "lfo1_sync";            // Free vs Clock Sync
inline constexpr const char* lfo1Keyfollow       = "lfo1_keyfollow";
inline constexpr const char* lfo2Mode            = "lfo2_mode";
inline constexpr const char* lfo2Contour         = "lfo2_contour";
inline constexpr const char* lfo2Sync            = "lfo2_sync";
inline constexpr const char* lfo2Keyfollow       = "lfo2_keyfollow";

// --- Analog Cascade Filter & Digital Lo-Fi Saturation ---
inline constexpr const char* fltKeyBaseNote      = "flt_key_base_note";    // MIDI note 0..127 (default 60 = C3)
inline constexpr const char* fltCascadeMode      = "flt_cascade_mode";     // Off, 1-Pole, 2-Pole, 3-Pole, 4-Pole
inline constexpr const char* fltCascadeOverload  = "flt_cascade_overload"; // Circuit overload drive
inline constexpr const char* satLoFiMode         = "sat_lofi_mode";        // Off, BitRed, RateRed, Rectifier, Shaper, LP, HP
inline constexpr const char* satLoFiAmount       = "sat_lofi_amount";

// --- Tape Delay & Knob Quantize ---
inline constexpr const char* delayTapeMode       = "fx_delay_tape_mode";   // Classic, Tape Clocked, Tape Free, Tape Doppler
inline constexpr const char* delayFeedback200    = "fx_delay_fdbk_200";    // 0.0 .. 2.0 (200% self-oscillation)
inline constexpr const char* knobQuantizeMode    = "knob_quantize_mode";   // Off, 1/4, 1/8, 1/16, 1/32

/**
 * Helper: Call from createParameterLayout() in PluginProcessor.cpp to register
 * all Phase 4 Access Virus TI2 parity parameters.
 */
inline void addPhase4Parameters(juce::AudioProcessorValueTreeState::ParameterLayout& layout)
{
    using APF = juce::AudioParameterFloat;
    using APC = juce::AudioParameterChoice;
    using APB = juce::AudioParameterBool;
    using API = juce::AudioParameterInt;
    using NR  = juce::NormalisableRange<float>;

    // Osc 3 & TI2 Osc Parity
    layout.add(std::make_unique<APC>(osc3Mode, "Osc 3 Mode",
        juce::StringArray{ "Off", "Slave", "Saw", "Pulse", "Triangle", "Sine" }, 0));
    layout.add(std::make_unique<API>(osc3Semi,       "Osc 3 Semi",       -24, 24, 0));
    layout.add(std::make_unique<APF>(osc3Detune,     "Osc 3 Detune",     NR(-50.0f, 50.0f, 0.1f), 0.0f));
    layout.add(std::make_unique<APF>(osc3Level,      "Osc 3 Level",      NR(0.0f, 1.0f, 0.001f), 0.0f));

    layout.add(std::make_unique<APF>(oscBalance,     "Osc 1/2 Balance",  NR(-1.0f, 1.0f, 0.001f), 0.0f));
    layout.add(std::make_unique<APC>(oscFmMode,      "FM Mode",
        juce::StringArray{ "Pos-Tri", "Wave", "Noise", "In L/R" }, 0));
    layout.add(std::make_unique<APF>(oscFmAmount,    "FM Amount",        NR(0.0f, 1.0f, 0.001f), 0.0f));
    layout.add(std::make_unique<APF>(oscPhaseInit,   "Phase Init",       NR(0.0f, 1.0f, 0.001f), 0.0f));
    layout.add(std::make_unique<APF>(oscPunch,       "Osc Punch",        NR(0.0f, 1.0f, 0.001f), 0.0f));
    layout.add(std::make_unique<APF>(wtInterpolation,"WT Interp",        NR(0.0f, 1.0f, 0.001f), 1.0f));
    layout.add(std::make_unique<APF>(wtFormantShift, "Formant Shift",    NR(-1.0f, 1.0f, 0.001f), 0.0f));

    // HyperSaw
    layout.add(std::make_unique<APB>(hypersawEnable,  "HyperSaw Enable",  false));
    layout.add(std::make_unique<API>(hypersawDensity, "HyperSaw Density", 1, 9, 5));
    layout.add(std::make_unique<APF>(hypersawDetune,  "HyperSaw Detune",  NR(0.0f, 1.0f, 0.001f), 0.35f));
    layout.add(std::make_unique<APF>(hypersawSubMix,  "HyperSaw Sub Mix", NR(0.0f, 1.0f, 0.001f), 0.0f));
    layout.add(std::make_unique<APF>(hypersawSync,    "HyperSaw Sync",    NR(0.0f, 1.0f, 0.001f), 0.0f));

    // ADSTR & LFO Modes
    layout.add(std::make_unique<APF>(ampSustainSlope, "Amp Sustain Slope", NR(-1.0f, 1.0f, 0.001f), 0.0f));
    layout.add(std::make_unique<APF>(fltSustainSlope, "Flt Sustain Slope", NR(-1.0f, 1.0f, 0.001f), 0.0f));

    const juce::StringArray lfoModes { "Poly", "Mono", "Env (One-Shot)" };
    layout.add(std::make_unique<APC>(lfo1Mode,      "LFO 1 Mode",      lfoModes, 0));
    layout.add(std::make_unique<APF>(lfo1Contour,   "LFO 1 Contour",   NR(-1.0f, 1.0f, 0.001f), 0.0f));
    layout.add(std::make_unique<APB>(lfo1Sync,      "LFO 1 Sync",      false));
    layout.add(std::make_unique<APF>(lfo1Keyfollow, "LFO 1 Keyfollow", NR(0.0f, 1.0f, 0.001f), 0.0f));

    layout.add(std::make_unique<APC>(lfo2Mode,      "LFO 2 Mode",      lfoModes, 0));
    layout.add(std::make_unique<APF>(lfo2Contour,   "LFO 2 Contour",   NR(-1.0f, 1.0f, 0.001f), 0.0f));
    layout.add(std::make_unique<APB>(lfo2Sync,      "LFO 2 Sync",      false));
    layout.add(std::make_unique<APF>(lfo2Keyfollow, "LFO 2 Keyfollow", NR(0.0f, 1.0f, 0.001f), 0.0f));

    // Analog Cascade & Lo-Fi Saturation
    layout.add(std::make_unique<API>(fltKeyBaseNote, "Filter Key Base", 0, 127, 60));
    layout.add(std::make_unique<APC>(fltCascadeMode, "Analog Cascade",
        juce::StringArray{ "Off", "1-Pole", "2-Pole", "3-Pole", "4-Pole" }, 0));
    layout.add(std::make_unique<APF>(fltCascadeOverload, "Cascade Overload", NR(0.0f, 1.0f, 0.001f), 0.0f));

    layout.add(std::make_unique<APC>(satLoFiMode, "Lo-Fi Sat Mode",
        juce::StringArray{ "Off", "Bit Reducer", "Rate Reducer", "Rectifier", "WaveShaper", "LP Sat", "HP Sat" }, 0));
    layout.add(std::make_unique<APF>(satLoFiAmount, "Lo-Fi Sat Amount", NR(0.0f, 1.0f, 0.001f), 0.0f));

    // Tape Delay & Knob Quantize
    layout.add(std::make_unique<APC>(delayTapeMode, "Delay Mode",
        juce::StringArray{ "Classic", "Tape Clocked", "Tape Free", "Tape Doppler" }, 0));
    layout.add(std::make_unique<APF>(delayFeedback200, "Tape Feedback", NR(0.0f, 2.0f, 0.001f), 0.35f));
    layout.add(std::make_unique<APC>(knobQuantizeMode, "Knob Quantize",
        juce::StringArray{ "Off", "1/4", "1/8", "1/16", "1/32" }, 0));
}

} // namespace Redtails::Synth::ParamIDs
