#pragma once
#include <JuceHeader.h>
#include <map>
#include "Phase2ParameterDefs.h"
#include "Phase3ParameterDefs.h"
#include "Phase4ParameterDefs.h"

namespace Redtails::Synth::ParamIDs {

/**
 * Convenience entry point for PluginProcessor::createParameterLayout().
 * Registers all Phase 2, Phase 3, and Phase 4 parameters in one call.
 */
inline void addAllPhasedParameters(juce::AudioProcessorValueTreeState::ParameterLayout& layout)
{
    addPhase2Parameters(layout);
    addPhase3Parameters(layout);
    addPhase4Parameters(layout);
}

/**
 * Returns deterministic, sonically neutral fallback defaults for every Phase 2-4
 * parameter so legacy v1 (v0.7.0) and v2 (.h16p / .h16m) presets sound identical
 * after migrating to Schema v3.
 */
inline const std::map<juce::String, float>& getNeutralLegacyDefaultsV3()
{
    static const std::map<juce::String, float> kDefaults = {
        // Phase 2: Sub / Noise / RingMod
        { subLevel,           0.0f },
        { subShape,           0.0f },
        { noiseLevel,         0.0f },
        { noiseColor,         0.0f },
        { ringModMix,         0.0f },

        // Phase 2: Unison (1 voice = bypassed)
        { unisonVoices,       1.0f },
        { unisonDetune,       0.0f },
        { unisonSpread,       0.0f },
        { unisonCenterMix,    1.0f },

        // Phase 2: Dual Filter Router & Per-Voice Saturation (Off)
        { filterRouting,      0.0f },
        { filterBalance,      0.0f },
        { filterLink,         0.0f },
        { f2CutoffOffset,     0.0f },
        { satCurve,           0.0f }, // Off
        { satDrive,           0.0f },
        { satRouting,         1.0f }, // Between F1-F2
        { satAutoGain,        1.0f },

        // Phase 2: Glide & Analog Drift (Off / 0.0)
        { glideMode,          0.0f },
        { glideTimeMs,        0.0f },
        { analogDriftAmt,     0.0f },
        { analogDriftRate,    0.45f },
        { analogDriftVar,     0.0f },

        // Phase 1/2: Master Glue (Off for legacy sonic parity)
        { masterGlueEnable,   0.0f },
        { masterGlueThresh,  -10.0f },
        { masterGlueRatio,    3.0f },
        { masterGlueMix,      0.0f },

        // Phase 3: Part 3-Band EQ (Flat) & Character (Off)
        { partEqEnable,       0.0f },
        { partEqLowGain,      0.0f },
        { partEqLowFreq,      110.0f },
        { partEqMidGain,      0.0f },
        { partEqMidFreq,      1000.0f },
        { partEqMidQ,         1.0f },
        { partEqHighGain,     0.0f },
        { partEqHighFreq,     8000.0f },
        { partCharMode,       0.0f }, // Off
        { partCharIntensity,  0.0f },

        // Phase 3: Frequency Shifter & FX (Bypassed)
        { freqShiftEnable,    0.0f },
        { freqShiftCoarse,    0.0f },
        { freqShiftFine,      0.0f },
        { freqShiftSpread,    0.0f },
        { freqShiftFeedback,  0.0f },
        { freqShiftMix,       0.0f },
        { phaserEnable,       0.0f },
        { chorusEnable,       0.0f },
        { delayEnable,        0.0f },
        { reverbEnable,       0.0f },

        // Phase 4: Virus TI2 Parity (All neutral/off)
        { osc3Mode,           0.0f }, // Off
        { osc3Semi,           0.0f },
        { osc3Detune,         0.0f },
        { osc3Level,          0.0f },
        { oscBalance,         0.0f },
        { oscFmMode,          0.0f },
        { oscFmAmount,        0.0f },
        { oscPhaseInit,       0.0f },
        { oscPunch,           0.0f },
        { wtInterpolation,    1.0f },
        { wtFormantShift,     0.0f },
        { hypersawEnable,     0.0f },
        { hypersawDensity,    1.0f },
        { hypersawDetune,     0.0f },
        { hypersawSubMix,     0.0f },
        { hypersawSync,       0.0f },
        { ampSustainSlope,    0.0f }, // Flat sustain
        { fltSustainSlope,    0.0f }, // Flat sustain
        { lfo1Mode,           0.0f },
        { lfo1Contour,        0.0f },
        { lfo1Sync,           0.0f },
        { lfo1Keyfollow,      0.0f },
        { lfo2Mode,           0.0f },
        { lfo2Contour,        0.0f },
        { lfo2Sync,           0.0f },
        { lfo2Keyfollow,      0.0f },
        { fltKeyBaseNote,     60.0f }, // C3
        { fltCascadeMode,     0.0f },  // Off
        { fltCascadeOverload, 0.0f },
        { satLoFiMode,        0.0f },  // Off
        { satLoFiAmount,      0.0f },
        { delayTapeMode,      0.0f },  // Classic
        { delayFeedback200,   0.35f },
        { knobQuantizeMode,   0.0f }   // Off
    };

    return kDefaults;
}

} // namespace Redtails::Synth::ParamIDs
