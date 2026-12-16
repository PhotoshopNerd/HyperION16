#pragma once
#include <JuceHeader.h>
#include <vector>
#include <map>

namespace Redtails::Synth {

// HyperION16 Mega Bank Part 2: 110 Pad + 75 Pluck + 70 Keys (255 Presets, Indices 360-614)
inline void appendFactoryPresetsPart2_PadPluckKeys(std::vector<FactoryPreset>& presets)
{
    presets.reserve(presets.size() + 255);

    // 360: Chorus Glow
    presets.push_back({
        "Chorus Glow", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.282f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.279f }, { "unisonSpread", 0.822f },
            { "osc2Mix", 0.654f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.983f }, { "osc3Mix", 0.25f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.532f }, { "voiceSpread", 0.754f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 2596.3f }, { "filter1Res", 0.166f }, { "filter1EnvAmt", 0.341f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.13f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.22f }, { "env1A", 1.307f }, { "env1D", 2.448f }, { "env1S", 0.9f },
            { "env1R", 1.622f }, { "env2A", 1.153f }, { "env2D", 2.576f }, { "env2S", 0.77f },
            { "env2R", 3.047f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.336f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.196f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.482f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.58f }, { "delayMix", 0.232f }, { "delayTime", 373.9f },
            { "reverbType", 3.0f }, { "reverbMix", 0.562f }, { "reverbDecay", 4.87f }, { "reverbSize", 2.12f }
        }
    });

    // 361: Wide Current
    presets.push_back({
        "Wide Current", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.63f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.297f }, { "unisonSpread", 0.775f },
            { "osc2Mix", 0.564f }, { "osc2Semi", 0.0f }, { "osc2Fine", 2.523f }, { "osc3Mix", 0.242f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.473f }, { "voiceSpread", 0.776f },
            { "filter1Model", 2.0f }, { "filter1Cutoff", 2116.1f }, { "filter1Res", 0.473f }, { "filter1EnvAmt", 0.272f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.32f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.24f }, { "env1A", 0.351f }, { "env1D", 2.568f }, { "env1S", 0.85f },
            { "env1R", 2.753f }, { "env2A", 1.141f }, { "env2D", 2.763f }, { "env2S", 0.62f },
            { "env2R", 1.683f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.373f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.204f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.508f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.547f }, { "delayMix", 0.366f }, { "delayTime", 427.1f },
            { "reverbType", 3.0f }, { "reverbMix", 0.424f }, { "reverbDecay", 6.56f }, { "reverbSize", 1.62f },
            { "semMorph", 0.415f }
        }
    });

    // 362: TI2 Vista
    presets.push_back({
        "TI2 Vista", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.28f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.269f }, { "unisonSpread", 0.898f },
            { "osc2Mix", 0.721f }, { "osc2Semi", 0.0f }, { "osc2Fine", 2.673f }, { "osc3Mix", 0.392f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 7.0f }, { "vintageDrift", 0.636f }, { "voiceSpread", 0.934f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 2753.0f }, { "filter1Res", 0.266f }, { "filter1EnvAmt", 0.281f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.19f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.23f }, { "env1A", 0.371f }, { "env1D", 2.127f }, { "env1S", 0.77f },
            { "env1R", 3.315f }, { "env2A", 0.465f }, { "env2D", 2.245f }, { "env2S", 0.69f },
            { "env2R", 2.894f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.296f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.351f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.482f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.564f }, { "delayMix", 0.374f }, { "delayTime", 536.4f },
            { "reverbType", 3.0f }, { "reverbMix", 0.575f }, { "reverbDecay", 6.53f }, { "reverbSize", 1.83f }
        }
    });

    // 363: Obsidian Pad
    presets.push_back({
        "Obsidian Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.622f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.272f }, { "unisonSpread", 0.824f },
            { "osc2Mix", 0.774f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.247f }, { "osc3Mix", 0.281f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.642f }, { "voiceSpread", 0.881f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 1015.3f }, { "filter1Res", 0.371f }, { "filter1EnvAmt", 0.354f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.22f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.3f }, { "env1A", 0.451f }, { "env1D", 1.504f }, { "env1S", 0.79f },
            { "env1R", 2.635f }, { "env2A", 0.54f }, { "env2D", 1.515f }, { "env2S", 0.57f },
            { "env2R", 1.516f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.454f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.255f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.513f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.414f }, { "delayMix", 0.327f }, { "delayTime", 372.1f },
            { "reverbType", 3.0f }, { "reverbMix", 0.695f }, { "reverbDecay", 7.4f }, { "reverbSize", 1.7f }
        }
    });

    // 364: Sunset Glow
    presets.push_back({
        "Sunset Glow", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.355f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.232f }, { "unisonSpread", 0.779f },
            { "osc2Mix", 0.719f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.907f }, { "osc3Mix", 0.403f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.585f }, { "voiceSpread", 0.922f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 2777.0f }, { "filter1Res", 0.189f }, { "filter1EnvAmt", 0.402f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.44f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.24f }, { "env1A", 0.643f }, { "env1D", 1.47f }, { "env1S", 0.81f },
            { "env1R", 2.515f }, { "env2A", 1.369f }, { "env2D", 1.621f }, { "env2S", 0.55f },
            { "env2R", 1.839f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.323f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.265f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.454f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.694f }, { "delayMix", 0.276f }, { "delayTime", 454.1f },
            { "reverbType", 3.0f }, { "reverbMix", 0.558f }, { "reverbDecay", 6.15f }, { "reverbSize", 1.86f }
        }
    });

    // 365: SEM Mirage
    presets.push_back({
        "SEM Mirage", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.513f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.25f }, { "unisonSpread", 0.849f },
            { "osc2Mix", 0.706f }, { "osc2Semi", 0.0f }, { "osc2Fine", -10.093f }, { "osc3Mix", 0.396f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.47f }, { "voiceSpread", 0.809f },
            { "filter1Model", 5.0f }, { "filter1Cutoff", 2260.3f }, { "filter1Res", 0.332f }, { "filter1EnvAmt", 0.273f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.21f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.31f }, { "env1A", 0.41f }, { "env1D", 2.273f }, { "env1S", 0.76f },
            { "env1R", 3.207f }, { "env2A", 0.488f }, { "env2D", 1.245f }, { "env2S", 0.65f },
            { "env2R", 2.413f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.424f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.326f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.512f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.435f }, { "delayMix", 0.294f }, { "delayTime", 504.9f },
            { "reverbType", 3.0f }, { "reverbMix", 0.385f }, { "reverbDecay", 5.42f }, { "reverbSize", 2.01f },
            { "semMorph", 0.388f }
        }
    });

    // 366: Spectral Pad
    presets.push_back({
        "Spectral Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.483f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.244f }, { "unisonSpread", 0.901f },
            { "osc2Mix", 0.583f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.113f }, { "osc3Mix", 0.401f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 7.0f }, { "vintageDrift", 0.61f }, { "voiceSpread", 0.727f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 3386.4f }, { "filter1Res", 0.324f }, { "filter1EnvAmt", 0.273f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.15f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.11f }, { "env1A", 0.585f }, { "env1D", 2.412f }, { "env1S", 0.92f },
            { "env1R", 1.774f }, { "env2A", 1.293f }, { "env2D", 2.13f }, { "env2S", 0.73f },
            { "env2R", 2.897f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.361f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.353f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.558f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.391f }, { "delayMix", 0.277f }, { "delayTime", 489.8f },
            { "reverbType", 3.0f }, { "reverbMix", 0.692f }, { "reverbDecay", 5.83f }, { "reverbSize", 2.14f }
        }
    });

    // 367: Deep Tension
    presets.push_back({
        "Deep Tension", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.504f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.771f },
            { "osc2Mix", 0.784f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.415f }, { "osc3Mix", 0.303f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.534f }, { "voiceSpread", 0.761f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 1013.0f }, { "filter1Res", 0.336f }, { "filter1EnvAmt", 0.295f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.29f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.09f }, { "env1A", 0.528f }, { "env1D", 2.336f }, { "env1S", 0.85f },
            { "env1R", 1.978f }, { "env2A", 0.469f }, { "env2D", 2.04f }, { "env2S", 0.64f },
            { "env2R", 2.968f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.334f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.273f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.424f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.436f }, { "delayMix", 0.244f }, { "delayTime", 560.4f },
            { "reverbType", 3.0f }, { "reverbMix", 0.682f }, { "reverbDecay", 8.91f }, { "reverbSize", 1.43f }
        }
    });

    // 368: Chorus Glow I
    presets.push_back({
        "Chorus Glow I", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.495f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.164f }, { "unisonSpread", 0.81f },
            { "osc2Mix", 0.779f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.769f }, { "osc3Mix", 0.357f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.543f }, { "voiceSpread", 0.781f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 2093.9f }, { "filter1Res", 0.268f }, { "filter1EnvAmt", 0.348f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.13f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.26f }, { "env1A", 0.476f }, { "env1D", 1.814f }, { "env1S", 0.82f },
            { "env1R", 2.383f }, { "env2A", 1.012f }, { "env2D", 1.464f }, { "env2S", 0.53f },
            { "env2R", 1.831f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.405f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.336f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.47f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.631f }, { "delayMix", 0.185f }, { "delayTime", 440.6f },
            { "reverbType", 3.0f }, { "reverbMix", 0.487f }, { "reverbDecay", 6.15f }, { "reverbSize", 1.36f }
        }
    });

    // 369: Phase Sky
    presets.push_back({
        "Phase Sky", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.604f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.272f }, { "unisonSpread", 0.871f },
            { "osc2Mix", 0.703f }, { "osc2Semi", 0.0f }, { "osc2Fine", -8.594f }, { "osc3Mix", 0.396f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.669f }, { "voiceSpread", 0.866f },
            { "filter1Model", 2.0f }, { "filter1Cutoff", 1389.5f }, { "filter1Res", 0.415f }, { "filter1EnvAmt", 0.293f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.28f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.12f }, { "env1A", 0.642f }, { "env1D", 2.205f }, { "env1S", 0.81f },
            { "env1R", 2.899f }, { "env2A", 0.798f }, { "env2D", 1.708f }, { "env2S", 0.52f },
            { "env2R", 1.881f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.419f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.205f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.477f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.525f }, { "delayMix", 0.332f }, { "delayTime", 526.5f },
            { "reverbType", 3.0f }, { "reverbMix", 0.363f }, { "reverbDecay", 4.74f }, { "reverbSize", 1.82f },
            { "semMorph", 0.457f }
        }
    });

    // 370: Glass Oceans
    presets.push_back({
        "Glass Oceans", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.373f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.246f }, { "unisonSpread", 0.778f },
            { "osc2Mix", 0.703f }, { "osc2Semi", 12.0f }, { "osc2Fine", 4.291f }, { "osc3Mix", 0.312f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.635f }, { "voiceSpread", 0.784f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 2872.3f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.39f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.34f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.15f }, { "env1A", 1.234f }, { "env1D", 1.14f }, { "env1S", 0.75f },
            { "env1R", 2.548f }, { "env2A", 1.439f }, { "env2D", 2.229f }, { "env2S", 0.55f },
            { "env2R", 2.68f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.414f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.228f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.509f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.421f }, { "delayMix", 0.233f }, { "delayTime", 371.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.646f }, { "reverbDecay", 9.64f }, { "reverbSize", 1.54f }
        }
    });

    // 371: Eclipse Pad
    presets.push_back({
        "Eclipse Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.52f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.248f }, { "unisonSpread", 0.876f },
            { "osc2Mix", 0.556f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.482f }, { "osc3Mix", 0.273f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.416f }, { "voiceSpread", 0.917f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 1445.6f }, { "filter1Res", 0.374f }, { "filter1EnvAmt", 0.392f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.42f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.15f }, { "env1A", 1.048f }, { "env1D", 2.297f }, { "env1S", 0.83f },
            { "env1R", 2.592f }, { "env2A", 1.151f }, { "env2D", 2.533f }, { "env2S", 0.72f },
            { "env2R", 2.877f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.406f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.259f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.428f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.439f }, { "delayMix", 0.28f }, { "delayTime", 363.2f },
            { "reverbType", 3.0f }, { "reverbMix", 0.576f }, { "reverbDecay", 7.93f }, { "reverbSize", 2.12f }
        }
    });

    // 372: Jupiter Ensemble
    presets.push_back({
        "Jupiter Ensemble", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.504f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.161f }, { "unisonSpread", 0.927f },
            { "osc2Mix", 0.606f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.491f }, { "osc3Mix", 0.34f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.478f }, { "voiceSpread", 0.852f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 2724.0f }, { "filter1Res", 0.221f }, { "filter1EnvAmt", 0.244f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.36f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.24f }, { "env1A", 0.679f }, { "env1D", 1.72f }, { "env1S", 0.83f },
            { "env1R", 3.042f }, { "env2A", 0.862f }, { "env2D", 1.184f }, { "env2S", 0.63f },
            { "env2R", 3.014f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.485f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.293f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.425f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.561f }, { "delayMix", 0.219f }, { "delayTime", 360.9f },
            { "reverbType", 3.0f }, { "reverbMix", 0.557f }, { "reverbDecay", 6.33f }, { "reverbSize", 1.59f }
        }
    });

    // 373: Sweep Chamber
    presets.push_back({
        "Sweep Chamber", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.518f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.284f }, { "unisonSpread", 0.791f },
            { "osc2Mix", 0.636f }, { "osc2Semi", 0.0f }, { "osc2Fine", -10.681f }, { "osc3Mix", 0.258f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.343f }, { "voiceSpread", 0.91f },
            { "filter1Model", 2.0f }, { "filter1Cutoff", 2471.0f }, { "filter1Res", 0.345f }, { "filter1EnvAmt", 0.33f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.18f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.18f }, { "env1A", 0.459f }, { "env1D", 2.04f }, { "env1S", 0.87f },
            { "env1R", 3.42f }, { "env2A", 0.842f }, { "env2D", 2.101f }, { "env2S", 0.78f },
            { "env2R", 1.773f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.362f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.316f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.424f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.525f }, { "delayMix", 0.243f }, { "delayTime", 523.1f },
            { "reverbType", 3.0f }, { "reverbMix", 0.412f }, { "reverbDecay", 3.93f }, { "reverbSize", 1.92f },
            { "semMorph", 0.418f }
        }
    });

    // 374: Oxford Pad
    presets.push_back({
        "Oxford Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.622f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.167f }, { "unisonSpread", 0.909f },
            { "osc2Mix", 0.64f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.978f }, { "osc3Mix", 0.232f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.484f }, { "voiceSpread", 0.815f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 2480.7f }, { "filter1Res", 0.216f }, { "filter1EnvAmt", 0.33f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.28f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.26f }, { "env1A", 1.01f }, { "env1D", 1.583f }, { "env1S", 0.9f },
            { "env1R", 3.481f }, { "env2A", 1.138f }, { "env2D", 2.594f }, { "env2S", 0.6f },
            { "env2R", 1.405f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.456f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.246f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.434f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.588f }, { "delayMix", 0.205f }, { "delayTime", 444.9f },
            { "reverbType", 3.0f }, { "reverbMix", 0.541f }, { "reverbDecay", 5.36f }, { "reverbSize", 1.7f }
        }
    });

    // 375: Blade Atmosphere
    presets.push_back({
        "Blade Atmosphere", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.488f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.243f }, { "unisonSpread", 0.77f },
            { "osc2Mix", 0.734f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.255f }, { "osc3Mix", 0.411f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.448f }, { "voiceSpread", 0.947f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 713.6f }, { "filter1Res", 0.259f }, { "filter1EnvAmt", 0.358f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.41f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.25f }, { "env1A", 0.904f }, { "env1D", 2.336f }, { "env1S", 0.81f },
            { "env1R", 1.947f }, { "env2A", 0.471f }, { "env2D", 2.38f }, { "env2S", 0.76f },
            { "env2R", 2.954f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.384f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.206f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.514f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.294f }, { "delayMix", 0.23f }, { "delayTime", 548.2f },
            { "reverbType", 3.0f }, { "reverbMix", 0.609f }, { "reverbDecay", 10.98f }, { "reverbSize", 2.12f }
        }
    });

    // 376: Lush Mist
    presets.push_back({
        "Lush Mist", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.596f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.295f }, { "unisonSpread", 0.818f },
            { "osc2Mix", 0.629f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.466f }, { "osc3Mix", 0.236f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.675f }, { "voiceSpread", 0.849f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 2870.3f }, { "filter1Res", 0.158f }, { "filter1EnvAmt", 0.414f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.33f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.26f }, { "env1A", 0.443f }, { "env1D", 1.192f }, { "env1S", 0.83f },
            { "env1R", 1.332f }, { "env2A", 0.961f }, { "env2D", 1.51f }, { "env2S", 0.75f },
            { "env2R", 2.48f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.521f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.284f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.554f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.655f }, { "delayMix", 0.286f }, { "delayTime", 412.2f },
            { "reverbType", 3.0f }, { "reverbMix", 0.398f }, { "reverbDecay", 5.25f }, { "reverbSize", 1.41f }
        }
    });

    // 377: SEM Notch Pad
    presets.push_back({
        "SEM Notch Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.295f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.241f }, { "unisonSpread", 0.942f },
            { "osc2Mix", 0.664f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.467f }, { "osc3Mix", 0.347f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.365f }, { "voiceSpread", 0.848f },
            { "filter1Model", 2.0f }, { "filter1Cutoff", 2167.5f }, { "filter1Res", 0.482f }, { "filter1EnvAmt", 0.358f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.25f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.16f }, { "env1A", 0.853f }, { "env1D", 1.265f }, { "env1S", 0.88f },
            { "env1R", 3.258f }, { "env2A", 0.499f }, { "env2D", 2.326f }, { "env2S", 0.6f },
            { "env2R", 1.353f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.549f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.223f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.474f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.489f }, { "delayMix", 0.237f }, { "delayTime", 417.5f },
            { "reverbType", 3.0f }, { "reverbMix", 0.482f }, { "reverbDecay", 6.07f }, { "reverbSize", 1.89f },
            { "semMorph", 0.57f }
        }
    });

    // 378: Ethereal Cosmos
    presets.push_back({
        "Ethereal Cosmos", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.402f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.196f }, { "unisonSpread", 0.906f },
            { "osc2Mix", 0.78f }, { "osc2Semi", 0.0f }, { "osc2Fine", -7.729f }, { "osc3Mix", 0.405f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.387f }, { "voiceSpread", 0.874f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 2705.2f }, { "filter1Res", 0.309f }, { "filter1EnvAmt", 0.262f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.44f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.16f }, { "env1A", 0.705f }, { "env1D", 1.585f }, { "env1S", 0.77f },
            { "env1R", 3.464f }, { "env2A", 1.231f }, { "env2D", 1.868f }, { "env2S", 0.7f },
            { "env2R", 2.87f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.331f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.274f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.464f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.423f }, { "delayMix", 0.213f }, { "delayTime", 433.9f },
            { "reverbType", 3.0f }, { "reverbMix", 0.571f }, { "reverbDecay", 9.96f }, { "reverbSize", 1.74f }
        }
    });

    // 379: Cinematic Omen
    presets.push_back({
        "Cinematic Omen", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.437f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.296f }, { "unisonSpread", 0.945f },
            { "osc2Mix", 0.647f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.066f }, { "osc3Mix", 0.226f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.401f }, { "voiceSpread", 0.932f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 701.9f }, { "filter1Res", 0.258f }, { "filter1EnvAmt", 0.324f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.32f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.27f }, { "env1A", 0.582f }, { "env1D", 1.067f }, { "env1S", 0.77f },
            { "env1R", 1.837f }, { "env2A", 1.041f }, { "env2D", 1.243f }, { "env2S", 0.58f },
            { "env2R", 1.675f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.357f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.247f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.525f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.362f }, { "delayMix", 0.201f }, { "delayTime", 560.9f },
            { "reverbType", 3.0f }, { "reverbMix", 0.51f }, { "reverbDecay", 6.93f }, { "reverbSize", 1.42f }
        }
    });

    // 380: Chorus Breeze
    presets.push_back({
        "Chorus Breeze", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.297f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.298f }, { "unisonSpread", 0.91f },
            { "osc2Mix", 0.642f }, { "osc2Semi", 0.0f }, { "osc2Fine", -4.112f }, { "osc3Mix", 0.258f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.508f }, { "voiceSpread", 0.744f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 2653.8f }, { "filter1Res", 0.167f }, { "filter1EnvAmt", 0.36f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.31f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.31f }, { "env1A", 0.643f }, { "env1D", 2.335f }, { "env1S", 0.79f },
            { "env1R", 2.073f }, { "env2A", 0.886f }, { "env2D", 1.82f }, { "env2S", 0.7f },
            { "env2R", 1.702f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.519f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.307f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.515f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.655f }, { "delayMix", 0.347f }, { "delayTime", 391.8f },
            { "reverbType", 3.0f }, { "reverbMix", 0.4f }, { "reverbDecay", 4.25f }, { "reverbSize", 1.45f }
        }
    });

    // 381: Airy Current
    presets.push_back({
        "Airy Current", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.383f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.181f }, { "unisonSpread", 0.854f },
            { "osc2Mix", 0.653f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.347f }, { "osc3Mix", 0.257f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.385f }, { "voiceSpread", 0.92f },
            { "filter1Model", 5.0f }, { "filter1Cutoff", 2700.6f }, { "filter1Res", 0.415f }, { "filter1EnvAmt", 0.244f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.43f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.13f }, { "env1A", 1.124f }, { "env1D", 1.379f }, { "env1S", 0.81f },
            { "env1R", 2.583f }, { "env2A", 0.483f }, { "env2D", 2.248f }, { "env2S", 0.75f },
            { "env2R", 2.059f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.545f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.332f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.395f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.552f }, { "delayMix", 0.301f }, { "delayTime", 571.9f },
            { "reverbType", 3.0f }, { "reverbMix", 0.429f }, { "reverbDecay", 6.03f }, { "reverbSize", 1.73f },
            { "semMorph", 0.553f }
        }
    });

    // 382: Crystal Expanses
    presets.push_back({
        "Crystal Expanses", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.284f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.184f }, { "unisonSpread", 0.902f },
            { "osc2Mix", 0.606f }, { "osc2Semi", 0.0f }, { "osc2Fine", -9.164f }, { "osc3Mix", 0.299f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.598f }, { "voiceSpread", 0.874f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 2664.1f }, { "filter1Res", 0.242f }, { "filter1EnvAmt", 0.281f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.21f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.15f }, { "env1A", 0.944f }, { "env1D", 1.316f }, { "env1S", 0.76f },
            { "env1R", 2.678f }, { "env2A", 1.14f }, { "env2D", 2.455f }, { "env2S", 0.77f },
            { "env2R", 1.501f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.481f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.325f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.499f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.619f }, { "delayMix", 0.27f }, { "delayTime", 413.3f },
            { "reverbType", 3.0f }, { "reverbMix", 0.521f }, { "reverbDecay", 8.31f }, { "reverbSize", 2.16f }
        }
    });

    // 383: Abyssal Atmosphere
    presets.push_back({
        "Abyssal Atmosphere", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.567f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.213f }, { "unisonSpread", 0.956f },
            { "osc2Mix", 0.653f }, { "osc2Semi", 0.0f }, { "osc2Fine", -6.097f }, { "osc3Mix", 0.404f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.321f }, { "voiceSpread", 0.834f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 1449.8f }, { "filter1Res", 0.264f }, { "filter1EnvAmt", 0.344f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.16f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.3f }, { "env1A", 1.007f }, { "env1D", 1.424f }, { "env1S", 0.85f },
            { "env1R", 1.444f }, { "env2A", 0.973f }, { "env2D", 2.627f }, { "env2S", 0.7f },
            { "env2R", 2.895f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.39f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.325f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.417f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.443f }, { "delayMix", 0.232f }, { "delayTime", 453.5f },
            { "reverbType", 3.0f }, { "reverbMix", 0.48f }, { "reverbDecay", 9.57f }, { "reverbSize", 1.83f }
        }
    });

    // 384: Warm Symphony
    presets.push_back({
        "Warm Symphony", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.391f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.227f }, { "unisonSpread", 0.778f },
            { "osc2Mix", 0.581f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.217f }, { "osc3Mix", 0.403f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.375f }, { "voiceSpread", 0.808f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 2553.9f }, { "filter1Res", 0.273f }, { "filter1EnvAmt", 0.334f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.27f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.25f }, { "env1A", 0.462f }, { "env1D", 2.033f }, { "env1S", 0.78f },
            { "env1R", 3.357f }, { "env2A", 1.381f }, { "env2D", 2.524f }, { "env2S", 0.7f },
            { "env2R", 1.643f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.358f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.199f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.439f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.768f }, { "delayMix", 0.204f }, { "delayTime", 540.7f },
            { "reverbType", 3.0f }, { "reverbMix", 0.555f }, { "reverbDecay", 3.38f }, { "reverbSize", 2.06f }
        }
    });

    // 385: Notch Current
    presets.push_back({
        "Notch Current", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.387f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.234f }, { "unisonSpread", 0.784f },
            { "osc2Mix", 0.78f }, { "osc2Semi", 0.0f }, { "osc2Fine", 2.674f }, { "osc3Mix", 0.29f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.535f }, { "voiceSpread", 0.873f },
            { "filter1Model", 2.0f }, { "filter1Cutoff", 1482.2f }, { "filter1Res", 0.447f }, { "filter1EnvAmt", 0.232f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.38f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.26f }, { "env1A", 1.348f }, { "env1D", 2.169f }, { "env1S", 0.85f },
            { "env1R", 3.047f }, { "env2A", 1.419f }, { "env2D", 2.178f }, { "env2S", 0.62f },
            { "env2R", 2.003f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.333f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.327f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.387f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.364f }, { "delayMix", 0.201f }, { "delayTime", 555.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.399f }, { "reverbDecay", 3.54f }, { "reverbSize", 2.18f },
            { "semMorph", 0.403f }
        }
    });

    // 386: Luminous Oceans
    presets.push_back({
        "Luminous Oceans", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.516f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.182f }, { "unisonSpread", 0.907f },
            { "osc2Mix", 0.772f }, { "osc2Semi", 0.0f }, { "osc2Fine", -4.728f }, { "osc3Mix", 0.419f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.463f }, { "voiceSpread", 0.753f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 4071.4f }, { "filter1Res", 0.246f }, { "filter1EnvAmt", 0.348f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.27f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.17f }, { "env1A", 0.537f }, { "env1D", 2.571f }, { "env1S", 0.9f },
            { "env1R", 2.547f }, { "env2A", 0.464f }, { "env2D", 1.747f }, { "env2S", 0.75f },
            { "env2R", 3.065f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.531f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.302f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.403f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.416f }, { "delayMix", 0.314f }, { "delayTime", 574.5f },
            { "reverbType", 3.0f }, { "reverbMix", 0.631f }, { "reverbDecay", 7.1f }, { "reverbSize", 1.36f }
        }
    });

    // 387: Noir Atmosphere
    presets.push_back({
        "Noir Atmosphere", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.485f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.197f }, { "unisonSpread", 0.902f },
            { "osc2Mix", 0.632f }, { "osc2Semi", 0.0f }, { "osc2Fine", 3.436f }, { "osc3Mix", 0.314f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.389f }, { "voiceSpread", 0.74f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 1142.1f }, { "filter1Res", 0.395f }, { "filter1EnvAmt", 0.353f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.21f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.25f }, { "env1A", 0.776f }, { "env1D", 1.792f }, { "env1S", 0.81f },
            { "env1R", 1.751f }, { "env2A", 0.743f }, { "env2D", 1.45f }, { "env2S", 0.56f },
            { "env2R", 1.258f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.371f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.252f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.471f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.382f }, { "delayMix", 0.211f }, { "delayTime", 491.1f },
            { "reverbType", 3.0f }, { "reverbMix", 0.626f }, { "reverbDecay", 5.82f }, { "reverbSize", 2.03f }
        }
    });

    // 388: Vintage Strings
    presets.push_back({
        "Vintage Strings", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.328f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.197f }, { "unisonSpread", 0.909f },
            { "osc2Mix", 0.705f }, { "osc2Semi", 0.0f }, { "osc2Fine", -2.903f }, { "osc3Mix", 0.346f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.505f }, { "voiceSpread", 0.908f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 2583.4f }, { "filter1Res", 0.233f }, { "filter1EnvAmt", 0.406f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.2f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.17f }, { "env1A", 0.448f }, { "env1D", 1.413f }, { "env1S", 0.84f },
            { "env1R", 1.683f }, { "env2A", 1.015f }, { "env2D", 1.157f }, { "env2S", 0.58f },
            { "env2R", 2.055f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.513f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.194f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.538f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.59f }, { "delayMix", 0.272f }, { "delayTime", 562.7f },
            { "reverbType", 3.0f }, { "reverbMix", 0.471f }, { "reverbDecay", 5.95f }, { "reverbSize", 2.03f }
        }
    });

    // 389: Expander Sky
    presets.push_back({
        "Expander Sky", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.589f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.174f }, { "unisonSpread", 0.835f },
            { "osc2Mix", 0.608f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.364f }, { "osc3Mix", 0.403f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.324f }, { "voiceSpread", 0.937f },
            { "filter1Model", 5.0f }, { "filter1Cutoff", 1552.8f }, { "filter1Res", 0.458f }, { "filter1EnvAmt", 0.302f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.28f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.3f }, { "env1A", 1.132f }, { "env1D", 2.266f }, { "env1S", 0.82f },
            { "env1R", 2.369f }, { "env2A", 1.005f }, { "env2D", 2.514f }, { "env2S", 0.55f },
            { "env2R", 1.927f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.529f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.211f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.416f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.481f }, { "delayMix", 0.249f }, { "delayTime", 380.7f },
            { "reverbType", 3.0f }, { "reverbMix", 0.464f }, { "reverbDecay", 5.9f }, { "reverbSize", 1.59f },
            { "semMorph", 0.337f }
        }
    });

    // 390: Oxford Choir
    presets.push_back({
        "Oxford Choir", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.552f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.245f }, { "unisonSpread", 0.876f },
            { "osc2Mix", 0.606f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.453f }, { "osc3Mix", 0.317f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 7.0f }, { "vintageDrift", 0.601f }, { "voiceSpread", 0.89f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 3603.1f }, { "filter1Res", 0.347f }, { "filter1EnvAmt", 0.256f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.2f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.32f }, { "env1A", 1.068f }, { "env1D", 1.747f }, { "env1S", 0.89f },
            { "env1R", 3.194f }, { "env2A", 0.778f }, { "env2D", 1.833f }, { "env2S", 0.64f },
            { "env2R", 1.711f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.511f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.244f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.407f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.415f }, { "delayMix", 0.276f }, { "delayTime", 572.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.485f }, { "reverbDecay", 9.36f }, { "reverbSize", 2.02f }
        }
    });

    // 391: Dystopian Swarm
    presets.push_back({
        "Dystopian Swarm", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.414f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.204f }, { "unisonSpread", 0.92f },
            { "osc2Mix", 0.718f }, { "osc2Semi", 0.0f }, { "osc2Fine", -9.415f }, { "osc3Mix", 0.263f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.403f }, { "voiceSpread", 0.913f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 1350.3f }, { "filter1Res", 0.386f }, { "filter1EnvAmt", 0.432f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.25f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.09f }, { "env1A", 0.974f }, { "env1D", 1.904f }, { "env1S", 0.75f },
            { "env1R", 3.066f }, { "env2A", 1.224f }, { "env2D", 2.683f }, { "env2S", 0.77f },
            { "env2R", 1.246f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.547f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.266f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.45f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.298f }, { "delayMix", 0.196f }, { "delayTime", 408.9f },
            { "reverbType", 3.0f }, { "reverbMix", 0.742f }, { "reverbDecay", 7.71f }, { "reverbSize", 2.08f }
        }
    });

    // 392: Golden Pillow
    presets.push_back({
        "Golden Pillow", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.53f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.193f }, { "unisonSpread", 0.763f },
            { "osc2Mix", 0.736f }, { "osc2Semi", 0.0f }, { "osc2Fine", -9.984f }, { "osc3Mix", 0.308f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.38f }, { "voiceSpread", 0.749f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 1936.6f }, { "filter1Res", 0.194f }, { "filter1EnvAmt", 0.289f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.38f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.32f }, { "env1A", 1.178f }, { "env1D", 1.289f }, { "env1S", 0.79f },
            { "env1R", 1.777f }, { "env2A", 0.76f }, { "env2D", 1.753f }, { "env2S", 0.58f },
            { "env2R", 3.113f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.302f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.311f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.499f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.605f }, { "delayMix", 0.38f }, { "delayTime", 470.9f },
            { "reverbType", 3.0f }, { "reverbMix", 0.39f }, { "reverbDecay", 5.29f }, { "reverbSize", 1.55f }
        }
    });

    // 393: Morphing Sweep Pad
    presets.push_back({
        "Morphing Sweep Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.431f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.207f }, { "unisonSpread", 0.798f },
            { "osc2Mix", 0.752f }, { "osc2Semi", 0.0f }, { "osc2Fine", -10.025f }, { "osc3Mix", 0.304f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.514f }, { "voiceSpread", 0.857f },
            { "filter1Model", 5.0f }, { "filter1Cutoff", 1472.7f }, { "filter1Res", 0.503f }, { "filter1EnvAmt", 0.316f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.29f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.26f }, { "env1A", 0.572f }, { "env1D", 1.297f }, { "env1S", 0.82f },
            { "env1R", 1.524f }, { "env2A", 0.856f }, { "env2D", 2.347f }, { "env2S", 0.77f },
            { "env2R", 2.587f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.501f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.319f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.539f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.408f }, { "delayMix", 0.353f }, { "delayTime", 460.7f },
            { "reverbType", 3.0f }, { "reverbMix", 0.534f }, { "reverbDecay", 4.58f }, { "reverbSize", 1.99f },
            { "semMorph", 0.328f }
        }
    });

    // 394: Nebula Expanses
    presets.push_back({
        "Nebula Expanses", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.46f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.273f }, { "unisonSpread", 0.954f },
            { "osc2Mix", 0.569f }, { "osc2Semi", 12.0f }, { "osc2Fine", 7.812f }, { "osc3Mix", 0.365f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.466f }, { "voiceSpread", 0.869f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 3656.9f }, { "filter1Res", 0.327f }, { "filter1EnvAmt", 0.431f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.26f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.24f }, { "env1A", 1.314f }, { "env1D", 2.518f }, { "env1S", 0.9f },
            { "env1R", 1.816f }, { "env2A", 0.55f }, { "env2D", 2.716f }, { "env2S", 0.59f },
            { "env2R", 2.487f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.385f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.304f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.531f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.589f }, { "delayMix", 0.273f }, { "delayTime", 395.6f },
            { "reverbType", 3.0f }, { "reverbMix", 0.529f }, { "reverbDecay", 8.13f }, { "reverbSize", 2.16f }
        }
    });

    // 395: Haunted Void
    presets.push_back({
        "Haunted Void", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.556f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.214f }, { "unisonSpread", 0.785f },
            { "osc2Mix", 0.651f }, { "osc2Semi", 0.0f }, { "osc2Fine", -2.184f }, { "osc3Mix", 0.325f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.401f }, { "voiceSpread", 0.91f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 1503.0f }, { "filter1Res", 0.282f }, { "filter1EnvAmt", 0.36f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.34f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.26f }, { "env1A", 0.453f }, { "env1D", 1.875f }, { "env1S", 0.85f },
            { "env1R", 3.322f }, { "env2A", 0.695f }, { "env2D", 2.215f }, { "env2S", 0.7f },
            { "env2R", 3.167f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.353f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.18f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.407f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.417f }, { "delayMix", 0.235f }, { "delayTime", 362.4f },
            { "reverbType", 3.0f }, { "reverbMix", 0.528f }, { "reverbDecay", 5.54f }, { "reverbSize", 1.91f }
        }
    });

    // 396: Warm Breeze
    presets.push_back({
        "Warm Breeze", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.434f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.191f }, { "unisonSpread", 0.884f },
            { "osc2Mix", 0.67f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.574f }, { "osc3Mix", 0.265f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.379f }, { "voiceSpread", 0.789f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1778.8f }, { "filter1Res", 0.165f }, { "filter1EnvAmt", 0.36f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.34f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.28f }, { "env1A", 0.971f }, { "env1D", 1.108f }, { "env1S", 0.76f },
            { "env1R", 3.004f }, { "env2A", 0.544f }, { "env2D", 1.412f }, { "env2S", 0.64f },
            { "env2R", 1.472f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.337f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.348f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.418f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.601f }, { "delayMix", 0.308f }, { "delayTime", 379.1f },
            { "reverbType", 3.0f }, { "reverbMix", 0.566f }, { "reverbDecay", 5.77f }, { "reverbSize", 2.12f }
        }
    });

    // 397: Notch Swell
    presets.push_back({
        "Notch Swell", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.269f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.244f }, { "unisonSpread", 0.785f },
            { "osc2Mix", 0.616f }, { "osc2Semi", 0.0f }, { "osc2Fine", -2.32f }, { "osc3Mix", 0.222f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.551f }, { "voiceSpread", 0.818f },
            { "filter1Model", 2.0f }, { "filter1Cutoff", 2132.2f }, { "filter1Res", 0.541f }, { "filter1EnvAmt", 0.29f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.33f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.13f }, { "env1A", 1.031f }, { "env1D", 2.265f }, { "env1S", 0.89f },
            { "env1R", 2.534f }, { "env2A", 0.477f }, { "env2D", 2.15f }, { "env2S", 0.75f },
            { "env2R", 1.795f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.434f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.224f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.474f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.363f }, { "delayMix", 0.196f }, { "delayTime", 371.6f },
            { "reverbType", 3.0f }, { "reverbMix", 0.452f }, { "reverbDecay", 4.3f }, { "reverbSize", 1.88f },
            { "semMorph", 0.33f }
        }
    });

    // 398: TI2 Shimmer
    presets.push_back({
        "TI2 Shimmer", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.528f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.255f }, { "unisonSpread", 0.9f },
            { "osc2Mix", 0.628f }, { "osc2Semi", 12.0f }, { "osc2Fine", -10.645f }, { "osc3Mix", 0.246f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 7.0f }, { "vintageDrift", 0.448f }, { "voiceSpread", 0.919f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 2205.0f }, { "filter1Res", 0.375f }, { "filter1EnvAmt", 0.27f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.28f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.09f }, { "env1A", 1.047f }, { "env1D", 1.414f }, { "env1S", 0.85f },
            { "env1R", 1.476f }, { "env2A", 0.611f }, { "env2D", 2.681f }, { "env2S", 0.64f },
            { "env2R", 1.677f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.298f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.218f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.399f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.56f }, { "delayMix", 0.297f }, { "delayTime", 398.6f },
            { "reverbType", 3.0f }, { "reverbMix", 0.479f }, { "reverbDecay", 6.14f }, { "reverbSize", 1.81f }
        }
    });

    // 399: Shadow Bed
    presets.push_back({
        "Shadow Bed", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.252f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.219f }, { "unisonSpread", 0.956f },
            { "osc2Mix", 0.789f }, { "osc2Semi", 0.0f }, { "osc2Fine", -3.965f }, { "osc3Mix", 0.232f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.412f }, { "voiceSpread", 0.76f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 818.8f }, { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.251f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.24f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.14f }, { "env1A", 0.49f }, { "env1D", 2.335f }, { "env1S", 0.79f },
            { "env1R", 2.99f }, { "env2A", 0.761f }, { "env2D", 1.71f }, { "env2S", 0.57f },
            { "env2R", 1.631f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.39f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.185f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.511f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.331f }, { "delayMix", 0.338f }, { "delayTime", 393.5f },
            { "reverbType", 3.0f }, { "reverbMix", 0.655f }, { "reverbDecay", 6.4f }, { "reverbSize", 1.51f }
        }
    });

    // 400: Soft Strings
    presets.push_back({
        "Soft Strings", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.294f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.933f },
            { "osc2Mix", 0.708f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.057f }, { "osc3Mix", 0.301f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.59f }, { "voiceSpread", 0.899f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 3130.8f }, { "filter1Res", 0.158f }, { "filter1EnvAmt", 0.393f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.18f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.31f }, { "env1A", 1.251f }, { "env1D", 1.832f }, { "env1S", 0.78f },
            { "env1R", 1.985f }, { "env2A", 0.479f }, { "env2D", 2.352f }, { "env2S", 0.62f },
            { "env2R", 1.94f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.469f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.239f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.531f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.747f }, { "delayMix", 0.18f }, { "delayTime", 530.1f },
            { "reverbType", 3.0f }, { "reverbMix", 0.569f }, { "reverbDecay", 4.31f }, { "reverbSize", 2.15f }
        }
    });

    // 401: Phase Drift
    presets.push_back({
        "Phase Drift", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.606f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.199f }, { "unisonSpread", 0.887f },
            { "osc2Mix", 0.667f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.269f }, { "osc3Mix", 0.292f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.494f }, { "voiceSpread", 0.776f },
            { "filter1Model", 2.0f }, { "filter1Cutoff", 2619.5f }, { "filter1Res", 0.421f }, { "filter1EnvAmt", 0.208f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.33f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.15f }, { "env1A", 0.508f }, { "env1D", 1.688f }, { "env1S", 0.79f },
            { "env1R", 2.088f }, { "env2A", 1.017f }, { "env2D", 2.443f }, { "env2S", 0.63f },
            { "env2R", 1.562f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.288f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.313f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.521f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.555f }, { "delayMix", 0.364f }, { "delayTime", 410.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.481f }, { "reverbDecay", 3.75f }, { "reverbSize", 2.18f },
            { "semMorph", 0.322f }
        }
    });

    // 402: Polar Vista
    presets.push_back({
        "Polar Vista", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.551f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.288f }, { "unisonSpread", 0.854f },
            { "osc2Mix", 0.654f }, { "osc2Semi", 12.0f }, { "osc2Fine", -10.209f }, { "osc3Mix", 0.281f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.328f }, { "voiceSpread", 0.853f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 2195.5f }, { "filter1Res", 0.227f }, { "filter1EnvAmt", 0.416f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.28f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.09f }, { "env1A", 0.888f }, { "env1D", 2.071f }, { "env1S", 0.87f },
            { "env1R", 2.24f }, { "env2A", 0.638f }, { "env2D", 1.349f }, { "env2S", 0.66f },
            { "env2R", 2.629f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.48f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.234f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.509f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.462f }, { "delayMix", 0.358f }, { "delayTime", 527.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.672f }, { "reverbDecay", 6.57f }, { "reverbSize", 1.45f }
        }
    });

    // 403: Haunted Bed
    presets.push_back({
        "Haunted Bed", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.327f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.209f }, { "unisonSpread", 0.848f },
            { "osc2Mix", 0.696f }, { "osc2Semi", 0.0f }, { "osc2Fine", 1.469f }, { "osc3Mix", 0.319f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.362f }, { "voiceSpread", 0.725f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 894.0f }, { "filter1Res", 0.241f }, { "filter1EnvAmt", 0.441f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.12f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.15f }, { "env1A", 0.528f }, { "env1D", 1.348f }, { "env1S", 0.75f },
            { "env1R", 2.335f }, { "env2A", 0.624f }, { "env2D", 1.238f }, { "env2S", 0.59f },
            { "env2R", 1.727f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.384f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.186f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.424f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.432f }, { "delayMix", 0.217f }, { "delayTime", 438.5f },
            { "reverbType", 3.0f }, { "reverbMix", 0.51f }, { "reverbDecay", 8.69f }, { "reverbSize", 1.91f }
        }
    });

    // 404: Chorus Glow II
    presets.push_back({
        "Chorus Glow II", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.457f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.197f }, { "unisonSpread", 0.839f },
            { "osc2Mix", 0.627f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.144f }, { "osc3Mix", 0.287f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.347f }, { "voiceSpread", 0.856f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 2124.1f }, { "filter1Res", 0.151f }, { "filter1EnvAmt", 0.399f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.42f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.2f }, { "env1A", 0.938f }, { "env1D", 2.334f }, { "env1S", 0.88f },
            { "env1R", 2.421f }, { "env2A", 0.645f }, { "env2D", 1.68f }, { "env2S", 0.72f },
            { "env2R", 2.756f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.34f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.302f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.46f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.571f }, { "delayMix", 0.348f }, { "delayTime", 435.9f },
            { "reverbType", 3.0f }, { "reverbMix", 0.507f }, { "reverbDecay", 3.32f }, { "reverbSize", 1.78f }
        }
    });

    // 405: SEM Cloud
    presets.push_back({
        "SEM Cloud", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.396f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.204f }, { "unisonSpread", 0.878f },
            { "osc2Mix", 0.769f }, { "osc2Semi", 0.0f }, { "osc2Fine", -3.619f }, { "osc3Mix", 0.42f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.506f }, { "voiceSpread", 0.877f },
            { "filter1Model", 5.0f }, { "filter1Cutoff", 1671.5f }, { "filter1Res", 0.359f }, { "filter1EnvAmt", 0.362f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.32f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.16f }, { "env1A", 0.614f }, { "env1D", 2.485f }, { "env1S", 0.9f },
            { "env1R", 3.354f }, { "env2A", 0.991f }, { "env2D", 2.699f }, { "env2S", 0.73f },
            { "env2R", 1.815f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.418f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.318f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.402f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.466f }, { "delayMix", 0.325f }, { "delayTime", 480.4f },
            { "reverbType", 3.0f }, { "reverbMix", 0.365f }, { "reverbDecay", 5.97f }, { "reverbSize", 1.64f },
            { "semMorph", 0.583f }
        }
    });

    // 406: Solar Wavetable
    presets.push_back({
        "Solar Wavetable", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.302f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.186f }, { "unisonSpread", 0.883f },
            { "osc2Mix", 0.724f }, { "osc2Semi", 0.0f }, { "osc2Fine", -9.36f }, { "osc3Mix", 0.391f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.342f }, { "voiceSpread", 0.762f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 3727.7f }, { "filter1Res", 0.21f }, { "filter1EnvAmt", 0.294f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.35f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.19f }, { "env1A", 0.807f }, { "env1D", 1.576f }, { "env1S", 0.79f },
            { "env1R", 2.448f }, { "env2A", 1.299f }, { "env2D", 2.42f }, { "env2S", 0.6f },
            { "env2R", 2.392f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.332f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.23f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.401f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.612f }, { "delayMix", 0.356f }, { "delayTime", 449.9f },
            { "reverbType", 3.0f }, { "reverbMix", 0.519f }, { "reverbDecay", 10.08f }, { "reverbSize", 1.93f }
        }
    });

    // 407: Deep Fog
    presets.push_back({
        "Deep Fog", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.323f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.223f }, { "unisonSpread", 0.782f },
            { "osc2Mix", 0.767f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.76f }, { "osc3Mix", 0.385f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.329f }, { "voiceSpread", 0.945f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 1578.7f }, { "filter1Res", 0.397f }, { "filter1EnvAmt", 0.414f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.15f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.25f }, { "env1A", 0.858f }, { "env1D", 1.919f }, { "env1S", 0.75f },
            { "env1R", 3.526f }, { "env2A", 1.384f }, { "env2D", 1.46f }, { "env2S", 0.73f },
            { "env2R", 2.209f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.441f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.336f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.503f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.511f }, { "delayMix", 0.302f }, { "delayTime", 566.3f },
            { "reverbType", 3.0f }, { "reverbMix", 0.635f }, { "reverbDecay", 7.17f }, { "reverbSize", 1.96f }
        }
    });

    // 408: Jupiter Glow
    presets.push_back({
        "Jupiter Glow", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.632f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.178f }, { "unisonSpread", 0.917f },
            { "osc2Mix", 0.729f }, { "osc2Semi", 0.0f }, { "osc2Fine", -3.362f }, { "osc3Mix", 0.409f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.68f }, { "voiceSpread", 0.74f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1703.4f }, { "filter1Res", 0.163f }, { "filter1EnvAmt", 0.41f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.14f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.31f }, { "env1A", 0.406f }, { "env1D", 1.272f }, { "env1S", 0.83f },
            { "env1R", 3.323f }, { "env2A", 1.054f }, { "env2D", 2.634f }, { "env2S", 0.63f },
            { "env2R", 2.611f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.408f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.299f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.393f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.637f }, { "delayMix", 0.358f }, { "delayTime", 570.6f },
            { "reverbType", 3.0f }, { "reverbMix", 0.532f }, { "reverbDecay", 6.25f }, { "reverbSize", 1.76f }
        }
    });

    // 409: Celestial Chamber
    presets.push_back({
        "Celestial Chamber", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.44f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.191f }, { "unisonSpread", 0.949f },
            { "osc2Mix", 0.669f }, { "osc2Semi", 0.0f }, { "osc2Fine", 0.075f }, { "osc3Mix", 0.222f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.362f }, { "voiceSpread", 0.848f },
            { "filter1Model", 5.0f }, { "filter1Cutoff", 2445.6f }, { "filter1Res", 0.406f }, { "filter1EnvAmt", 0.239f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.18f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.31f }, { "env1A", 1.077f }, { "env1D", 2.446f }, { "env1S", 0.9f },
            { "env1R", 1.893f }, { "env2A", 0.948f }, { "env2D", 1.371f }, { "env2S", 0.69f },
            { "env2R", 2.897f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.471f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.199f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.409f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.522f }, { "delayMix", 0.249f }, { "delayTime", 401.8f },
            { "reverbType", 3.0f }, { "reverbMix", 0.436f }, { "reverbDecay", 4.87f }, { "reverbSize", 1.42f },
            { "semMorph", 0.446f }
        }
    });

    // 410: Astral Veil
    presets.push_back({
        "Astral Veil", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.585f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.248f }, { "unisonSpread", 0.929f },
            { "osc2Mix", 0.72f }, { "osc2Semi", 12.0f }, { "osc2Fine", 5.883f }, { "osc3Mix", 0.343f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.657f }, { "voiceSpread", 0.859f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 2813.1f }, { "filter1Res", 0.313f }, { "filter1EnvAmt", 0.35f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.2f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.28f }, { "env1A", 1.119f }, { "env1D", 2.355f }, { "env1S", 0.77f },
            { "env1R", 1.867f }, { "env2A", 1.26f }, { "env2D", 2.736f }, { "env2S", 0.76f },
            { "env2R", 1.65f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.46f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.347f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.506f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.509f }, { "delayMix", 0.264f }, { "delayTime", 525.7f },
            { "reverbType", 3.0f }, { "reverbMix", 0.698f }, { "reverbDecay", 9.39f }, { "reverbSize", 1.68f }
        }
    });

    // 411: Eclipse Void
    presets.push_back({
        "Eclipse Void", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.599f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.294f }, { "unisonSpread", 0.845f },
            { "osc2Mix", 0.655f }, { "osc2Semi", 0.0f }, { "osc2Fine", 0.154f }, { "osc3Mix", 0.401f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.455f }, { "voiceSpread", 0.793f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 1331.8f }, { "filter1Res", 0.376f }, { "filter1EnvAmt", 0.364f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.2f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.2f }, { "env1A", 1.145f }, { "env1D", 2.534f }, { "env1S", 0.81f },
            { "env1R", 2.795f }, { "env2A", 0.748f }, { "env2D", 2.553f }, { "env2S", 0.57f },
            { "env2R", 2.66f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.475f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.335f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.481f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.334f }, { "delayMix", 0.193f }, { "delayTime", 361.3f },
            { "reverbType", 3.0f }, { "reverbMix", 0.526f }, { "reverbDecay", 10.64f }, { "reverbSize", 1.73f }
        }
    });

    // 412: Golden Symphony
    presets.push_back({
        "Golden Symphony", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.406f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.167f }, { "unisonSpread", 0.818f },
            { "osc2Mix", 0.626f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.16f }, { "osc3Mix", 0.226f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.456f }, { "voiceSpread", 0.912f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 2072.1f }, { "filter1Res", 0.169f }, { "filter1EnvAmt", 0.304f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.21f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.3f }, { "env1A", 0.707f }, { "env1D", 1.183f }, { "env1S", 0.86f },
            { "env1R", 3.188f }, { "env2A", 1.216f }, { "env2D", 1.387f }, { "env2S", 0.53f },
            { "env2R", 2.001f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.366f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.288f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.473f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.695f }, { "delayMix", 0.301f }, { "delayTime", 438.2f },
            { "reverbType", 3.0f }, { "reverbMix", 0.421f }, { "reverbDecay", 6.26f }, { "reverbSize", 1.78f }
        }
    });

    // 413: Expander Chamber
    presets.push_back({
        "Expander Chamber", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.504f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.234f }, { "unisonSpread", 0.787f },
            { "osc2Mix", 0.718f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.697f }, { "osc3Mix", 0.325f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.566f }, { "voiceSpread", 0.829f },
            { "filter1Model", 5.0f }, { "filter1Cutoff", 1397.3f }, { "filter1Res", 0.49f }, { "filter1EnvAmt", 0.379f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.33f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.14f }, { "env1A", 0.809f }, { "env1D", 1.96f }, { "env1S", 0.83f },
            { "env1R", 1.968f }, { "env2A", 1.184f }, { "env2D", 1.683f }, { "env2S", 0.59f },
            { "env2R", 2.568f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.514f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.229f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.474f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.545f }, { "delayMix", 0.232f }, { "delayTime", 467.3f },
            { "reverbType", 3.0f }, { "reverbMix", 0.41f }, { "reverbDecay", 5.04f }, { "reverbSize", 1.56f },
            { "semMorph", 0.44f }
        }
    });

    // 414: Oxford Cosmos
    presets.push_back({
        "Oxford Cosmos", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.474f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.161f }, { "unisonSpread", 0.85f },
            { "osc2Mix", 0.657f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.272f }, { "osc3Mix", 0.238f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.563f }, { "voiceSpread", 0.919f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 3145.8f }, { "filter1Res", 0.331f }, { "filter1EnvAmt", 0.288f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.4f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.27f }, { "env1A", 1.29f }, { "env1D", 1.62f }, { "env1S", 0.9f },
            { "env1R", 3.403f }, { "env2A", 0.569f }, { "env2D", 2.665f }, { "env2S", 0.65f },
            { "env2R", 2.102f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.438f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.313f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.429f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.547f }, { "delayMix", 0.261f }, { "delayTime", 378.5f },
            { "reverbType", 3.0f }, { "reverbMix", 0.649f }, { "reverbDecay", 9.11f }, { "reverbSize", 2.1f }
        }
    });

    // 415: Deep Monolith
    presets.push_back({
        "Deep Monolith", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.426f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.295f }, { "unisonSpread", 0.913f },
            { "osc2Mix", 0.65f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.543f }, { "osc3Mix", 0.418f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.61f }, { "voiceSpread", 0.847f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 990.7f }, { "filter1Res", 0.328f }, { "filter1EnvAmt", 0.296f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.29f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.26f }, { "env1A", 0.482f }, { "env1D", 2.184f }, { "env1S", 0.77f },
            { "env1R", 1.977f }, { "env2A", 1.277f }, { "env2D", 1.487f }, { "env2S", 0.71f },
            { "env2R", 2.238f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.49f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.263f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.529f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.293f }, { "delayMix", 0.206f }, { "delayTime", 398.9f },
            { "reverbType", 3.0f }, { "reverbMix", 0.629f }, { "reverbDecay", 6.51f }, { "reverbSize", 1.38f }
        }
    });

    // 416: Velvet Haze
    presets.push_back({
        "Velvet Haze", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.496f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.222f }, { "unisonSpread", 0.812f },
            { "osc2Mix", 0.644f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.066f }, { "osc3Mix", 0.294f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.566f }, { "voiceSpread", 0.756f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 2029.3f }, { "filter1Res", 0.149f }, { "filter1EnvAmt", 0.239f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.44f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.31f }, { "env1A", 1.117f }, { "env1D", 1.991f }, { "env1S", 0.85f },
            { "env1R", 2.205f }, { "env2A", 1.074f }, { "env2D", 1.805f }, { "env2S", 0.72f },
            { "env2R", 2.676f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.418f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.338f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.469f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.525f }, { "delayMix", 0.281f }, { "delayTime", 555.8f },
            { "reverbType", 3.0f }, { "reverbMix", 0.562f }, { "reverbDecay", 6.39f }, { "reverbSize", 1.67f }
        }
    });

    // 417: Sweep Chamber I
    presets.push_back({
        "Sweep Chamber I", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.429f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.201f }, { "unisonSpread", 0.925f },
            { "osc2Mix", 0.776f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.993f }, { "osc3Mix", 0.315f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.427f }, { "voiceSpread", 0.885f },
            { "filter1Model", 2.0f }, { "filter1Cutoff", 1734.1f }, { "filter1Res", 0.487f }, { "filter1EnvAmt", 0.331f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.37f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.23f }, { "env1A", 0.496f }, { "env1D", 1.317f }, { "env1S", 0.91f },
            { "env1R", 1.854f }, { "env2A", 0.931f }, { "env2D", 1.345f }, { "env2S", 0.52f },
            { "env2R", 2.46f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.315f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.352f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.49f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.538f }, { "delayMix", 0.378f }, { "delayTime", 469.3f },
            { "reverbType", 3.0f }, { "reverbMix", 0.517f }, { "reverbDecay", 4.94f }, { "reverbSize", 1.58f },
            { "semMorph", 0.587f }
        }
    });

    // 418: Astral Shimmer
    presets.push_back({
        "Astral Shimmer", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.459f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.295f }, { "unisonSpread", 0.793f },
            { "osc2Mix", 0.633f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.948f }, { "osc3Mix", 0.25f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 7.0f }, { "vintageDrift", 0.335f }, { "voiceSpread", 0.892f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 3708.7f }, { "filter1Res", 0.243f }, { "filter1EnvAmt", 0.352f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.19f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.28f }, { "env1A", 0.393f }, { "env1D", 1.25f }, { "env1S", 0.84f },
            { "env1R", 2.792f }, { "env2A", 0.937f }, { "env2D", 1.109f }, { "env2S", 0.53f },
            { "env2R", 1.716f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.404f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.346f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.429f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.604f }, { "delayMix", 0.304f }, { "delayTime", 556.6f },
            { "reverbType", 3.0f }, { "reverbMix", 0.576f }, { "reverbDecay", 9.04f }, { "reverbSize", 1.93f }
        }
    });

    // 419: Shadow Void
    presets.push_back({
        "Shadow Void", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.388f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.234f }, { "unisonSpread", 0.803f },
            { "osc2Mix", 0.582f }, { "osc2Semi", 0.0f }, { "osc2Fine", 1.214f }, { "osc3Mix", 0.225f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.467f }, { "voiceSpread", 0.743f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 766.2f }, { "filter1Res", 0.31f }, { "filter1EnvAmt", 0.261f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.23f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.24f }, { "env1A", 0.888f }, { "env1D", 1.179f }, { "env1S", 0.78f },
            { "env1R", 1.311f }, { "env2A", 1.481f }, { "env2D", 1.72f }, { "env2S", 0.53f },
            { "env2R", 1.289f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.544f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.296f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.506f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.391f }, { "delayMix", 0.309f }, { "delayTime", 578.4f },
            { "reverbType", 3.0f }, { "reverbMix", 0.521f }, { "reverbDecay", 8.0f }, { "reverbSize", 1.8f }
        }
    });

    // 420: Soft Strings I
    presets.push_back({
        "Soft Strings I", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.543f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.29f }, { "unisonSpread", 0.777f },
            { "osc2Mix", 0.642f }, { "osc2Semi", 0.0f }, { "osc2Fine", -9.963f }, { "osc3Mix", 0.38f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.447f }, { "voiceSpread", 0.723f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 2140.2f }, { "filter1Res", 0.269f }, { "filter1EnvAmt", 0.224f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.23f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.18f }, { "env1A", 0.387f }, { "env1D", 1.142f }, { "env1S", 0.86f },
            { "env1R", 2.956f }, { "env2A", 0.504f }, { "env2D", 2.45f }, { "env2S", 0.59f },
            { "env2R", 1.62f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.354f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.342f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.488f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.757f }, { "delayMix", 0.219f }, { "delayTime", 414.9f },
            { "reverbType", 3.0f }, { "reverbMix", 0.472f }, { "reverbDecay", 3.43f }, { "reverbSize", 1.73f }
        }
    });

    // 421: Matrix Halo
    presets.push_back({
        "Matrix Halo", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.604f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.192f }, { "unisonSpread", 0.839f },
            { "osc2Mix", 0.561f }, { "osc2Semi", 0.0f }, { "osc2Fine", -6.38f }, { "osc3Mix", 0.28f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.402f }, { "voiceSpread", 0.803f },
            { "filter1Model", 5.0f }, { "filter1Cutoff", 2684.5f }, { "filter1Res", 0.344f }, { "filter1EnvAmt", 0.307f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.35f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.28f }, { "env1A", 0.817f }, { "env1D", 1.274f }, { "env1S", 0.91f },
            { "env1R", 2.633f }, { "env2A", 1.068f }, { "env2D", 1.825f }, { "env2S", 0.58f },
            { "env2R", 2.87f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.302f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.272f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.541f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.484f }, { "delayMix", 0.197f }, { "delayTime", 575.4f },
            { "reverbType", 3.0f }, { "reverbMix", 0.38f }, { "reverbDecay", 5.43f }, { "reverbSize", 2.04f },
            { "semMorph", 0.363f }
        }
    });

    // 422: Arctic Choir
    presets.push_back({
        "Arctic Choir", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.432f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.295f }, { "unisonSpread", 0.801f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.132f }, { "osc3Mix", 0.319f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.546f }, { "voiceSpread", 0.792f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 3289.2f }, { "filter1Res", 0.335f }, { "filter1EnvAmt", 0.343f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.44f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.19f }, { "env1A", 0.778f }, { "env1D", 2.242f }, { "env1S", 0.8f },
            { "env1R", 2.356f }, { "env2A", 0.502f }, { "env2D", 2.195f }, { "env2S", 0.58f },
            { "env2R", 2.424f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.393f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.242f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.497f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.413f }, { "delayMix", 0.323f }, { "delayTime", 455.2f },
            { "reverbType", 3.0f }, { "reverbMix", 0.475f }, { "reverbDecay", 7.85f }, { "reverbSize", 1.69f }
        }
    });

    // 423: Dystopian Tension
    presets.push_back({
        "Dystopian Tension", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.544f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.26f }, { "unisonSpread", 0.914f },
            { "osc2Mix", 0.741f }, { "osc2Semi", 0.0f }, { "osc2Fine", -1.993f }, { "osc3Mix", 0.282f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.643f }, { "voiceSpread", 0.937f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 906.1f }, { "filter1Res", 0.379f }, { "filter1EnvAmt", 0.434f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.26f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.23f }, { "env1A", 0.668f }, { "env1D", 2.469f }, { "env1S", 0.75f },
            { "env1R", 2.986f }, { "env2A", 1.101f }, { "env2D", 1.978f }, { "env2S", 0.75f },
            { "env2R", 2.945f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.495f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.285f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.472f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.511f }, { "delayMix", 0.321f }, { "delayTime", 438.7f },
            { "reverbType", 3.0f }, { "reverbMix", 0.672f }, { "reverbDecay", 9.36f }, { "reverbSize", 1.4f }
        }
    });

    // 424: Soft Ensemble
    presets.push_back({
        "Soft Ensemble", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.472f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.241f }, { "unisonSpread", 0.823f },
            { "osc2Mix", 0.718f }, { "osc2Semi", 0.0f }, { "osc2Fine", -10.854f }, { "osc3Mix", 0.344f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.487f }, { "voiceSpread", 0.801f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 2775.2f }, { "filter1Res", 0.239f }, { "filter1EnvAmt", 0.35f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.37f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.26f }, { "env1A", 1.194f }, { "env1D", 2.096f }, { "env1S", 0.88f },
            { "env1R", 3.165f }, { "env2A", 1.2f }, { "env2D", 1.546f }, { "env2S", 0.67f },
            { "env2R", 2.729f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.393f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.271f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.393f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.698f }, { "delayMix", 0.325f }, { "delayTime", 566.3f },
            { "reverbType", 3.0f }, { "reverbMix", 0.405f }, { "reverbDecay", 4.35f }, { "reverbSize", 1.37f }
        }
    });

    // 425: SEM Swell
    presets.push_back({
        "SEM Swell", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.64f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.218f }, { "unisonSpread", 0.941f },
            { "osc2Mix", 0.688f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.356f }, { "osc3Mix", 0.336f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.607f }, { "voiceSpread", 0.777f },
            { "filter1Model", 5.0f }, { "filter1Cutoff", 2581.1f }, { "filter1Res", 0.531f }, { "filter1EnvAmt", 0.24f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.15f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.17f }, { "env1A", 0.567f }, { "env1D", 1.408f }, { "env1S", 0.88f },
            { "env1R", 2.62f }, { "env2A", 1.076f }, { "env2D", 1.803f }, { "env2S", 0.69f },
            { "env2R", 1.995f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.456f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.299f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.524f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.442f }, { "delayMix", 0.359f }, { "delayTime", 422.6f },
            { "reverbType", 3.0f }, { "reverbMix", 0.379f }, { "reverbDecay", 4.53f }, { "reverbSize", 1.53f },
            { "semMorph", 0.527f }
        }
    });

    // 426: Luminous Veil
    presets.push_back({
        "Luminous Veil", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.593f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.287f }, { "unisonSpread", 0.752f },
            { "osc2Mix", 0.727f }, { "osc2Semi", 12.0f }, { "osc2Fine", -9.496f }, { "osc3Mix", 0.377f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.527f }, { "voiceSpread", 0.91f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 2801.3f }, { "filter1Res", 0.31f }, { "filter1EnvAmt", 0.404f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.37f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.32f }, { "env1A", 1.222f }, { "env1D", 1.251f }, { "env1S", 0.88f },
            { "env1R", 1.886f }, { "env2A", 1.248f }, { "env2D", 2.426f }, { "env2S", 0.58f },
            { "env2R", 1.146f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.489f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.249f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.408f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.601f }, { "delayMix", 0.308f }, { "delayTime", 461.8f },
            { "reverbType", 3.0f }, { "reverbMix", 0.472f }, { "reverbDecay", 8.87f }, { "reverbSize", 1.98f }
        }
    });

    // 427: Storm Swell
    presets.push_back({
        "Storm Swell", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.314f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.297f }, { "unisonSpread", 0.949f },
            { "osc2Mix", 0.561f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.734f }, { "osc3Mix", 0.236f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.613f }, { "voiceSpread", 0.908f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 939.2f }, { "filter1Res", 0.364f }, { "filter1EnvAmt", 0.362f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.43f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.16f }, { "env1A", 1.054f }, { "env1D", 1.889f }, { "env1S", 0.87f },
            { "env1R", 1.509f }, { "env2A", 1.433f }, { "env2D", 2.112f }, { "env2S", 0.78f },
            { "env2R", 3.017f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.417f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.208f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.453f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.479f }, { "delayMix", 0.201f }, { "delayTime", 478.1f },
            { "reverbType", 3.0f }, { "reverbMix", 0.498f }, { "reverbDecay", 8.4f }, { "reverbSize", 1.77f }
        }
    });

    // 428: Sunset Horizon
    presets.push_back({
        "Sunset Horizon", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.28f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.273f }, { "unisonSpread", 0.918f },
            { "osc2Mix", 0.634f }, { "osc2Semi", 0.0f }, { "osc2Fine", -10.5f }, { "osc3Mix", 0.418f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.632f }, { "voiceSpread", 0.733f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 2754.2f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.234f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.27f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.25f }, { "env1A", 1.047f }, { "env1D", 1.737f }, { "env1S", 0.76f },
            { "env1R", 2.407f }, { "env2A", 0.824f }, { "env2D", 2.176f }, { "env2S", 0.59f },
            { "env2R", 1.129f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.521f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.285f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.504f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.481f }, { "delayMix", 0.355f }, { "delayTime", 465.3f },
            { "reverbType", 3.0f }, { "reverbMix", 0.541f }, { "reverbDecay", 5.56f }, { "reverbSize", 1.5f }
        }
    });

    // 429: SEM Cloud I
    presets.push_back({
        "SEM Cloud I", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.595f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.19f }, { "unisonSpread", 0.864f },
            { "osc2Mix", 0.721f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.748f }, { "osc3Mix", 0.237f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.469f }, { "voiceSpread", 0.801f },
            { "filter1Model", 2.0f }, { "filter1Cutoff", 1619.9f }, { "filter1Res", 0.396f }, { "filter1EnvAmt", 0.315f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.15f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.11f }, { "env1A", 0.981f }, { "env1D", 1.987f }, { "env1S", 0.91f },
            { "env1R", 2.835f }, { "env2A", 1.231f }, { "env2D", 1.694f }, { "env2S", 0.73f },
            { "env2R", 3.03f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.35f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.252f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.496f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.365f }, { "delayMix", 0.325f }, { "delayTime", 372.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.415f }, { "reverbDecay", 4.85f }, { "reverbSize", 1.96f },
            { "semMorph", 0.566f }
        }
    });

    // 430: Spectral Sanctuary
    presets.push_back({
        "Spectral Sanctuary", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.648f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.201f }, { "unisonSpread", 0.828f },
            { "osc2Mix", 0.75f }, { "osc2Semi", 0.0f }, { "osc2Fine", -1.954f }, { "osc3Mix", 0.373f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.345f }, { "voiceSpread", 0.874f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 2498.7f }, { "filter1Res", 0.288f }, { "filter1EnvAmt", 0.368f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.38f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.13f }, { "env1A", 0.618f }, { "env1D", 1.472f }, { "env1S", 0.91f },
            { "env1R", 2.423f }, { "env2A", 1.095f }, { "env2D", 1.208f }, { "env2S", 0.59f },
            { "env2R", 2.905f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.419f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.259f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.432f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.389f }, { "delayMix", 0.247f }, { "delayTime", 405.9f },
            { "reverbType", 3.0f }, { "reverbMix", 0.548f }, { "reverbDecay", 8.27f }, { "reverbSize", 1.78f }
        }
    });

    // 431: Blade Pad
    presets.push_back({
        "Blade Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.278f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.218f }, { "unisonSpread", 0.824f },
            { "osc2Mix", 0.618f }, { "osc2Semi", 0.0f }, { "osc2Fine", -4.283f }, { "osc3Mix", 0.403f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.606f }, { "voiceSpread", 0.763f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 1640.9f }, { "filter1Res", 0.359f }, { "filter1EnvAmt", 0.376f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.15f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.27f }, { "env1A", 0.808f }, { "env1D", 1.793f }, { "env1S", 0.77f },
            { "env1R", 3.265f }, { "env2A", 0.574f }, { "env2D", 1.903f }, { "env2S", 0.56f },
            { "env2R", 2.409f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.532f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.192f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.473f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.346f }, { "delayMix", 0.254f }, { "delayTime", 510.8f },
            { "reverbType", 3.0f }, { "reverbMix", 0.7f }, { "reverbDecay", 7.57f }, { "reverbSize", 1.7f }
        }
    });

    // 432: Golden Glow
    presets.push_back({
        "Golden Glow", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.284f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.295f }, { "unisonSpread", 0.771f },
            { "osc2Mix", 0.7f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.599f }, { "osc3Mix", 0.224f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.576f }, { "voiceSpread", 0.939f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 2848.2f }, { "filter1Res", 0.256f }, { "filter1EnvAmt", 0.337f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.14f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.31f }, { "env1A", 0.776f }, { "env1D", 2.562f }, { "env1S", 0.82f },
            { "env1R", 2.914f }, { "env2A", 1.281f }, { "env2D", 1.556f }, { "env2S", 0.76f },
            { "env2R", 2.188f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.391f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.276f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.451f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.675f }, { "delayMix", 0.206f }, { "delayTime", 553.8f },
            { "reverbType", 3.0f }, { "reverbMix", 0.381f }, { "reverbDecay", 3.98f }, { "reverbSize", 1.76f }
        }
    });

    // 433: Prism Morph
    presets.push_back({
        "Prism Morph", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.622f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.169f }, { "unisonSpread", 0.851f },
            { "osc2Mix", 0.691f }, { "osc2Semi", 0.0f }, { "osc2Fine", -7.44f }, { "osc3Mix", 0.228f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.542f }, { "voiceSpread", 0.79f },
            { "filter1Model", 5.0f }, { "filter1Cutoff", 2153.2f }, { "filter1Res", 0.463f }, { "filter1EnvAmt", 0.229f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.2f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.17f }, { "env1A", 1.165f }, { "env1D", 1.412f }, { "env1S", 0.86f },
            { "env1R", 1.961f }, { "env2A", 1.315f }, { "env2D", 2.044f }, { "env2S", 0.71f },
            { "env2R", 1.427f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.292f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.34f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.443f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.487f }, { "delayMix", 0.337f }, { "delayTime", 380.4f },
            { "reverbType", 3.0f }, { "reverbMix", 0.37f }, { "reverbDecay", 5.29f }, { "reverbSize", 1.75f },
            { "semMorph", 0.361f }
        }
    });

    // 434: TI2 Choir
    presets.push_back({
        "TI2 Choir", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.582f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.199f }, { "unisonSpread", 0.878f },
            { "osc2Mix", 0.676f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.917f }, { "osc3Mix", 0.409f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.675f }, { "voiceSpread", 0.75f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 4073.0f }, { "filter1Res", 0.324f }, { "filter1EnvAmt", 0.379f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.42f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.2f }, { "env1A", 1.04f }, { "env1D", 2.076f }, { "env1S", 0.82f },
            { "env1R", 2.807f }, { "env2A", 1.446f }, { "env2D", 2.736f }, { "env2S", 0.68f },
            { "env2R", 2.258f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.475f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.354f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.438f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.55f }, { "delayMix", 0.285f }, { "delayTime", 452.2f },
            { "reverbType", 3.0f }, { "reverbMix", 0.615f }, { "reverbDecay", 6.64f }, { "reverbSize", 1.91f }
        }
    });

    // 435: Subterranean Monolith
    presets.push_back({
        "Subterranean Monolith", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.539f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.17f }, { "unisonSpread", 0.769f },
            { "osc2Mix", 0.568f }, { "osc2Semi", 0.0f }, { "osc2Fine", -7.942f }, { "osc3Mix", 0.26f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.479f }, { "voiceSpread", 0.903f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 1235.6f }, { "filter1Res", 0.4f }, { "filter1EnvAmt", 0.328f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.14f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.22f }, { "env1A", 1.204f }, { "env1D", 2.36f }, { "env1S", 0.83f },
            { "env1R", 1.237f }, { "env2A", 1.44f }, { "env2D", 2.6f }, { "env2S", 0.58f },
            { "env2R", 1.268f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.342f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.329f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.522f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.438f }, { "delayMix", 0.259f }, { "delayTime", 492.1f },
            { "reverbType", 3.0f }, { "reverbMix", 0.63f }, { "reverbDecay", 9.64f }, { "reverbSize", 2.04f }
        }
    });

    // 436: Sunset Pad
    presets.push_back({
        "Sunset Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.407f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.208f }, { "unisonSpread", 0.846f },
            { "osc2Mix", 0.741f }, { "osc2Semi", 0.0f }, { "osc2Fine", -9.739f }, { "osc3Mix", 0.286f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.561f }, { "voiceSpread", 0.894f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 2568.1f }, { "filter1Res", 0.277f }, { "filter1EnvAmt", 0.238f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.41f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.21f }, { "env1A", 0.803f }, { "env1D", 2.367f }, { "env1S", 0.9f },
            { "env1R", 1.439f }, { "env2A", 0.965f }, { "env2D", 1.511f }, { "env2S", 0.54f },
            { "env2R", 2.967f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.549f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.192f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.439f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.639f }, { "delayMix", 0.251f }, { "delayTime", 411.1f },
            { "reverbType", 3.0f }, { "reverbMix", 0.447f }, { "reverbDecay", 5.12f }, { "reverbSize", 2.04f }
        }
    });

    // 437: Floating Wave
    presets.push_back({
        "Floating Wave", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.533f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.241f }, { "unisonSpread", 0.877f },
            { "osc2Mix", 0.741f }, { "osc2Semi", 0.0f }, { "osc2Fine", -2.155f }, { "osc3Mix", 0.401f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.491f }, { "voiceSpread", 0.723f },
            { "filter1Model", 2.0f }, { "filter1Cutoff", 1697.9f }, { "filter1Res", 0.422f }, { "filter1EnvAmt", 0.336f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.43f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.26f }, { "env1A", 0.985f }, { "env1D", 2.201f }, { "env1S", 0.78f },
            { "env1R", 1.798f }, { "env2A", 0.587f }, { "env2D", 1.104f }, { "env2S", 0.52f },
            { "env2R", 2.909f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.314f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.273f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.494f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.444f }, { "delayMix", 0.265f }, { "delayTime", 487.5f },
            { "reverbType", 3.0f }, { "reverbMix", 0.406f }, { "reverbDecay", 6.65f }, { "reverbSize", 1.81f },
            { "semMorph", 0.41f }
        }
    });

    // 438: Astral Oceans
    presets.push_back({
        "Astral Oceans", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.341f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.237f }, { "unisonSpread", 0.939f },
            { "osc2Mix", 0.714f }, { "osc2Semi", 0.0f }, { "osc2Fine", -2.198f }, { "osc3Mix", 0.328f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 7.0f }, { "vintageDrift", 0.5f }, { "voiceSpread", 0.948f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 2302.3f }, { "filter1Res", 0.376f }, { "filter1EnvAmt", 0.301f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.32f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.16f }, { "env1A", 1.156f }, { "env1D", 1.379f }, { "env1S", 0.8f },
            { "env1R", 3.09f }, { "env2A", 0.94f }, { "env2D", 2.082f }, { "env2S", 0.63f },
            { "env2R", 1.104f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.431f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.319f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.495f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.406f }, { "delayMix", 0.229f }, { "delayTime", 529.5f },
            { "reverbType", 3.0f }, { "reverbMix", 0.691f }, { "reverbDecay", 8.4f }, { "reverbSize", 1.47f }
        }
    });

    // 439: Subterranean Swarm
    presets.push_back({
        "Subterranean Swarm", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.295f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.284f }, { "unisonSpread", 0.93f },
            { "osc2Mix", 0.64f }, { "osc2Semi", 0.0f }, { "osc2Fine", -8.28f }, { "osc3Mix", 0.343f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.469f }, { "voiceSpread", 0.869f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 692.5f }, { "filter1Res", 0.376f }, { "filter1EnvAmt", 0.457f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.38f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.2f }, { "env1A", 1.013f }, { "env1D", 1.69f }, { "env1S", 0.84f },
            { "env1R", 2.435f }, { "env2A", 1.035f }, { "env2D", 2.109f }, { "env2S", 0.69f },
            { "env2R", 2.241f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.446f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.326f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.55f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.344f }, { "delayMix", 0.335f }, { "delayTime", 531.3f },
            { "reverbType", 3.0f }, { "reverbMix", 0.514f }, { "reverbDecay", 7.97f }, { "reverbSize", 1.5f }
        }
    });

    // 440: Velvet Pillow
    presets.push_back({
        "Velvet Pillow", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.442f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.209f }, { "unisonSpread", 0.888f },
            { "osc2Mix", 0.628f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.41f }, { "osc3Mix", 0.365f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.334f }, { "voiceSpread", 0.939f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1533.9f }, { "filter1Res", 0.269f }, { "filter1EnvAmt", 0.338f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.34f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.24f }, { "env1A", 0.949f }, { "env1D", 2.222f }, { "env1S", 0.76f },
            { "env1R", 3.013f }, { "env2A", 0.731f }, { "env2D", 1.59f }, { "env2S", 0.68f },
            { "env2R", 2.175f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.314f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.309f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.525f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.655f }, { "delayMix", 0.377f }, { "delayTime", 566.7f },
            { "reverbType", 3.0f }, { "reverbMix", 0.539f }, { "reverbDecay", 4.07f }, { "reverbSize", 1.81f }
        }
    });

    // 441: Prism Swell
    presets.push_back({
        "Prism Swell", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.344f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.794f },
            { "osc2Mix", 0.759f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.331f }, { "osc3Mix", 0.312f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.351f }, { "voiceSpread", 0.915f },
            { "filter1Model", 2.0f }, { "filter1Cutoff", 2669.2f }, { "filter1Res", 0.448f }, { "filter1EnvAmt", 0.253f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.14f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.13f }, { "env1A", 0.362f }, { "env1D", 1.854f }, { "env1S", 0.83f },
            { "env1R", 1.486f }, { "env2A", 1.453f }, { "env2D", 2.771f }, { "env2S", 0.61f },
            { "env2R", 1.697f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.382f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.207f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.405f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.483f }, { "delayMix", 0.375f }, { "delayTime", 375.7f },
            { "reverbType", 3.0f }, { "reverbMix", 0.526f }, { "reverbDecay", 4.34f }, { "reverbSize", 1.9f },
            { "semMorph", 0.563f }
        }
    });

    // 442: Glass Shimmer
    presets.push_back({
        "Glass Shimmer", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.442f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.218f }, { "unisonSpread", 0.805f },
            { "osc2Mix", 0.736f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.788f }, { "osc3Mix", 0.42f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.326f }, { "voiceSpread", 0.754f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 2518.0f }, { "filter1Res", 0.329f }, { "filter1EnvAmt", 0.437f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.36f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.31f }, { "env1A", 1.156f }, { "env1D", 2.158f }, { "env1S", 0.78f },
            { "env1R", 1.651f }, { "env2A", 0.875f }, { "env2D", 2.648f }, { "env2S", 0.64f },
            { "env2R", 2.621f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.318f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.307f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.458f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.398f }, { "delayMix", 0.231f }, { "delayTime", 398.3f },
            { "reverbType", 3.0f }, { "reverbMix", 0.497f }, { "reverbDecay", 6.91f }, { "reverbSize", 2.05f }
        }
    });

    // 443: Subterranean Swarm I
    presets.push_back({
        "Subterranean Swarm I", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.446f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.852f },
            { "osc2Mix", 0.637f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.121f }, { "osc3Mix", 0.232f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.503f }, { "voiceSpread", 0.927f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 864.8f }, { "filter1Res", 0.399f }, { "filter1EnvAmt", 0.412f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.13f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.31f }, { "env1A", 0.55f }, { "env1D", 2.088f }, { "env1S", 0.81f },
            { "env1R", 1.892f }, { "env2A", 1.124f }, { "env2D", 2.182f }, { "env2S", 0.55f },
            { "env2R", 3.114f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.338f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.332f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.555f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.285f }, { "delayMix", 0.209f }, { "delayTime", 454.9f },
            { "reverbType", 3.0f }, { "reverbMix", 0.511f }, { "reverbDecay", 9.27f }, { "reverbSize", 1.55f }
        }
    });

    // 444: Velvet Mist
    presets.push_back({
        "Velvet Mist", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.614f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.282f }, { "unisonSpread", 0.888f },
            { "osc2Mix", 0.733f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.724f }, { "osc3Mix", 0.326f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.408f }, { "voiceSpread", 0.844f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 2180.3f }, { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.285f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.42f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.08f }, { "env1A", 0.72f }, { "env1D", 1.74f }, { "env1S", 0.91f },
            { "env1R", 2.518f }, { "env2A", 0.971f }, { "env2D", 2.37f }, { "env2S", 0.7f },
            { "env2R", 2.957f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.466f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.331f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.425f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.684f }, { "delayMix", 0.211f }, { "delayTime", 422.6f },
            { "reverbType", 3.0f }, { "reverbMix", 0.538f }, { "reverbDecay", 5.76f }, { "reverbSize", 1.7f }
        }
    });

    // 445: Notch Sky
    presets.push_back({
        "Notch Sky", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.452f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.279f }, { "unisonSpread", 0.789f },
            { "osc2Mix", 0.569f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.2f }, { "osc3Mix", 0.398f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.329f }, { "voiceSpread", 0.943f },
            { "filter1Model", 5.0f }, { "filter1Cutoff", 2629.3f }, { "filter1Res", 0.48f }, { "filter1EnvAmt", 0.324f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.15f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.26f }, { "env1A", 1.01f }, { "env1D", 1.429f }, { "env1S", 0.87f },
            { "env1R", 3.368f }, { "env2A", 1.185f }, { "env2D", 1.201f }, { "env2S", 0.59f },
            { "env2R", 2.866f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.34f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.327f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.548f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.351f }, { "delayMix", 0.3f }, { "delayTime", 513.1f },
            { "reverbType", 3.0f }, { "reverbMix", 0.462f }, { "reverbDecay", 3.89f }, { "reverbSize", 1.52f },
            { "semMorph", 0.346f }
        }
    });

    // 446: Arctic Oceans
    presets.push_back({
        "Arctic Oceans", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.355f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.28f }, { "unisonSpread", 0.791f },
            { "osc2Mix", 0.793f }, { "osc2Semi", 12.0f }, { "osc2Fine", -3.836f }, { "osc3Mix", 0.391f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.482f }, { "voiceSpread", 0.802f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 3695.1f }, { "filter1Res", 0.313f }, { "filter1EnvAmt", 0.432f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.31f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.16f }, { "env1A", 1.219f }, { "env1D", 1.342f }, { "env1S", 0.88f },
            { "env1R", 1.91f }, { "env2A", 0.503f }, { "env2D", 1.695f }, { "env2S", 0.53f },
            { "env2R", 2.762f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.515f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.354f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.485f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.389f }, { "delayMix", 0.207f }, { "delayTime", 427.8f },
            { "reverbType", 3.0f }, { "reverbMix", 0.459f }, { "reverbDecay", 10.46f }, { "reverbSize", 2.16f }
        }
    });

    // 447: Haunted Tension
    presets.push_back({
        "Haunted Tension", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.343f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.273f }, { "unisonSpread", 0.802f },
            { "osc2Mix", 0.654f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.078f }, { "osc3Mix", 0.341f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.393f }, { "voiceSpread", 0.811f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 780.2f }, { "filter1Res", 0.274f }, { "filter1EnvAmt", 0.343f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.41f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.18f }, { "env1A", 0.628f }, { "env1D", 2.387f }, { "env1S", 0.77f },
            { "env1R", 3.163f }, { "env2A", 0.616f }, { "env2D", 2.583f }, { "env2S", 0.7f },
            { "env2R", 2.248f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.468f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.271f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.517f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.463f }, { "delayMix", 0.273f }, { "delayTime", 461.3f },
            { "reverbType", 3.0f }, { "reverbMix", 0.656f }, { "reverbDecay", 8.92f }, { "reverbSize", 1.55f }
        }
    });

    // 448: Dream Ensemble
    presets.push_back({
        "Dream Ensemble", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.65f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.2f }, { "unisonSpread", 0.9f },
            { "osc2Mix", 0.771f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.547f }, { "osc3Mix", 0.376f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.58f }, { "voiceSpread", 0.837f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 3154.2f }, { "filter1Res", 0.263f }, { "filter1EnvAmt", 0.23f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.29f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.11f }, { "env1A", 0.436f }, { "env1D", 1.67f }, { "env1S", 0.75f },
            { "env1R", 1.668f }, { "env2A", 0.813f }, { "env2D", 2.512f }, { "env2S", 0.69f },
            { "env2R", 1.855f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.355f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.358f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.492f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.634f }, { "delayMix", 0.33f }, { "delayTime", 369.7f },
            { "reverbType", 3.0f }, { "reverbMix", 0.46f }, { "reverbDecay", 5.32f }, { "reverbSize", 2.1f }
        }
    });

    // 449: Matrix Cloud
    presets.push_back({
        "Matrix Cloud", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.374f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.237f }, { "unisonSpread", 0.898f },
            { "osc2Mix", 0.773f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.811f }, { "osc3Mix", 0.288f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.585f }, { "voiceSpread", 0.901f },
            { "filter1Model", 5.0f }, { "filter1Cutoff", 1278.9f }, { "filter1Res", 0.404f }, { "filter1EnvAmt", 0.358f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.39f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.09f }, { "env1A", 0.494f }, { "env1D", 1.926f }, { "env1S", 0.86f },
            { "env1R", 2.7f }, { "env2A", 0.969f }, { "env2D", 2.477f }, { "env2S", 0.7f },
            { "env2R", 1.372f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.475f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.194f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.394f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.45f }, { "delayMix", 0.233f }, { "delayTime", 455.8f },
            { "reverbType", 3.0f }, { "reverbMix", 0.451f }, { "reverbDecay", 5.78f }, { "reverbSize", 1.31f },
            { "semMorph", 0.528f }
        }
    });

    // 450: Crystal Cathedral
    presets.push_back({
        "Crystal Cathedral", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.327f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.277f }, { "unisonSpread", 0.925f },
            { "osc2Mix", 0.612f }, { "osc2Semi", 0.0f }, { "osc2Fine", 3.82f }, { "osc3Mix", 0.33f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.634f }, { "voiceSpread", 0.92f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 1964.3f }, { "filter1Res", 0.31f }, { "filter1EnvAmt", 0.247f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.28f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.21f }, { "env1A", 0.653f }, { "env1D", 1.037f }, { "env1S", 0.74f },
            { "env1R", 2.279f }, { "env2A", 0.818f }, { "env2D", 2.718f }, { "env2S", 0.71f },
            { "env2R", 1.978f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.339f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.197f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.417f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.467f }, { "delayMix", 0.336f }, { "delayTime", 390.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.589f }, { "reverbDecay", 7.1f }, { "reverbSize", 1.74f }
        }
    });

    // 451: Haunted Pad
    presets.push_back({
        "Haunted Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.616f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.182f }, { "unisonSpread", 0.918f },
            { "osc2Mix", 0.611f }, { "osc2Semi", 0.0f }, { "osc2Fine", -9.767f }, { "osc3Mix", 0.296f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.448f }, { "voiceSpread", 0.78f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 763.8f }, { "filter1Res", 0.269f }, { "filter1EnvAmt", 0.349f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.18f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.21f }, { "env1A", 0.96f }, { "env1D", 1.335f }, { "env1S", 0.84f },
            { "env1R", 2.951f }, { "env2A", 1.49f }, { "env2D", 2.097f }, { "env2S", 0.52f },
            { "env2R", 1.68f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.462f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.309f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.457f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.498f }, { "delayMix", 0.235f }, { "delayTime", 430.9f },
            { "reverbType", 3.0f }, { "reverbMix", 0.558f }, { "reverbDecay", 11.49f }, { "reverbSize", 1.39f }
        }
    });

    // 452: Velvet Wash
    presets.push_back({
        "Velvet Wash", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.569f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.211f }, { "unisonSpread", 0.878f },
            { "osc2Mix", 0.681f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.058f }, { "osc3Mix", 0.233f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.59f }, { "voiceSpread", 0.95f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 3108.7f }, { "filter1Res", 0.206f }, { "filter1EnvAmt", 0.369f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.2f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.11f }, { "env1A", 1.088f }, { "env1D", 2.489f }, { "env1S", 0.76f },
            { "env1R", 2.572f }, { "env2A", 1.025f }, { "env2D", 2.335f }, { "env2S", 0.6f },
            { "env2R", 1.321f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.461f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.242f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.457f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.651f }, { "delayMix", 0.279f }, { "delayTime", 575.7f },
            { "reverbType", 3.0f }, { "reverbMix", 0.391f }, { "reverbDecay", 5.26f }, { "reverbSize", 1.56f }
        }
    });

    // 453: Sweeping Morph
    presets.push_back({
        "Sweeping Morph", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.568f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.278f }, { "unisonSpread", 0.834f },
            { "osc2Mix", 0.775f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.15f }, { "osc3Mix", 0.24f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.462f }, { "voiceSpread", 0.857f },
            { "filter1Model", 5.0f }, { "filter1Cutoff", 1528.7f }, { "filter1Res", 0.509f }, { "filter1EnvAmt", 0.35f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.19f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.28f }, { "env1A", 1.242f }, { "env1D", 1.854f }, { "env1S", 0.75f },
            { "env1R", 3.273f }, { "env2A", 0.707f }, { "env2D", 2.2f }, { "env2S", 0.59f },
            { "env2R", 2.77f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.472f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.295f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.444f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.357f }, { "delayMix", 0.325f }, { "delayTime", 401.8f },
            { "reverbType", 3.0f }, { "reverbMix", 0.391f }, { "reverbDecay", 4.04f }, { "reverbSize", 2.09f },
            { "semMorph", 0.491f }
        }
    });

    // 454: Arctic Oceans I
    presets.push_back({
        "Arctic Oceans I", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.599f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.196f }, { "unisonSpread", 0.835f },
            { "osc2Mix", 0.776f }, { "osc2Semi", 12.0f }, { "osc2Fine", -5.676f }, { "osc3Mix", 0.321f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 7.0f }, { "vintageDrift", 0.447f }, { "voiceSpread", 0.816f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 3115.6f }, { "filter1Res", 0.213f }, { "filter1EnvAmt", 0.367f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.39f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.14f }, { "env1A", 0.903f }, { "env1D", 2.519f }, { "env1S", 0.79f },
            { "env1R", 2.809f }, { "env2A", 0.688f }, { "env2D", 1.496f }, { "env2S", 0.56f },
            { "env2R", 1.262f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.456f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.302f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.499f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.423f }, { "delayMix", 0.263f }, { "delayTime", 537.3f },
            { "reverbType", 3.0f }, { "reverbMix", 0.598f }, { "reverbDecay", 6.26f }, { "reverbSize", 1.61f }
        }
    });

    // 455: Dark Swarm
    presets.push_back({
        "Dark Swarm", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.57f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.277f }, { "unisonSpread", 0.795f },
            { "osc2Mix", 0.576f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.738f }, { "osc3Mix", 0.351f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.623f }, { "voiceSpread", 0.949f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 1625.7f }, { "filter1Res", 0.226f }, { "filter1EnvAmt", 0.289f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.31f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.27f }, { "env1A", 0.937f }, { "env1D", 1.018f }, { "env1S", 0.84f },
            { "env1R", 3.482f }, { "env2A", 1.485f }, { "env2D", 1.871f }, { "env2S", 0.54f },
            { "env2R", 1.212f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.281f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.258f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.536f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.37f }, { "delayMix", 0.274f }, { "delayTime", 550.6f },
            { "reverbType", 3.0f }, { "reverbMix", 0.597f }, { "reverbDecay", 6.08f }, { "reverbSize", 1.41f }
        }
    });

    // 456: Chorus Glow III
    presets.push_back({
        "Chorus Glow III", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.49f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.204f }, { "unisonSpread", 0.797f },
            { "osc2Mix", 0.611f }, { "osc2Semi", 0.0f }, { "osc2Fine", -1.167f }, { "osc3Mix", 0.264f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.418f }, { "voiceSpread", 0.895f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 2195.6f }, { "filter1Res", 0.149f }, { "filter1EnvAmt", 0.408f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.43f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.17f }, { "env1A", 0.452f }, { "env1D", 2.596f }, { "env1S", 0.79f },
            { "env1R", 2.392f }, { "env2A", 0.584f }, { "env2D", 1.181f }, { "env2S", 0.68f },
            { "env2R", 3.184f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.356f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.198f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.416f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.658f }, { "delayMix", 0.198f }, { "delayTime", 462.3f },
            { "reverbType", 3.0f }, { "reverbMix", 0.474f }, { "reverbDecay", 5.1f }, { "reverbSize", 1.93f }
        }
    });

    // 457: Sweeping Mirage
    presets.push_back({
        "Sweeping Mirage", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.295f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.297f }, { "unisonSpread", 0.955f },
            { "osc2Mix", 0.628f }, { "osc2Semi", 0.0f }, { "osc2Fine", -2.792f }, { "osc3Mix", 0.408f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.534f }, { "voiceSpread", 0.815f },
            { "filter1Model", 2.0f }, { "filter1Cutoff", 1783.2f }, { "filter1Res", 0.353f }, { "filter1EnvAmt", 0.318f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.22f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.08f }, { "env1A", 0.671f }, { "env1D", 2.454f }, { "env1S", 0.86f },
            { "env1R", 3.324f }, { "env2A", 0.497f }, { "env2D", 2.706f }, { "env2S", 0.54f },
            { "env2R", 2.114f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.363f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.297f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.497f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.534f }, { "delayMix", 0.36f }, { "delayTime", 533.3f },
            { "reverbType", 3.0f }, { "reverbMix", 0.525f }, { "reverbDecay", 5.01f }, { "reverbSize", 2.07f },
            { "semMorph", 0.39f }
        }
    });

    // 458: Luminous Shimmer
    presets.push_back({
        "Luminous Shimmer", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.485f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.163f }, { "unisonSpread", 0.868f },
            { "osc2Mix", 0.76f }, { "osc2Semi", 12.0f }, { "osc2Fine", -1.838f }, { "osc3Mix", 0.223f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.406f }, { "voiceSpread", 0.827f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 2597.8f }, { "filter1Res", 0.378f }, { "filter1EnvAmt", 0.428f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.33f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.08f }, { "env1A", 0.949f }, { "env1D", 1.896f }, { "env1S", 0.78f },
            { "env1R", 2.021f }, { "env2A", 1.478f }, { "env2D", 1.528f }, { "env2S", 0.52f },
            { "env2R", 1.907f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.486f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.206f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.511f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.597f }, { "delayMix", 0.198f }, { "delayTime", 491.6f },
            { "reverbType", 3.0f }, { "reverbMix", 0.52f }, { "reverbDecay", 9.96f }, { "reverbSize", 1.97f }
        }
    });

    // 459: Eclipse Pad I
    presets.push_back({
        "Eclipse Pad I", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.573f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.204f }, { "unisonSpread", 0.83f },
            { "osc2Mix", 0.78f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.12f }, { "osc3Mix", 0.253f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.516f }, { "voiceSpread", 0.935f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 1125.7f }, { "filter1Res", 0.37f }, { "filter1EnvAmt", 0.254f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.29f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.29f }, { "env1A", 0.703f }, { "env1D", 2.465f }, { "env1S", 0.88f },
            { "env1R", 2.391f }, { "env2A", 1.336f }, { "env2D", 1.168f }, { "env2S", 0.61f },
            { "env2R", 2.558f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.497f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.215f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.522f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.496f }, { "delayMix", 0.22f }, { "delayTime", 436.6f },
            { "reverbType", 3.0f }, { "reverbMix", 0.656f }, { "reverbDecay", 10.07f }, { "reverbSize", 1.67f }
        }
    });

    // 460: Pastel Clouds
    presets.push_back({
        "Pastel Clouds", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.469f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.198f }, { "unisonSpread", 0.753f },
            { "osc2Mix", 0.723f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.804f }, { "osc3Mix", 0.395f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.645f }, { "voiceSpread", 0.847f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 2111.0f }, { "filter1Res", 0.154f }, { "filter1EnvAmt", 0.264f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.21f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.16f }, { "env1A", 0.659f }, { "env1D", 1.27f }, { "env1S", 0.9f },
            { "env1R", 1.202f }, { "env2A", 1.455f }, { "env2D", 1.757f }, { "env2S", 0.65f },
            { "env2R", 2.732f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.495f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.322f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.526f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.742f }, { "delayMix", 0.307f }, { "delayTime", 407.6f },
            { "reverbType", 3.0f }, { "reverbMix", 0.497f }, { "reverbDecay", 3.58f }, { "reverbSize", 1.86f }
        }
    });

    // 461: Floating Sky
    presets.push_back({
        "Floating Sky", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.535f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.238f }, { "unisonSpread", 0.952f },
            { "osc2Mix", 0.623f }, { "osc2Semi", 0.0f }, { "osc2Fine", 3.066f }, { "osc3Mix", 0.34f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.49f }, { "voiceSpread", 0.9f },
            { "filter1Model", 2.0f }, { "filter1Cutoff", 2024.7f }, { "filter1Res", 0.462f }, { "filter1EnvAmt", 0.273f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.44f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.11f }, { "env1A", 1.115f }, { "env1D", 1.893f }, { "env1S", 0.78f },
            { "env1R", 3.359f }, { "env2A", 0.987f }, { "env2D", 2.277f }, { "env2S", 0.64f },
            { "env2R", 2.568f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.362f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.221f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.388f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.562f }, { "delayMix", 0.316f }, { "delayTime", 386.8f },
            { "reverbType", 3.0f }, { "reverbMix", 0.453f }, { "reverbDecay", 6.64f }, { "reverbSize", 1.84f },
            { "semMorph", 0.52f }
        }
    });

    // 462: Quantum Wavetable
    presets.push_back({
        "Quantum Wavetable", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.562f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.197f }, { "unisonSpread", 0.956f },
            { "osc2Mix", 0.642f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.704f }, { "osc3Mix", 0.375f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.605f }, { "voiceSpread", 0.753f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 4087.4f }, { "filter1Res", 0.329f }, { "filter1EnvAmt", 0.429f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.29f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.3f }, { "env1A", 0.712f }, { "env1D", 1.843f }, { "env1S", 0.83f },
            { "env1R", 1.464f }, { "env2A", 0.454f }, { "env2D", 2.257f }, { "env2S", 0.75f },
            { "env2R", 1.967f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.399f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.237f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.462f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.56f }, { "delayMix", 0.248f }, { "delayTime", 469.7f },
            { "reverbType", 3.0f }, { "reverbMix", 0.452f }, { "reverbDecay", 6.79f }, { "reverbSize", 1.48f }
        }
    });

    // 463: Eclipse Monolith
    presets.push_back({
        "Eclipse Monolith", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.618f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.254f }, { "unisonSpread", 0.907f },
            { "osc2Mix", 0.555f }, { "osc2Semi", 0.0f }, { "osc2Fine", -2.626f }, { "osc3Mix", 0.246f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.637f }, { "voiceSpread", 0.786f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 1626.8f }, { "filter1Res", 0.234f }, { "filter1EnvAmt", 0.436f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.42f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.19f }, { "env1A", 1.088f }, { "env1D", 1.864f }, { "env1S", 0.82f },
            { "env1R", 3.333f }, { "env2A", 1.303f }, { "env2D", 2.283f }, { "env2S", 0.57f },
            { "env2R", 2.854f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.487f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.352f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.522f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.361f }, { "delayMix", 0.275f }, { "delayTime", 479.8f },
            { "reverbType", 3.0f }, { "reverbMix", 0.735f }, { "reverbDecay", 8.99f }, { "reverbSize", 2.16f }
        }
    });

    // 464: Juno Aura
    presets.push_back({
        "Juno Aura", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.574f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.247f }, { "unisonSpread", 0.788f },
            { "osc2Mix", 0.729f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.669f }, { "osc3Mix", 0.313f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.333f }, { "voiceSpread", 0.919f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 2268.5f }, { "filter1Res", 0.21f }, { "filter1EnvAmt", 0.376f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.36f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.25f }, { "env1A", 0.668f }, { "env1D", 2.331f }, { "env1S", 0.82f },
            { "env1R", 3.471f }, { "env2A", 1.176f }, { "env2D", 2.335f }, { "env2S", 0.53f },
            { "env2R", 1.318f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.531f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.325f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.413f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.557f }, { "delayMix", 0.238f }, { "delayTime", 380.7f },
            { "reverbType", 3.0f }, { "reverbMix", 0.473f }, { "reverbDecay", 4.93f }, { "reverbSize", 1.52f }
        }
    });

    // 465: Oberheim Cloud
    presets.push_back({
        "Oberheim Cloud", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.576f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.17f }, { "unisonSpread", 0.805f },
            { "osc2Mix", 0.675f }, { "osc2Semi", 0.0f }, { "osc2Fine", -1.553f }, { "osc3Mix", 0.287f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.389f }, { "voiceSpread", 0.732f },
            { "filter1Model", 2.0f }, { "filter1Cutoff", 2555.3f }, { "filter1Res", 0.383f }, { "filter1EnvAmt", 0.324f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.34f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.28f }, { "env1A", 1.213f }, { "env1D", 2.416f }, { "env1S", 0.9f },
            { "env1R", 1.343f }, { "env2A", 0.954f }, { "env2D", 1.412f }, { "env2S", 0.69f },
            { "env2R", 1.376f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.45f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.237f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.458f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.369f }, { "delayMix", 0.342f }, { "delayTime", 385.6f },
            { "reverbType", 3.0f }, { "reverbMix", 0.45f }, { "reverbDecay", 6.51f }, { "reverbSize", 1.39f },
            { "semMorph", 0.571f }
        }
    });

    // 466: Arctic Cosmos
    presets.push_back({
        "Arctic Cosmos", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.411f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.177f }, { "unisonSpread", 0.894f },
            { "osc2Mix", 0.623f }, { "osc2Semi", 0.0f }, { "osc2Fine", -8.762f }, { "osc3Mix", 0.388f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.621f }, { "voiceSpread", 0.865f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 4199.0f }, { "filter1Res", 0.267f }, { "filter1EnvAmt", 0.278f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.35f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.23f }, { "env1A", 1.147f }, { "env1D", 1.211f }, { "env1S", 0.81f },
            { "env1R", 2.778f }, { "env2A", 0.906f }, { "env2D", 1.795f }, { "env2S", 0.73f },
            { "env2R", 1.396f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.377f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.3f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.382f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.432f }, { "delayMix", 0.278f }, { "delayTime", 405.7f },
            { "reverbType", 3.0f }, { "reverbMix", 0.657f }, { "reverbDecay", 8.17f }, { "reverbSize", 1.31f }
        }
    });

    // 467: Deep Swell
    presets.push_back({
        "Deep Swell", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.622f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.168f }, { "unisonSpread", 0.911f },
            { "osc2Mix", 0.715f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.78f }, { "osc3Mix", 0.38f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.496f }, { "voiceSpread", 0.8f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 857.7f }, { "filter1Res", 0.394f }, { "filter1EnvAmt", 0.478f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.14f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.15f }, { "env1A", 1.007f }, { "env1D", 2.097f }, { "env1S", 0.88f },
            { "env1R", 2.47f }, { "env2A", 0.997f }, { "env2D", 1.716f }, { "env2S", 0.75f },
            { "env2R", 1.802f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.332f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.294f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.414f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.391f }, { "delayMix", 0.181f }, { "delayTime", 446.6f },
            { "reverbType", 3.0f }, { "reverbMix", 0.649f }, { "reverbDecay", 5.57f }, { "reverbSize", 1.41f }
        }
    });

    // 468: Warm Glow
    presets.push_back({
        "Warm Glow", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.64f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.172f }, { "unisonSpread", 0.808f },
            { "osc2Mix", 0.628f }, { "osc2Semi", 0.0f }, { "osc2Fine", 1.493f }, { "osc3Mix", 0.244f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.574f }, { "voiceSpread", 0.814f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 2595.3f }, { "filter1Res", 0.21f }, { "filter1EnvAmt", 0.357f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.29f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.11f }, { "env1A", 0.561f }, { "env1D", 1.612f }, { "env1S", 0.91f },
            { "env1R", 2.124f }, { "env2A", 1.368f }, { "env2D", 1.347f }, { "env2S", 0.53f },
            { "env2R", 3.033f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.35f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.182f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.427f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.738f }, { "delayMix", 0.314f }, { "delayTime", 410.6f },
            { "reverbType", 3.0f }, { "reverbMix", 0.477f }, { "reverbDecay", 5.62f }, { "reverbSize", 1.96f }
        }
    });

    // 469: Expander Wave
    presets.push_back({
        "Expander Wave", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.475f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.227f }, { "unisonSpread", 0.823f },
            { "osc2Mix", 0.753f }, { "osc2Semi", 0.0f }, { "osc2Fine", -3.078f }, { "osc3Mix", 0.268f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "vintageDrift", 0.581f }, { "voiceSpread", 0.9f },
            { "filter1Model", 5.0f }, { "filter1Cutoff", 2728.7f }, { "filter1Res", 0.38f }, { "filter1EnvAmt", 0.377f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.45f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.3f }, { "env1A", 1.285f }, { "env1D", 2.218f }, { "env1S", 0.8f },
            { "env1R", 2.517f }, { "env2A", 1.162f }, { "env2D", 1.723f }, { "env2S", 0.58f },
            { "env2R", 2.355f }, { "mod1Src", 4.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.502f },
            { "mod2Src", 5.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.26f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.427f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.562f }, { "delayMix", 0.209f }, { "delayTime", 501.2f },
            { "reverbType", 3.0f }, { "reverbMix", 0.464f }, { "reverbDecay", 4.31f }, { "reverbSize", 2.17f },
            { "semMorph", 0.377f }
        }
    });

    // 470: Velvet Pluck
    presets.push_back({
        "Velvet Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.327f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.2f }, { "unisonSpread", 0.656f },
            { "osc2Mix", 0.525f }, { "osc2Semi", 0.0f }, { "osc2Fine", 1.054f }, { "subMix", 0.291f },
            { "subShape", 0.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 483.2f }, { "filter1Res", 0.337f },
            { "filter1EnvAmt", 0.828f }, { "env1A", 0.0013f }, { "env1D", 0.431f }, { "env1S", 0.01f },
            { "env1R", 0.309f }, { "env2A", 0.0009f }, { "env2D", 0.226f }, { "env2S", 0.0f },
            { "env2R", 0.393f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.535f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.505f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.302f }, { "delayMix", 0.314f },
            { "delayTime", 362.9f }, { "delayFeedback", 0.373f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.388f },
            { "reverbDecay", 2.54f }
        }
    });

    // 471: Nylon Drop
    presets.push_back({
        "Nylon Drop", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.56f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.185f }, { "unisonSpread", 0.813f },
            { "osc2Mix", 0.507f }, { "osc2Semi", 0.0f }, { "osc2Fine", -6.855f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 3041.2f }, { "filter1Res", 0.431f },
            { "filter1EnvAmt", 0.463f }, { "env1A", 0.0038f }, { "env1D", 0.238f }, { "env1S", 0.07f },
            { "env1R", 0.54f }, { "env2A", 0.0019f }, { "env2D", 0.311f }, { "env2S", 0.0f },
            { "env2R", 0.321f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.403f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.446f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.391f }, { "delayMix", 0.348f },
            { "delayTime", 406.8f }, { "delayFeedback", 0.492f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.413f },
            { "reverbDecay", 3.75f }
        }
    });

    // 472: Silver Echo
    presets.push_back({
        "Silver Echo", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.227f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.154f }, { "unisonSpread", 0.747f },
            { "osc2Mix", 0.48f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.736f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 4390.7f }, { "filter1Res", 0.255f },
            { "filter1EnvAmt", 0.392f }, { "env1A", 0.0036f }, { "env1D", 0.528f }, { "env1S", 0.03f },
            { "env1R", 0.575f }, { "env2A", 0.0008f }, { "env2D", 0.258f }, { "env2S", 0.0f },
            { "env2R", 0.416f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.575f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.522f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.28f }, { "delayMix", 0.314f },
            { "delayTime", 362.0f }, { "delayFeedback", 0.374f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.301f },
            { "reverbDecay", 2.64f }
        }
    });

    // 473: Neon Saw Pluck
    presets.push_back({
        "Neon Saw Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.538f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.221f }, { "unisonSpread", 0.858f },
            { "osc2Mix", 0.579f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.202f }, { "subMix", 0.258f },
            { "subShape", 0.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 455.5f }, { "filter1Res", 0.328f },
            { "filter1EnvAmt", 0.638f }, { "env1A", 0.0011f }, { "env1D", 0.465f }, { "env1S", 0.0f },
            { "env1R", 0.669f }, { "env2A", 0.0017f }, { "env2D", 0.351f }, { "env2S", 0.0f },
            { "env2R", 0.352f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.46f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.455f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.42f }, { "delayMix", 0.321f },
            { "delayTime", 338.0f }, { "delayFeedback", 0.349f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.376f },
            { "reverbDecay", 4.58f }
        }
    });

    // 474: Silk Drop
    presets.push_back({
        "Silk Drop", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.503f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.238f }, { "unisonSpread", 0.783f },
            { "osc2Mix", 0.452f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.293f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 3255.3f }, { "filter1Res", 0.314f },
            { "filter1EnvAmt", 0.532f }, { "env1A", 0.0023f }, { "env1D", 0.311f }, { "env1S", 0.07f },
            { "env1R", 0.564f }, { "env2A", 0.0015f }, { "env2D", 0.324f }, { "env2S", 0.0f },
            { "env2R", 0.223f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.534f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.386f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.324f }, { "delayMix", 0.381f },
            { "delayTime", 387.4f }, { "delayFeedback", 0.45f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.446f },
            { "reverbDecay", 4.54f }
        }
    });

    // 475: Digital Prism
    presets.push_back({
        "Digital Prism", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.564f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.158f }, { "unisonSpread", 0.868f },
            { "osc2Mix", 0.516f }, { "osc2Semi", 12.0f }, { "osc2Fine", 4.242f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 4243.3f }, { "filter1Res", 0.274f },
            { "filter1EnvAmt", 0.563f }, { "env1A", 0.0015f }, { "env1D", 0.317f }, { "env1S", 0.07f },
            { "env1R", 0.392f }, { "env2A", 0.0012f }, { "env2D", 0.189f }, { "env2S", 0.0f },
            { "env2R", 0.288f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.504f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.54f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.377f }, { "delayMix", 0.413f },
            { "delayTime", 321.5f }, { "delayFeedback", 0.427f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.385f },
            { "reverbDecay", 2.78f }
        }
    });

    // 476: Melodic Drop
    presets.push_back({
        "Melodic Drop", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.471f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.206f }, { "unisonSpread", 0.733f },
            { "osc2Mix", 0.604f }, { "osc2Semi", 0.0f }, { "osc2Fine", 0.705f }, { "subMix", 0.298f },
            { "subShape", 0.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 773.6f }, { "filter1Res", 0.317f },
            { "filter1EnvAmt", 0.837f }, { "env1A", 0.0017f }, { "env1D", 0.49f }, { "env1S", 0.05f },
            { "env1R", 0.358f }, { "env2A", 0.0029f }, { "env2D", 0.188f }, { "env2S", 0.0f },
            { "env2R", 0.397f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.547f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.5f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.299f }, { "delayMix", 0.331f },
            { "delayTime", 311.6f }, { "delayFeedback", 0.46f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.303f },
            { "reverbDecay", 3.43f }
        }
    });

    // 477: Nylon String
    presets.push_back({
        "Nylon String", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.49f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.156f }, { "unisonSpread", 0.846f },
            { "osc2Mix", 0.543f }, { "osc2Semi", 0.0f }, { "osc2Fine", 2.638f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 3120.3f }, { "filter1Res", 0.316f },
            { "filter1EnvAmt", 0.614f }, { "env1A", 0.0029f }, { "env1D", 0.62f }, { "env1S", 0.04f },
            { "env1R", 0.455f }, { "env2A", 0.0016f }, { "env2D", 0.373f }, { "env2S", 0.0f },
            { "env2R", 0.325f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.575f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.49f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.32f }, { "delayMix", 0.405f },
            { "delayTime", 349.1f }, { "delayFeedback", 0.366f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.35f },
            { "reverbDecay", 3.14f }
        }
    });

    // 478: Sparkle Chime
    presets.push_back({
        "Sparkle Chime", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.325f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.202f }, { "unisonSpread", 0.668f },
            { "osc2Mix", 0.609f }, { "osc2Semi", 12.0f }, { "osc2Fine", 2.269f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 3281.2f }, { "filter1Res", 0.265f },
            { "filter1EnvAmt", 0.566f }, { "env1A", 0.0031f }, { "env1D", 0.665f }, { "env1S", 0.07f },
            { "env1R", 0.301f }, { "env2A", 0.001f }, { "env2D", 0.157f }, { "env2S", 0.0f },
            { "env2R", 0.377f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.459f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.488f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.399f }, { "delayMix", 0.325f },
            { "delayTime", 390.2f }, { "delayFeedback", 0.404f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.392f },
            { "reverbDecay", 2.64f }
        }
    });

    // 479: Euphoric Stab
    presets.push_back({
        "Euphoric Stab", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.253f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.25f }, { "unisonSpread", 0.803f },
            { "osc2Mix", 0.567f }, { "osc2Semi", 0.0f }, { "osc2Fine", 2.858f }, { "subMix", 0.296f },
            { "subShape", 0.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 681.4f }, { "filter1Res", 0.31f },
            { "filter1EnvAmt", 0.656f }, { "env1A", 0.0007f }, { "env1D", 0.591f }, { "env1S", 0.03f },
            { "env1R", 0.582f }, { "env2A", 0.0006f }, { "env2D", 0.353f }, { "env2S", 0.0f },
            { "env2R", 0.429f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.464f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.534f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.415f }, { "delayMix", 0.278f },
            { "delayTime", 315.6f }, { "delayFeedback", 0.343f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.301f },
            { "reverbDecay", 2.68f }
        }
    });

    // 480: Celtic Mallet
    presets.push_back({
        "Celtic Mallet", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.339f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.237f }, { "unisonSpread", 0.752f },
            { "osc2Mix", 0.666f }, { "osc2Semi", 12.0f }, { "osc2Fine", -2.232f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 2197.7f }, { "filter1Res", 0.427f },
            { "filter1EnvAmt", 0.449f }, { "env1A", 0.004f }, { "env1D", 0.3f }, { "env1S", 0.03f },
            { "env1R", 0.456f }, { "env2A", 0.0012f }, { "env2D", 0.366f }, { "env2S", 0.0f },
            { "env2R", 0.385f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.513f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.487f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.342f }, { "delayMix", 0.367f },
            { "delayTime", 390.2f }, { "delayFeedback", 0.436f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.323f },
            { "reverbDecay", 3.76f }
        }
    });

    // 481: Crystal Echo
    presets.push_back({
        "Crystal Echo", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.284f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.218f }, { "unisonSpread", 0.784f },
            { "osc2Mix", 0.527f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.415f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 3214.9f }, { "filter1Res", 0.323f },
            { "filter1EnvAmt", 0.48f }, { "env1A", 0.0022f }, { "env1D", 0.481f }, { "env1S", 0.06f },
            { "env1R", 0.527f }, { "env2A", 0.0023f }, { "env2D", 0.33f }, { "env2S", 0.0f },
            { "env2R", 0.183f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.569f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.447f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.353f }, { "delayMix", 0.406f },
            { "delayTime", 365.5f }, { "delayFeedback", 0.46f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.337f },
            { "reverbDecay", 3.03f }
        }
    });

    // 482: Sunset Starlight
    presets.push_back({
        "Sunset Starlight", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.377f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.191f }, { "unisonSpread", 0.814f },
            { "osc2Mix", 0.504f }, { "osc2Semi", 0.0f }, { "osc2Fine", -3.924f }, { "subMix", 0.356f },
            { "subShape", 0.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 561.3f }, { "filter1Res", 0.289f },
            { "filter1EnvAmt", 0.791f }, { "env1A", 0.0024f }, { "env1D", 0.346f }, { "env1S", 0.02f },
            { "env1R", 0.559f }, { "env2A", 0.0029f }, { "env2D", 0.164f }, { "env2S", 0.0f },
            { "env2R", 0.28f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.462f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.551f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.227f }, { "delayMix", 0.392f },
            { "delayTime", 372.6f }, { "delayFeedback", 0.492f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.284f },
            { "reverbDecay", 3.48f }
        }
    });

    // 483: Kalimba Thumb Piano
    presets.push_back({
        "Kalimba Thumb Piano", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.461f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.273f }, { "unisonSpread", 0.752f },
            { "osc2Mix", 0.472f }, { "osc2Semi", 12.0f }, { "osc2Fine", -6.26f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 2340.3f }, { "filter1Res", 0.313f },
            { "filter1EnvAmt", 0.525f }, { "env1A", 0.0019f }, { "env1D", 0.667f }, { "env1S", 0.03f },
            { "env1R", 0.473f }, { "env2A", 0.0007f }, { "env2D", 0.298f }, { "env2S", 0.0f },
            { "env2R", 0.42f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.589f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.387f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.432f }, { "delayMix", 0.329f },
            { "delayTime", 384.6f }, { "delayFeedback", 0.348f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.276f },
            { "reverbDecay", 4.6f }
        }
    });

    // 484: Pure Tine
    presets.push_back({
        "Pure Tine", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.506f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.273f }, { "unisonSpread", 0.715f },
            { "osc2Mix", 0.642f }, { "osc2Semi", 0.0f }, { "osc2Fine", -6.853f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 4305.7f }, { "filter1Res", 0.244f },
            { "filter1EnvAmt", 0.548f }, { "env1A", 0.0006f }, { "env1D", 0.47f }, { "env1S", 0.05f },
            { "env1R", 0.537f }, { "env2A", 0.0016f }, { "env2D", 0.356f }, { "env2S", 0.0f },
            { "env2R", 0.267f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.482f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.496f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.369f }, { "delayMix", 0.301f },
            { "delayTime", 268.2f }, { "delayFeedback", 0.355f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.36f },
            { "reverbDecay", 3.1f }
        }
    });

    // 485: Trance Beacon
    presets.push_back({
        "Trance Beacon", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.445f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.241f }, { "unisonSpread", 0.644f },
            { "osc2Mix", 0.507f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.69f }, { "subMix", 0.381f },
            { "subShape", 0.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 1130.4f }, { "filter1Res", 0.414f },
            { "filter1EnvAmt", 0.776f }, { "env1A", 0.0036f }, { "env1D", 0.332f }, { "env1S", 0.07f },
            { "env1R", 0.537f }, { "env2A", 0.0011f }, { "env2D", 0.216f }, { "env2S", 0.0f },
            { "env2R", 0.22f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.518f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.485f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.251f }, { "delayMix", 0.383f },
            { "delayTime", 314.4f }, { "delayFeedback", 0.447f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.358f },
            { "reverbDecay", 4.31f }
        }
    });

    // 486: Organic Zither
    presets.push_back({
        "Organic Zither", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.303f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.263f }, { "unisonSpread", 0.762f },
            { "osc2Mix", 0.645f }, { "osc2Semi", 0.0f }, { "osc2Fine", -4.76f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 1667.6f }, { "filter1Res", 0.299f },
            { "filter1EnvAmt", 0.526f }, { "env1A", 0.0007f }, { "env1D", 0.243f }, { "env1S", 0.05f },
            { "env1R", 0.535f }, { "env2A", 0.0021f }, { "env2D", 0.276f }, { "env2S", 0.0f },
            { "env2R", 0.258f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.53f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.483f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.388f }, { "delayMix", 0.305f },
            { "delayTime", 376.6f }, { "delayFeedback", 0.457f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.452f },
            { "reverbDecay", 2.87f }
        }
    });

    // 487: FM Tine
    presets.push_back({
        "FM Tine", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.459f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.248f }, { "unisonSpread", 0.654f },
            { "osc2Mix", 0.49f }, { "osc2Semi", 0.0f }, { "osc2Fine", -6.173f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 5742.2f }, { "filter1Res", 0.284f },
            { "filter1EnvAmt", 0.413f }, { "env1A", 0.0032f }, { "env1D", 0.471f }, { "env1S", 0.03f },
            { "env1R", 0.745f }, { "env2A", 0.0024f }, { "env2D", 0.241f }, { "env2S", 0.0f },
            { "env2R", 0.377f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.602f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.531f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.359f }, { "delayMix", 0.304f },
            { "delayTime", 288.3f }, { "delayFeedback", 0.396f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.41f },
            { "reverbDecay", 3.75f }
        }
    });

    // 488: Anjuna Chord Pluck
    presets.push_back({
        "Anjuna Chord Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.267f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.203f }, { "unisonSpread", 0.735f },
            { "osc2Mix", 0.486f }, { "osc2Semi", 0.0f }, { "osc2Fine", 2.691f }, { "subMix", 0.42f },
            { "subShape", 0.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 464.2f }, { "filter1Res", 0.345f },
            { "filter1EnvAmt", 0.762f }, { "env1A", 0.003f }, { "env1D", 0.626f }, { "env1S", 0.06f },
            { "env1R", 0.314f }, { "env2A", 0.0015f }, { "env2D", 0.284f }, { "env2S", 0.0f },
            { "env2R", 0.224f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.607f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.447f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.244f }, { "delayMix", 0.389f },
            { "delayTime", 419.2f }, { "delayFeedback", 0.423f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.457f },
            { "reverbDecay", 2.36f }
        }
    });

    // 489: Mallet Harp
    presets.push_back({
        "Mallet Harp", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.256f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.195f }, { "unisonSpread", 0.758f },
            { "osc2Mix", 0.473f }, { "osc2Semi", 12.0f }, { "osc2Fine", 3.675f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 1960.7f }, { "filter1Res", 0.503f },
            { "filter1EnvAmt", 0.443f }, { "env1A", 0.0011f }, { "env1D", 0.449f }, { "env1S", 0.02f },
            { "env1R", 0.716f }, { "env2A", 0.0021f }, { "env2D", 0.218f }, { "env2S", 0.0f },
            { "env2R", 0.272f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.6f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.531f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.232f }, { "delayMix", 0.322f },
            { "delayTime", 370.1f }, { "delayFeedback", 0.386f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.351f },
            { "reverbDecay", 2.53f }
        }
    });

    // 490: Digital Glint
    presets.push_back({
        "Digital Glint", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.477f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.166f }, { "unisonSpread", 0.64f },
            { "osc2Mix", 0.705f }, { "osc2Semi", 0.0f }, { "osc2Fine", 2.262f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 5471.7f }, { "filter1Res", 0.299f },
            { "filter1EnvAmt", 0.494f }, { "env1A", 0.004f }, { "env1D", 0.31f }, { "env1S", 0.01f },
            { "env1R", 0.386f }, { "env2A", 0.002f }, { "env2D", 0.316f }, { "env2S", 0.0f },
            { "env2R", 0.375f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.406f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.394f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.221f }, { "delayMix", 0.351f },
            { "delayTime", 334.0f }, { "delayFeedback", 0.416f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.29f },
            { "reverbDecay", 3.89f }
        }
    });

    // 491: Anjuna Spark
    presets.push_back({
        "Anjuna Spark", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.326f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.182f }, { "unisonSpread", 0.872f },
            { "osc2Mix", 0.452f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.923f }, { "subMix", 0.336f },
            { "subShape", 0.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 1081.3f }, { "filter1Res", 0.362f },
            { "filter1EnvAmt", 0.729f }, { "env1A", 0.003f }, { "env1D", 0.502f }, { "env1S", 0.04f },
            { "env1R", 0.341f }, { "env2A", 0.0013f }, { "env2D", 0.334f }, { "env2S", 0.0f },
            { "env2R", 0.261f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.45f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.503f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.291f }, { "delayMix", 0.43f },
            { "delayTime", 320.4f }, { "delayFeedback", 0.443f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.299f },
            { "reverbDecay", 3.11f }
        }
    });

    // 492: Koto Resonance
    presets.push_back({
        "Koto Resonance", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.555f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.173f }, { "unisonSpread", 0.766f },
            { "osc2Mix", 0.692f }, { "osc2Semi", 12.0f }, { "osc2Fine", -1.752f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 3311.5f }, { "filter1Res", 0.301f },
            { "filter1EnvAmt", 0.634f }, { "env1A", 0.0016f }, { "env1D", 0.262f }, { "env1S", 0.02f },
            { "env1R", 0.308f }, { "env2A", 0.0028f }, { "env2D", 0.23f }, { "env2S", 0.0f },
            { "env2R", 0.236f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.582f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.396f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.312f }, { "delayMix", 0.299f },
            { "delayTime", 274.6f }, { "delayFeedback", 0.475f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.281f },
            { "reverbDecay", 4.66f }
        }
    });

    // 493: Diamond Prism
    presets.push_back({
        "Diamond Prism", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.359f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.142f }, { "unisonSpread", 0.73f },
            { "osc2Mix", 0.516f }, { "osc2Semi", 12.0f }, { "osc2Fine", 2.173f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 2873.0f }, { "filter1Res", 0.219f },
            { "filter1EnvAmt", 0.53f }, { "env1A", 0.0038f }, { "env1D", 0.449f }, { "env1S", 0.01f },
            { "env1R", 0.491f }, { "env2A", 0.0023f }, { "env2D", 0.33f }, { "env2S", 0.0f },
            { "env2R", 0.425f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.532f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.421f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.416f }, { "delayMix", 0.343f },
            { "delayTime", 362.4f }, { "delayFeedback", 0.415f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.274f },
            { "reverbDecay", 3.09f }
        }
    });

    // 494: Euphoric Saw Pluck
    presets.push_back({
        "Euphoric Saw Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.384f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.163f }, { "unisonSpread", 0.682f },
            { "osc2Mix", 0.472f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.549f }, { "subMix", 0.39f },
            { "subShape", 0.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 1122.3f }, { "filter1Res", 0.415f },
            { "filter1EnvAmt", 0.731f }, { "env1A", 0.002f }, { "env1D", 0.395f }, { "env1S", 0.07f },
            { "env1R", 0.474f }, { "env2A", 0.0012f }, { "env2D", 0.178f }, { "env2S", 0.0f },
            { "env2R", 0.325f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.559f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.511f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.354f }, { "delayMix", 0.3f },
            { "delayTime", 331.3f }, { "delayFeedback", 0.466f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.362f },
            { "reverbDecay", 3.71f }
        }
    });

    // 495: Marimba Pluck
    presets.push_back({
        "Marimba Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.325f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.196f }, { "unisonSpread", 0.87f },
            { "osc2Mix", 0.71f }, { "osc2Semi", 12.0f }, { "osc2Fine", -6.212f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 1962.8f }, { "filter1Res", 0.406f },
            { "filter1EnvAmt", 0.631f }, { "env1A", 0.0033f }, { "env1D", 0.654f }, { "env1S", 0.07f },
            { "env1R", 0.498f }, { "env2A", 0.0024f }, { "env2D", 0.356f }, { "env2S", 0.0f },
            { "env2R", 0.268f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.478f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.432f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.396f }, { "delayMix", 0.362f },
            { "delayTime", 345.3f }, { "delayFeedback", 0.408f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.347f },
            { "reverbDecay", 3.23f }
        }
    });

    // 496: Ice Bell
    presets.push_back({
        "Ice Bell", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.535f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.181f }, { "unisonSpread", 0.827f },
            { "osc2Mix", 0.597f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.554f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 4755.8f }, { "filter1Res", 0.299f },
            { "filter1EnvAmt", 0.364f }, { "env1A", 0.0012f }, { "env1D", 0.305f }, { "env1S", 0.05f },
            { "env1R", 0.328f }, { "env2A", 0.0006f }, { "env2D", 0.342f }, { "env2S", 0.0f },
            { "env2R", 0.348f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.469f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.568f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.431f }, { "delayMix", 0.369f },
            { "delayTime", 358.9f }, { "delayFeedback", 0.464f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.358f },
            { "reverbDecay", 4.47f }
        }
    });

    // 497: Deep Chord Pluck
    presets.push_back({
        "Deep Chord Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.233f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.261f }, { "unisonSpread", 0.677f },
            { "osc2Mix", 0.483f }, { "osc2Semi", 0.0f }, { "osc2Fine", 3.571f }, { "subMix", 0.352f },
            { "subShape", 0.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 856.0f }, { "filter1Res", 0.221f },
            { "filter1EnvAmt", 0.761f }, { "env1A", 0.0022f }, { "env1D", 0.673f }, { "env1S", 0.03f },
            { "env1R", 0.283f }, { "env2A", 0.0029f }, { "env2D", 0.33f }, { "env2S", 0.0f },
            { "env2R", 0.257f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.57f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.577f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.341f }, { "delayMix", 0.434f },
            { "delayTime", 381.9f }, { "delayFeedback", 0.451f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.294f },
            { "reverbDecay", 2.31f }
        }
    });

    // 498: Acoustic Pluck
    presets.push_back({
        "Acoustic Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.536f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.219f }, { "unisonSpread", 0.664f },
            { "osc2Mix", 0.463f }, { "osc2Semi", 12.0f }, { "osc2Fine", 0.16f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 2248.3f }, { "filter1Res", 0.47f },
            { "filter1EnvAmt", 0.502f }, { "env1A", 0.0036f }, { "env1D", 0.306f }, { "env1S", 0.01f },
            { "env1R", 0.311f }, { "env2A", 0.0012f }, { "env2D", 0.3f }, { "env2S", 0.0f },
            { "env2R", 0.27f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.475f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.48f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.31f }, { "delayMix", 0.328f },
            { "delayTime", 266.7f }, { "delayFeedback", 0.469f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.296f },
            { "reverbDecay", 4.72f }
        }
    });

    // 499: Shimmer Droplet
    presets.push_back({
        "Shimmer Droplet", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.307f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.157f }, { "unisonSpread", 0.813f },
            { "osc2Mix", 0.55f }, { "osc2Semi", 12.0f }, { "osc2Fine", -4.916f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 5610.4f }, { "filter1Res", 0.338f },
            { "filter1EnvAmt", 0.49f }, { "env1A", 0.0038f }, { "env1D", 0.234f }, { "env1S", 0.04f },
            { "env1R", 0.736f }, { "env2A", 0.0024f }, { "env2D", 0.243f }, { "env2S", 0.0f },
            { "env2R", 0.332f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.558f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.558f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.282f }, { "delayMix", 0.397f },
            { "delayTime", 409.7f }, { "delayFeedback", 0.409f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.284f },
            { "reverbDecay", 3.34f }
        }
    });

    // 500: Sunset Horizon I
    presets.push_back({
        "Sunset Horizon I", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.271f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.707f },
            { "osc2Mix", 0.493f }, { "osc2Semi", 0.0f }, { "osc2Fine", -6.129f }, { "subMix", 0.402f },
            { "subShape", 0.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 567.3f }, { "filter1Res", 0.386f },
            { "filter1EnvAmt", 0.828f }, { "env1A", 0.003f }, { "env1D", 0.305f }, { "env1S", 0.01f },
            { "env1R", 0.466f }, { "env2A", 0.0028f }, { "env2D", 0.318f }, { "env2S", 0.0f },
            { "env2R", 0.313f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.419f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.459f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.228f }, { "delayMix", 0.283f },
            { "delayTime", 404.5f }, { "delayFeedback", 0.455f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.343f },
            { "reverbDecay", 3.19f }
        }
    });

    // 501: Celtic String
    presets.push_back({
        "Celtic String", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.483f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.25f }, { "unisonSpread", 0.709f },
            { "osc2Mix", 0.545f }, { "osc2Semi", 0.0f }, { "osc2Fine", 2.268f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 2887.5f }, { "filter1Res", 0.304f },
            { "filter1EnvAmt", 0.558f }, { "env1A", 0.0021f }, { "env1D", 0.335f }, { "env1S", 0.08f },
            { "env1R", 0.706f }, { "env2A", 0.0025f }, { "env2D", 0.371f }, { "env2S", 0.0f },
            { "env2R", 0.339f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.529f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.48f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.276f }, { "delayMix", 0.37f },
            { "delayTime", 296.4f }, { "delayFeedback", 0.424f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.275f },
            { "reverbDecay", 3.59f }
        }
    });

    // 502: Frost Echo
    presets.push_back({
        "Frost Echo", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.49f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.185f }, { "unisonSpread", 0.684f },
            { "osc2Mix", 0.54f }, { "osc2Semi", 12.0f }, { "osc2Fine", -6.594f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 5646.8f }, { "filter1Res", 0.23f },
            { "filter1EnvAmt", 0.395f }, { "env1A", 0.0036f }, { "env1D", 0.414f }, { "env1S", 0.07f },
            { "env1R", 0.447f }, { "env2A", 0.0024f }, { "env2D", 0.21f }, { "env2S", 0.0f },
            { "env2R", 0.329f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.615f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.487f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.404f }, { "delayMix", 0.422f },
            { "delayTime", 392.1f }, { "delayFeedback", 0.381f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.378f },
            { "reverbDecay", 4.13f }
        }
    });

    // 503: Trance Saw Pluck
    presets.push_back({
        "Trance Saw Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.294f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.222f }, { "unisonSpread", 0.875f },
            { "osc2Mix", 0.644f }, { "osc2Semi", 0.0f }, { "osc2Fine", 3.437f }, { "subMix", 0.382f },
            { "subShape", 0.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 673.3f }, { "filter1Res", 0.278f },
            { "filter1EnvAmt", 0.825f }, { "env1A", 0.0029f }, { "env1D", 0.442f }, { "env1S", 0.05f },
            { "env1R", 0.404f }, { "env2A", 0.0019f }, { "env2D", 0.212f }, { "env2S", 0.0f },
            { "env2R", 0.327f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.445f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.434f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.268f }, { "delayMix", 0.425f },
            { "delayTime", 299.4f }, { "delayFeedback", 0.404f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.276f },
            { "reverbDecay", 3.62f }
        }
    });

    // 504: Harp Key
    presets.push_back({
        "Harp Key", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.304f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.143f }, { "unisonSpread", 0.73f },
            { "osc2Mix", 0.607f }, { "osc2Semi", 12.0f }, { "osc2Fine", -7.648f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 1824.9f }, { "filter1Res", 0.299f },
            { "filter1EnvAmt", 0.541f }, { "env1A", 0.0008f }, { "env1D", 0.63f }, { "env1S", 0.03f },
            { "env1R", 0.415f }, { "env2A", 0.0029f }, { "env2D", 0.173f }, { "env2S", 0.0f },
            { "env2R", 0.275f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.476f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.544f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.39f }, { "delayMix", 0.369f },
            { "delayTime", 345.6f }, { "delayFeedback", 0.408f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.338f },
            { "reverbDecay", 3.4f }
        }
    });

    // 505: Prism Shard
    presets.push_back({
        "Prism Shard", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.436f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.222f }, { "unisonSpread", 0.66f },
            { "osc2Mix", 0.483f }, { "osc2Semi", 12.0f }, { "osc2Fine", 4.033f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 6122.5f }, { "filter1Res", 0.277f },
            { "filter1EnvAmt", 0.454f }, { "env1A", 0.0006f }, { "env1D", 0.562f }, { "env1S", 0.04f },
            { "env1R", 0.719f }, { "env2A", 0.0022f }, { "env2D", 0.321f }, { "env2S", 0.0f },
            { "env2R", 0.373f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.612f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.536f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.312f }, { "delayMix", 0.335f },
            { "delayTime", 295.2f }, { "delayFeedback", 0.415f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.263f },
            { "reverbDecay", 2.78f }
        }
    });

    // 506: Pulse Poly Pluck
    presets.push_back({
        "Pulse Poly Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.494f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.863f },
            { "osc2Mix", 0.674f }, { "osc2Semi", 0.0f }, { "osc2Fine", 0.089f }, { "subMix", 0.284f },
            { "subShape", 0.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 612.4f }, { "filter1Res", 0.271f },
            { "filter1EnvAmt", 0.634f }, { "env1A", 0.0021f }, { "env1D", 0.537f }, { "env1S", 0.03f },
            { "env1R", 0.589f }, { "env2A", 0.0018f }, { "env2D", 0.305f }, { "env2S", 0.0f },
            { "env2R", 0.203f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.573f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.428f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.421f }, { "delayMix", 0.336f },
            { "delayTime", 361.5f }, { "delayFeedback", 0.39f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.289f },
            { "reverbDecay", 3.64f }
        }
    });

    // 507: Nylon Mallet
    presets.push_back({
        "Nylon Mallet", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.251f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.222f }, { "unisonSpread", 0.747f },
            { "osc2Mix", 0.455f }, { "osc2Semi", 0.0f }, { "osc2Fine", 3.573f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 3073.0f }, { "filter1Res", 0.396f },
            { "filter1EnvAmt", 0.512f }, { "env1A", 0.0023f }, { "env1D", 0.595f }, { "env1S", 0.06f },
            { "env1R", 0.244f }, { "env2A", 0.0007f }, { "env2D", 0.147f }, { "env2S", 0.0f },
            { "env2R", 0.374f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.618f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.572f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.391f }, { "delayMix", 0.378f },
            { "delayTime", 339.2f }, { "delayFeedback", 0.44f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.363f },
            { "reverbDecay", 4.64f }
        }
    });

    // 508: Celestial Pluck
    presets.push_back({
        "Celestial Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.297f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.145f }, { "unisonSpread", 0.751f },
            { "osc2Mix", 0.641f }, { "osc2Semi", 12.0f }, { "osc2Fine", 5.623f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 5225.9f }, { "filter1Res", 0.299f },
            { "filter1EnvAmt", 0.391f }, { "env1A", 0.0035f }, { "env1D", 0.6f }, { "env1S", 0.03f },
            { "env1R", 0.227f }, { "env2A", 0.0012f }, { "env2D", 0.229f }, { "env2S", 0.0f },
            { "env2R", 0.318f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.502f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.48f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.297f }, { "delayMix", 0.421f },
            { "delayTime", 292.3f }, { "delayFeedback", 0.381f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.261f },
            { "reverbDecay", 3.69f }
        }
    });

    // 509: Sunset Wave
    presets.push_back({
        "Sunset Wave", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.408f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.273f }, { "unisonSpread", 0.725f },
            { "osc2Mix", 0.456f }, { "osc2Semi", 0.0f }, { "osc2Fine", -1.035f }, { "subMix", 0.293f },
            { "subShape", 0.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 451.6f }, { "filter1Res", 0.377f },
            { "filter1EnvAmt", 0.795f }, { "env1A", 0.0029f }, { "env1D", 0.538f }, { "env1S", 0.01f },
            { "env1R", 0.664f }, { "env2A", 0.0024f }, { "env2D", 0.279f }, { "env2S", 0.0f },
            { "env2R", 0.168f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.496f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.496f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.414f }, { "delayMix", 0.287f },
            { "delayTime", 329.7f }, { "delayFeedback", 0.36f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.377f },
            { "reverbDecay", 4.46f }
        }
    });

    // 510: Balafon Chime
    presets.push_back({
        "Balafon Chime", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.45f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.261f }, { "unisonSpread", 0.656f },
            { "osc2Mix", 0.691f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.271f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 2315.9f }, { "filter1Res", 0.294f },
            { "filter1EnvAmt", 0.494f }, { "env1A", 0.0033f }, { "env1D", 0.463f }, { "env1S", 0.07f },
            { "env1R", 0.538f }, { "env2A", 0.0009f }, { "env2D", 0.149f }, { "env2S", 0.0f },
            { "env2R", 0.32f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.548f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.484f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.286f }, { "delayMix", 0.302f },
            { "delayTime", 283.2f }, { "delayFeedback", 0.461f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.415f },
            { "reverbDecay", 4.25f }
        }
    });

    // 511: Prism Prism I
    presets.push_back({
        "Prism Prism I", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.544f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.226f }, { "unisonSpread", 0.71f },
            { "osc2Mix", 0.577f }, { "osc2Semi", 12.0f }, { "osc2Fine", -2.105f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 4733.3f }, { "filter1Res", 0.291f },
            { "filter1EnvAmt", 0.494f }, { "env1A", 0.0024f }, { "env1D", 0.371f }, { "env1S", 0.01f },
            { "env1R", 0.56f }, { "env2A", 0.0026f }, { "env2D", 0.284f }, { "env2S", 0.0f },
            { "env2R", 0.288f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.54f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.411f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.312f }, { "delayMix", 0.272f },
            { "delayTime", 382.3f }, { "delayFeedback", 0.377f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.293f },
            { "reverbDecay", 3.41f }
        }
    });

    // 512: Melodic Chord Pluck
    presets.push_back({
        "Melodic Chord Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.513f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.192f }, { "unisonSpread", 0.673f },
            { "osc2Mix", 0.515f }, { "osc2Semi", 0.0f }, { "osc2Fine", -2.667f }, { "subMix", 0.387f },
            { "subShape", 0.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 859.6f }, { "filter1Res", 0.259f },
            { "filter1EnvAmt", 0.748f }, { "env1A", 0.0033f }, { "env1D", 0.486f }, { "env1S", 0.03f },
            { "env1R", 0.285f }, { "env2A", 0.0025f }, { "env2D", 0.371f }, { "env2S", 0.0f },
            { "env2R", 0.415f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.468f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.524f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.283f }, { "delayMix", 0.411f },
            { "delayTime", 270.2f }, { "delayFeedback", 0.351f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.36f },
            { "reverbDecay", 3.83f }
        }
    });

    // 513: Acoustic Note
    presets.push_back({
        "Acoustic Note", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.418f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.165f }, { "unisonSpread", 0.785f },
            { "osc2Mix", 0.598f }, { "osc2Semi", 12.0f }, { "osc2Fine", -7.173f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 1554.3f }, { "filter1Res", 0.441f },
            { "filter1EnvAmt", 0.443f }, { "env1A", 0.0032f }, { "env1D", 0.488f }, { "env1S", 0.03f },
            { "env1R", 0.365f }, { "env2A", 0.0027f }, { "env2D", 0.242f }, { "env2S", 0.0f },
            { "env2R", 0.4f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.4f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.479f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.234f }, { "delayMix", 0.361f },
            { "delayTime", 276.5f }, { "delayFeedback", 0.491f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.337f },
            { "reverbDecay", 4.3f }
        }
    });

    // 514: Celestial Bell
    presets.push_back({
        "Celestial Bell", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.373f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.27f }, { "unisonSpread", 0.645f },
            { "osc2Mix", 0.6f }, { "osc2Semi", 0.0f }, { "osc2Fine", 1.739f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 3158.6f }, { "filter1Res", 0.321f },
            { "filter1EnvAmt", 0.451f }, { "env1A", 0.0034f }, { "env1D", 0.361f }, { "env1S", 0.01f },
            { "env1R", 0.61f }, { "env2A", 0.0007f }, { "env2D", 0.142f }, { "env2S", 0.0f },
            { "env2R", 0.332f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.541f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.444f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.363f }, { "delayMix", 0.423f },
            { "delayTime", 352.9f }, { "delayFeedback", 0.388f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.326f },
            { "reverbDecay", 3.01f }
        }
    });

    // 515: Hypnotic Poly Pluck
    presets.push_back({
        "Hypnotic Poly Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.365f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.208f }, { "unisonSpread", 0.738f },
            { "osc2Mix", 0.48f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.469f }, { "subMix", 0.434f },
            { "subShape", 0.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 586.7f }, { "filter1Res", 0.357f },
            { "filter1EnvAmt", 0.771f }, { "env1A", 0.0034f }, { "env1D", 0.606f }, { "env1S", 0.05f },
            { "env1R", 0.281f }, { "env2A", 0.0014f }, { "env2D", 0.375f }, { "env2S", 0.0f },
            { "env2R", 0.2f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.481f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.573f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.361f }, { "delayMix", 0.435f },
            { "delayTime", 266.0f }, { "delayFeedback", 0.41f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.391f },
            { "reverbDecay", 3.05f }
        }
    });

    // 516: Ceramic Chime
    presets.push_back({
        "Ceramic Chime", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.284f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.163f }, { "unisonSpread", 0.697f },
            { "osc2Mix", 0.693f }, { "osc2Semi", 12.0f }, { "osc2Fine", -5.871f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 1836.3f }, { "filter1Res", 0.377f },
            { "filter1EnvAmt", 0.535f }, { "env1A", 0.0037f }, { "env1D", 0.487f }, { "env1S", 0.08f },
            { "env1R", 0.425f }, { "env2A", 0.0028f }, { "env2D", 0.341f }, { "env2S", 0.0f },
            { "env2R", 0.179f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.613f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.415f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.285f }, { "delayMix", 0.345f },
            { "delayTime", 327.5f }, { "delayFeedback", 0.451f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.401f },
            { "reverbDecay", 3.96f }
        }
    });

    // 517: Prism Shard I
    presets.push_back({
        "Prism Shard I", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.324f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.277f }, { "unisonSpread", 0.665f },
            { "osc2Mix", 0.651f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.48f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 5345.9f }, { "filter1Res", 0.305f },
            { "filter1EnvAmt", 0.519f }, { "env1A", 0.0026f }, { "env1D", 0.222f }, { "env1S", 0.0f },
            { "env1R", 0.443f }, { "env2A", 0.002f }, { "env2D", 0.364f }, { "env2S", 0.0f },
            { "env2R", 0.271f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.614f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.486f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.363f }, { "delayMix", 0.337f },
            { "delayTime", 384.2f }, { "delayFeedback", 0.421f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.452f },
            { "reverbDecay", 2.43f }
        }
    });

    // 518: Mau5 Spark
    presets.push_back({
        "Mau5 Spark", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.403f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.156f }, { "unisonSpread", 0.849f },
            { "osc2Mix", 0.667f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.121f }, { "subMix", 0.354f },
            { "subShape", 0.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 946.8f }, { "filter1Res", 0.229f },
            { "filter1EnvAmt", 0.827f }, { "env1A", 0.004f }, { "env1D", 0.638f }, { "env1S", 0.07f },
            { "env1R", 0.375f }, { "env2A", 0.0024f }, { "env2D", 0.249f }, { "env2S", 0.0f },
            { "env2R", 0.449f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.448f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.458f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.417f }, { "delayMix", 0.406f },
            { "delayTime", 398.1f }, { "delayFeedback", 0.389f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.27f },
            { "reverbDecay", 2.38f }
        }
    });

    // 519: Organic String
    presets.push_back({
        "Organic String", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.387f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.273f }, { "unisonSpread", 0.707f },
            { "osc2Mix", 0.567f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.425f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 1990.6f }, { "filter1Res", 0.403f },
            { "filter1EnvAmt", 0.555f }, { "env1A", 0.0019f }, { "env1D", 0.299f }, { "env1S", 0.07f },
            { "env1R", 0.507f }, { "env2A", 0.0025f }, { "env2D", 0.171f }, { "env2S", 0.0f },
            { "env2R", 0.312f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.615f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.568f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.253f }, { "delayMix", 0.38f },
            { "delayTime", 385.5f }, { "delayFeedback", 0.486f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.276f },
            { "reverbDecay", 2.79f }
        }
    });

    // 520: Ice Chime
    presets.push_back({
        "Ice Chime", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.359f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.221f }, { "unisonSpread", 0.846f },
            { "osc2Mix", 0.667f }, { "osc2Semi", 12.0f }, { "osc2Fine", -6.246f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 5913.3f }, { "filter1Res", 0.337f },
            { "filter1EnvAmt", 0.459f }, { "env1A", 0.0018f }, { "env1D", 0.667f }, { "env1S", 0.0f },
            { "env1R", 0.221f }, { "env2A", 0.0025f }, { "env2D", 0.173f }, { "env2S", 0.0f },
            { "env2R", 0.355f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.468f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.411f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.266f }, { "delayMix", 0.393f },
            { "delayTime", 332.6f }, { "delayFeedback", 0.423f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.324f },
            { "reverbDecay", 4.61f }
        }
    });

    // 521: Neon Poly Pluck
    presets.push_back({
        "Neon Poly Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.528f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.17f }, { "unisonSpread", 0.694f },
            { "osc2Mix", 0.465f }, { "osc2Semi", 0.0f }, { "osc2Fine", -7.869f }, { "subMix", 0.315f },
            { "subShape", 0.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 1116.6f }, { "filter1Res", 0.258f },
            { "filter1EnvAmt", 0.825f }, { "env1A", 0.0007f }, { "env1D", 0.664f }, { "env1S", 0.06f },
            { "env1R", 0.443f }, { "env2A", 0.0006f }, { "env2D", 0.22f }, { "env2S", 0.0f },
            { "env2R", 0.275f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.609f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.383f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.26f }, { "delayMix", 0.42f },
            { "delayTime", 368.3f }, { "delayFeedback", 0.475f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.389f },
            { "reverbDecay", 3.97f }
        }
    });

    // 522: Koto Harp
    presets.push_back({
        "Koto Harp", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.274f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.148f }, { "unisonSpread", 0.831f },
            { "osc2Mix", 0.599f }, { "osc2Semi", 0.0f }, { "osc2Fine", 1.58f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 2000.1f }, { "filter1Res", 0.455f },
            { "filter1EnvAmt", 0.424f }, { "env1A", 0.0015f }, { "env1D", 0.236f }, { "env1S", 0.05f },
            { "env1R", 0.674f }, { "env2A", 0.0006f }, { "env2D", 0.184f }, { "env2S", 0.0f },
            { "env2R", 0.374f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.556f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.479f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.43f }, { "delayMix", 0.279f },
            { "delayTime", 393.6f }, { "delayFeedback", 0.42f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.309f },
            { "reverbDecay", 4.71f }
        }
    });

    // 523: Prism Bell Pluck
    presets.push_back({
        "Prism Bell Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.262f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.193f }, { "unisonSpread", 0.778f },
            { "osc2Mix", 0.575f }, { "osc2Semi", 12.0f }, { "osc2Fine", 7.069f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 2960.9f }, { "filter1Res", 0.326f },
            { "filter1EnvAmt", 0.481f }, { "env1A", 0.0016f }, { "env1D", 0.559f }, { "env1S", 0.07f },
            { "env1R", 0.679f }, { "env2A", 0.0029f }, { "env2D", 0.229f }, { "env2S", 0.0f },
            { "env2R", 0.235f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.442f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.388f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.425f }, { "delayMix", 0.353f },
            { "delayTime", 377.3f }, { "delayFeedback", 0.456f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.421f },
            { "reverbDecay", 4.01f }
        }
    });

    // 524: Ibiza Spark
    presets.push_back({
        "Ibiza Spark", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.558f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.251f }, { "unisonSpread", 0.672f },
            { "osc2Mix", 0.61f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.482f }, { "subMix", 0.263f },
            { "subShape", 0.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 591.7f }, { "filter1Res", 0.246f },
            { "filter1EnvAmt", 0.756f }, { "env1A", 0.003f }, { "env1D", 0.422f }, { "env1S", 0.07f },
            { "env1R", 0.379f }, { "env2A", 0.0029f }, { "env2D", 0.3f }, { "env2S", 0.0f },
            { "env2R", 0.236f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.591f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.472f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.369f }, { "delayMix", 0.357f },
            { "delayTime", 353.2f }, { "delayFeedback", 0.388f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.375f },
            { "reverbDecay", 4.04f }
        }
    });

    // 525: Wooden Key
    presets.push_back({
        "Wooden Key", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.498f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.205f }, { "unisonSpread", 0.66f },
            { "osc2Mix", 0.477f }, { "osc2Semi", 12.0f }, { "osc2Fine", -6.557f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 1899.2f }, { "filter1Res", 0.363f },
            { "filter1EnvAmt", 0.436f }, { "env1A", 0.0028f }, { "env1D", 0.655f }, { "env1S", 0.08f },
            { "env1R", 0.588f }, { "env2A", 0.0015f }, { "env2D", 0.227f }, { "env2S", 0.0f },
            { "env2R", 0.222f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.573f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.486f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.417f }, { "delayMix", 0.351f },
            { "delayTime", 276.8f }, { "delayFeedback", 0.512f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.298f },
            { "reverbDecay", 3.84f }
        }
    });

    // 526: FM Bell Pluck
    presets.push_back({
        "FM Bell Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.471f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.144f }, { "unisonSpread", 0.625f },
            { "osc2Mix", 0.647f }, { "osc2Semi", 12.0f }, { "osc2Fine", -7.401f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 3617.6f }, { "filter1Res", 0.266f },
            { "filter1EnvAmt", 0.416f }, { "env1A", 0.0021f }, { "env1D", 0.653f }, { "env1S", 0.06f },
            { "env1R", 0.675f }, { "env2A", 0.0016f }, { "env2D", 0.16f }, { "env2S", 0.0f },
            { "env2R", 0.337f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.51f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.506f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.347f }, { "delayMix", 0.362f },
            { "delayTime", 361.0f }, { "delayFeedback", 0.433f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.29f },
            { "reverbDecay", 3.67f }
        }
    });

    // 527: Afterlife Chord Pluck
    presets.push_back({
        "Afterlife Chord Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.229f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.147f }, { "unisonSpread", 0.785f },
            { "osc2Mix", 0.557f }, { "osc2Semi", 0.0f }, { "osc2Fine", 0.876f }, { "subMix", 0.406f },
            { "subShape", 0.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 1087.8f }, { "filter1Res", 0.297f },
            { "filter1EnvAmt", 0.76f }, { "env1A", 0.0023f }, { "env1D", 0.222f }, { "env1S", 0.02f },
            { "env1R", 0.334f }, { "env2A", 0.0013f }, { "env2D", 0.155f }, { "env2S", 0.0f },
            { "env2R", 0.313f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.528f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.503f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.339f }, { "delayMix", 0.348f },
            { "delayTime", 309.9f }, { "delayFeedback", 0.493f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.264f },
            { "reverbDecay", 3.64f }
        }
    });

    // 528: Bamboo Chime
    presets.push_back({
        "Bamboo Chime", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.42f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.164f }, { "unisonSpread", 0.876f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 12.0f }, { "osc2Fine", -1.0f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 2943.5f }, { "filter1Res", 0.439f },
            { "filter1EnvAmt", 0.423f }, { "env1A", 0.0006f }, { "env1D", 0.37f }, { "env1S", 0.0f },
            { "env1R", 0.32f }, { "env2A", 0.0019f }, { "env2D", 0.218f }, { "env2S", 0.0f },
            { "env2R", 0.216f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.588f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.53f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.376f }, { "delayMix", 0.376f },
            { "delayTime", 367.1f }, { "delayFeedback", 0.443f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.36f },
            { "reverbDecay", 3.11f }
        }
    });

    // 529: Shimmer Bell Pluck
    presets.push_back({
        "Shimmer Bell Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.303f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.265f }, { "unisonSpread", 0.81f },
            { "osc2Mix", 0.527f }, { "osc2Semi", 12.0f }, { "osc2Fine", -7.279f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 3711.3f }, { "filter1Res", 0.343f },
            { "filter1EnvAmt", 0.544f }, { "env1A", 0.0037f }, { "env1D", 0.247f }, { "env1S", 0.01f },
            { "env1R", 0.695f }, { "env2A", 0.0011f }, { "env2D", 0.196f }, { "env2S", 0.0f },
            { "env2R", 0.197f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.455f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.444f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.32f }, { "delayMix", 0.264f },
            { "delayTime", 294.7f }, { "delayFeedback", 0.397f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.356f },
            { "reverbDecay", 2.66f }
        }
    });

    // 530: Euphoric Wave
    presets.push_back({
        "Euphoric Wave", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.358f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.2f }, { "unisonSpread", 0.867f },
            { "osc2Mix", 0.681f }, { "osc2Semi", 0.0f }, { "osc2Fine", 0.497f }, { "subMix", 0.304f },
            { "subShape", 0.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 732.3f }, { "filter1Res", 0.341f },
            { "filter1EnvAmt", 0.695f }, { "env1A", 0.0009f }, { "env1D", 0.468f }, { "env1S", 0.04f },
            { "env1R", 0.669f }, { "env2A", 0.0024f }, { "env2D", 0.28f }, { "env2S", 0.0f },
            { "env2R", 0.246f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.415f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.419f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.243f }, { "delayMix", 0.279f },
            { "delayTime", 370.6f }, { "delayFeedback", 0.414f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.42f },
            { "reverbDecay", 4.47f }
        }
    });

    // 531: Wooden String
    presets.push_back({
        "Wooden String", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.386f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.144f }, { "unisonSpread", 0.775f },
            { "osc2Mix", 0.531f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.543f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 1920.8f }, { "filter1Res", 0.481f },
            { "filter1EnvAmt", 0.545f }, { "env1A", 0.0013f }, { "env1D", 0.511f }, { "env1S", 0.01f },
            { "env1R", 0.281f }, { "env2A", 0.0017f }, { "env2D", 0.217f }, { "env2S", 0.0f },
            { "env2R", 0.377f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.513f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.384f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.257f }, { "delayMix", 0.331f },
            { "delayTime", 396.7f }, { "delayFeedback", 0.441f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.447f },
            { "reverbDecay", 4.2f }
        }
    });

    // 532: Silver Chime
    presets.push_back({
        "Silver Chime", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.29f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.172f }, { "unisonSpread", 0.624f },
            { "osc2Mix", 0.493f }, { "osc2Semi", 12.0f }, { "osc2Fine", -4.965f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 4830.2f }, { "filter1Res", 0.21f },
            { "filter1EnvAmt", 0.53f }, { "env1A", 0.002f }, { "env1D", 0.333f }, { "env1S", 0.06f },
            { "env1R", 0.443f }, { "env2A", 0.0027f }, { "env2D", 0.249f }, { "env2S", 0.0f },
            { "env2R", 0.165f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.556f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.49f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.277f }, { "delayMix", 0.418f },
            { "delayTime", 381.9f }, { "delayFeedback", 0.433f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.387f },
            { "reverbDecay", 3.15f }
        }
    });

    // 533: Euphoric Stab I
    presets.push_back({
        "Euphoric Stab I", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.549f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.216f }, { "unisonSpread", 0.858f },
            { "osc2Mix", 0.571f }, { "osc2Semi", 0.0f }, { "osc2Fine", -4.907f }, { "subMix", 0.272f },
            { "subShape", 0.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 950.8f }, { "filter1Res", 0.287f },
            { "filter1EnvAmt", 0.733f }, { "env1A", 0.0006f }, { "env1D", 0.33f }, { "env1S", 0.04f },
            { "env1R", 0.682f }, { "env2A", 0.0021f }, { "env2D", 0.222f }, { "env2S", 0.0f },
            { "env2R", 0.172f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.427f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.509f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.357f }, { "delayMix", 0.414f },
            { "delayTime", 378.3f }, { "delayFeedback", 0.518f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.337f },
            { "reverbDecay", 4.51f }
        }
    });

    // 534: Silk Harp
    presets.push_back({
        "Silk Harp", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.354f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.272f }, { "unisonSpread", 0.708f },
            { "osc2Mix", 0.515f }, { "osc2Semi", 12.0f }, { "osc2Fine", -6.843f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 1552.6f }, { "filter1Res", 0.298f },
            { "filter1EnvAmt", 0.513f }, { "env1A", 0.0028f }, { "env1D", 0.558f }, { "env1S", 0.05f },
            { "env1R", 0.305f }, { "env2A", 0.0029f }, { "env2D", 0.25f }, { "env2S", 0.0f },
            { "env2R", 0.407f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.506f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.421f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.274f }, { "delayMix", 0.369f },
            { "delayTime", 378.3f }, { "delayFeedback", 0.497f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.39f },
            { "reverbDecay", 4.02f }
        }
    });

    // 535: Sparkle Glint
    presets.push_back({
        "Sparkle Glint", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.225f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.174f }, { "unisonSpread", 0.628f },
            { "osc2Mix", 0.624f }, { "osc2Semi", 0.0f }, { "osc2Fine", -7.268f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 5791.4f }, { "filter1Res", 0.207f },
            { "filter1EnvAmt", 0.507f }, { "env1A", 0.0032f }, { "env1D", 0.439f }, { "env1S", 0.06f },
            { "env1R", 0.31f }, { "env2A", 0.0022f }, { "env2D", 0.315f }, { "env2S", 0.0f },
            { "env2R", 0.178f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.452f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.548f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.382f }, { "delayMix", 0.351f },
            { "delayTime", 340.3f }, { "delayFeedback", 0.463f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.381f },
            { "reverbDecay", 3.3f }
        }
    });

    // 536: Melodic Horizon
    presets.push_back({
        "Melodic Horizon", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.307f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.209f }, { "unisonSpread", 0.752f },
            { "osc2Mix", 0.619f }, { "osc2Semi", 0.0f }, { "osc2Fine", -6.679f }, { "subMix", 0.278f },
            { "subShape", 0.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 929.9f }, { "filter1Res", 0.396f },
            { "filter1EnvAmt", 0.788f }, { "env1A", 0.001f }, { "env1D", 0.598f }, { "env1S", 0.01f },
            { "env1R", 0.486f }, { "env2A", 0.0019f }, { "env2D", 0.277f }, { "env2S", 0.0f },
            { "env2R", 0.194f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.5f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.529f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.369f }, { "delayMix", 0.366f },
            { "delayTime", 347.4f }, { "delayFeedback", 0.474f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.415f },
            { "reverbDecay", 2.82f }
        }
    });

    // 537: Celtic Kalimba
    presets.push_back({
        "Celtic Kalimba", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.313f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.168f }, { "unisonSpread", 0.695f },
            { "osc2Mix", 0.506f }, { "osc2Semi", 12.0f }, { "osc2Fine", 5.105f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 2059.9f }, { "filter1Res", 0.387f },
            { "filter1EnvAmt", 0.493f }, { "env1A", 0.0007f }, { "env1D", 0.279f }, { "env1S", 0.06f },
            { "env1R", 0.56f }, { "env2A", 0.0011f }, { "env2D", 0.228f }, { "env2S", 0.0f },
            { "env2R", 0.221f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.526f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.538f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.342f }, { "delayMix", 0.405f },
            { "delayTime", 399.2f }, { "delayFeedback", 0.417f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.356f },
            { "reverbDecay", 4.57f }
        }
    });

    // 538: FM Prism
    presets.push_back({
        "FM Prism", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.239f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.239f }, { "unisonSpread", 0.698f },
            { "osc2Mix", 0.541f }, { "osc2Semi", 12.0f }, { "osc2Fine", 5.081f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 5714.8f }, { "filter1Res", 0.36f },
            { "filter1EnvAmt", 0.367f }, { "env1A", 0.0024f }, { "env1D", 0.362f }, { "env1S", 0.07f },
            { "env1R", 0.698f }, { "env2A", 0.002f }, { "env2D", 0.268f }, { "env2S", 0.0f },
            { "env2R", 0.352f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.572f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.446f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.256f }, { "delayMix", 0.39f },
            { "delayTime", 365.7f }, { "delayFeedback", 0.357f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.274f },
            { "reverbDecay", 2.55f }
        }
    });

    // 539: Euphoric Beacon
    presets.push_back({
        "Euphoric Beacon", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.226f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.178f }, { "unisonSpread", 0.632f },
            { "osc2Mix", 0.452f }, { "osc2Semi", 0.0f }, { "osc2Fine", -6.289f }, { "subMix", 0.444f },
            { "subShape", 0.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 883.6f }, { "filter1Res", 0.267f },
            { "filter1EnvAmt", 0.647f }, { "env1A", 0.0026f }, { "env1D", 0.62f }, { "env1S", 0.0f },
            { "env1R", 0.255f }, { "env2A", 0.0029f }, { "env2D", 0.277f }, { "env2S", 0.0f },
            { "env2R", 0.358f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.546f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.553f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.318f }, { "delayMix", 0.345f },
            { "delayTime", 379.6f }, { "delayFeedback", 0.429f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.371f },
            { "reverbDecay", 2.31f }
        }
    });

    // 540: Balafon Resonance
    presets.push_back({
        "Balafon Resonance", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.334f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.278f }, { "unisonSpread", 0.839f },
            { "osc2Mix", 0.46f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.74f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 1806.6f }, { "filter1Res", 0.497f },
            { "filter1EnvAmt", 0.643f }, { "env1A", 0.0007f }, { "env1D", 0.618f }, { "env1S", 0.06f },
            { "env1R", 0.458f }, { "env2A", 0.0022f }, { "env2D", 0.31f }, { "env2S", 0.0f },
            { "env2R", 0.366f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.593f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.39f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.236f }, { "delayMix", 0.357f },
            { "delayTime", 299.0f }, { "delayFeedback", 0.404f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.35f },
            { "reverbDecay", 3.37f }
        }
    });

    // 541: Bell Spark
    presets.push_back({
        "Bell Spark", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.569f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.273f }, { "unisonSpread", 0.75f },
            { "osc2Mix", 0.492f }, { "osc2Semi", 12.0f }, { "osc2Fine", 4.978f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 2878.1f }, { "filter1Res", 0.277f },
            { "filter1EnvAmt", 0.437f }, { "env1A", 0.0033f }, { "env1D", 0.623f }, { "env1S", 0.07f },
            { "env1R", 0.268f }, { "env2A", 0.001f }, { "env2D", 0.259f }, { "env2S", 0.0f },
            { "env2R", 0.309f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.456f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.414f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.423f }, { "delayMix", 0.262f },
            { "delayTime", 372.1f }, { "delayFeedback", 0.519f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.381f },
            { "reverbDecay", 2.67f }
        }
    });

    // 542: Trance Poly Pluck
    presets.push_back({
        "Trance Poly Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.329f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.203f }, { "unisonSpread", 0.622f },
            { "osc2Mix", 0.515f }, { "osc2Semi", 0.0f }, { "osc2Fine", -7.927f }, { "subMix", 0.342f },
            { "subShape", 0.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 1115.8f }, { "filter1Res", 0.278f },
            { "filter1EnvAmt", 0.763f }, { "env1A", 0.0011f }, { "env1D", 0.527f }, { "env1S", 0.0f },
            { "env1R", 0.313f }, { "env2A", 0.0015f }, { "env2D", 0.276f }, { "env2S", 0.0f },
            { "env2R", 0.22f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.517f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.466f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.293f }, { "delayMix", 0.379f },
            { "delayTime", 344.0f }, { "delayFeedback", 0.421f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.41f },
            { "reverbDecay", 2.56f }
        }
    });

    // 543: Harp Kalimba
    presets.push_back({
        "Harp Kalimba", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.343f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.232f }, { "unisonSpread", 0.749f },
            { "osc2Mix", 0.538f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.23f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 2668.1f }, { "filter1Res", 0.456f },
            { "filter1EnvAmt", 0.509f }, { "env1A", 0.0025f }, { "env1D", 0.333f }, { "env1S", 0.06f },
            { "env1R", 0.459f }, { "env2A", 0.0021f }, { "env2D", 0.205f }, { "env2S", 0.0f },
            { "env2R", 0.415f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.496f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.561f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.344f }, { "delayMix", 0.319f },
            { "delayTime", 327.2f }, { "delayFeedback", 0.377f }, { "fx_delay_tape_mode", 1.0f }, { "reverbMix", 0.416f },
            { "reverbDecay", 4.11f }
        }
    });

    // 544: Celestial Shard
    presets.push_back({
        "Celestial Shard", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.501f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.258f }, { "unisonSpread", 0.76f },
            { "osc2Mix", 0.458f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.724f }, { "subMix", 0.0f },
            { "subShape", 0.0f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 3503.9f }, { "filter1Res", 0.265f },
            { "filter1EnvAmt", 0.422f }, { "env1A", 0.0028f }, { "env1D", 0.673f }, { "env1S", 0.05f },
            { "env1R", 0.494f }, { "env2A", 0.0025f }, { "env2D", 0.344f }, { "env2S", 0.0f },
            { "env2R", 0.345f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.521f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.5f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.279f }, { "delayMix", 0.395f },
            { "delayTime", 302.6f }, { "delayFeedback", 0.47f }, { "fx_delay_tape_mode", 0.0f }, { "reverbMix", 0.43f },
            { "reverbDecay", 4.45f }
        }
    });

    // 545: Chime Keys
    presets.push_back({
        "Chime Keys", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.631f }, { "osc2Mix", 0.555f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.98f },
            { "osc3Mix", 0.258f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.234f }, { "vintageDrift", 0.327f },
            { "voiceSpread", 0.557f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 5699.1f }, { "filter1Res", 0.234f },
            { "filter1EnvAmt", 0.497f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.74f }, { "env1A", 0.0022f },
            { "env1D", 1.773f }, { "env1S", 0.33f }, { "env1R", 0.591f }, { "env2A", 0.0023f },
            { "env2D", 0.441f }, { "env2S", 0.27f }, { "env2R", 0.447f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.402f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.364f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.447f }, { "phaserMix", 0.0f }, { "delayMix", 0.18f }, { "reverbMix", 0.326f },
            { "reverbDecay", 3.48f }
        }
    });

    // 546: Lo-Fi Salon
    presets.push_back({
        "Lo-Fi Salon", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.546f }, { "osc2Mix", 0.652f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.58f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.712f },
            { "voiceSpread", 0.65f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 1418.2f }, { "filter1Res", 0.205f },
            { "filter1EnvAmt", 0.379f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 1.13f }, { "env1A", 0.0087f },
            { "env1D", 1.343f }, { "env1S", 0.18f }, { "env1R", 0.543f }, { "env2A", 0.0036f },
            { "env2D", 0.383f }, { "env2S", 0.09f }, { "env2R", 0.337f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.556f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.031f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.54f }, { "phaserMix", 0.0f }, { "delayMix", 0.211f }, { "reverbMix", 0.323f },
            { "reverbDecay", 3.99f }, { "sat_lofi_mode", 5.0f }, { "sat_lofi_amount", 0.339f }
        }
    });

    // 547: Bitey Reed
    presets.push_back({
        "Bitey Reed", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.42f }, { "osc2Mix", 0.648f }, { "osc2Semi", 0.0f }, { "osc2Fine", -4.791f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.325f },
            { "voiceSpread", 0.663f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 3612.8f }, { "filter1Res", 0.287f },
            { "filter1EnvAmt", 0.554f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.64f }, { "env1A", 0.0015f },
            { "env1D", 1.228f }, { "env1S", 0.39f }, { "env1R", 0.468f }, { "env2A", 0.0021f },
            { "env2D", 0.276f }, { "env2S", 0.15f }, { "env2R", 0.26f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.46f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.371f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.29f }, { "phaserMix", 0.311f }, { "delayMix", 0.19f }, { "reverbMix", 0.281f },
            { "reverbDecay", 2.06f }
        }
    });

    // 548: Velvet Keys
    presets.push_back({
        "Velvet Keys", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.597f }, { "osc2Mix", 0.436f }, { "osc2Semi", 12.0f }, { "osc2Fine", 2.593f },
            { "osc3Mix", 0.418f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.235f }, { "vintageDrift", 0.313f },
            { "voiceSpread", 0.519f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 5483.8f }, { "filter1Res", 0.137f },
            { "filter1EnvAmt", 0.368f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.38f }, { "env1A", 0.0068f },
            { "env1D", 1.341f }, { "env1S", 0.31f }, { "env1R", 0.632f }, { "env2A", 0.0014f },
            { "env2D", 0.54f }, { "env2S", 0.1f }, { "env2R", 0.258f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.523f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.504f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.464f }, { "phaserMix", 0.0f }, { "delayMix", 0.276f }, { "reverbMix", 0.344f },
            { "reverbDecay", 3.62f }
        }
    });

    // 549: Faded Boards
    presets.push_back({
        "Faded Boards", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.679f }, { "osc2Mix", 0.525f }, { "osc2Semi", 0.0f }, { "osc2Fine", 1.553f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.69f },
            { "voiceSpread", 0.484f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 1608.9f }, { "filter1Res", 0.206f },
            { "filter1EnvAmt", 0.333f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 1.54f }, { "env1A", 0.0066f },
            { "env1D", 0.833f }, { "env1S", 0.46f }, { "env1R", 0.919f }, { "env2A", 0.0069f },
            { "env2D", 0.579f }, { "env2S", 0.24f }, { "env2R", 0.635f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.397f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.043f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.31f }, { "phaserMix", 0.0f }, { "delayMix", 0.181f }, { "reverbMix", 0.387f },
            { "reverbDecay", 3.13f }, { "sat_lofi_mode", 5.0f }, { "sat_lofi_amount", 0.32f }
        }
    });

    // 550: Transistor Hammond
    presets.push_back({
        "Transistor Hammond", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.468f }, { "osc2Mix", 0.496f }, { "osc2Semi", 0.0f }, { "osc2Fine", -4.003f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.261f },
            { "voiceSpread", 0.474f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 3510.8f }, { "filter1Res", 0.405f },
            { "filter1EnvAmt", 0.572f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.5f }, { "env1A", 0.0089f },
            { "env1D", 1.811f }, { "env1S", 0.29f }, { "env1R", 0.533f }, { "env2A", 0.0025f },
            { "env2D", 0.611f }, { "env2S", 0.13f }, { "env2R", 0.612f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.453f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.446f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.384f }, { "phaserMix", 0.25f }, { "delayMix", 0.219f }, { "reverbMix", 0.419f },
            { "reverbDecay", 3.56f }
        }
    });

    // 551: Pure EP
    presets.push_back({
        "Pure EP", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.527f }, { "osc2Mix", 0.66f }, { "osc2Semi", 12.0f }, { "osc2Fine", -0.356f },
            { "osc3Mix", 0.355f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.245f }, { "vintageDrift", 0.188f },
            { "voiceSpread", 0.571f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 4422.4f }, { "filter1Res", 0.203f },
            { "filter1EnvAmt", 0.385f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.43f }, { "env1A", 0.0102f },
            { "env1D", 1.564f }, { "env1S", 0.3f }, { "env1R", 0.725f }, { "env2A", 0.0036f },
            { "env2D", 0.335f }, { "env2S", 0.26f }, { "env2R", 0.392f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.406f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.366f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.351f }, { "phaserMix", 0.0f }, { "delayMix", 0.151f }, { "reverbMix", 0.365f },
            { "reverbDecay", 2.88f }
        }
    });

    // 552: Worn Boards
    presets.push_back({
        "Worn Boards", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.488f }, { "osc2Mix", 0.593f }, { "osc2Semi", 0.0f }, { "osc2Fine", 2.735f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.875f },
            { "voiceSpread", 0.608f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 2053.1f }, { "filter1Res", 0.294f },
            { "filter1EnvAmt", 0.38f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 2.02f }, { "env1A", 0.0116f },
            { "env1D", 1.304f }, { "env1S", 0.45f }, { "env1R", 0.923f }, { "env2A", 0.0074f },
            { "env2D", 0.382f }, { "env2S", 0.08f }, { "env2R", 0.639f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.473f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.066f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.389f }, { "phaserMix", 0.0f }, { "delayMix", 0.206f }, { "reverbMix", 0.306f },
            { "reverbDecay", 2.3f }, { "sat_lofi_mode", 5.0f }, { "sat_lofi_amount", 0.206f }
        }
    });

    // 553: Rotary Vox
    presets.push_back({
        "Rotary Vox", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.413f }, { "osc2Mix", 0.648f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.083f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.228f },
            { "voiceSpread", 0.653f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 4222.7f }, { "filter1Res", 0.498f },
            { "filter1EnvAmt", 0.524f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.58f }, { "env1A", 0.0091f },
            { "env1D", 1.764f }, { "env1S", 0.42f }, { "env1R", 0.83f }, { "env2A", 0.0053f },
            { "env2D", 0.394f }, { "env2S", 0.08f }, { "env2R", 0.486f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.389f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.374f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.412f }, { "phaserMix", 0.303f }, { "delayMix", 0.224f }, { "reverbMix", 0.366f },
            { "reverbDecay", 2.23f }
        }
    });

    // 554: Tine Keys
    presets.push_back({
        "Tine Keys", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.365f }, { "osc2Mix", 0.574f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.509f },
            { "osc3Mix", 0.248f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.214f }, { "vintageDrift", 0.3f },
            { "voiceSpread", 0.477f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 4893.7f }, { "filter1Res", 0.208f },
            { "filter1EnvAmt", 0.382f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.83f }, { "env1A", 0.0029f },
            { "env1D", 0.872f }, { "env1S", 0.28f }, { "env1R", 0.711f }, { "env2A", 0.0057f },
            { "env2D", 0.582f }, { "env2S", 0.1f }, { "env2R", 0.619f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.43f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.369f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.5f }, { "phaserMix", 0.0f }, { "delayMix", 0.168f }, { "reverbMix", 0.323f },
            { "reverbDecay", 2.06f }
        }
    });

    // 555: Nostalgic Memories
    presets.push_back({
        "Nostalgic Memories", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.581f }, { "osc2Mix", 0.503f }, { "osc2Semi", 0.0f }, { "osc2Fine", -6.292f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.848f },
            { "voiceSpread", 0.676f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 1124.9f }, { "filter1Res", 0.281f },
            { "filter1EnvAmt", 0.407f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 1.88f }, { "env1A", 0.004f },
            { "env1D", 0.968f }, { "env1S", 0.34f }, { "env1R", 0.905f }, { "env2A", 0.0074f },
            { "env2D", 0.545f }, { "env2S", 0.27f }, { "env2R", 0.262f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.424f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.057f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.398f }, { "phaserMix", 0.0f }, { "delayMix", 0.204f }, { "reverbMix", 0.291f },
            { "reverbDecay", 2.77f }, { "sat_lofi_mode", 1.0f }, { "sat_lofi_amount", 0.272f }
        }
    });

    // 556: Funky Spinet
    presets.push_back({
        "Funky Spinet", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.403f }, { "osc2Mix", 0.486f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.034f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.355f },
            { "voiceSpread", 0.691f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 2251.6f }, { "filter1Res", 0.513f },
            { "filter1EnvAmt", 0.569f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.36f }, { "env1A", 0.0092f },
            { "env1D", 1.791f }, { "env1S", 0.43f }, { "env1R", 0.656f }, { "env2A", 0.001f },
            { "env2D", 0.614f }, { "env2S", 0.21f }, { "env2R", 0.378f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.414f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.51f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.465f }, { "phaserMix", 0.353f }, { "delayMix", 0.2f }, { "reverbMix", 0.375f },
            { "reverbDecay", 3.35f }
        }
    });

    // 557: Stage Bell Keys
    presets.push_back({
        "Stage Bell Keys", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.37f }, { "osc2Mix", 0.615f }, { "osc2Semi", 12.0f }, { "osc2Fine", -2.543f },
            { "osc3Mix", 0.362f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.237f }, { "vintageDrift", 0.345f },
            { "voiceSpread", 0.554f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 3417.7f }, { "filter1Res", 0.133f },
            { "filter1EnvAmt", 0.504f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.76f }, { "env1A", 0.0072f },
            { "env1D", 1.053f }, { "env1S", 0.37f }, { "env1R", 0.749f }, { "env2A", 0.0047f },
            { "env2D", 0.612f }, { "env2S", 0.13f }, { "env2R", 0.551f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.523f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.482f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.509f }, { "phaserMix", 0.0f }, { "delayMix", 0.237f }, { "reverbMix", 0.426f },
            { "reverbDecay", 2.02f }
        }
    });

    // 558: Analog Salon
    presets.push_back({
        "Analog Salon", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.241f }, { "osc2Mix", 0.677f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.836f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.651f },
            { "voiceSpread", 0.552f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 1320.6f }, { "filter1Res", 0.277f },
            { "filter1EnvAmt", 0.34f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 2.36f }, { "env1A", 0.0027f },
            { "env1D", 1.248f }, { "env1S", 0.14f }, { "env1R", 0.722f }, { "env2A", 0.0056f },
            { "env2D", 0.441f }, { "env2S", 0.15f }, { "env2R", 0.302f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.426f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.04f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.44f }, { "phaserMix", 0.0f }, { "delayMix", 0.145f }, { "reverbMix", 0.312f },
            { "reverbDecay", 3.92f }, { "sat_lofi_mode", 2.0f }, { "sat_lofi_amount", 0.304f }
        }
    });

    // 559: Baroque Organ
    presets.push_back({
        "Baroque Organ", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.425f }, { "osc2Mix", 0.493f }, { "osc2Semi", 0.0f }, { "osc2Fine", 1.75f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.29f },
            { "voiceSpread", 0.5f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 2531.7f }, { "filter1Res", 0.393f },
            { "filter1EnvAmt", 0.444f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.63f }, { "env1A", 0.0117f },
            { "env1D", 1.202f }, { "env1S", 0.45f }, { "env1R", 0.665f }, { "env2A", 0.0039f },
            { "env2D", 0.569f }, { "env2S", 0.24f }, { "env2R", 0.52f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.54f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.432f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.436f }, { "phaserMix", 0.358f }, { "delayMix", 0.219f }, { "reverbMix", 0.265f },
            { "reverbDecay", 3.65f }
        }
    });

    // 560: FM EP
    presets.push_back({
        "FM EP", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.625f }, { "osc2Mix", 0.57f }, { "osc2Semi", 12.0f }, { "osc2Fine", -2.682f },
            { "osc3Mix", 0.414f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.276f }, { "vintageDrift", 0.193f },
            { "voiceSpread", 0.568f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 5666.6f }, { "filter1Res", 0.223f },
            { "filter1EnvAmt", 0.479f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.66f }, { "env1A", 0.0066f },
            { "env1D", 1.273f }, { "env1S", 0.22f }, { "env1R", 0.64f }, { "env2A", 0.0069f },
            { "env2D", 0.518f }, { "env2S", 0.27f }, { "env2R", 0.521f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.493f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.463f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.469f }, { "phaserMix", 0.0f }, { "delayMix", 0.142f }, { "reverbMix", 0.245f },
            { "reverbDecay", 4.15f }
        }
    });

    // 561: Flutter Memories
    presets.push_back({
        "Flutter Memories", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.349f }, { "osc2Mix", 0.542f }, { "osc2Semi", 0.0f }, { "osc2Fine", -1.393f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.819f },
            { "voiceSpread", 0.511f }, { "filter1Model", 14.0f }, { "filter1Cutoff", 2370.7f }, { "filter1Res", 0.209f },
            { "filter1EnvAmt", 0.46f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 2.07f }, { "env1A", 0.0023f },
            { "env1D", 0.725f }, { "env1S", 0.44f }, { "env1R", 0.811f }, { "env2A", 0.0025f },
            { "env2D", 0.279f }, { "env2S", 0.17f }, { "env2R", 0.623f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.435f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.044f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.335f }, { "phaserMix", 0.0f }, { "delayMix", 0.16f }, { "reverbMix", 0.292f },
            { "reverbDecay", 3.87f }, { "sat_lofi_mode", 2.0f }, { "sat_lofi_amount", 0.199f }
        }
    });

    // 562: Baroque Hammond
    presets.push_back({
        "Baroque Hammond", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.569f }, { "osc2Mix", 0.599f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.192f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.318f },
            { "voiceSpread", 0.513f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 4200.5f }, { "filter1Res", 0.419f },
            { "filter1EnvAmt", 0.454f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.37f }, { "env1A", 0.0019f },
            { "env1D", 1.51f }, { "env1S", 0.24f }, { "env1R", 0.641f }, { "env2A", 0.007f },
            { "env2D", 0.287f }, { "env2S", 0.09f }, { "env2R", 0.593f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.492f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.414f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.506f }, { "phaserMix", 0.258f }, { "delayMix", 0.235f }, { "reverbMix", 0.421f },
            { "reverbDecay", 2.28f }
        }
    });

    // 563: Stage Keys
    presets.push_back({
        "Stage Keys", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.576f }, { "osc2Mix", 0.55f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.026f },
            { "osc3Mix", 0.308f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.192f }, { "vintageDrift", 0.275f },
            { "voiceSpread", 0.451f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 5620.4f }, { "filter1Res", 0.13f },
            { "filter1EnvAmt", 0.405f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.62f }, { "env1A", 0.0112f },
            { "env1D", 1.496f }, { "env1S", 0.16f }, { "env1R", 0.34f }, { "env2A", 0.0032f },
            { "env2D", 0.366f }, { "env2S", 0.15f }, { "env2R", 0.508f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.574f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.429f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.351f }, { "phaserMix", 0.0f }, { "delayMix", 0.262f }, { "reverbMix", 0.429f },
            { "reverbDecay", 2.48f }
        }
    });

    // 564: Vinyl Piano
    presets.push_back({
        "Vinyl Piano", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.331f }, { "osc2Mix", 0.674f }, { "osc2Semi", 0.0f }, { "osc2Fine", -7.786f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.719f },
            { "voiceSpread", 0.458f }, { "filter1Model", 14.0f }, { "filter1Cutoff", 2396.8f }, { "filter1Res", 0.22f },
            { "filter1EnvAmt", 0.368f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 1.68f }, { "env1A", 0.0051f },
            { "env1D", 0.965f }, { "env1S", 0.18f }, { "env1R", 0.905f }, { "env2A", 0.0025f },
            { "env2D", 0.451f }, { "env2S", 0.14f }, { "env2R", 0.525f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.517f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.067f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.465f }, { "phaserMix", 0.0f }, { "delayMix", 0.171f }, { "reverbMix", 0.35f },
            { "reverbDecay", 2.74f }, { "sat_lofi_mode", 5.0f }, { "sat_lofi_amount", 0.231f }
        }
    });

    // 565: Soul Reed
    presets.push_back({
        "Soul Reed", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.269f }, { "osc2Mix", 0.497f }, { "osc2Semi", 0.0f }, { "osc2Fine", -7.65f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.375f },
            { "voiceSpread", 0.669f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 2435.1f }, { "filter1Res", 0.325f },
            { "filter1EnvAmt", 0.559f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.41f }, { "env1A", 0.0078f },
            { "env1D", 1.486f }, { "env1S", 0.31f }, { "env1R", 0.558f }, { "env2A", 0.0065f },
            { "env2D", 0.486f }, { "env2S", 0.19f }, { "env2R", 0.415f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.417f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.397f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.315f }, { "phaserMix", 0.304f }, { "delayMix", 0.254f }, { "reverbMix", 0.316f },
            { "reverbDecay", 3.81f }
        }
    });

    // 566: DX Bell Keys
    presets.push_back({
        "DX Bell Keys", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.299f }, { "osc2Mix", 0.536f }, { "osc2Semi", 12.0f }, { "osc2Fine", -4.086f },
            { "osc3Mix", 0.243f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.256f }, { "vintageDrift", 0.251f },
            { "voiceSpread", 0.564f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 4966.7f }, { "filter1Res", 0.179f },
            { "filter1EnvAmt", 0.503f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.7f }, { "env1A", 0.0061f },
            { "env1D", 1.672f }, { "env1S", 0.32f }, { "env1R", 0.344f }, { "env2A", 0.0053f },
            { "env2D", 0.537f }, { "env2S", 0.22f }, { "env2R", 0.535f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.523f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.391f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.501f }, { "phaserMix", 0.0f }, { "delayMix", 0.163f }, { "reverbMix", 0.384f },
            { "reverbDecay", 2.36f }
        }
    });

    // 567: Lo-Fi Tape EP
    presets.push_back({
        "Lo-Fi Tape EP", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.4f }, { "osc2Mix", 0.495f }, { "osc2Semi", 0.0f }, { "osc2Fine", -7.827f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.696f },
            { "voiceSpread", 0.619f }, { "filter1Model", 14.0f }, { "filter1Cutoff", 1663.3f }, { "filter1Res", 0.297f },
            { "filter1EnvAmt", 0.31f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 1.83f }, { "env1A", 0.0021f },
            { "env1D", 0.828f }, { "env1S", 0.47f }, { "env1R", 0.692f }, { "env2A", 0.0028f },
            { "env2D", 0.598f }, { "env2S", 0.22f }, { "env2R", 0.578f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.388f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.068f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.474f }, { "phaserMix", 0.0f }, { "delayMix", 0.203f }, { "reverbMix", 0.336f },
            { "reverbDecay", 3.99f }, { "sat_lofi_mode", 5.0f }, { "sat_lofi_amount", 0.273f }
        }
    });

    // 568: Drawbar Organ
    presets.push_back({
        "Drawbar Organ", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.638f }, { "osc2Mix", 0.522f }, { "osc2Semi", 0.0f }, { "osc2Fine", -3.813f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.185f },
            { "voiceSpread", 0.527f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 3600.5f }, { "filter1Res", 0.346f },
            { "filter1EnvAmt", 0.423f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.4f }, { "env1A", 0.0055f },
            { "env1D", 1.532f }, { "env1S", 0.19f }, { "env1R", 0.372f }, { "env2A", 0.0061f },
            { "env2D", 0.393f }, { "env2S", 0.15f }, { "env2R", 0.268f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.402f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.487f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.312f }, { "phaserMix", 0.259f }, { "delayMix", 0.176f }, { "reverbMix", 0.415f },
            { "reverbDecay", 3.01f }
        }
    });

    // 569: DX Clav
    presets.push_back({
        "DX Clav", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.283f }, { "osc2Mix", 0.437f }, { "osc2Semi", 12.0f }, { "osc2Fine", 0.494f },
            { "osc3Mix", 0.415f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.155f }, { "vintageDrift", 0.288f },
            { "voiceSpread", 0.663f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 3799.5f }, { "filter1Res", 0.192f },
            { "filter1EnvAmt", 0.451f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.7f }, { "env1A", 0.0015f },
            { "env1D", 1.116f }, { "env1S", 0.45f }, { "env1R", 0.652f }, { "env2A", 0.0054f },
            { "env2D", 0.621f }, { "env2S", 0.1f }, { "env2R", 0.443f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.513f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.407f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.415f }, { "phaserMix", 0.0f }, { "delayMix", 0.14f }, { "reverbMix", 0.369f },
            { "reverbDecay", 3.62f }
        }
    });

    // 570: Flutter Tape EP
    presets.push_back({
        "Flutter Tape EP", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.373f }, { "osc2Mix", 0.631f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.942f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.632f },
            { "voiceSpread", 0.55f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 1629.2f }, { "filter1Res", 0.279f },
            { "filter1EnvAmt", 0.423f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 1.92f }, { "env1A", 0.0053f },
            { "env1D", 1.689f }, { "env1S", 0.35f }, { "env1R", 0.785f }, { "env2A", 0.0014f },
            { "env2D", 0.571f }, { "env2S", 0.08f }, { "env2R", 0.491f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.406f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.032f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.402f }, { "phaserMix", 0.0f }, { "delayMix", 0.196f }, { "reverbMix", 0.298f },
            { "reverbDecay", 2.78f }, { "sat_lofi_mode", 2.0f }, { "sat_lofi_amount", 0.351f }
        }
    });

    // 571: Vintage Clav
    presets.push_back({
        "Vintage Clav", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.559f }, { "osc2Mix", 0.673f }, { "osc2Semi", 0.0f }, { "osc2Fine", -2.874f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.189f },
            { "voiceSpread", 0.611f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 4519.2f }, { "filter1Res", 0.297f },
            { "filter1EnvAmt", 0.48f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.42f }, { "env1A", 0.004f },
            { "env1D", 1.601f }, { "env1S", 0.17f }, { "env1R", 0.443f }, { "env2A", 0.0016f },
            { "env2D", 0.613f }, { "env2S", 0.27f }, { "env2R", 0.548f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.438f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.382f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.514f }, { "phaserMix", 0.284f }, { "delayMix", 0.212f }, { "reverbMix", 0.271f },
            { "reverbDecay", 4.08f }
        }
    });

    // 572: Ballad Piano
    presets.push_back({
        "Ballad Piano", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.513f }, { "osc2Mix", 0.603f }, { "osc2Semi", 12.0f }, { "osc2Fine", 3.193f },
            { "osc3Mix", 0.346f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.26f }, { "vintageDrift", 0.341f },
            { "voiceSpread", 0.492f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 4249.8f }, { "filter1Res", 0.133f },
            { "filter1EnvAmt", 0.483f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.51f }, { "env1A", 0.0056f },
            { "env1D", 0.83f }, { "env1S", 0.41f }, { "env1R", 0.627f }, { "env2A", 0.0014f },
            { "env2D", 0.441f }, { "env2S", 0.07f }, { "env2R", 0.421f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.518f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.499f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.472f }, { "phaserMix", 0.0f }, { "delayMix", 0.171f }, { "reverbMix", 0.414f },
            { "reverbDecay", 3.52f }
        }
    });

    // 573: Tape Organ
    presets.push_back({
        "Tape Organ", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.358f }, { "osc2Mix", 0.626f }, { "osc2Semi", 0.0f }, { "osc2Fine", -1.636f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.746f },
            { "voiceSpread", 0.47f }, { "filter1Model", 14.0f }, { "filter1Cutoff", 2054.8f }, { "filter1Res", 0.182f },
            { "filter1EnvAmt", 0.406f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 2.1f }, { "env1A", 0.0022f },
            { "env1D", 0.704f }, { "env1S", 0.15f }, { "env1R", 0.553f }, { "env2A", 0.003f },
            { "env2D", 0.578f }, { "env2S", 0.26f }, { "env2R", 0.381f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.385f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.067f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.477f }, { "phaserMix", 0.0f }, { "delayMix", 0.276f }, { "reverbMix", 0.324f },
            { "reverbDecay", 3.41f }, { "sat_lofi_mode", 1.0f }, { "sat_lofi_amount", 0.376f }
        }
    });

    // 574: Auto-Wah Reed
    presets.push_back({
        "Auto-Wah Reed", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.659f }, { "osc2Mix", 0.592f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.827f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.351f },
            { "voiceSpread", 0.46f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 3376.6f }, { "filter1Res", 0.417f },
            { "filter1EnvAmt", 0.468f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.81f }, { "env1A", 0.0065f },
            { "env1D", 1.635f }, { "env1S", 0.35f }, { "env1R", 0.783f }, { "env2A", 0.0056f },
            { "env2D", 0.258f }, { "env2S", 0.27f }, { "env2R", 0.407f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.547f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.376f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.315f }, { "phaserMix", 0.336f }, { "delayMix", 0.236f }, { "reverbMix", 0.428f },
            { "reverbDecay", 3.96f }
        }
    });

    // 575: 80s Piano
    presets.push_back({
        "80s Piano", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.402f }, { "osc2Mix", 0.456f }, { "osc2Semi", 12.0f }, { "osc2Fine", 1.675f },
            { "osc3Mix", 0.278f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.177f }, { "vintageDrift", 0.245f },
            { "voiceSpread", 0.455f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 4098.6f }, { "filter1Res", 0.211f },
            { "filter1EnvAmt", 0.464f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.39f }, { "env1A", 0.0054f },
            { "env1D", 1.601f }, { "env1S", 0.26f }, { "env1R", 0.721f }, { "env2A", 0.0055f },
            { "env2D", 0.589f }, { "env2S", 0.07f }, { "env2R", 0.59f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.499f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.413f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.549f }, { "phaserMix", 0.0f }, { "delayMix", 0.21f }, { "reverbMix", 0.279f },
            { "reverbDecay", 3.64f }
        }
    });

    // 576: Flutter Piano
    presets.push_back({
        "Flutter Piano", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.379f }, { "osc2Mix", 0.442f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.025f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.667f },
            { "voiceSpread", 0.554f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 2208.2f }, { "filter1Res", 0.214f },
            { "filter1EnvAmt", 0.368f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 2.33f }, { "env1A", 0.0028f },
            { "env1D", 1.204f }, { "env1S", 0.46f }, { "env1R", 0.68f }, { "env2A", 0.0036f },
            { "env2D", 0.605f }, { "env2S", 0.14f }, { "env2R", 0.566f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.575f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.038f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.302f }, { "phaserMix", 0.0f }, { "delayMix", 0.275f }, { "reverbMix", 0.39f },
            { "reverbDecay", 2.55f }, { "sat_lofi_mode", 2.0f }, { "sat_lofi_amount", 0.214f }
        }
    });

    // 577: Rotary Harpsichord
    presets.push_back({
        "Rotary Harpsichord", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.61f }, { "osc2Mix", 0.446f }, { "osc2Semi", 0.0f }, { "osc2Fine", -1.08f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.274f },
            { "voiceSpread", 0.487f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 4502.2f }, { "filter1Res", 0.501f },
            { "filter1EnvAmt", 0.554f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.4f }, { "env1A", 0.0046f },
            { "env1D", 0.78f }, { "env1S", 0.15f }, { "env1R", 0.687f }, { "env2A", 0.0037f },
            { "env2D", 0.39f }, { "env2S", 0.21f }, { "env2R", 0.501f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.401f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.486f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.377f }, { "phaserMix", 0.258f }, { "delayMix", 0.276f }, { "reverbMix", 0.254f },
            { "reverbDecay", 2.52f }
        }
    });

    // 578: Tine Celesta
    presets.push_back({
        "Tine Celesta", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.243f }, { "osc2Mix", 0.513f }, { "osc2Semi", 12.0f }, { "osc2Fine", -1.717f },
            { "osc3Mix", 0.32f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.243f }, { "vintageDrift", 0.241f },
            { "voiceSpread", 0.454f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 5531.9f }, { "filter1Res", 0.16f },
            { "filter1EnvAmt", 0.405f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.73f }, { "env1A", 0.0118f },
            { "env1D", 1.408f }, { "env1S", 0.14f }, { "env1R", 0.439f }, { "env2A", 0.0035f },
            { "env2D", 0.494f }, { "env2S", 0.27f }, { "env2R", 0.412f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.391f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.413f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.319f }, { "phaserMix", 0.0f }, { "delayMix", 0.263f }, { "reverbMix", 0.432f },
            { "reverbDecay", 3.24f }
        }
    });

    // 579: Faded Memories
    presets.push_back({
        "Faded Memories", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.428f }, { "osc2Mix", 0.565f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.339f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.66f },
            { "voiceSpread", 0.71f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 1902.9f }, { "filter1Res", 0.208f },
            { "filter1EnvAmt", 0.388f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 1.39f }, { "env1A", 0.0092f },
            { "env1D", 0.854f }, { "env1S", 0.39f }, { "env1R", 0.898f }, { "env2A", 0.0011f },
            { "env2D", 0.535f }, { "env2S", 0.19f }, { "env2R", 0.255f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.472f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.04f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.298f }, { "phaserMix", 0.0f }, { "delayMix", 0.245f }, { "reverbMix", 0.425f },
            { "reverbDecay", 3.14f }, { "sat_lofi_mode", 5.0f }, { "sat_lofi_amount", 0.213f }
        }
    });

    // 580: Vintage Spinet
    presets.push_back({
        "Vintage Spinet", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.548f }, { "osc2Mix", 0.598f }, { "osc2Semi", 0.0f }, { "osc2Fine", 0.077f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.186f },
            { "voiceSpread", 0.506f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 3620.4f }, { "filter1Res", 0.355f },
            { "filter1EnvAmt", 0.561f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.64f }, { "env1A", 0.0116f },
            { "env1D", 1.787f }, { "env1S", 0.41f }, { "env1R", 0.813f }, { "env2A", 0.002f },
            { "env2D", 0.245f }, { "env2S", 0.26f }, { "env2R", 0.532f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.387f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.454f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.311f }, { "phaserMix", 0.332f }, { "delayMix", 0.233f }, { "reverbMix", 0.325f },
            { "reverbDecay", 3.69f }
        }
    });

    // 581: Pure EP I
    presets.push_back({
        "Pure EP I", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.297f }, { "osc2Mix", 0.632f }, { "osc2Semi", 12.0f }, { "osc2Fine", 1.926f },
            { "osc3Mix", 0.299f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.277f }, { "vintageDrift", 0.185f },
            { "voiceSpread", 0.712f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 4116.1f }, { "filter1Res", 0.181f },
            { "filter1EnvAmt", 0.338f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.8f }, { "env1A", 0.0096f },
            { "env1D", 1.154f }, { "env1S", 0.14f }, { "env1R", 0.486f }, { "env2A", 0.0072f },
            { "env2D", 0.632f }, { "env2S", 0.22f }, { "env2R", 0.467f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.453f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.478f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.407f }, { "phaserMix", 0.0f }, { "delayMix", 0.167f }, { "reverbMix", 0.265f },
            { "reverbDecay", 2.35f }
        }
    });

    // 582: Dusty Keys
    presets.push_back({
        "Dusty Keys", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.501f }, { "osc2Mix", 0.48f }, { "osc2Semi", 0.0f }, { "osc2Fine", -4.842f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.722f },
            { "voiceSpread", 0.514f }, { "filter1Model", 14.0f }, { "filter1Cutoff", 2134.1f }, { "filter1Res", 0.251f },
            { "filter1EnvAmt", 0.324f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 2.25f }, { "env1A", 0.0085f },
            { "env1D", 1.646f }, { "env1S", 0.36f }, { "env1R", 0.696f }, { "env2A", 0.0079f },
            { "env2D", 0.433f }, { "env2S", 0.16f }, { "env2R", 0.429f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.502f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.039f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.377f }, { "phaserMix", 0.0f }, { "delayMix", 0.215f }, { "reverbMix", 0.291f },
            { "reverbDecay", 3.17f }, { "sat_lofi_mode", 2.0f }, { "sat_lofi_amount", 0.225f }
        }
    });

    // 583: Phased Reed
    presets.push_back({
        "Phased Reed", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.267f }, { "osc2Mix", 0.48f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.737f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.298f },
            { "voiceSpread", 0.528f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 3889.0f }, { "filter1Res", 0.464f },
            { "filter1EnvAmt", 0.546f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.69f }, { "env1A", 0.0031f },
            { "env1D", 1.845f }, { "env1S", 0.3f }, { "env1R", 0.742f }, { "env2A", 0.005f },
            { "env2D", 0.551f }, { "env2S", 0.18f }, { "env2R", 0.441f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.48f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.426f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.319f }, { "phaserMix", 0.359f }, { "delayMix", 0.19f }, { "reverbMix", 0.333f },
            { "reverbDecay", 3.52f }
        }
    });

    // 584: Crystal Clav
    presets.push_back({
        "Crystal Clav", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.381f }, { "osc2Mix", 0.474f }, { "osc2Semi", 12.0f }, { "osc2Fine", -7.332f },
            { "osc3Mix", 0.32f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.159f }, { "vintageDrift", 0.373f },
            { "voiceSpread", 0.561f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 5455.5f }, { "filter1Res", 0.138f },
            { "filter1EnvAmt", 0.506f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.39f }, { "env1A", 0.0039f },
            { "env1D", 0.991f }, { "env1S", 0.42f }, { "env1R", 0.885f }, { "env2A", 0.002f },
            { "env2D", 0.352f }, { "env2S", 0.13f }, { "env2R", 0.394f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.438f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.463f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.416f }, { "phaserMix", 0.0f }, { "delayMix", 0.271f }, { "reverbMix", 0.286f },
            { "reverbDecay", 3.62f }
        }
    });

    // 585: Hazy Tape EP
    presets.push_back({
        "Hazy Tape EP", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.307f }, { "osc2Mix", 0.511f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.497f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.777f },
            { "voiceSpread", 0.476f }, { "filter1Model", 14.0f }, { "filter1Cutoff", 1768.8f }, { "filter1Res", 0.199f },
            { "filter1EnvAmt", 0.408f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 1.26f }, { "env1A", 0.0051f },
            { "env1D", 1.043f }, { "env1S", 0.32f }, { "env1R", 0.576f }, { "env2A", 0.0039f },
            { "env2D", 0.608f }, { "env2S", 0.12f }, { "env2R", 0.598f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.397f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.064f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.315f }, { "phaserMix", 0.0f }, { "delayMix", 0.182f }, { "reverbMix", 0.349f },
            { "reverbDecay", 3.21f }, { "sat_lofi_mode", 1.0f }, { "sat_lofi_amount", 0.335f }
        }
    });

    // 586: Baroque Spinet
    presets.push_back({
        "Baroque Spinet", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.609f }, { "osc2Mix", 0.566f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.088f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.335f },
            { "voiceSpread", 0.691f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 2243.0f }, { "filter1Res", 0.492f },
            { "filter1EnvAmt", 0.492f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.53f }, { "env1A", 0.0069f },
            { "env1D", 1.021f }, { "env1S", 0.21f }, { "env1R", 0.591f }, { "env2A", 0.0017f },
            { "env2D", 0.595f }, { "env2S", 0.17f }, { "env2R", 0.296f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.407f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.378f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.389f }, { "phaserMix", 0.187f }, { "delayMix", 0.198f }, { "reverbMix", 0.391f },
            { "reverbDecay", 3.11f }
        }
    });

    // 587: FM Electric Piano
    presets.push_back({
        "FM Electric Piano", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.249f }, { "osc2Mix", 0.446f }, { "osc2Semi", 12.0f }, { "osc2Fine", 1.923f },
            { "osc3Mix", 0.342f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.255f }, { "vintageDrift", 0.23f },
            { "voiceSpread", 0.559f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 3562.8f }, { "filter1Res", 0.168f },
            { "filter1EnvAmt", 0.427f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.68f }, { "env1A", 0.0054f },
            { "env1D", 1.335f }, { "env1S", 0.46f }, { "env1R", 0.391f }, { "env2A", 0.0031f },
            { "env2D", 0.273f }, { "env2S", 0.27f }, { "env2R", 0.638f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.402f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.435f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.539f }, { "phaserMix", 0.0f }, { "delayMix", 0.2f }, { "reverbMix", 0.264f },
            { "reverbDecay", 4.16f }
        }
    });

    // 588: Vinyl Memories
    presets.push_back({
        "Vinyl Memories", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.367f }, { "osc2Mix", 0.584f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.02f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.8f },
            { "voiceSpread", 0.488f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 2007.8f }, { "filter1Res", 0.247f },
            { "filter1EnvAmt", 0.442f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 2.08f }, { "env1A", 0.0038f },
            { "env1D", 1.065f }, { "env1S", 0.32f }, { "env1R", 0.477f }, { "env2A", 0.004f },
            { "env2D", 0.308f }, { "env2S", 0.2f }, { "env2R", 0.443f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.554f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.036f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.383f }, { "phaserMix", 0.0f }, { "delayMix", 0.222f }, { "reverbMix", 0.389f },
            { "reverbDecay", 2.23f }, { "sat_lofi_mode", 1.0f }, { "sat_lofi_amount", 0.198f }
        }
    });

    // 589: D6 Clavinet
    presets.push_back({
        "D6 Clavinet", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.361f }, { "osc2Mix", 0.578f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.519f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.346f },
            { "voiceSpread", 0.602f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 1808.0f }, { "filter1Res", 0.44f },
            { "filter1EnvAmt", 0.446f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.59f }, { "env1A", 0.0067f },
            { "env1D", 0.798f }, { "env1S", 0.33f }, { "env1R", 0.917f }, { "env2A", 0.0038f },
            { "env2D", 0.556f }, { "env2S", 0.25f }, { "env2R", 0.408f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.536f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.367f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.372f }, { "phaserMix", 0.332f }, { "delayMix", 0.178f }, { "reverbMix", 0.389f },
            { "reverbDecay", 3.82f }
        }
    });

    // 590: Digital Rhodes
    presets.push_back({
        "Digital Rhodes", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.382f }, { "osc2Mix", 0.629f }, { "osc2Semi", 12.0f }, { "osc2Fine", -4.226f },
            { "osc3Mix", 0.269f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.237f }, { "vintageDrift", 0.296f },
            { "voiceSpread", 0.543f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 3121.0f }, { "filter1Res", 0.135f },
            { "filter1EnvAmt", 0.323f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.65f }, { "env1A", 0.006f },
            { "env1D", 1.768f }, { "env1S", 0.21f }, { "env1R", 0.679f }, { "env2A", 0.0029f },
            { "env2D", 0.581f }, { "env2S", 0.27f }, { "env2R", 0.412f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.574f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.435f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.396f }, { "phaserMix", 0.0f }, { "delayMix", 0.263f }, { "reverbMix", 0.434f },
            { "reverbDecay", 2.71f }
        }
    });

    // 591: Cassette Electric
    presets.push_back({
        "Cassette Electric", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.321f }, { "osc2Mix", 0.476f }, { "osc2Semi", 0.0f }, { "osc2Fine", -3.124f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.798f },
            { "voiceSpread", 0.505f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 2260.5f }, { "filter1Res", 0.218f },
            { "filter1EnvAmt", 0.353f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 2.16f }, { "env1A", 0.0047f },
            { "env1D", 1.673f }, { "env1S", 0.14f }, { "env1R", 0.528f }, { "env2A", 0.0011f },
            { "env2D", 0.359f }, { "env2S", 0.11f }, { "env2R", 0.565f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.475f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.033f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.393f }, { "phaserMix", 0.0f }, { "delayMix", 0.276f }, { "reverbMix", 0.253f },
            { "reverbDecay", 3.37f }, { "sat_lofi_mode", 1.0f }, { "sat_lofi_amount", 0.298f }
        }
    });

    // 592: Phased Reed I
    presets.push_back({
        "Phased Reed I", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.423f }, { "osc2Mix", 0.516f }, { "osc2Semi", 0.0f }, { "osc2Fine", -6.732f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.265f },
            { "voiceSpread", 0.604f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 2731.1f }, { "filter1Res", 0.322f },
            { "filter1EnvAmt", 0.519f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.64f }, { "env1A", 0.0049f },
            { "env1D", 1.31f }, { "env1S", 0.42f }, { "env1R", 0.748f }, { "env2A", 0.0045f },
            { "env2D", 0.28f }, { "env2S", 0.27f }, { "env2R", 0.405f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.463f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.369f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.327f }, { "phaserMix", 0.191f }, { "delayMix", 0.172f }, { "reverbMix", 0.43f },
            { "reverbDecay", 4.05f }
        }
    });

    // 593: DX Celesta
    presets.push_back({
        "DX Celesta", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.603f }, { "osc2Mix", 0.588f }, { "osc2Semi", 12.0f }, { "osc2Fine", 3.652f },
            { "osc3Mix", 0.35f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.173f }, { "vintageDrift", 0.294f },
            { "voiceSpread", 0.661f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 5051.7f }, { "filter1Res", 0.162f },
            { "filter1EnvAmt", 0.457f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.57f }, { "env1A", 0.0069f },
            { "env1D", 1.78f }, { "env1S", 0.43f }, { "env1R", 0.65f }, { "env2A", 0.0068f },
            { "env2D", 0.427f }, { "env2S", 0.12f }, { "env2R", 0.622f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.433f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.455f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.376f }, { "phaserMix", 0.0f }, { "delayMix", 0.25f }, { "reverbMix", 0.318f },
            { "reverbDecay", 3.17f }
        }
    });

    // 594: Hazy Piano
    presets.push_back({
        "Hazy Piano", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.629f }, { "osc2Mix", 0.482f }, { "osc2Semi", 0.0f }, { "osc2Fine", -7.013f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.838f },
            { "voiceSpread", 0.553f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 1719.4f }, { "filter1Res", 0.19f },
            { "filter1EnvAmt", 0.4f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 1.47f }, { "env1A", 0.0076f },
            { "env1D", 1.159f }, { "env1S", 0.27f }, { "env1R", 0.945f }, { "env2A", 0.0077f },
            { "env2D", 0.346f }, { "env2S", 0.24f }, { "env2R", 0.576f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.442f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.044f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.485f }, { "phaserMix", 0.0f }, { "delayMix", 0.219f }, { "reverbMix", 0.363f },
            { "reverbDecay", 3.68f }, { "sat_lofi_mode", 2.0f }, { "sat_lofi_amount", 0.202f }
        }
    });

    // 595: Soul Clavinet
    presets.push_back({
        "Soul Clavinet", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.574f }, { "osc2Mix", 0.521f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.642f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.376f },
            { "voiceSpread", 0.543f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 2489.2f }, { "filter1Res", 0.28f },
            { "filter1EnvAmt", 0.582f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.48f }, { "env1A", 0.0107f },
            { "env1D", 1.511f }, { "env1S", 0.16f }, { "env1R", 0.625f }, { "env2A", 0.0016f },
            { "env2D", 0.615f }, { "env2S", 0.14f }, { "env2R", 0.549f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.493f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.417f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.526f }, { "phaserMix", 0.277f }, { "delayMix", 0.154f }, { "reverbMix", 0.41f },
            { "reverbDecay", 3.85f }
        }
    });

    // 596: Velvet Clav
    presets.push_back({
        "Velvet Clav", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.605f }, { "osc2Mix", 0.641f }, { "osc2Semi", 12.0f }, { "osc2Fine", -7.677f },
            { "osc3Mix", 0.402f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.178f }, { "vintageDrift", 0.185f },
            { "voiceSpread", 0.562f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 4779.6f }, { "filter1Res", 0.158f },
            { "filter1EnvAmt", 0.516f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.65f }, { "env1A", 0.0022f },
            { "env1D", 1.827f }, { "env1S", 0.18f }, { "env1R", 0.555f }, { "env2A", 0.0016f },
            { "env2D", 0.33f }, { "env2S", 0.09f }, { "env2R", 0.6f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.563f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.473f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.361f }, { "phaserMix", 0.0f }, { "delayMix", 0.141f }, { "reverbMix", 0.277f },
            { "reverbDecay", 2.52f }
        }
    });

    // 597: Bedroom Tape EP
    presets.push_back({
        "Bedroom Tape EP", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.567f }, { "osc2Mix", 0.53f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.235f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.809f },
            { "voiceSpread", 0.57f }, { "filter1Model", 14.0f }, { "filter1Cutoff", 2057.7f }, { "filter1Res", 0.191f },
            { "filter1EnvAmt", 0.348f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 1.55f }, { "env1A", 0.0099f },
            { "env1D", 0.733f }, { "env1S", 0.41f }, { "env1R", 0.659f }, { "env2A", 0.0014f },
            { "env2D", 0.481f }, { "env2S", 0.17f }, { "env2R", 0.53f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.539f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.043f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.53f }, { "phaserMix", 0.0f }, { "delayMix", 0.252f }, { "reverbMix", 0.241f },
            { "reverbDecay", 2.99f }, { "sat_lofi_mode", 2.0f }, { "sat_lofi_amount", 0.246f }
        }
    });

    // 598: Crisp Hammond
    presets.push_back({
        "Crisp Hammond", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.568f }, { "osc2Mix", 0.646f }, { "osc2Semi", 0.0f }, { "osc2Fine", -7.298f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.31f },
            { "voiceSpread", 0.494f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 4526.6f }, { "filter1Res", 0.374f },
            { "filter1EnvAmt", 0.622f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.64f }, { "env1A", 0.0078f },
            { "env1D", 1.604f }, { "env1S", 0.47f }, { "env1R", 0.354f }, { "env2A", 0.002f },
            { "env2D", 0.279f }, { "env2S", 0.24f }, { "env2R", 0.636f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.435f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.503f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.501f }, { "phaserMix", 0.353f }, { "delayMix", 0.147f }, { "reverbMix", 0.272f },
            { "reverbDecay", 3.52f }
        }
    });

    // 599: Suitcase Piano
    presets.push_back({
        "Suitcase Piano", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.364f }, { "osc2Mix", 0.649f }, { "osc2Semi", 12.0f }, { "osc2Fine", -0.404f },
            { "osc3Mix", 0.383f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.16f }, { "vintageDrift", 0.291f },
            { "voiceSpread", 0.681f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 3455.1f }, { "filter1Res", 0.188f },
            { "filter1EnvAmt", 0.453f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.51f }, { "env1A", 0.0036f },
            { "env1D", 0.707f }, { "env1S", 0.18f }, { "env1R", 0.656f }, { "env2A", 0.0027f },
            { "env2D", 0.433f }, { "env2S", 0.16f }, { "env2R", 0.351f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.558f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.439f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.329f }, { "phaserMix", 0.0f }, { "delayMix", 0.152f }, { "reverbMix", 0.332f },
            { "reverbDecay", 3.48f }
        }
    });

    // 600: Worn Wurli
    presets.push_back({
        "Worn Wurli", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.559f }, { "osc2Mix", 0.525f }, { "osc2Semi", 0.0f }, { "osc2Fine", -2.144f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.755f },
            { "voiceSpread", 0.63f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 2218.0f }, { "filter1Res", 0.175f },
            { "filter1EnvAmt", 0.453f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 2.17f }, { "env1A", 0.0072f },
            { "env1D", 1.539f }, { "env1S", 0.24f }, { "env1R", 0.33f }, { "env2A", 0.0035f },
            { "env2D", 0.444f }, { "env2S", 0.25f }, { "env2R", 0.266f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.477f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.068f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.371f }, { "phaserMix", 0.0f }, { "delayMix", 0.211f }, { "reverbMix", 0.317f },
            { "reverbDecay", 2.86f }, { "sat_lofi_mode", 1.0f }, { "sat_lofi_amount", 0.347f }
        }
    });

    // 601: Combo Vox
    presets.push_back({
        "Combo Vox", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.548f }, { "osc2Mix", 0.479f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.22f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.288f },
            { "voiceSpread", 0.536f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 4203.1f }, { "filter1Res", 0.453f },
            { "filter1EnvAmt", 0.484f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.41f }, { "env1A", 0.009f },
            { "env1D", 0.804f }, { "env1S", 0.18f }, { "env1R", 0.343f }, { "env2A", 0.0046f },
            { "env2D", 0.4f }, { "env2S", 0.08f }, { "env2R", 0.466f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.446f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.362f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.465f }, { "phaserMix", 0.334f }, { "delayMix", 0.253f }, { "reverbMix", 0.433f },
            { "reverbDecay", 2.77f }
        }
    });

    // 602: Glass Tines
    presets.push_back({
        "Glass Tines", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.653f }, { "osc2Mix", 0.567f }, { "osc2Semi", 12.0f }, { "osc2Fine", -0.515f },
            { "osc3Mix", 0.303f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.277f }, { "vintageDrift", 0.331f },
            { "voiceSpread", 0.473f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 3292.2f }, { "filter1Res", 0.208f },
            { "filter1EnvAmt", 0.471f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.78f }, { "env1A", 0.0023f },
            { "env1D", 1.696f }, { "env1S", 0.36f }, { "env1R", 0.772f }, { "env2A", 0.0024f },
            { "env2D", 0.333f }, { "env2S", 0.24f }, { "env2R", 0.27f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.496f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.396f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.293f }, { "phaserMix", 0.0f }, { "delayMix", 0.198f }, { "reverbMix", 0.411f },
            { "reverbDecay", 2.91f }
        }
    });

    // 603: Flutter Electric
    presets.push_back({
        "Flutter Electric", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.388f }, { "osc2Mix", 0.474f }, { "osc2Semi", 0.0f }, { "osc2Fine", 2.299f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.845f },
            { "voiceSpread", 0.484f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 1296.0f }, { "filter1Res", 0.17f },
            { "filter1EnvAmt", 0.407f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 2.0f }, { "env1A", 0.0108f },
            { "env1D", 1.54f }, { "env1S", 0.4f }, { "env1R", 0.44f }, { "env2A", 0.0047f },
            { "env2D", 0.348f }, { "env2S", 0.11f }, { "env2R", 0.395f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.433f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.065f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.286f }, { "phaserMix", 0.0f }, { "delayMix", 0.243f }, { "reverbMix", 0.426f },
            { "reverbDecay", 2.29f }, { "sat_lofi_mode", 5.0f }, { "sat_lofi_amount", 0.196f }
        }
    });

    // 604: Auto-Wah Combo Organ
    presets.push_back({
        "Auto-Wah Combo Organ", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.463f }, { "osc2Mix", 0.486f }, { "osc2Semi", 0.0f }, { "osc2Fine", -3.412f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.216f },
            { "voiceSpread", 0.641f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 4148.7f }, { "filter1Res", 0.322f },
            { "filter1EnvAmt", 0.473f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.4f }, { "env1A", 0.0056f },
            { "env1D", 1.73f }, { "env1S", 0.32f }, { "env1R", 0.537f }, { "env2A", 0.0022f },
            { "env2D", 0.304f }, { "env2S", 0.21f }, { "env2R", 0.477f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.562f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.496f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.37f }, { "phaserMix", 0.203f }, { "delayMix", 0.268f }, { "reverbMix", 0.326f },
            { "reverbDecay", 2.21f }
        }
    });

    // 605: Glass EP
    presets.push_back({
        "Glass EP", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.444f }, { "osc2Mix", 0.506f }, { "osc2Semi", 12.0f }, { "osc2Fine", -3.793f },
            { "osc3Mix", 0.253f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.259f }, { "vintageDrift", 0.228f },
            { "voiceSpread", 0.641f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 5063.5f }, { "filter1Res", 0.13f },
            { "filter1EnvAmt", 0.45f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.81f }, { "env1A", 0.006f },
            { "env1D", 1.13f }, { "env1S", 0.19f }, { "env1R", 0.809f }, { "env2A", 0.004f },
            { "env2D", 0.602f }, { "env2S", 0.07f }, { "env2R", 0.474f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.509f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.374f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.557f }, { "phaserMix", 0.0f }, { "delayMix", 0.275f }, { "reverbMix", 0.328f },
            { "reverbDecay", 3.63f }
        }
    });

    // 606: Warm Boards
    presets.push_back({
        "Warm Boards", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.466f }, { "osc2Mix", 0.493f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.816f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.857f },
            { "voiceSpread", 0.656f }, { "filter1Model", 14.0f }, { "filter1Cutoff", 2077.7f }, { "filter1Res", 0.213f },
            { "filter1EnvAmt", 0.443f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 1.17f }, { "env1A", 0.0104f },
            { "env1D", 0.802f }, { "env1S", 0.32f }, { "env1R", 0.938f }, { "env2A", 0.0055f },
            { "env2D", 0.299f }, { "env2S", 0.19f }, { "env2R", 0.372f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.458f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.033f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.454f }, { "phaserMix", 0.0f }, { "delayMix", 0.277f }, { "reverbMix", 0.311f },
            { "reverbDecay", 4.15f }, { "sat_lofi_mode", 1.0f }, { "sat_lofi_amount", 0.378f }
        }
    });

    // 607: Auto-Wah Organ
    presets.push_back({
        "Auto-Wah Organ", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.389f }, { "osc2Mix", 0.457f }, { "osc2Semi", 0.0f }, { "osc2Fine", -2.308f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.233f },
            { "voiceSpread", 0.481f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 3387.6f }, { "filter1Res", 0.399f },
            { "filter1EnvAmt", 0.6f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.36f }, { "env1A", 0.0087f },
            { "env1D", 1.324f }, { "env1S", 0.2f }, { "env1R", 0.484f }, { "env2A", 0.0051f },
            { "env2D", 0.291f }, { "env2S", 0.19f }, { "env2R", 0.402f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.411f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.499f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.459f }, { "phaserMix", 0.288f }, { "delayMix", 0.16f }, { "reverbMix", 0.34f },
            { "reverbDecay", 4.07f }
        }
    });

    // 608: Bell Celesta
    presets.push_back({
        "Bell Celesta", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.495f }, { "osc2Mix", 0.517f }, { "osc2Semi", 12.0f }, { "osc2Fine", 3.792f },
            { "osc3Mix", 0.286f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.189f }, { "vintageDrift", 0.368f },
            { "voiceSpread", 0.605f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 3174.9f }, { "filter1Res", 0.161f },
            { "filter1EnvAmt", 0.338f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.68f }, { "env1A", 0.0097f },
            { "env1D", 1.077f }, { "env1S", 0.48f }, { "env1R", 0.942f }, { "env2A", 0.0035f },
            { "env2D", 0.5f }, { "env2S", 0.08f }, { "env2R", 0.556f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.389f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.435f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.512f }, { "phaserMix", 0.0f }, { "delayMix", 0.279f }, { "reverbMix", 0.429f },
            { "reverbDecay", 3.53f }
        }
    });

    // 609: Faded Piano
    presets.push_back({
        "Faded Piano", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.651f }, { "osc2Mix", 0.675f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.308f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.828f },
            { "voiceSpread", 0.567f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 1335.0f }, { "filter1Res", 0.237f },
            { "filter1EnvAmt", 0.373f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 2.25f }, { "env1A", 0.0047f },
            { "env1D", 1.088f }, { "env1S", 0.35f }, { "env1R", 0.378f }, { "env2A", 0.0011f },
            { "env2D", 0.515f }, { "env2S", 0.12f }, { "env2R", 0.284f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.572f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.046f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.302f }, { "phaserMix", 0.0f }, { "delayMix", 0.142f }, { "reverbMix", 0.331f },
            { "reverbDecay", 2.89f }, { "sat_lofi_mode", 2.0f }, { "sat_lofi_amount", 0.247f }
        }
    });

    // 610: Vintage Reed
    presets.push_back({
        "Vintage Reed", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.662f }, { "osc2Mix", 0.583f }, { "osc2Semi", 0.0f }, { "osc2Fine", -3.914f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.299f },
            { "voiceSpread", 0.479f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 2538.4f }, { "filter1Res", 0.472f },
            { "filter1EnvAmt", 0.568f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.41f }, { "env1A", 0.0091f },
            { "env1D", 1.267f }, { "env1S", 0.19f }, { "env1R", 0.716f }, { "env2A", 0.0069f },
            { "env2D", 0.493f }, { "env2S", 0.14f }, { "env2R", 0.452f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.382f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.443f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.326f }, { "phaserMix", 0.294f }, { "delayMix", 0.145f }, { "reverbMix", 0.258f },
            { "reverbDecay", 3.34f }
        }
    });

    // 611: Ballad Bell Keys
    presets.push_back({
        "Ballad Bell Keys", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.658f }, { "osc2Mix", 0.492f }, { "osc2Semi", 12.0f }, { "osc2Fine", 4.205f },
            { "osc3Mix", 0.263f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.254f }, { "vintageDrift", 0.331f },
            { "voiceSpread", 0.543f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 3531.1f }, { "filter1Res", 0.234f },
            { "filter1EnvAmt", 0.442f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.74f }, { "env1A", 0.0101f },
            { "env1D", 1.133f }, { "env1S", 0.21f }, { "env1R", 0.917f }, { "env2A", 0.0062f },
            { "env2D", 0.412f }, { "env2S", 0.21f }, { "env2R", 0.417f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.486f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.5f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.543f }, { "phaserMix", 0.0f }, { "delayMix", 0.155f }, { "reverbMix", 0.382f },
            { "reverbDecay", 2.06f }
        }
    });

    // 612: Flutter Keys
    presets.push_back({
        "Flutter Keys", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.515f }, { "osc2Mix", 0.6f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.873f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.715f },
            { "voiceSpread", 0.49f }, { "filter1Model", 14.0f }, { "filter1Cutoff", 1221.6f }, { "filter1Res", 0.243f },
            { "filter1EnvAmt", 0.444f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 2.29f }, { "env1A", 0.0059f },
            { "env1D", 1.655f }, { "env1S", 0.45f }, { "env1R", 0.847f }, { "env2A", 0.0074f },
            { "env2D", 0.323f }, { "env2S", 0.06f }, { "env2R", 0.36f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.43f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.057f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.461f }, { "phaserMix", 0.0f }, { "delayMix", 0.274f }, { "reverbMix", 0.43f },
            { "reverbDecay", 3.53f }, { "sat_lofi_mode", 2.0f }, { "sat_lofi_amount", 0.205f }
        }
    });

    // 613: Drawbar Reed
    presets.push_back({
        "Drawbar Reed", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.674f }, { "osc2Mix", 0.423f }, { "osc2Semi", 0.0f }, { "osc2Fine", 2.927f },
            { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "xmodOsc3Pitch", 0.0f }, { "vintageDrift", 0.336f },
            { "voiceSpread", 0.537f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 2471.7f }, { "filter1Res", 0.355f },
            { "filter1EnvAmt", 0.508f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.7f }, { "env1A", 0.0117f },
            { "env1D", 1.747f }, { "env1S", 0.41f }, { "env1R", 0.755f }, { "env2A", 0.0062f },
            { "env2D", 0.397f }, { "env2S", 0.27f }, { "env2R", 0.54f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.494f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.464f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.551f }, { "phaserMix", 0.339f }, { "delayMix", 0.145f }, { "reverbMix", 0.314f },
            { "reverbDecay", 4.18f }
        }
    });

    // 614: Stage Keys I
    presets.push_back({
        "Stage Keys I", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.373f }, { "osc2Mix", 0.601f }, { "osc2Semi", 12.0f }, { "osc2Fine", -3.353f },
            { "osc3Mix", 0.331f }, { "osc3_mode", 5.0f }, { "xmodOsc3Pitch", 0.24f }, { "vintageDrift", 0.324f },
            { "voiceSpread", 0.621f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 4457.5f }, { "filter1Res", 0.203f },
            { "filter1EnvAmt", 0.414f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.38f }, { "env1A", 0.0055f },
            { "env1D", 1.14f }, { "env1S", 0.32f }, { "env1R", 0.521f }, { "env2A", 0.0034f },
            { "env2D", 0.396f }, { "env2S", 0.09f }, { "env2R", 0.307f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.535f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.49f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.449f }, { "phaserMix", 0.0f }, { "delayMix", 0.256f }, { "reverbMix", 0.287f },
            { "reverbDecay", 3.71f }
        }
    });

}

} // namespace Redtails::Synth
