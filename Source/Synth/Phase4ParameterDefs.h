#pragma once
#include <JuceHeader.h>

namespace Redtails::Synth::ParamIDs {

// --- Oscillator 3 & TI2 Oscillator Parity ---
inline constexpr const char* osc3Mode            = "osc3_mode";            // Off, Slave, Saw, Pulse, Tri, Sine
inline constexpr const char* osc3Semi            = "osc3Semi";           // Canonical core ID
inline constexpr const char* osc3Detune          = "osc3Fine";           // Canonical core ID
inline constexpr const char* osc3Level           = "osc3Mix";            // Canonical core ID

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
inline constexpr const char* lfo1Sync            = "lfo1Sync";             // Canonical core ID
inline constexpr const char* lfo1Keyfollow       = "lfo1_keyfollow";
inline constexpr const char* lfo2Mode            = "lfo2_mode";
inline constexpr const char* lfo2Contour         = "lfo2_contour";
inline constexpr const char* lfo2Sync            = "lfo2Sync";             // Canonical core ID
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
// --- Virus TI2 Full Import Parity (Portamento, Sync, Pitch, 3-Band EQ, Character, Env4, Arp, Soft Knobs, FX) ---
inline constexpr const char* portamentoTime      = "portamentoTime";
inline constexpr const char* monoMode            = "monoMode";
inline constexpr const char* oscSync             = "oscSync";
inline constexpr const char* osc1Semi            = "osc1Semi";
inline constexpr const char* osc1Fine            = "osc1Fine";
inline constexpr const char* pitchBendUp         = "pitchBendUp";
inline constexpr const char* pitchBendDown       = "pitchBendDown";

inline constexpr const char* eqLowGain           = "eqLowGain";
inline constexpr const char* eqLowFreq           = "eqLowFreq";
inline constexpr const char* eqMidGain           = "eqMidGain";
inline constexpr const char* eqMidFreq           = "eqMidFreq";
inline constexpr const char* eqMidQ              = "eqMidQ";
inline constexpr const char* eqHighGain          = "eqHighGain";
inline constexpr const char* eqHighFreq          = "eqHighFreq";

inline constexpr const char* analogBoost         = "analogBoost";
inline constexpr const char* analogBoostTune     = "analogBoostTune";
inline constexpr const char* characterMode       = "characterMode";

inline constexpr const char* env4A               = "env4A";
inline constexpr const char* env4D               = "env4D";
inline constexpr const char* env4S               = "env4S";
inline constexpr const char* env4R               = "env4R";

inline constexpr const char* arpMode             = "arpMode";
inline constexpr const char* arpModeExtended     = "arpModeExtended";
inline constexpr const char* arpRate             = "arpRate";
inline constexpr const char* arpOctaves          = "arpOctaves";
inline constexpr const char* arpSwing            = "arpSwing";
inline constexpr const char* arpNoteLength       = "arpNoteLength";
inline constexpr const char* arpHold             = "arpHold";

inline constexpr const char* softKnob1Func       = "softKnob1Func";
inline constexpr const char* softKnob2Func       = "softKnob2Func";
inline constexpr const char* softKnob3Func       = "softKnob3Func";

inline constexpr const char* distortionType      = "distortionType";
inline constexpr const char* distortionIntensity = "distortionIntensity";
inline constexpr const char* reverbType          = "reverbType";
inline constexpr const char* delayClockDiv       = "delayClockDiv";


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
        juce::StringArray{ "Off", "Slave", "Saw", "Pulse", "Triangle", "Sine", "Wavetable" }, 0));
    // osc3Semi, osc3Fine (osc3Detune), and osc3Mix (osc3Level) are registered in core layout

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
    // lfo1Sync is registered in core layout
    layout.add(std::make_unique<APF>(lfo1Keyfollow, "LFO 1 Keyfollow", NR(0.0f, 1.0f, 0.001f), 0.0f));

    layout.add(std::make_unique<APC>(lfo2Mode,      "LFO 2 Mode",      lfoModes, 0));
    layout.add(std::make_unique<APF>(lfo2Contour,   "LFO 2 Contour",   NR(-1.0f, 1.0f, 0.001f), 0.0f));
    // lfo2Sync is registered in core layout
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
    // Virus TI2 Full Import Parity: Portamento, Key Mode, Sync, Pitch Bend, Osc1 Tuning
    layout.add(std::make_unique<APF>(portamentoTime, "Portamento Time", NR(0.0f, 1.0f, 0.001f), 0.0f));
    layout.add(std::make_unique<APC>(monoMode, "Key Mode",
        juce::StringArray{ "Poly", "Mono 1", "Mono 2", "Mono 3", "Mono 4" }, 0));
    layout.add(std::make_unique<APB>(oscSync, "Osc Sync", false));
    layout.add(std::make_unique<APF>(osc1Semi, "Osc 1 Semitones", NR(-48.0f, 48.0f, 1.0f), 0.0f));
    layout.add(std::make_unique<APF>(osc1Fine, "Osc 1 Fine", NR(-100.0f, 100.0f, 1.0f), 0.0f));
    layout.add(std::make_unique<API>(pitchBendUp, "Pitch Bend Up", 0, 24, 2));
    layout.add(std::make_unique<API>(pitchBendDown, "Pitch Bend Down", 0, 24, 2));

    // Virus TI2 3-Band EQ
    layout.add(std::make_unique<APF>(eqLowGain,  "EQ Low Gain",  NR(-16.0f, 16.0f, 0.1f), 0.0f));
    layout.add(std::make_unique<APF>(eqLowFreq,  "EQ Low Freq",  NR(0.0f, 1.0f, 0.001f), 0.25f));
    layout.add(std::make_unique<APF>(eqMidGain,  "EQ Mid Gain",  NR(-16.0f, 16.0f, 0.1f), 0.0f));
    layout.add(std::make_unique<APF>(eqMidFreq,  "EQ Mid Freq",  NR(0.0f, 1.0f, 0.001f), 0.50f));
    layout.add(std::make_unique<APF>(eqMidQ,     "EQ Mid Q",     NR(0.0f, 1.0f, 0.001f), 0.40f));
    layout.add(std::make_unique<APF>(eqHighGain, "EQ High Gain", NR(-16.0f, 16.0f, 0.1f), 0.0f));
    layout.add(std::make_unique<APF>(eqHighFreq, "EQ High Freq", NR(0.0f, 1.0f, 0.001f), 0.75f));

    // Character & Analog Boost
    layout.add(std::make_unique<APF>(analogBoost,     "Analog Boost",      NR(0.0f, 1.0f, 0.001f), 0.0f));
    layout.add(std::make_unique<APF>(analogBoostTune, "Analog Boost Tune", NR(0.0f, 1.0f, 0.001f), 0.35f));
    layout.add(std::make_unique<APC>(characterMode, "Character Mode",
        juce::StringArray{ "Off", "Analog Boost", "Vintage", "Air" }, 0));

    // Envelope 4 (Virus TI2)
    auto tiEnvRange = NR(0.0005f, 20.0f, 0.0005f, 0.26f);
    layout.add(std::make_unique<APF>(env4A, "Env 4 Attack",  tiEnvRange, 0.010f));
    layout.add(std::make_unique<APF>(env4D, "Env 4 Decay",   tiEnvRange, 0.400f));
    layout.add(std::make_unique<APF>(env4S, "Env 4 Sustain", NR(0.0f, 1.0f, 0.001f), 0.50f));
    layout.add(std::make_unique<APF>(env4R, "Env 4 Release", tiEnvRange, 0.400f));

    // Arpeggiator (Patch-level APVTS mirror)
    layout.add(std::make_unique<APC>(arpMode, "Arp Mode",
        juce::StringArray{ "Off", "Up", "Down", "Up & Down", "Random", "Chord", "As Played" }, 0));
    layout.add(std::make_unique<APC>(arpModeExtended, "Arp Mode Extension",
        juce::StringArray{ "Classic", "Down & Up", "Converge", "Diverge" }, 0));
    layout.add(std::make_unique<APC>(arpRate, "Arp Rate",
        juce::StringArray{ "1/1", "1/2", "1/4", "1/8", "1/16", "1/32", "1/8T", "1/16T" }, 4));
    layout.add(std::make_unique<API>(arpOctaves, "Arp Octaves", 1, 4, 1));
    layout.add(std::make_unique<APF>(arpSwing, "Arp Swing", NR(0.0f, 1.0f, 0.001f), 0.0f));
    layout.add(std::make_unique<APF>(arpNoteLength, "Arp Note Length", NR(0.0f, 1.0f, 0.001f), 0.50f));
    layout.add(std::make_unique<APB>(arpHold, "Arp Hold", false));

    // Soft Knobs 1-3 Function Assignments
    layout.add(std::make_unique<API>(softKnob1Func, "Soft Knob 1 Func", 0, 127, 0));
    layout.add(std::make_unique<API>(softKnob2Func, "Soft Knob 2 Func", 0, 127, 0));
    layout.add(std::make_unique<API>(softKnob3Func, "Soft Knob 3 Func", 0, 127, 0));

    // FX Extras (Distortion, Reverb Type, Delay Clock)
    layout.add(std::make_unique<APC>(distortionType, "Distortion Type",
        juce::StringArray{ "Off", "Light", "Soft", "Middle", "Hard", "Digital", "Shaper", "Rectifier", "BitReducer", "RateReducer" }, 0));
    layout.add(std::make_unique<APF>(distortionIntensity, "Distortion Intensity", NR(0.0f, 1.0f, 0.001f), 0.0f));
    layout.add(std::make_unique<APC>(reverbType, "Reverb Type",
        juce::StringArray{ "Ambience", "Small Room", "Large Room", "Hall" }, 2));
    layout.add(std::make_unique<APC>(delayClockDiv, "Delay Clock",
        juce::StringArray{ "Off", "1/16", "1/8", "1/4", "1/2", "3/16", "3/8", "1/8T", "1/4T" }, 0));

}

} // namespace Redtails::Synth::ParamIDs
