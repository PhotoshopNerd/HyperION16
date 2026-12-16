#pragma once
#include <JuceHeader.h>
#include <vector>
#include <map>

namespace Redtails::Synth {

// HyperION16 Mega Bank Part 4: 28 TR-808 + 28 TR-909 Individual Drum Patches (56 Presets, Indices 770-825)
inline void appendFactoryPresetsPart4_808_909_Drums(std::vector<FactoryPreset>& presets)
{
    presets.reserve(presets.size() + 56);

    // 770: 808 Kick Pure Sub
    presets.push_back({
        "808 Kick Pure Sub", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.0f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.0f }, { "osc3Mix", 0.0f },
            { "subMix", 0.72f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.78f },
            { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 210.0f }, { "filter1Res", 0.22f },
            { "filter1EnvAmt", 0.35f }, { "filter1Drive", 0.24f }, { "characterMode", 1.0f }, { "analogBoost", 0.58f },
            { "eqLowGain", 4.0f }, { "distortionType", 0.0f }, { "distortionIntensity", 0.0f }, { "env1A", 0.0005f },
            { "env1D", 0.75f }, { "env1S", 0.0f }, { "env1R", 0.24f }, { "env2A", 0.0005f },
            { "env2D", 0.026f }, { "env2S", 0.0f }, { "env2R", 0.015f }, { "xmodEnv2Pitch", 0.74f },
            { "mod1Src", 2.0f }, { "mod1Dst", 1.0f }, { "mod1Amt", 0.82f }, { "mod2Src", 11.0f },
            { "mod2Dst", 11.0f }, { "mod2Amt", 0.45f }, { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f },
            { "softKnob3Func", 42.0f }, { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.0f }
        }
    });

    // 771: 808 Kick Long Boom
    presets.push_back({
        "808 Kick Long Boom", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.0f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.0f }, { "osc3Mix", 0.0f },
            { "subMix", 0.72f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.78f },
            { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 220.0f }, { "filter1Res", 0.22f },
            { "filter1EnvAmt", 0.35f }, { "filter1Drive", 0.3f }, { "characterMode", 1.0f }, { "analogBoost", 0.66f },
            { "eqLowGain", 5.0f }, { "distortionType", 0.0f }, { "distortionIntensity", 0.0f }, { "env1A", 0.0005f },
            { "env1D", 1.45f }, { "env1S", 0.0f }, { "env1R", 0.28f }, { "env2A", 0.0005f },
            { "env2D", 0.03f }, { "env2S", 0.0f }, { "env2R", 0.015f }, { "xmodEnv2Pitch", 0.76f },
            { "mod1Src", 2.0f }, { "mod1Dst", 1.0f }, { "mod1Amt", 0.84f }, { "mod2Src", 11.0f },
            { "mod2Dst", 11.0f }, { "mod2Amt", 0.45f }, { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f },
            { "softKnob3Func", 42.0f }, { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.0f }
        }
    });

    // 772: 808 Kick Tight Punch
    presets.push_back({
        "808 Kick Tight Punch", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.0f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.0f }, { "osc3Mix", 0.0f },
            { "subMix", 0.72f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.78f },
            { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 260.0f }, { "filter1Res", 0.22f },
            { "filter1EnvAmt", 0.35f }, { "filter1Drive", 0.34f }, { "characterMode", 1.0f }, { "analogBoost", 0.54f },
            { "eqLowGain", 3.8f }, { "distortionType", 0.0f }, { "distortionIntensity", 0.0f }, { "env1A", 0.0005f },
            { "env1D", 0.36f }, { "env1S", 0.0f }, { "env1R", 0.1152f }, { "env2A", 0.0005f },
            { "env2D", 0.02f }, { "env2S", 0.0f }, { "env2R", 0.015f }, { "xmodEnv2Pitch", 0.8f },
            { "mod1Src", 2.0f }, { "mod1Dst", 1.0f }, { "mod1Amt", 0.88f }, { "mod2Src", 11.0f },
            { "mod2Dst", 11.0f }, { "mod2Amt", 0.45f }, { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f },
            { "softKnob3Func", 42.0f }, { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.0f }
        }
    });

    // 773: 808 Kick Saturated Tape
    presets.push_back({
        "808 Kick Saturated Tape", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.0f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.0f }, { "osc3Mix", 0.0f },
            { "subMix", 0.72f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.78f },
            { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 290.0f }, { "filter1Res", 0.22f },
            { "filter1EnvAmt", 0.35f }, { "filter1Drive", 0.54f }, { "characterMode", 1.0f }, { "analogBoost", 0.68f },
            { "eqLowGain", 4.5f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.36f }, { "env1A", 0.0005f },
            { "env1D", 0.88f }, { "env1S", 0.0f }, { "env1R", 0.28f }, { "env2A", 0.0005f },
            { "env2D", 0.027f }, { "env2S", 0.0f }, { "env2R", 0.015f }, { "xmodEnv2Pitch", 0.75f },
            { "mod1Src", 2.0f }, { "mod1Dst", 1.0f }, { "mod1Amt", 0.83f }, { "mod2Src", 11.0f },
            { "mod2Dst", 11.0f }, { "mod2Amt", 0.45f }, { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f },
            { "softKnob3Func", 42.0f }, { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.0f }
        }
    });

    // 774: 808 Kick Hard Clip Trap
    presets.push_back({
        "808 Kick Hard Clip Trap", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.0f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.0f }, { "osc3Mix", 0.0f },
            { "subMix", 0.72f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.78f },
            { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 340.0f }, { "filter1Res", 0.22f },
            { "filter1EnvAmt", 0.35f }, { "filter1Drive", 0.68f }, { "characterMode", 1.0f }, { "analogBoost", 0.72f },
            { "eqLowGain", 4.8f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.54f }, { "env1A", 0.0005f },
            { "env1D", 1.15f }, { "env1S", 0.0f }, { "env1R", 0.28f }, { "env2A", 0.0005f },
            { "env2D", 0.028f }, { "env2S", 0.0f }, { "env2R", 0.015f }, { "xmodEnv2Pitch", 0.82f },
            { "mod1Src", 2.0f }, { "mod1Dst", 1.0f }, { "mod1Amt", 0.9f }, { "mod2Src", 11.0f },
            { "mod2Dst", 11.0f }, { "mod2Amt", 0.45f }, { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f },
            { "softKnob3Func", 42.0f }, { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.0f }
        }
    });

    // 775: 808 Kick Miami Bass
    presets.push_back({
        "808 Kick Miami Bass", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.0f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.0f }, { "osc3Mix", 0.0f },
            { "subMix", 0.72f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.78f },
            { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 240.0f }, { "filter1Res", 0.22f },
            { "filter1EnvAmt", 0.35f }, { "filter1Drive", 0.42f }, { "characterMode", 1.0f }, { "analogBoost", 0.78f },
            { "eqLowGain", 6.0f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.24f }, { "env1A", 0.0005f },
            { "env1D", 1.25f }, { "env1S", 0.0f }, { "env1R", 0.28f }, { "env2A", 0.0005f },
            { "env2D", 0.034f }, { "env2S", 0.0f }, { "env2R", 0.015f }, { "xmodEnv2Pitch", 0.85f },
            { "mod1Src", 2.0f }, { "mod1Dst", 1.0f }, { "mod1Amt", 0.93f }, { "mod2Src", 11.0f },
            { "mod2Dst", 11.0f }, { "mod2Amt", 0.45f }, { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f },
            { "softKnob3Func", 42.0f }, { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.0f }
        }
    });

    // 776: 808 Snare Classic Snap
    presets.push_back({
        "808 Snare Classic Snap", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.08f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.65f }, { "osc2Semi", 9.0f },
            { "osc3Mix", 0.0f }, { "noiseLevel", 0.84f }, { "noiseColor", 0.86f }, { "osc_punch", 0.64f },
            { "osc_phase_init", 1.0f }, { "filter1Model", 0.0f }, { "filterRouting", 2.0f }, { "filter1Cutoff", 660.0f },
            { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.42f }, { "filter2Mode", 2.0f }, { "filter2Cutoff", 1300.0f },
            { "filter2Res", 0.26f }, { "env1A", 0.0005f }, { "env1D", 0.185f }, { "env1S", 0.0f },
            { "env1R", 0.075f }, { "env2A", 0.0005f }, { "env2D", 0.022f }, { "env2S", 0.0f },
            { "env2R", 0.018f }, { "xmodEnv2Pitch", 0.44f }, { "mod1Src", 11.0f }, { "mod1Dst", 13.0f },
            { "mod1Amt", 0.45f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.38f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.06f }, { "reverbDecay", 0.75f }
        }
    });

    // 777: 808 Snare High Tone
    presets.push_back({
        "808 Snare High Tone", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.08f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.65f }, { "osc2Semi", 12.0f },
            { "osc3Mix", 0.0f }, { "noiseLevel", 0.8f }, { "noiseColor", 0.9f }, { "osc_punch", 0.64f },
            { "osc_phase_init", 1.0f }, { "filter1Model", 0.0f }, { "filterRouting", 2.0f }, { "filter1Cutoff", 820.0f },
            { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.42f }, { "filter2Mode", 2.0f }, { "filter2Cutoff", 1550.0f },
            { "filter2Res", 0.26f }, { "env1A", 0.0005f }, { "env1D", 0.165f }, { "env1S", 0.0f },
            { "env1R", 0.075f }, { "env2A", 0.0005f }, { "env2D", 0.022f }, { "env2S", 0.0f },
            { "env2R", 0.018f }, { "xmodEnv2Pitch", 0.44f }, { "mod1Src", 11.0f }, { "mod1Dst", 13.0f },
            { "mod1Amt", 0.45f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.38f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.06f }, { "reverbDecay", 0.75f }
        }
    });

    // 778: 808 Snare Low Fat
    presets.push_back({
        "808 Snare Low Fat", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.08f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.65f }, { "osc2Semi", 7.0f },
            { "osc3Mix", 0.0f }, { "noiseLevel", 0.88f }, { "noiseColor", 0.78f }, { "osc_punch", 0.64f },
            { "osc_phase_init", 1.0f }, { "filter1Model", 0.0f }, { "filterRouting", 2.0f }, { "filter1Cutoff", 540.0f },
            { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.42f }, { "filter2Mode", 2.0f }, { "filter2Cutoff", 1050.0f },
            { "filter2Res", 0.26f }, { "env1A", 0.0005f }, { "env1D", 0.235f }, { "env1S", 0.0f },
            { "env1R", 0.075f }, { "env2A", 0.0005f }, { "env2D", 0.022f }, { "env2S", 0.0f },
            { "env2R", 0.018f }, { "xmodEnv2Pitch", 0.44f }, { "mod1Src", 11.0f }, { "mod1Dst", 13.0f },
            { "mod1Amt", 0.45f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.38f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.06f }, { "reverbDecay", 0.75f }
        }
    });

    // 779: 808 Snare Electro Crisp
    presets.push_back({
        "808 Snare Electro Crisp", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.08f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.65f }, { "osc2Semi", 10.0f },
            { "osc3Mix", 0.0f }, { "noiseLevel", 0.92f }, { "noiseColor", 0.94f }, { "osc_punch", 0.64f },
            { "osc_phase_init", 1.0f }, { "filter1Model", 0.0f }, { "filterRouting", 2.0f }, { "filter1Cutoff", 740.0f },
            { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.42f }, { "filter2Mode", 2.0f }, { "filter2Cutoff", 1750.0f },
            { "filter2Res", 0.26f }, { "env1A", 0.0005f }, { "env1D", 0.14f }, { "env1S", 0.0f },
            { "env1R", 0.075f }, { "env2A", 0.0005f }, { "env2D", 0.022f }, { "env2S", 0.0f },
            { "env2R", 0.018f }, { "xmodEnv2Pitch", 0.44f }, { "mod1Src", 11.0f }, { "mod1Dst", 13.0f },
            { "mod1Amt", 0.45f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.38f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.06f }, { "reverbDecay", 0.75f }
        }
    });

    // 780: 808 Rimshot Wood Click
    presets.push_back({
        "808 Rimshot Wood Click", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.12f }, { "unisonVoices", 0.0f }, { "osc1Semi", 12.0f }, { "osc2Mix", 0.85f },
            { "osc2Semi", 19.0f }, { "osc2Fine", -14.0f }, { "noiseLevel", 0.12f }, { "noiseColor", 0.85f },
            { "osc_punch", 0.75f }, { "osc_phase_init", 1.0f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 1750.0f },
            { "filter1Res", 0.68f }, { "filter1Drive", 0.32f }, { "env1A", 0.0005f }, { "env1D", 0.032f },
            { "env1S", 0.0f }, { "env1R", 0.018f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.35f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 91.0f },
            { "reverbMix", 0.06f }
        }
    });

    // 781: 808 Clap Classic Multi
    presets.push_back({
        "808 Clap Classic Multi", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 11.0f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.0f }, { "osc3Mix", 0.0f }, { "noiseLevel", 1.0f },
            { "noiseColor", 0.7f }, { "filter1Model", 11.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 1150.0f },
            { "filter1Res", 0.64f }, { "filter1Drive", 0.38f }, { "filter2Mode", 2.0f }, { "filter2Cutoff", 800.0f },
            { "filter2Res", 0.25f }, { "lfo1Wave", 3.0f }, { "lfo1Rate", 76.0f }, { "lfo1Retrig", 1.0f },
            { "env1A", 0.0005f }, { "env1D", 0.22f }, { "env1S", 0.0f }, { "env1R", 0.1f },
            { "mod1Src", 4.0f }, { "mod1Dst", 22.0f }, { "mod1Amt", 0.44f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.42f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 91.0f }, { "reverbType", 1.0f }, { "reverbMix", 0.2f }, { "reverbDecay", 1.1f }
        }
    });

    // 782: 808 Clap Tight Dry
    presets.push_back({
        "808 Clap Tight Dry", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 11.0f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.0f }, { "osc3Mix", 0.0f }, { "noiseLevel", 1.0f },
            { "noiseColor", 0.7f }, { "filter1Model", 11.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 1280.0f },
            { "filter1Res", 0.64f }, { "filter1Drive", 0.38f }, { "filter2Mode", 2.0f }, { "filter2Cutoff", 800.0f },
            { "filter2Res", 0.25f }, { "lfo1Wave", 3.0f }, { "lfo1Rate", 84.0f }, { "lfo1Retrig", 1.0f },
            { "env1A", 0.0005f }, { "env1D", 0.145f }, { "env1S", 0.0f }, { "env1R", 0.1f },
            { "mod1Src", 4.0f }, { "mod1Dst", 22.0f }, { "mod1Amt", 0.44f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.42f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 91.0f }, { "reverbType", 1.0f }, { "reverbMix", 0.04f }, { "reverbDecay", 0.5f }
        }
    });

    // 783: 808 Clap Slap Reverb
    presets.push_back({
        "808 Clap Slap Reverb", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 11.0f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.0f }, { "osc3Mix", 0.0f }, { "noiseLevel", 1.0f },
            { "noiseColor", 0.7f }, { "filter1Model", 11.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 1080.0f },
            { "filter1Res", 0.64f }, { "filter1Drive", 0.38f }, { "filter2Mode", 2.0f }, { "filter2Cutoff", 800.0f },
            { "filter2Res", 0.25f }, { "lfo1Wave", 3.0f }, { "lfo1Rate", 72.0f }, { "lfo1Retrig", 1.0f },
            { "env1A", 0.0005f }, { "env1D", 0.26f }, { "env1S", 0.0f }, { "env1R", 0.1f },
            { "mod1Src", 4.0f }, { "mod1Dst", 22.0f }, { "mod1Amt", 0.44f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.42f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 91.0f }, { "reverbType", 1.0f }, { "reverbMix", 0.36f }, { "reverbDecay", 1.8f }
        }
    });

    // 784: 808 Closed Hat Crisp
    presets.push_back({
        "808 Closed Hat Crisp", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.68f }, { "unisonVoices", 0.0f }, { "osc1Semi", 21.0f }, { "osc2Mix", 0.82f },
            { "osc2Semi", 33.0f }, { "osc2Fine", 29.0f }, { "osc3Mix", 0.66f }, { "osc3_mode", 3.0f },
            { "osc3Semi", 27.0f }, { "xmodOsc3Pitch", 0.72f }, { "ringModMix", 0.9f }, { "noiseLevel", 0.68f },
            { "noiseColor", 1.0f }, { "filter1Model", 12.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 6600.0f },
            { "filter1Res", 0.36f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 7100.0f }, { "filter2Res", 0.3f },
            { "env1A", 0.0005f }, { "env1D", 0.052f }, { "env1S", 0.0f }, { "env1R", 0.0182f },
            { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.32f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.42f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 91.0f }, { "reverbMix", 0.03f }
        }
    });

    // 785: 808 Closed Hat Tight
    presets.push_back({
        "808 Closed Hat Tight", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.68f }, { "unisonVoices", 0.0f }, { "osc1Semi", 21.0f }, { "osc2Mix", 0.82f },
            { "osc2Semi", 33.0f }, { "osc2Fine", 29.0f }, { "osc3Mix", 0.66f }, { "osc3_mode", 3.0f },
            { "osc3Semi", 27.0f }, { "xmodOsc3Pitch", 0.72f }, { "ringModMix", 0.9f }, { "noiseLevel", 0.68f },
            { "noiseColor", 1.0f }, { "filter1Model", 12.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 7400.0f },
            { "filter1Res", 0.32f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 7900.0f }, { "filter2Res", 0.3f },
            { "env1A", 0.0005f }, { "env1D", 0.028f }, { "env1S", 0.0f }, { "env1R", 0.0098f },
            { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.32f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.42f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 91.0f }, { "reverbMix", 0.02f }
        }
    });

    // 786: 808 Open Hat Classic
    presets.push_back({
        "808 Open Hat Classic", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.68f }, { "unisonVoices", 0.0f }, { "osc1Semi", 21.0f }, { "osc2Mix", 0.82f },
            { "osc2Semi", 33.0f }, { "osc2Fine", 29.0f }, { "osc3Mix", 0.66f }, { "osc3_mode", 3.0f },
            { "osc3Semi", 27.0f }, { "xmodOsc3Pitch", 0.72f }, { "ringModMix", 0.9f }, { "noiseLevel", 0.68f },
            { "noiseColor", 1.0f }, { "filter1Model", 12.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 6200.0f },
            { "filter1Res", 0.4f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 6700.0f }, { "filter2Res", 0.3f },
            { "env1A", 0.0005f }, { "env1D", 0.42f }, { "env1S", 0.0f }, { "env1R", 0.147f },
            { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.32f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.42f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 91.0f }, { "reverbMix", 0.08f }
        }
    });

    // 787: 808 Open Hat Short
    presets.push_back({
        "808 Open Hat Short", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.68f }, { "unisonVoices", 0.0f }, { "osc1Semi", 21.0f }, { "osc2Mix", 0.82f },
            { "osc2Semi", 33.0f }, { "osc2Fine", 29.0f }, { "osc3Mix", 0.66f }, { "osc3_mode", 3.0f },
            { "osc3Semi", 27.0f }, { "xmodOsc3Pitch", 0.72f }, { "ringModMix", 0.9f }, { "noiseLevel", 0.68f },
            { "noiseColor", 1.0f }, { "filter1Model", 12.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 6500.0f },
            { "filter1Res", 0.38f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 7000.0f }, { "filter2Res", 0.3f },
            { "env1A", 0.0005f }, { "env1D", 0.195f }, { "env1S", 0.0f }, { "env1R", 0.0682f },
            { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.32f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.42f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 91.0f }, { "reverbMix", 0.06f }
        }
    });

    // 788: 808 Cymbal Crash
    presets.push_back({
        "808 Cymbal Crash", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.68f }, { "unisonVoices", 0.0f }, { "osc1Semi", 21.0f }, { "osc2Mix", 0.82f },
            { "osc2Semi", 33.0f }, { "osc2Fine", 29.0f }, { "osc3Mix", 0.66f }, { "osc3_mode", 3.0f },
            { "osc3Semi", 27.0f }, { "xmodOsc3Pitch", 0.72f }, { "ringModMix", 0.9f }, { "noiseLevel", 0.68f },
            { "noiseColor", 1.0f }, { "filter1Model", 12.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 5400.0f },
            { "filter1Res", 0.44f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 5900.0f }, { "filter2Res", 0.3f },
            { "env1A", 0.0005f }, { "env1D", 1.35f }, { "env1S", 0.0f }, { "env1R", 0.22f },
            { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.32f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.42f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 91.0f }, { "reverbMix", 0.16f }
        }
    });

    // 789: 808 Low Tom
    presets.push_back({
        "808 Low Tom", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.05f }, { "unisonVoices", 0.0f }, { "osc1Semi", -7.0f }, { "osc2Mix", 0.35f },
            { "osc2Semi", -7.0f }, { "osc2Fine", 5.0f }, { "noiseLevel", 0.08f }, { "noiseColor", 0.65f },
            { "osc_punch", 0.56f }, { "osc_phase_init", 1.0f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 420.0f },
            { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.44f }, { "env1A", 0.0005f }, { "env1D", 0.34f },
            { "env1S", 0.0f }, { "env1R", 0.09f }, { "env2A", 0.0005f }, { "env2D", 0.085f },
            { "env2S", 0.0f }, { "env2R", 0.05f }, { "xmodEnv2Pitch", 0.52f }, { "mod1Src", 2.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.52f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.4f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 91.0f },
            { "reverbMix", 0.1f }
        }
    });

    // 790: 808 Mid Tom
    presets.push_back({
        "808 Mid Tom", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.05f }, { "unisonVoices", 0.0f }, { "osc1Semi", 0.0f }, { "osc2Mix", 0.35f },
            { "osc2Semi", 0.0f }, { "osc2Fine", 5.0f }, { "noiseLevel", 0.08f }, { "noiseColor", 0.65f },
            { "osc_punch", 0.56f }, { "osc_phase_init", 1.0f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 560.0f },
            { "filter1Res", 0.3f }, { "filter1EnvAmt", 0.44f }, { "env1A", 0.0005f }, { "env1D", 0.29f },
            { "env1S", 0.0f }, { "env1R", 0.09f }, { "env2A", 0.0005f }, { "env2D", 0.085f },
            { "env2S", 0.0f }, { "env2R", 0.05f }, { "xmodEnv2Pitch", 0.5f }, { "mod1Src", 2.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.5f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.4f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 91.0f },
            { "reverbMix", 0.1f }
        }
    });

    // 791: 808 High Tom
    presets.push_back({
        "808 High Tom", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.05f }, { "unisonVoices", 0.0f }, { "osc1Semi", 7.0f }, { "osc2Mix", 0.35f },
            { "osc2Semi", 7.0f }, { "osc2Fine", 5.0f }, { "noiseLevel", 0.08f }, { "noiseColor", 0.65f },
            { "osc_punch", 0.56f }, { "osc_phase_init", 1.0f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 740.0f },
            { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.44f }, { "env1A", 0.0005f }, { "env1D", 0.25f },
            { "env1S", 0.0f }, { "env1R", 0.09f }, { "env2A", 0.0005f }, { "env2D", 0.085f },
            { "env2S", 0.0f }, { "env2R", 0.05f }, { "xmodEnv2Pitch", 0.48f }, { "mod1Src", 2.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.48f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.4f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 91.0f },
            { "reverbMix", 0.1f }
        }
    });

    // 792: 808 Low Conga
    presets.push_back({
        "808 Low Conga", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.05f }, { "unisonVoices", 0.0f }, { "osc1Semi", -2.0f }, { "osc2Mix", 0.35f },
            { "osc2Semi", -2.0f }, { "osc2Fine", 5.0f }, { "noiseLevel", 0.08f }, { "noiseColor", 0.65f },
            { "osc_punch", 0.56f }, { "osc_phase_init", 1.0f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 620.0f },
            { "filter1Res", 0.42f }, { "filter1EnvAmt", 0.44f }, { "env1A", 0.0005f }, { "env1D", 0.22f },
            { "env1S", 0.0f }, { "env1R", 0.09f }, { "env2A", 0.0005f }, { "env2D", 0.085f },
            { "env2S", 0.0f }, { "env2R", 0.05f }, { "xmodEnv2Pitch", 0.36f }, { "mod1Src", 2.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.36f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.4f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 91.0f },
            { "reverbMix", 0.1f }
        }
    });

    // 793: 808 Mid Conga
    presets.push_back({
        "808 Mid Conga", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.05f }, { "unisonVoices", 0.0f }, { "osc1Semi", 5.0f }, { "osc2Mix", 0.35f },
            { "osc2Semi", 5.0f }, { "osc2Fine", 5.0f }, { "noiseLevel", 0.08f }, { "noiseColor", 0.65f },
            { "osc_punch", 0.56f }, { "osc_phase_init", 1.0f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 820.0f },
            { "filter1Res", 0.44f }, { "filter1EnvAmt", 0.44f }, { "env1A", 0.0005f }, { "env1D", 0.19f },
            { "env1S", 0.0f }, { "env1R", 0.09f }, { "env2A", 0.0005f }, { "env2D", 0.085f },
            { "env2S", 0.0f }, { "env2R", 0.05f }, { "xmodEnv2Pitch", 0.34f }, { "mod1Src", 2.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.34f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.4f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 91.0f },
            { "reverbMix", 0.1f }
        }
    });

    // 794: 808 High Conga
    presets.push_back({
        "808 High Conga", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.05f }, { "unisonVoices", 0.0f }, { "osc1Semi", 12.0f }, { "osc2Mix", 0.35f },
            { "osc2Semi", 12.0f }, { "osc2Fine", 5.0f }, { "noiseLevel", 0.08f }, { "noiseColor", 0.65f },
            { "osc_punch", 0.56f }, { "osc_phase_init", 1.0f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 1080.0f },
            { "filter1Res", 0.46f }, { "filter1EnvAmt", 0.44f }, { "env1A", 0.0005f }, { "env1D", 0.165f },
            { "env1S", 0.0f }, { "env1R", 0.09f }, { "env2A", 0.0005f }, { "env2D", 0.085f },
            { "env2S", 0.0f }, { "env2R", 0.05f }, { "xmodEnv2Pitch", 0.32f }, { "mod1Src", 2.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.32f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.4f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 91.0f },
            { "reverbMix", 0.1f }
        }
    });

    // 795: 808 Cowbell Classic
    presets.push_back({
        "808 Cowbell Classic", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 5.0f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.88f }, { "osc2Semi", 7.0f }, { "osc2Fine", -22.0f },
            { "osc3Mix", 0.0f }, { "noiseLevel", 0.0f }, { "osc_phase_init", 1.0f }, { "filter1Model", 11.0f },
            { "filter1Cutoff", 850.0f }, { "filter1Res", 0.6f }, { "filter1Drive", 0.26f }, { "env1A", 0.0005f },
            { "env1D", 0.245f }, { "env1S", 0.0f }, { "env1R", 0.08f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.42f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 91.0f }, { "reverbMix", 0.06f }
        }
    });

    // 796: 808 Clave Sharp
    presets.push_back({
        "808 Clave Sharp", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "unisonVoices", 0.0f }, { "osc1Semi", 24.0f }, { "osc2Mix", 0.45f }, { "osc2Semi", 31.0f },
            { "osc2Fine", 8.0f }, { "osc_phase_init", 1.0f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 2450.0f },
            { "filter1Res", 0.78f }, { "filter1Drive", 0.22f }, { "env1A", 0.0005f }, { "env1D", 0.036f },
            { "env1S", 0.0f }, { "env1R", 0.02f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.3f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 91.0f },
            { "reverbMix", 0.08f }
        }
    });

    // 797: 808 Maraca Shaker
    presets.push_back({
        "808 Maraca Shaker", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 11.0f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.0f }, { "osc3Mix", 0.0f }, { "noiseLevel", 1.0f },
            { "noiseColor", 0.96f }, { "filter1Model", 12.0f }, { "filter1Cutoff", 5600.0f }, { "filter1Res", 0.32f },
            { "filter2Mode", 6.0f }, { "filter2Cutoff", 6200.0f }, { "filter2Res", 0.28f }, { "env1A", 0.006f },
            { "env1D", 0.044f }, { "env1S", 0.0f }, { "env1R", 0.025f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.34f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 91.0f }, { "reverbMix", 0.04f }
        }
    });

    // 798: 909 Kick Classic House
    presets.push_back({
        "909 Kick Classic House", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.24f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.38f }, { "osc2Semi", 0.0f },
            { "osc3Mix", 0.0f }, { "noiseLevel", 0.22f }, { "noiseColor", 0.8f }, { "monoMode", 1.0f },
            { "osc_punch", 0.9f }, { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 360.0f },
            { "filter1Res", 0.3f }, { "filter1EnvAmt", 0.64f }, { "filter1Drive", 0.48f }, { "distortionType", 2.0f },
            { "distortionIntensity", 0.32f }, { "eqLowGain", 4.0f }, { "env1A", 0.0005f }, { "env1D", 0.32f },
            { "env1S", 0.0f }, { "env1R", 0.085f }, { "env2A", 0.0005f }, { "env2D", 0.018f },
            { "env2S", 0.0f }, { "env2R", 0.015f }, { "xmodEnv2Pitch", 0.8f }, { "mod1Src", 2.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.8f }, { "mod2Src", 11.0f }, { "mod2Dst", 11.0f },
            { "mod2Amt", 0.5f }, { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 42.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.0f }
        }
    });

    // 799: 909 Kick Hard Techno
    presets.push_back({
        "909 Kick Hard Techno", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.24f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.38f }, { "osc2Semi", 0.0f },
            { "osc3Mix", 0.0f }, { "noiseLevel", 0.26f }, { "noiseColor", 0.8f }, { "monoMode", 1.0f },
            { "osc_punch", 0.9f }, { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 480.0f },
            { "filter1Res", 0.3f }, { "filter1EnvAmt", 0.64f }, { "filter1Drive", 0.68f }, { "distortionType", 4.0f },
            { "distortionIntensity", 0.56f }, { "eqLowGain", 4.5f }, { "env1A", 0.0005f }, { "env1D", 0.28f },
            { "env1S", 0.0f }, { "env1R", 0.085f }, { "env2A", 0.0005f }, { "env2D", 0.016f },
            { "env2S", 0.0f }, { "env2R", 0.015f }, { "xmodEnv2Pitch", 0.86f }, { "mod1Src", 2.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.86f }, { "mod2Src", 11.0f }, { "mod2Dst", 11.0f },
            { "mod2Amt", 0.5f }, { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 42.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.0f }
        }
    });

    // 800: 909 Kick Gabber Overdrive
    presets.push_back({
        "909 Kick Gabber Overdrive", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.24f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.38f }, { "osc2Semi", 0.0f },
            { "osc3Mix", 0.0f }, { "noiseLevel", 0.28f }, { "noiseColor", 0.8f }, { "monoMode", 1.0f },
            { "osc_punch", 0.9f }, { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 720.0f },
            { "filter1Res", 0.3f }, { "filter1EnvAmt", 0.64f }, { "filter1Drive", 0.85f }, { "distortionType", 4.0f },
            { "distortionIntensity", 0.82f }, { "eqLowGain", 5.0f }, { "env1A", 0.0005f }, { "env1D", 0.46f },
            { "env1S", 0.0f }, { "env1R", 0.085f }, { "env2A", 0.0005f }, { "env2D", 0.022f },
            { "env2S", 0.0f }, { "env2R", 0.015f }, { "xmodEnv2Pitch", 0.88f }, { "mod1Src", 2.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.88f }, { "mod2Src", 11.0f }, { "mod2Dst", 11.0f },
            { "mod2Amt", 0.5f }, { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 42.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.0f }
        }
    });

    // 801: 909 Kick Deep Subby
    presets.push_back({
        "909 Kick Deep Subby", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.24f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.38f }, { "osc2Semi", 0.0f },
            { "osc3Mix", 0.0f }, { "noiseLevel", 0.16f }, { "noiseColor", 0.8f }, { "monoMode", 1.0f },
            { "osc_punch", 0.9f }, { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 280.0f },
            { "filter1Res", 0.3f }, { "filter1EnvAmt", 0.64f }, { "filter1Drive", 0.44f }, { "distortionType", 2.0f },
            { "distortionIntensity", 0.26f }, { "eqLowGain", 5.2f }, { "env1A", 0.0005f }, { "env1D", 0.42f },
            { "env1S", 0.0f }, { "env1R", 0.085f }, { "env2A", 0.0005f }, { "env2D", 0.021f },
            { "env2S", 0.0f }, { "env2R", 0.015f }, { "xmodEnv2Pitch", 0.76f }, { "mod1Src", 2.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.76f }, { "mod2Src", 11.0f }, { "mod2Dst", 11.0f },
            { "mod2Amt", 0.5f }, { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 42.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.0f }
        }
    });

    // 802: 909 Kick Acid Punch
    presets.push_back({
        "909 Kick Acid Punch", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.24f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.38f }, { "osc2Semi", 0.0f },
            { "osc3Mix", 0.0f }, { "noiseLevel", 0.24f }, { "noiseColor", 0.8f }, { "monoMode", 1.0f },
            { "osc_punch", 0.9f }, { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 420.0f },
            { "filter1Res", 0.3f }, { "filter1EnvAmt", 0.64f }, { "filter1Drive", 0.58f }, { "distortionType", 3.0f },
            { "distortionIntensity", 0.44f }, { "eqLowGain", 4.2f }, { "env1A", 0.0005f }, { "env1D", 0.34f },
            { "env1S", 0.0f }, { "env1R", 0.085f }, { "env2A", 0.0005f }, { "env2D", 0.019f },
            { "env2S", 0.0f }, { "env2R", 0.015f }, { "xmodEnv2Pitch", 0.82f }, { "mod1Src", 2.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.82f }, { "mod2Src", 11.0f }, { "mod2Dst", 11.0f },
            { "mod2Amt", 0.5f }, { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 42.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.0f }
        }
    });

    // 803: 909 Kick Clicky Club
    presets.push_back({
        "909 Kick Clicky Club", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.24f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.38f }, { "osc2Semi", 0.0f },
            { "osc3Mix", 0.0f }, { "noiseLevel", 0.34f }, { "noiseColor", 0.8f }, { "monoMode", 1.0f },
            { "osc_punch", 0.9f }, { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 520.0f },
            { "filter1Res", 0.3f }, { "filter1EnvAmt", 0.64f }, { "filter1Drive", 0.52f }, { "distortionType", 2.0f },
            { "distortionIntensity", 0.36f }, { "eqLowGain", 3.8f }, { "env1A", 0.0005f }, { "env1D", 0.25f },
            { "env1S", 0.0f }, { "env1R", 0.085f }, { "env2A", 0.0005f }, { "env2D", 0.014f },
            { "env2S", 0.0f }, { "env2R", 0.015f }, { "xmodEnv2Pitch", 0.84f }, { "mod1Src", 2.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.84f }, { "mod2Src", 11.0f }, { "mod2Dst", 11.0f },
            { "mod2Amt", 0.5f }, { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 42.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.0f }
        }
    });

    // 804: 909 Snare Classic Crack
    presets.push_back({
        "909 Snare Classic Crack", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.16f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.7f }, { "osc2Semi", 7.0f },
            { "osc2Fine", 14.0f }, { "ringModMix", 0.22f }, { "noiseLevel", 0.88f }, { "noiseColor", 0.88f },
            { "osc_punch", 0.76f }, { "filter1Model", 3.0f }, { "filterRouting", 1.0f }, { "filter1Cutoff", 920.0f },
            { "filter1Res", 0.32f }, { "filter1Drive", 0.45f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 1550.0f },
            { "filter2Res", 0.24f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.34f }, { "env1A", 0.0005f },
            { "env1D", 0.225f }, { "env1S", 0.0f }, { "env1R", 0.09f }, { "env2A", 0.0005f },
            { "env2D", 0.016f }, { "env2S", 0.0f }, { "env2R", 0.015f }, { "xmodEnv2Pitch", 0.52f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.48f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f }, { "reverbMix", 0.12f }, { "reverbDecay", 1.0f }
        }
    });

    // 805: 909 Snare High Pitch
    presets.push_back({
        "909 Snare High Pitch", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.16f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.7f }, { "osc2Semi", 11.0f },
            { "osc2Fine", 14.0f }, { "ringModMix", 0.26f }, { "noiseLevel", 0.85f }, { "noiseColor", 0.88f },
            { "osc_punch", 0.76f }, { "filter1Model", 3.0f }, { "filterRouting", 1.0f }, { "filter1Cutoff", 1180.0f },
            { "filter1Res", 0.32f }, { "filter1Drive", 0.45f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 1550.0f },
            { "filter2Res", 0.24f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.38f }, { "env1A", 0.0005f },
            { "env1D", 0.19f }, { "env1S", 0.0f }, { "env1R", 0.09f }, { "env2A", 0.0005f },
            { "env2D", 0.016f }, { "env2S", 0.0f }, { "env2R", 0.015f }, { "xmodEnv2Pitch", 0.52f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.48f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f }, { "reverbMix", 0.12f }, { "reverbDecay", 1.0f }
        }
    });

    // 806: 909 Snare Heavy Body
    presets.push_back({
        "909 Snare Heavy Body", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.16f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.7f }, { "osc2Semi", 5.0f },
            { "osc2Fine", 14.0f }, { "ringModMix", 0.2f }, { "noiseLevel", 0.84f }, { "noiseColor", 0.88f },
            { "osc_punch", 0.76f }, { "filter1Model", 3.0f }, { "filterRouting", 1.0f }, { "filter1Cutoff", 780.0f },
            { "filter1Res", 0.32f }, { "filter1Drive", 0.45f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 1550.0f },
            { "filter2Res", 0.24f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.44f }, { "env1A", 0.0005f },
            { "env1D", 0.255f }, { "env1S", 0.0f }, { "env1R", 0.09f }, { "env2A", 0.0005f },
            { "env2D", 0.016f }, { "env2S", 0.0f }, { "env2R", 0.015f }, { "xmodEnv2Pitch", 0.52f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.48f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f }, { "reverbMix", 0.12f }, { "reverbDecay", 1.0f }
        }
    });

    // 807: 909 Snare Industrial
    presets.push_back({
        "909 Snare Industrial", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.16f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.7f }, { "osc2Semi", 9.0f },
            { "osc2Fine", 14.0f }, { "ringModMix", 0.48f }, { "noiseLevel", 0.92f }, { "noiseColor", 0.88f },
            { "osc_punch", 0.76f }, { "filter1Model", 3.0f }, { "filterRouting", 1.0f }, { "filter1Cutoff", 1320.0f },
            { "filter1Res", 0.32f }, { "filter1Drive", 0.45f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 1550.0f },
            { "filter2Res", 0.24f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.62f }, { "env1A", 0.0005f },
            { "env1D", 0.24f }, { "env1S", 0.0f }, { "env1R", 0.09f }, { "env2A", 0.0005f },
            { "env2D", 0.016f }, { "env2S", 0.0f }, { "env2R", 0.015f }, { "xmodEnv2Pitch", 0.52f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.48f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f }, { "reverbMix", 0.12f }, { "reverbDecay", 1.0f }
        }
    });

    // 808: 909 Rimshot Sharp
    presets.push_back({
        "909 Rimshot Sharp", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.22f }, { "unisonVoices", 0.0f }, { "osc1Semi", 14.0f }, { "osc2Mix", 0.82f },
            { "osc2Semi", 21.0f }, { "osc2Fine", 16.0f }, { "ringModMix", 0.36f }, { "noiseLevel", 0.24f },
            { "noiseColor", 0.9f }, { "osc_punch", 0.82f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 1950.0f },
            { "filter1Res", 0.66f }, { "filter1Drive", 0.42f }, { "env1A", 0.0005f }, { "env1D", 0.03f },
            { "env1S", 0.0f }, { "env1R", 0.016f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.4f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f },
            { "reverbMix", 0.08f }
        }
    });

    // 809: 909 Clap Classic Rave
    presets.push_back({
        "909 Clap Classic Rave", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 11.0f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.0f }, { "osc3Mix", 0.0f }, { "noiseLevel", 1.0f },
            { "noiseColor", 0.84f }, { "filter1Model", 11.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 1380.0f },
            { "filter1Res", 0.56f }, { "filter1Drive", 0.46f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 1100.0f },
            { "filter2Res", 0.25f }, { "lfo1Wave", 3.0f }, { "lfo1Rate", 82.0f }, { "lfo1Retrig", 1.0f },
            { "env1A", 0.0005f }, { "env1D", 0.215f }, { "env1S", 0.0f }, { "env1R", 0.095f },
            { "mod1Src", 4.0f }, { "mod1Dst", 22.0f }, { "mod1Amt", 0.46f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.45f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f },
            { "softKnob3Func", 91.0f }, { "reverbType", 2.0f }, { "reverbMix", 0.22f }, { "reverbDecay", 1.3f }
        }
    });

    // 810: 909 Clap Punchy Short
    presets.push_back({
        "909 Clap Punchy Short", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 11.0f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.0f }, { "osc3Mix", 0.0f }, { "noiseLevel", 1.0f },
            { "noiseColor", 0.84f }, { "filter1Model", 11.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 1520.0f },
            { "filter1Res", 0.56f }, { "filter1Drive", 0.46f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 1100.0f },
            { "filter2Res", 0.25f }, { "lfo1Wave", 3.0f }, { "lfo1Rate", 82.0f }, { "lfo1Retrig", 1.0f },
            { "env1A", 0.0005f }, { "env1D", 0.135f }, { "env1S", 0.0f }, { "env1R", 0.095f },
            { "mod1Src", 4.0f }, { "mod1Dst", 22.0f }, { "mod1Amt", 0.46f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.45f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f },
            { "softKnob3Func", 91.0f }, { "reverbType", 2.0f }, { "reverbMix", 0.06f }, { "reverbDecay", 0.6f }
        }
    });

    // 811: 909 Clap Arena Verb
    presets.push_back({
        "909 Clap Arena Verb", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 11.0f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.0f }, { "osc3Mix", 0.0f }, { "noiseLevel", 1.0f },
            { "noiseColor", 0.84f }, { "filter1Model", 11.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 1320.0f },
            { "filter1Res", 0.56f }, { "filter1Drive", 0.46f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 1100.0f },
            { "filter2Res", 0.25f }, { "lfo1Wave", 3.0f }, { "lfo1Rate", 82.0f }, { "lfo1Retrig", 1.0f },
            { "env1A", 0.0005f }, { "env1D", 0.25f }, { "env1S", 0.0f }, { "env1R", 0.095f },
            { "mod1Src", 4.0f }, { "mod1Dst", 22.0f }, { "mod1Amt", 0.46f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.45f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f },
            { "softKnob3Func", 91.0f }, { "reverbType", 2.0f }, { "reverbMix", 0.42f }, { "reverbDecay", 2.2f }
        }
    });

    // 812: 909 Closed Hat Classic
    presets.push_back({
        "909 Closed Hat Classic", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.7f }, { "unisonVoices", 0.0f }, { "osc1Semi", 19.0f }, { "osc2Mix", 0.8f },
            { "osc2Semi", 31.0f }, { "osc2Fine", 31.0f }, { "osc3Mix", 0.65f }, { "osc3_mode", 3.0f },
            { "osc3Semi", 25.0f }, { "xmodOsc3Pitch", 0.72f }, { "ringModMix", 0.86f }, { "noiseLevel", 0.8f },
            { "noiseColor", 1.0f }, { "filter1Model", 12.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 6800.0f },
            { "filter1Res", 0.36f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 7250.0f }, { "filter2Res", 0.3f },
            { "env1A", 0.0005f }, { "env1D", 0.05f }, { "env1S", 0.0f }, { "env1R", 0.0175f },
            { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.34f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.44f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 91.0f }, { "reverbMix", 0.04f }
        }
    });

    // 813: 909 Closed Hat Short
    presets.push_back({
        "909 Closed Hat Short", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.7f }, { "unisonVoices", 0.0f }, { "osc1Semi", 19.0f }, { "osc2Mix", 0.8f },
            { "osc2Semi", 31.0f }, { "osc2Fine", 31.0f }, { "osc3Mix", 0.65f }, { "osc3_mode", 3.0f },
            { "osc3Semi", 25.0f }, { "xmodOsc3Pitch", 0.72f }, { "ringModMix", 0.84f }, { "noiseLevel", 0.8f },
            { "noiseColor", 1.0f }, { "filter1Model", 12.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 7500.0f },
            { "filter1Res", 0.32f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 7950.0f }, { "filter2Res", 0.3f },
            { "env1A", 0.0005f }, { "env1D", 0.032f }, { "env1S", 0.0f }, { "env1R", 0.0112f },
            { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.34f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.44f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 91.0f }, { "reverbMix", 0.03f }
        }
    });

    // 814: 909 Closed Hat Pedal
    presets.push_back({
        "909 Closed Hat Pedal", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.7f }, { "unisonVoices", 0.0f }, { "osc1Semi", 19.0f }, { "osc2Mix", 0.8f },
            { "osc2Semi", 31.0f }, { "osc2Fine", 31.0f }, { "osc3Mix", 0.65f }, { "osc3_mode", 3.0f },
            { "osc3Semi", 25.0f }, { "xmodOsc3Pitch", 0.72f }, { "ringModMix", 0.82f }, { "noiseLevel", 0.8f },
            { "noiseColor", 1.0f }, { "filter1Model", 12.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 5800.0f },
            { "filter1Res", 0.4f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 6250.0f }, { "filter2Res", 0.3f },
            { "env1A", 0.0005f }, { "env1D", 0.075f }, { "env1S", 0.0f }, { "env1R", 0.0262f },
            { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.34f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.44f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 91.0f }, { "reverbMix", 0.05f }
        }
    });

    // 815: 909 Open Hat Classic
    presets.push_back({
        "909 Open Hat Classic", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.7f }, { "unisonVoices", 0.0f }, { "osc1Semi", 19.0f }, { "osc2Mix", 0.8f },
            { "osc2Semi", 31.0f }, { "osc2Fine", 31.0f }, { "osc3Mix", 0.65f }, { "osc3_mode", 3.0f },
            { "osc3Semi", 25.0f }, { "xmodOsc3Pitch", 0.72f }, { "ringModMix", 0.88f }, { "noiseLevel", 0.8f },
            { "noiseColor", 1.0f }, { "filter1Model", 12.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 6200.0f },
            { "filter1Res", 0.38f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 6650.0f }, { "filter2Res", 0.3f },
            { "env1A", 0.0005f }, { "env1D", 0.39f }, { "env1S", 0.0f }, { "env1R", 0.1365f },
            { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.34f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.44f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 91.0f }, { "reverbMix", 0.08f }
        }
    });

    // 816: 909 Open Hat Long Wash
    presets.push_back({
        "909 Open Hat Long Wash", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.7f }, { "unisonVoices", 0.0f }, { "osc1Semi", 19.0f }, { "osc2Mix", 0.8f },
            { "osc2Semi", 31.0f }, { "osc2Fine", 31.0f }, { "osc3Mix", 0.65f }, { "osc3_mode", 3.0f },
            { "osc3Semi", 25.0f }, { "xmodOsc3Pitch", 0.72f }, { "ringModMix", 0.9f }, { "noiseLevel", 0.8f },
            { "noiseColor", 1.0f }, { "filter1Model", 12.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 6000.0f },
            { "filter1Res", 0.42f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 6450.0f }, { "filter2Res", 0.3f },
            { "env1A", 0.0005f }, { "env1D", 0.66f }, { "env1S", 0.0f }, { "env1R", 0.231f },
            { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.34f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.44f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 91.0f }, { "reverbMix", 0.12f }
        }
    });

    // 817: 909 Crash Cymbal
    presets.push_back({
        "909 Crash Cymbal", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.7f }, { "unisonVoices", 0.0f }, { "osc1Semi", 19.0f }, { "osc2Mix", 0.8f },
            { "osc2Semi", 31.0f }, { "osc2Fine", 31.0f }, { "osc3Mix", 0.65f }, { "osc3_mode", 3.0f },
            { "osc3Semi", 25.0f }, { "xmodOsc3Pitch", 0.72f }, { "ringModMix", 0.92f }, { "noiseLevel", 0.8f },
            { "noiseColor", 1.0f }, { "filter1Model", 12.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 5200.0f },
            { "filter1Res", 0.44f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 5650.0f }, { "filter2Res", 0.3f },
            { "env1A", 0.0005f }, { "env1D", 1.75f }, { "env1S", 0.0f }, { "env1R", 0.28f },
            { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.34f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.44f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 91.0f }, { "reverbMix", 0.22f }
        }
    });

    // 818: 909 Ride Cymbal Bell
    presets.push_back({
        "909 Ride Cymbal Bell", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.7f }, { "unisonVoices", 0.0f }, { "osc1Semi", 19.0f }, { "osc2Mix", 0.8f },
            { "osc2Semi", 31.0f }, { "osc2Fine", 31.0f }, { "osc3Mix", 0.65f }, { "osc3_mode", 3.0f },
            { "osc3Semi", 25.0f }, { "xmodOsc3Pitch", 0.72f }, { "ringModMix", 0.94f }, { "noiseLevel", 0.8f },
            { "noiseColor", 1.0f }, { "filter1Model", 12.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 4800.0f },
            { "filter1Res", 0.68f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 5250.0f }, { "filter2Res", 0.3f },
            { "env1A", 0.0005f }, { "env1D", 0.68f }, { "env1S", 0.0f }, { "env1R", 0.238f },
            { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.34f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.44f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 91.0f }, { "reverbMix", 0.14f }
        }
    });

    // 819: 909 Ride Cymbal Edge
    presets.push_back({
        "909 Ride Cymbal Edge", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.7f }, { "unisonVoices", 0.0f }, { "osc1Semi", 19.0f }, { "osc2Mix", 0.8f },
            { "osc2Semi", 31.0f }, { "osc2Fine", 31.0f }, { "osc3Mix", 0.65f }, { "osc3_mode", 3.0f },
            { "osc3Semi", 25.0f }, { "xmodOsc3Pitch", 0.72f }, { "ringModMix", 0.9f }, { "noiseLevel", 0.8f },
            { "noiseColor", 1.0f }, { "filter1Model", 12.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 5600.0f },
            { "filter1Res", 0.48f }, { "filter2Mode", 6.0f }, { "filter2Cutoff", 6050.0f }, { "filter2Res", 0.3f },
            { "env1A", 0.0005f }, { "env1D", 0.92f }, { "env1S", 0.0f }, { "env1R", 0.28f },
            { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.34f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.44f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 91.0f }, { "reverbMix", 0.16f }
        }
    });

    // 820: 909 Low Tom
    presets.push_back({
        "909 Low Tom", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.14f }, { "unisonVoices", 0.0f }, { "osc1Semi", -7.0f }, { "osc2Mix", 0.48f },
            { "osc2Semi", -7.0f }, { "osc2Fine", 7.0f }, { "noiseLevel", 0.18f }, { "noiseColor", 0.78f },
            { "osc_punch", 0.68f }, { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 520.0f },
            { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.56f }, { "filter1Drive", 0.36f }, { "env1A", 0.0005f },
            { "env1D", 0.33f }, { "env1S", 0.0f }, { "env1R", 0.095f }, { "env2A", 0.0005f },
            { "env2D", 0.095f }, { "env2S", 0.0f }, { "env2R", 0.055f }, { "xmodEnv2Pitch", 0.58f },
            { "mod1Src", 2.0f }, { "mod1Dst", 1.0f }, { "mod1Amt", 0.58f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.44f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f },
            { "softKnob3Func", 91.0f }, { "reverbMix", 0.12f }
        }
    });

    // 821: 909 Mid Tom
    presets.push_back({
        "909 Mid Tom", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.14f }, { "unisonVoices", 0.0f }, { "osc1Semi", 0.0f }, { "osc2Mix", 0.48f },
            { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f }, { "noiseLevel", 0.2f }, { "noiseColor", 0.78f },
            { "osc_punch", 0.68f }, { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 680.0f },
            { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.56f }, { "filter1Drive", 0.38f }, { "env1A", 0.0005f },
            { "env1D", 0.285f }, { "env1S", 0.0f }, { "env1R", 0.095f }, { "env2A", 0.0005f },
            { "env2D", 0.095f }, { "env2S", 0.0f }, { "env2R", 0.055f }, { "xmodEnv2Pitch", 0.56f },
            { "mod1Src", 2.0f }, { "mod1Dst", 1.0f }, { "mod1Amt", 0.56f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.44f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f },
            { "softKnob3Func", 91.0f }, { "reverbMix", 0.12f }
        }
    });

    // 822: 909 High Tom
    presets.push_back({
        "909 High Tom", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.14f }, { "unisonVoices", 0.0f }, { "osc1Semi", 7.0f }, { "osc2Mix", 0.48f },
            { "osc2Semi", 7.0f }, { "osc2Fine", 7.0f }, { "noiseLevel", 0.22f }, { "noiseColor", 0.78f },
            { "osc_punch", 0.68f }, { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 880.0f },
            { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.56f }, { "filter1Drive", 0.4f }, { "env1A", 0.0005f },
            { "env1D", 0.24f }, { "env1S", 0.0f }, { "env1R", 0.095f }, { "env2A", 0.0005f },
            { "env2D", 0.095f }, { "env2S", 0.0f }, { "env2R", 0.055f }, { "xmodEnv2Pitch", 0.54f },
            { "mod1Src", 2.0f }, { "mod1Dst", 1.0f }, { "mod1Amt", 0.54f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.44f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f },
            { "softKnob3Func", 91.0f }, { "reverbMix", 0.12f }
        }
    });

    // 823: 909 Perc Zap Tom
    presets.push_back({
        "909 Perc Zap Tom", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.14f }, { "unisonVoices", 0.0f }, { "osc1Semi", 12.0f }, { "osc2Mix", 0.48f },
            { "osc2Semi", 12.0f }, { "osc2Fine", 7.0f }, { "noiseLevel", 0.16f }, { "noiseColor", 0.78f },
            { "osc_punch", 0.68f }, { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 1250.0f },
            { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.56f }, { "filter1Drive", 0.52f }, { "env1A", 0.0005f },
            { "env1D", 0.21f }, { "env1S", 0.0f }, { "env1R", 0.095f }, { "env2A", 0.0005f },
            { "env2D", 0.095f }, { "env2S", 0.0f }, { "env2R", 0.055f }, { "xmodEnv2Pitch", 0.82f },
            { "mod1Src", 2.0f }, { "mod1Dst", 1.0f }, { "mod1Amt", 0.82f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.44f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f },
            { "softKnob3Func", 91.0f }, { "reverbMix", 0.12f }
        }
    });

    // 824: 909 Noise Riser Hit
    presets.push_back({
        "909 Noise Riser Hit", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 11.0f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.0f }, { "osc3Mix", 0.0f }, { "noiseLevel", 1.0f },
            { "noiseColor", 0.9f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 2200.0f }, { "filter1Res", 0.54f },
            { "filter1EnvAmt", 0.62f }, { "filter1Drive", 0.42f }, { "env1A", 0.018f }, { "env1D", 0.28f },
            { "env1S", 0.0f }, { "env1R", 0.16f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.52f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "delayMix", 0.24f }, { "reverbMix", 0.28f }
        }
    });

    // 825: 909 Metallic Perc Ping
    presets.push_back({
        "909 Metallic Perc Ping", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.64f }, { "unisonVoices", 0.0f }, { "osc1Semi", 12.0f }, { "osc2Mix", 0.74f },
            { "osc2Semi", 19.0f }, { "osc2Fine", 18.0f }, { "osc3Mix", 0.58f }, { "osc3_mode", 5.0f },
            { "osc3Semi", 26.0f }, { "xmodOsc3Pitch", 0.74f }, { "ringModMix", 0.68f }, { "noiseLevel", 0.22f },
            { "noiseColor", 0.88f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 1850.0f }, { "filter1Res", 0.72f },
            { "filter1Drive", 0.48f }, { "env1A", 0.0005f }, { "env1D", 0.095f }, { "env1S", 0.0f },
            { "env1R", 0.045f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.45f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f }, { "delayMix", 0.16f },
            { "reverbMix", 0.14f }
        }
    });

}

} // namespace Redtails::Synth
