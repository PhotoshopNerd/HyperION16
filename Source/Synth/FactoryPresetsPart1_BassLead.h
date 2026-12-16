#pragma once
#include <JuceHeader.h>
#include <vector>
#include <map>

namespace Redtails::Synth {

// HyperION16 Mega Bank Part 1: 115 Bass + 115 Lead (230 Presets, Indices 130-359)
inline void appendFactoryPresetsPart1_BassLead(std::vector<FactoryPreset>& presets)
{
    presets.reserve(presets.size() + 230);

    // 130: Velvet Bottom End
    presets.push_back({
        "Velvet Bottom End", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.565f }, { "osc_punch", 0.329f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.692f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -0.653f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.806f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 14.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 168.5f },
            { "filter1Res", 0.358f }, { "filter1EnvAmt", 0.566f }, { "filter1Drive", 0.411f }, { "characterMode", 1.0f },
            { "analogBoost", 0.491f }, { "eqLowGain", 3.321f }, { "env1A", 0.0012f }, { "env1D", 0.3f },
            { "env1S", 0.19f }, { "env1R", 0.143f }, { "env2A", 0.007f }, { "env2D", 0.292f },
            { "env2S", 0.17f }, { "env2R", 0.065f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.347f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.435f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.048f }
        }
    });

    // 131: 303 Gurgle
    presets.push_back({
        "303 Gurgle", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.515f }, { "osc_punch", 0.555f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.748f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 4.818f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.356f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 401.4f },
            { "filter1Res", 0.851f }, { "filter1EnvAmt", 0.803f }, { "filter1Drive", 0.597f }, { "characterMode", 0.0f },
            { "analogBoost", 0.307f }, { "eqLowGain", 4.312f }, { "env1A", 0.0036f }, { "env1D", 0.18f },
            { "env1S", 0.17f }, { "env1R", 0.082f }, { "env2A", 0.0022f }, { "env2D", 0.227f },
            { "env2S", 0.08f }, { "env2R", 0.139f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.563f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.521f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.032f },
            { "delayMix", 0.059f }, { "reverbMix", 0.114f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.425f }
        }
    });

    // 132: Dark Shatter Low
    presets.push_back({
        "Dark Shatter Low", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.207f }, { "osc_punch", 0.543f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 2.0f },
            { "unisonDetune", 0.293f }, { "unisonSpread", 0.452f }, { "osc2Mix", 0.808f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 20.078f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.792f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.317f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 509.2f },
            { "filter1Res", 0.585f }, { "filter1EnvAmt", 0.407f }, { "filter1Drive", 0.554f }, { "characterMode", 2.0f },
            { "analogBoost", 0.515f }, { "eqLowGain", 2.287f }, { "env1A", 0.0047f }, { "env1D", 0.305f },
            { "env1S", 0.65f }, { "env1R", 0.109f }, { "env2A", 0.0012f }, { "env2D", 0.138f },
            { "env2S", 0.05f }, { "env2R", 0.077f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.468f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.545f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.288f },
            { "delayMix", 0.024f }, { "reverbMix", 0.152f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.456f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 1145.9f }, { "filter2Res", 0.631f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 1.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 13.0f },
            { "mod3Amt", 0.468f }
        }
    });

    // 133: Punch Click Sub
    presets.push_back({
        "Punch Click Sub", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.497f }, { "osc_punch", 0.594f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.803f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 7.878f }, { "osc3Mix", 0.342f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.279f }, { "subMix", 0.546f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.165f }, { "filter1Model", 7.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 1197.3f },
            { "filter1Res", 0.374f }, { "filter1EnvAmt", 0.686f }, { "filter1Drive", 0.451f }, { "characterMode", 3.0f },
            { "analogBoost", 0.278f }, { "eqLowGain", 3.003f }, { "env1A", 0.0016f }, { "env1D", 0.26f },
            { "env1S", 0.05f }, { "env1R", 0.112f }, { "env2A", 0.0073f }, { "env2D", 0.153f },
            { "env2S", 0.16f }, { "env2R", 0.118f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.406f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.454f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.16f },
            { "delayMix", 0.016f }, { "reverbMix", 0.122f }, { "distortionType", 1.0f }, { "distortionIntensity", 0.192f }
        }
    });

    // 134: 80s Saw Pulse
    presets.push_back({
        "80s Saw Pulse", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.086f }, { "osc_punch", 0.407f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.259f }, { "unisonSpread", 0.516f }, { "osc2Mix", 0.736f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 7.292f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.735f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 0.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 671.1f },
            { "filter1Res", 0.469f }, { "filter1EnvAmt", 0.69f }, { "filter1Drive", 0.281f }, { "characterMode", 2.0f },
            { "analogBoost", 0.578f }, { "eqLowGain", 3.303f }, { "env1A", 0.0015f }, { "env1D", 0.477f },
            { "env1S", 0.63f }, { "env1R", 0.061f }, { "env2A", 0.0037f }, { "env2D", 0.273f },
            { "env2S", 0.17f }, { "env2R", 0.136f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.453f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.411f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.269f },
            { "delayMix", 0.118f }, { "reverbMix", 0.157f }
        }
    });

    // 135: Dub Stomp Sub
    presets.push_back({
        "Dub Stomp Sub", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.584f }, { "osc_punch", 0.458f }, { "osc_phase_init", 0.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.358f }, { "unisonSpread", 0.528f }, { "osc2Mix", 0.48f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -7.606f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.735f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.16f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 872.3f },
            { "filter1Res", 0.732f }, { "filter1EnvAmt", 0.4f }, { "filter1Drive", 0.66f }, { "characterMode", 1.0f },
            { "analogBoost", 0.686f }, { "eqLowGain", 3.998f }, { "env1A", 0.0022f }, { "env1D", 0.166f },
            { "env1S", 0.58f }, { "env1R", 0.061f }, { "env2A", 0.0068f }, { "env2D", 0.287f },
            { "env2S", 0.07f }, { "env2R", 0.119f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.441f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.588f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.239f },
            { "delayMix", 0.064f }, { "reverbMix", 0.066f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.487f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 1208.2f }, { "filter2Res", 0.664f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 4.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.486f }
        }
    });

    // 136: Low Moog Pulse
    presets.push_back({
        "Low Moog Pulse", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.235f }, { "osc_punch", 0.399f }, { "osc_phase_init", 0.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.55f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 6.977f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.813f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 13.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 416.9f },
            { "filter1Res", 0.237f }, { "filter1EnvAmt", 0.676f }, { "filter1Drive", 0.392f }, { "characterMode", 1.0f },
            { "analogBoost", 0.458f }, { "eqLowGain", 3.629f }, { "env1A", 0.0007f }, { "env1D", 0.327f },
            { "env1S", 0.23f }, { "env1R", 0.116f }, { "env2A", 0.0011f }, { "env2D", 0.302f },
            { "env2S", 0.03f }, { "env2R", 0.086f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.507f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.519f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.013f }
        }
    });

    // 137: Biting Overdrive 303
    presets.push_back({
        "Biting Overdrive 303", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.4f }, { "osc_punch", 0.455f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.539f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 6.189f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.521f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.319f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 694.5f },
            { "filter1Res", 0.811f }, { "filter1EnvAmt", 0.657f }, { "filter1Drive", 0.619f }, { "characterMode", 0.0f },
            { "analogBoost", 0.369f }, { "eqLowGain", 1.705f }, { "env1A", 0.0037f }, { "env1D", 0.466f },
            { "env1S", 0.09f }, { "env1R", 0.114f }, { "env2A", 0.0033f }, { "env2D", 0.275f },
            { "env2S", 0.21f }, { "env2R", 0.159f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.417f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.41f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.07f },
            { "delayMix", 0.152f }, { "reverbMix", 0.12f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.477f }
        }
    });

    // 138: Cyber Roller
    presets.push_back({
        "Cyber Roller", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.54f }, { "osc_punch", 0.428f }, { "osc_phase_init", 0.0f }, { "unisonVoices", 2.0f },
            { "unisonDetune", 0.296f }, { "unisonSpread", 0.625f }, { "osc2Mix", 0.555f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 22.311f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.566f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.212f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 733.2f },
            { "filter1Res", 0.357f }, { "filter1EnvAmt", 0.414f }, { "filter1Drive", 0.532f }, { "characterMode", 2.0f },
            { "analogBoost", 0.518f }, { "eqLowGain", 2.583f }, { "env1A", 0.0045f }, { "env1D", 0.318f },
            { "env1S", 0.39f }, { "env1R", 0.125f }, { "env2A", 0.0063f }, { "env2D", 0.299f },
            { "env2S", 0.15f }, { "env2R", 0.089f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.548f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.389f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.247f },
            { "delayMix", 0.092f }, { "reverbMix", 0.14f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.463f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 1081.0f }, { "filter2Res", 0.727f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 1.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 13.0f },
            { "mod3Amt", 0.529f }
        }
    });

    // 139: Slap Bell Bass
    presets.push_back({
        "Slap Bell Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.601f }, { "osc_punch", 0.546f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.538f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 6.719f }, { "osc3Mix", 0.368f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.22f }, { "subMix", 0.584f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 7.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 1197.8f },
            { "filter1Res", 0.412f }, { "filter1EnvAmt", 0.598f }, { "filter1Drive", 0.344f }, { "characterMode", 3.0f },
            { "analogBoost", 0.247f }, { "eqLowGain", 1.767f }, { "env1A", 0.0039f }, { "env1D", 0.433f },
            { "env1S", 0.09f }, { "env1R", 0.102f }, { "env2A", 0.0044f }, { "env2D", 0.177f },
            { "env2S", 0.01f }, { "env2R", 0.129f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.518f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.525f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.228f },
            { "delayMix", 0.036f }, { "reverbMix", 0.087f }, { "distortionType", 1.0f }, { "distortionIntensity", 0.214f }
        }
    });

    // 140: Disco Night Bass
    presets.push_back({
        "Disco Night Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.509f }, { "osc_punch", 0.305f }, { "osc_phase_init", 0.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.285f }, { "unisonSpread", 0.449f }, { "osc2Mix", 0.562f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 6.644f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.5f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 0.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 609.7f },
            { "filter1Res", 0.382f }, { "filter1EnvAmt", 0.643f }, { "filter1Drive", 0.376f }, { "characterMode", 2.0f },
            { "analogBoost", 0.501f }, { "eqLowGain", 3.766f }, { "env1A", 0.0038f }, { "env1D", 0.425f },
            { "env1S", 0.3f }, { "env1R", 0.13f }, { "env2A", 0.0032f }, { "env2D", 0.232f },
            { "env2S", 0.0f }, { "env2R", 0.1f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.394f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.383f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.212f },
            { "delayMix", 0.136f }, { "reverbMix", 0.154f }
        }
    });

    // 141: Riddim Talk Bass
    presets.push_back({
        "Riddim Talk Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.343f }, { "osc_punch", 0.428f }, { "osc_phase_init", 0.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.296f }, { "unisonSpread", 0.441f }, { "osc2Mix", 0.77f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -5.287f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.621f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 9.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 719.8f },
            { "filter1Res", 0.73f }, { "filter1EnvAmt", 0.312f }, { "filter1Drive", 0.7f }, { "characterMode", 1.0f },
            { "analogBoost", 0.54f }, { "eqLowGain", 2.465f }, { "env1A", 0.0052f }, { "env1D", 0.36f },
            { "env1S", 0.28f }, { "env1R", 0.114f }, { "env2A", 0.0037f }, { "env2D", 0.245f },
            { "env2S", 0.12f }, { "env2R", 0.115f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.376f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.558f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.101f },
            { "delayMix", 0.048f }, { "reverbMix", 0.129f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.594f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 741.5f }, { "filter2Res", 0.7f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 2.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.527f }
        }
    });

    // 142: Warm Weight Bass
    presets.push_back({
        "Warm Weight Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.53f }, { "osc_punch", 0.262f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.757f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 5.3f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.66f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 13.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 324.3f },
            { "filter1Res", 0.247f }, { "filter1EnvAmt", 0.65f }, { "filter1Drive", 0.294f }, { "characterMode", 1.0f },
            { "analogBoost", 0.541f }, { "eqLowGain", 2.715f }, { "env1A", 0.0031f }, { "env1D", 0.22f },
            { "env1S", 0.56f }, { "env1R", 0.176f }, { "env2A", 0.0037f }, { "env2D", 0.292f },
            { "env2S", 0.09f }, { "env2R", 0.145f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.464f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.442f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.025f }
        }
    });

    // 143: Razor Filter Burn
    presets.push_back({
        "Razor Filter Burn", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.311f }, { "osc_punch", 0.527f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.549f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 2.049f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.519f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 370.0f },
            { "filter1Res", 0.868f }, { "filter1EnvAmt", 0.626f }, { "filter1Drive", 0.707f }, { "characterMode", 0.0f },
            { "analogBoost", 0.33f }, { "eqLowGain", 2.381f }, { "env1A", 0.002f }, { "env1D", 0.379f },
            { "env1S", 0.35f }, { "env1R", 0.109f }, { "env2A", 0.0079f }, { "env2D", 0.285f },
            { "env2S", 0.04f }, { "env2R", 0.063f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.523f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.416f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.065f },
            { "delayMix", 0.066f }, { "reverbMix", 0.107f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.319f }
        }
    });

    // 144: Vortex Reese
    presets.push_back({
        "Vortex Reese", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.212f }, { "osc_punch", 0.75f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 2.0f },
            { "unisonDetune", 0.38f }, { "unisonSpread", 0.473f }, { "osc2Mix", 0.721f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 24.688f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.768f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.133f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 730.1f },
            { "filter1Res", 0.497f }, { "filter1EnvAmt", 0.249f }, { "filter1Drive", 0.561f }, { "characterMode", 2.0f },
            { "analogBoost", 0.528f }, { "eqLowGain", 3.287f }, { "env1A", 0.0053f }, { "env1D", 0.279f },
            { "env1S", 0.31f }, { "env1R", 0.122f }, { "env2A", 0.0037f }, { "env2D", 0.195f },
            { "env2S", 0.21f }, { "env2R", 0.144f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.438f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.446f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.227f },
            { "delayMix", 0.026f }, { "reverbMix", 0.065f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.516f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 1137.4f }, { "filter2Res", 0.581f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 1.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 13.0f },
            { "mod3Amt", 0.594f }
        }
    });

    // 145: Oxford Rubber Low
    presets.push_back({
        "Oxford Rubber Low", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.538f }, { "osc_punch", 0.47f }, { "osc_phase_init", 0.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.72f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 5.951f }, { "osc3Mix", 0.325f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.231f }, { "subMix", 0.625f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 9.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 832.8f },
            { "filter1Res", 0.298f }, { "filter1EnvAmt", 0.692f }, { "filter1Drive", 0.328f }, { "characterMode", 3.0f },
            { "analogBoost", 0.365f }, { "eqLowGain", 3.813f }, { "env1A", 0.0029f }, { "env1D", 0.197f },
            { "env1S", 0.11f }, { "env1R", 0.156f }, { "env2A", 0.0069f }, { "env2D", 0.32f },
            { "env2S", 0.13f }, { "env2R", 0.138f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.374f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.518f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.234f },
            { "delayMix", 0.116f }, { "reverbMix", 0.057f }, { "distortionType", 1.0f }, { "distortionIntensity", 0.197f }
        }
    });

    // 146: Jupiter Horizon Low
    presets.push_back({
        "Jupiter Horizon Low", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.287f }, { "osc_punch", 0.271f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.332f }, { "unisonSpread", 0.52f }, { "osc2Mix", 0.453f }, { "osc2Semi", -12.0f },
            { "osc2Fine", -7.058f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.673f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.206f }, { "filter1Model", 3.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 407.5f },
            { "filter1Res", 0.381f }, { "filter1EnvAmt", 0.586f }, { "filter1Drive", 0.465f }, { "characterMode", 2.0f },
            { "analogBoost", 0.489f }, { "eqLowGain", 2.869f }, { "env1A", 0.0053f }, { "env1D", 0.265f },
            { "env1S", 0.44f }, { "env1R", 0.083f }, { "env2A", 0.0061f }, { "env2D", 0.29f },
            { "env2S", 0.21f }, { "env2R", 0.153f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.484f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.395f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.188f },
            { "delayMix", 0.088f }, { "reverbMix", 0.095f }
        }
    });

    // 147: Riddim Throat Bass
    presets.push_back({
        "Riddim Throat Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.092f }, { "osc_punch", 0.589f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.323f }, { "unisonSpread", 0.492f }, { "osc2Mix", 0.742f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -8.268f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.659f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 9.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 692.5f },
            { "filter1Res", 0.565f }, { "filter1EnvAmt", 0.474f }, { "filter1Drive", 0.56f }, { "characterMode", 1.0f },
            { "analogBoost", 0.582f }, { "eqLowGain", 3.048f }, { "env1A", 0.0007f }, { "env1D", 0.435f },
            { "env1S", 0.39f }, { "env1R", 0.108f }, { "env2A", 0.0057f }, { "env2D", 0.21f },
            { "env2S", 0.2f }, { "env2R", 0.093f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.474f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.534f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.179f },
            { "delayMix", 0.102f }, { "reverbMix", 0.143f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.472f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 672.7f }, { "filter2Res", 0.606f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 5.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.65f }
        }
    });

    // 148: Creamy Analog Low
    presets.push_back({
        "Creamy Analog Low", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.61f }, { "osc_punch", 0.664f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.624f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 2.865f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.752f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 14.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 225.3f },
            { "filter1Res", 0.402f }, { "filter1EnvAmt", 0.698f }, { "filter1Drive", 0.351f }, { "characterMode", 1.0f },
            { "analogBoost", 0.635f }, { "eqLowGain", 3.874f }, { "env1A", 0.0018f }, { "env1D", 0.339f },
            { "env1S", 0.15f }, { "env1R", 0.098f }, { "env2A", 0.0023f }, { "env2D", 0.22f },
            { "env2S", 0.0f }, { "env2R", 0.071f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.526f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.413f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.04f }
        }
    });

    // 149: Rave Acid Line
    presets.push_back({
        "Rave Acid Line", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.318f }, { "osc_punch", 0.641f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.691f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 6.606f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.3f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 502.9f },
            { "filter1Res", 0.83f }, { "filter1EnvAmt", 0.826f }, { "filter1Drive", 0.462f }, { "characterMode", 0.0f },
            { "analogBoost", 0.35f }, { "eqLowGain", 2.34f }, { "env1A", 0.0052f }, { "env1D", 0.199f },
            { "env1S", 0.1f }, { "env1R", 0.148f }, { "env2A", 0.0069f }, { "env2D", 0.264f },
            { "env2S", 0.14f }, { "env2R", 0.123f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.561f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.581f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.001f },
            { "delayMix", 0.007f }, { "reverbMix", 0.054f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.422f }
        }
    });

    // 150: Twisted Phase Bass
    presets.push_back({
        "Twisted Phase Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.106f }, { "osc_punch", 0.629f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 2.0f },
            { "unisonDetune", 0.243f }, { "unisonSpread", 0.656f }, { "osc2Mix", 0.616f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 21.018f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.623f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.298f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 710.5f },
            { "filter1Res", 0.509f }, { "filter1EnvAmt", 0.322f }, { "filter1Drive", 0.794f }, { "characterMode", 2.0f },
            { "analogBoost", 0.539f }, { "eqLowGain", 2.357f }, { "env1A", 0.0059f }, { "env1D", 0.311f },
            { "env1S", 0.48f }, { "env1R", 0.123f }, { "env2A", 0.0056f }, { "env2D", 0.277f },
            { "env2S", 0.17f }, { "env2R", 0.134f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.557f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.489f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.257f },
            { "delayMix", 0.002f }, { "reverbMix", 0.07f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.56f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 1125.4f }, { "filter2Res", 0.703f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 2.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 13.0f },
            { "mod3Amt", 0.486f }
        }
    });

    // 151: Digital Pluck Bass
    presets.push_back({
        "Digital Pluck Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.631f }, { "osc_punch", 0.28f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.803f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 1.548f }, { "osc3Mix", 0.275f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.227f }, { "subMix", 0.7f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 7.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 1148.6f },
            { "filter1Res", 0.345f }, { "filter1EnvAmt", 0.566f }, { "filter1Drive", 0.49f }, { "characterMode", 3.0f },
            { "analogBoost", 0.271f }, { "eqLowGain", 2.805f }, { "env1A", 0.0042f }, { "env1D", 0.359f },
            { "env1S", 0.04f }, { "env1R", 0.107f }, { "env2A", 0.0064f }, { "env2D", 0.294f },
            { "env2S", 0.14f }, { "env2R", 0.088f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.479f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.495f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.162f },
            { "delayMix", 0.018f }, { "reverbMix", 0.052f }, { "distortionType", 1.0f }, { "distortionIntensity", 0.26f }
        }
    });

    // 152: Laser Night Bass
    presets.push_back({
        "Laser Night Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.447f }, { "osc_punch", 0.356f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.41f }, { "unisonSpread", 0.518f }, { "osc2Mix", 0.814f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 7.594f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.539f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.171f }, { "filter1Model", 3.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 356.0f },
            { "filter1Res", 0.414f }, { "filter1EnvAmt", 0.645f }, { "filter1Drive", 0.268f }, { "characterMode", 2.0f },
            { "analogBoost", 0.378f }, { "eqLowGain", 2.583f }, { "env1A", 0.006f }, { "env1D", 0.475f },
            { "env1S", 0.14f }, { "env1R", 0.083f }, { "env2A", 0.0011f }, { "env2D", 0.132f },
            { "env2S", 0.14f }, { "env2R", 0.097f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.369f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.509f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.146f },
            { "delayMix", 0.095f }, { "reverbMix", 0.114f }
        }
    });

    // 153: Riddim Slam Bass
    presets.push_back({
        "Riddim Slam Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.493f }, { "osc_punch", 0.49f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.352f }, { "unisonSpread", 0.586f }, { "osc2Mix", 0.689f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -5.884f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.621f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 9.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 836.5f },
            { "filter1Res", 0.704f }, { "filter1EnvAmt", 0.321f }, { "filter1Drive", 0.767f }, { "characterMode", 1.0f },
            { "analogBoost", 0.584f }, { "eqLowGain", 3.983f }, { "env1A", 0.0055f }, { "env1D", 0.415f },
            { "env1S", 0.33f }, { "env1R", 0.126f }, { "env2A", 0.0021f }, { "env2D", 0.273f },
            { "env2S", 0.2f }, { "env2R", 0.131f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.571f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.519f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.128f },
            { "delayMix", 0.05f }, { "reverbMix", 0.099f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.677f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 976.6f }, { "filter2Res", 0.68f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 4.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.504f }
        }
    });

    // 154: Fat Sine Thump
    presets.push_back({
        "Fat Sine Thump", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.224f }, { "osc_punch", 0.329f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.727f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 3.033f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.661f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 14.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 356.2f },
            { "filter1Res", 0.373f }, { "filter1EnvAmt", 0.666f }, { "filter1Drive", 0.565f }, { "characterMode", 1.0f },
            { "analogBoost", 0.567f }, { "eqLowGain", 3.099f }, { "env1A", 0.0027f }, { "env1D", 0.346f },
            { "env1S", 0.17f }, { "env1R", 0.176f }, { "env2A", 0.007f }, { "env2D", 0.226f },
            { "env2S", 0.15f }, { "env2R", 0.138f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.443f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.392f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.055f }
        }
    });

    // 155: Rave Acid Line I
    presets.push_back({
        "Rave Acid Line I", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.187f }, { "osc_punch", 0.331f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.787f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 0.608f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.267f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 386.9f },
            { "filter1Res", 0.736f }, { "filter1EnvAmt", 0.839f }, { "filter1Drive", 0.517f }, { "characterMode", 0.0f },
            { "analogBoost", 0.318f }, { "eqLowGain", 3.117f }, { "env1A", 0.0045f }, { "env1D", 0.446f },
            { "env1S", 0.61f }, { "env1R", 0.179f }, { "env2A", 0.0044f }, { "env2D", 0.201f },
            { "env2S", 0.05f }, { "env2R", 0.073f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.574f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.441f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.074f },
            { "delayMix", 0.056f }, { "reverbMix", 0.063f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.386f }
        }
    });

    // 156: Reese Swarm Low
    presets.push_back({
        "Reese Swarm Low", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.215f }, { "osc_punch", 0.293f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 2.0f },
            { "unisonDetune", 0.405f }, { "unisonSpread", 0.541f }, { "osc2Mix", 0.766f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 20.266f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.56f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.244f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 482.7f },
            { "filter1Res", 0.357f }, { "filter1EnvAmt", 0.275f }, { "filter1Drive", 0.773f }, { "characterMode", 2.0f },
            { "analogBoost", 0.479f }, { "eqLowGain", 4.451f }, { "env1A", 0.0014f }, { "env1D", 0.399f },
            { "env1S", 0.17f }, { "env1R", 0.066f }, { "env2A", 0.0007f }, { "env2D", 0.186f },
            { "env2S", 0.11f }, { "env2R", 0.106f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.35f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.486f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.194f },
            { "delayMix", 0.082f }, { "reverbMix", 0.147f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.528f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 1470.7f }, { "filter2Res", 0.604f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 4.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 13.0f },
            { "mod3Amt", 0.576f }
        }
    });

    // 157: Lately Spike Low
    presets.push_back({
        "Lately Spike Low", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.357f }, { "osc_punch", 0.564f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.791f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -7.107f }, { "osc3Mix", 0.395f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.221f }, { "subMix", 0.706f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 7.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 467.8f },
            { "filter1Res", 0.268f }, { "filter1EnvAmt", 0.728f }, { "filter1Drive", 0.396f }, { "characterMode", 3.0f },
            { "analogBoost", 0.352f }, { "eqLowGain", 3.034f }, { "env1A", 0.0015f }, { "env1D", 0.277f },
            { "env1S", 0.04f }, { "env1R", 0.174f }, { "env2A", 0.0023f }, { "env2D", 0.298f },
            { "env2S", 0.14f }, { "env2R", 0.112f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.478f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.471f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.099f },
            { "delayMix", 0.104f }, { "reverbMix", 0.144f }, { "distortionType", 1.0f }, { "distortionIntensity", 0.253f }
        }
    });

    // 158: Midnight JP Bass
    presets.push_back({
        "Midnight JP Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.546f }, { "osc_punch", 0.48f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.207f }, { "unisonSpread", 0.386f }, { "osc2Mix", 0.841f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 4.281f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.642f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.258f }, { "filter1Model", 3.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 547.9f },
            { "filter1Res", 0.506f }, { "filter1EnvAmt", 0.548f }, { "filter1Drive", 0.425f }, { "characterMode", 2.0f },
            { "analogBoost", 0.596f }, { "eqLowGain", 3.579f }, { "env1A", 0.0048f }, { "env1D", 0.295f },
            { "env1S", 0.2f }, { "env1R", 0.078f }, { "env2A", 0.0037f }, { "env2D", 0.274f },
            { "env2S", 0.06f }, { "env2R", 0.127f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.565f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.395f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.219f },
            { "delayMix", 0.038f }, { "reverbMix", 0.165f }
        }
    });

    // 159: Talk Grit Sub
    presets.push_back({
        "Talk Grit Sub", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.211f }, { "osc_punch", 0.678f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.338f }, { "unisonSpread", 0.57f }, { "osc2Mix", 0.458f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 3.762f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.606f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 552.9f },
            { "filter1Res", 0.493f }, { "filter1EnvAmt", 0.32f }, { "filter1Drive", 0.709f }, { "characterMode", 1.0f },
            { "analogBoost", 0.584f }, { "eqLowGain", 3.652f }, { "env1A", 0.0033f }, { "env1D", 0.386f },
            { "env1S", 0.46f }, { "env1R", 0.158f }, { "env2A", 0.0052f }, { "env2D", 0.231f },
            { "env2S", 0.11f }, { "env2R", 0.087f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.352f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.43f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.138f },
            { "delayMix", 0.09f }, { "reverbMix", 0.144f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.465f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 925.1f }, { "filter2Res", 0.595f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 2.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.721f }
        }
    });

    // 160: Creamy Foundation
    presets.push_back({
        "Creamy Foundation", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.518f }, { "osc_punch", 0.711f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.617f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -6.939f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.823f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 14.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 202.4f },
            { "filter1Res", 0.429f }, { "filter1EnvAmt", 0.554f }, { "filter1Drive", 0.38f }, { "characterMode", 1.0f },
            { "analogBoost", 0.61f }, { "eqLowGain", 2.513f }, { "env1A", 0.0025f }, { "env1D", 0.265f },
            { "env1S", 0.19f }, { "env1R", 0.17f }, { "env2A", 0.0045f }, { "env2D", 0.357f },
            { "env2S", 0.14f }, { "env2R", 0.066f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.462f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.433f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.022f }
        }
    });

    // 161: Razor Slide Bass
    presets.push_back({
        "Razor Slide Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.608f }, { "osc_punch", 0.477f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.486f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -2.492f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.436f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.316f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 430.7f },
            { "filter1Res", 0.684f }, { "filter1EnvAmt", 0.634f }, { "filter1Drive", 0.71f }, { "characterMode", 0.0f },
            { "analogBoost", 0.284f }, { "eqLowGain", 3.043f }, { "env1A", 0.0057f }, { "env1D", 0.164f },
            { "env1S", 0.59f }, { "env1R", 0.153f }, { "env2A", 0.0012f }, { "env2D", 0.202f },
            { "env2S", 0.13f }, { "env2R", 0.067f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.48f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.611f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.072f },
            { "delayMix", 0.054f }, { "reverbMix", 0.068f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.328f }
        }
    });

    // 162: Submerged Reese
    presets.push_back({
        "Submerged Reese", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.297f }, { "osc_punch", 0.268f }, { "osc_phase_init", 0.0f }, { "unisonVoices", 2.0f },
            { "unisonDetune", 0.389f }, { "unisonSpread", 0.743f }, { "osc2Mix", 0.638f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 23.65f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.625f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.094f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 461.3f },
            { "filter1Res", 0.592f }, { "filter1EnvAmt", 0.344f }, { "filter1Drive", 0.557f }, { "characterMode", 2.0f },
            { "analogBoost", 0.496f }, { "eqLowGain", 1.964f }, { "env1A", 0.0055f }, { "env1D", 0.386f },
            { "env1S", 0.59f }, { "env1R", 0.089f }, { "env2A", 0.0013f }, { "env2D", 0.147f },
            { "env2S", 0.12f }, { "env2R", 0.071f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.458f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.384f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.363f },
            { "delayMix", 0.094f }, { "reverbMix", 0.132f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.491f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 1134.0f }, { "filter2Res", 0.656f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 2.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 13.0f },
            { "mod3Amt", 0.485f }
        }
    });

    // 163: DX Knocker
    presets.push_back({
        "DX Knocker", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.6f }, { "osc_punch", 0.706f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.485f }, { "osc2Semi", -12.0f },
            { "osc2Fine", -8.179f }, { "osc3Mix", 0.404f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.404f }, { "subMix", 0.581f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 7.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 704.0f },
            { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.724f }, { "filter1Drive", 0.412f }, { "characterMode", 3.0f },
            { "analogBoost", 0.234f }, { "eqLowGain", 1.919f }, { "env1A", 0.0044f }, { "env1D", 0.412f },
            { "env1S", 0.04f }, { "env1R", 0.13f }, { "env2A", 0.0074f }, { "env2D", 0.275f },
            { "env2S", 0.11f }, { "env2R", 0.122f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.488f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.599f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.153f },
            { "delayMix", 0.102f }, { "reverbMix", 0.136f }, { "distortionType", 1.0f }, { "distortionIntensity", 0.19f }
        }
    });

    // 164: Jupiter Horizon Low I
    presets.push_back({
        "Jupiter Horizon Low I", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.59f }, { "osc_punch", 0.711f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.295f }, { "unisonSpread", 0.36f }, { "osc2Mix", 0.465f }, { "osc2Semi", -12.0f },
            { "osc2Fine", -2.938f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.638f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 4.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 808.7f },
            { "filter1Res", 0.537f }, { "filter1EnvAmt", 0.715f }, { "filter1Drive", 0.429f }, { "characterMode", 2.0f },
            { "analogBoost", 0.509f }, { "eqLowGain", 4.232f }, { "env1A", 0.0037f }, { "env1D", 0.443f },
            { "env1S", 0.17f }, { "env1R", 0.111f }, { "env2A", 0.0064f }, { "env2D", 0.218f },
            { "env2S", 0.02f }, { "env2R", 0.061f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.336f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.382f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.124f },
            { "delayMix", 0.042f }, { "reverbMix", 0.154f }
        }
    });

    // 165: Formant Formant Low
    presets.push_back({
        "Formant Formant Low", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.581f }, { "osc_punch", 0.527f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.338f }, { "unisonSpread", 0.61f }, { "osc2Mix", 0.627f }, { "osc2Semi", -12.0f },
            { "osc2Fine", -6.563f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.749f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 9.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 762.5f },
            { "filter1Res", 0.582f }, { "filter1EnvAmt", 0.539f }, { "filter1Drive", 0.817f }, { "characterMode", 1.0f },
            { "analogBoost", 0.593f }, { "eqLowGain", 4.074f }, { "env1A", 0.0012f }, { "env1D", 0.363f },
            { "env1S", 0.46f }, { "env1R", 0.095f }, { "env2A", 0.0037f }, { "env2D", 0.229f },
            { "env2S", 0.17f }, { "env2R", 0.067f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.434f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.443f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.248f },
            { "delayMix", 0.12f }, { "reverbMix", 0.153f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.534f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 895.1f }, { "filter2Res", 0.672f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 4.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.599f }
        }
    });

    // 166: Fat Moog Pulse
    presets.push_back({
        "Fat Moog Pulse", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.274f }, { "osc_punch", 0.633f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.729f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 5.351f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.597f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.287f }, { "filter1Model", 14.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 360.7f },
            { "filter1Res", 0.334f }, { "filter1EnvAmt", 0.56f }, { "filter1Drive", 0.369f }, { "characterMode", 1.0f },
            { "analogBoost", 0.486f }, { "eqLowGain", 3.734f }, { "env1A", 0.0026f }, { "env1D", 0.469f },
            { "env1S", 0.11f }, { "env1R", 0.179f }, { "env2A", 0.0049f }, { "env2D", 0.174f },
            { "env2S", 0.12f }, { "env2R", 0.138f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.414f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.503f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.046f }
        }
    });

    // 167: Liquid Reso Bite
    presets.push_back({
        "Liquid Reso Bite", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.4f }, { "osc_punch", 0.314f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.504f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -0.812f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.454f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 679.7f },
            { "filter1Res", 0.843f }, { "filter1EnvAmt", 0.801f }, { "filter1Drive", 0.665f }, { "characterMode", 0.0f },
            { "analogBoost", 0.216f }, { "eqLowGain", 2.111f }, { "env1A", 0.0039f }, { "env1D", 0.236f },
            { "env1S", 0.62f }, { "env1R", 0.175f }, { "env2A", 0.0017f }, { "env2D", 0.13f },
            { "env2S", 0.15f }, { "env2R", 0.079f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.326f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.404f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.056f },
            { "delayMix", 0.179f }, { "reverbMix", 0.089f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.391f }
        }
    });

    // 168: Vortex Roller
    presets.push_back({
        "Vortex Roller", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.441f }, { "osc_punch", 0.356f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 2.0f },
            { "unisonDetune", 0.284f }, { "unisonSpread", 0.747f }, { "osc2Mix", 0.775f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 15.883f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.616f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.302f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 572.3f },
            { "filter1Res", 0.487f }, { "filter1EnvAmt", 0.261f }, { "filter1Drive", 0.777f }, { "characterMode", 2.0f },
            { "analogBoost", 0.387f }, { "eqLowGain", 2.955f }, { "env1A", 0.0015f }, { "env1D", 0.26f },
            { "env1S", 0.33f }, { "env1R", 0.131f }, { "env2A", 0.0061f }, { "env2D", 0.282f },
            { "env2S", 0.02f }, { "env2R", 0.134f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.482f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.56f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.306f },
            { "delayMix", 0.107f }, { "reverbMix", 0.085f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.526f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 1074.2f }, { "filter2Res", 0.576f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 2.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 13.0f },
            { "mod3Amt", 0.635f }
        }
    });

    // 169: Solid Knocker
    presets.push_back({
        "Solid Knocker", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.177f }, { "osc_punch", 0.538f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.687f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -5.973f }, { "osc3Mix", 0.3f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.282f }, { "subMix", 0.707f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 7.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 595.3f },
            { "filter1Res", 0.339f }, { "filter1EnvAmt", 0.614f }, { "filter1Drive", 0.427f }, { "characterMode", 3.0f },
            { "analogBoost", 0.204f }, { "eqLowGain", 3.827f }, { "env1A", 0.0029f }, { "env1D", 0.246f },
            { "env1S", 0.12f }, { "env1R", 0.062f }, { "env2A", 0.0045f }, { "env2D", 0.225f },
            { "env2S", 0.18f }, { "env2R", 0.089f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.44f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.419f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.214f },
            { "delayMix", 0.007f }, { "reverbMix", 0.13f }, { "distortionType", 1.0f }, { "distortionIntensity", 0.263f }
        }
    });

    // 170: Laser Motor Bass
    presets.push_back({
        "Laser Motor Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.236f }, { "osc_punch", 0.418f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.366f }, { "unisonSpread", 0.359f }, { "osc2Mix", 0.688f }, { "osc2Semi", -12.0f },
            { "osc2Fine", -4.238f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.711f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 0.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 483.9f },
            { "filter1Res", 0.291f }, { "filter1EnvAmt", 0.69f }, { "filter1Drive", 0.475f }, { "characterMode", 2.0f },
            { "analogBoost", 0.407f }, { "eqLowGain", 2.348f }, { "env1A", 0.0012f }, { "env1D", 0.48f },
            { "env1S", 0.57f }, { "env1R", 0.141f }, { "env2A", 0.007f }, { "env2D", 0.158f },
            { "env2S", 0.16f }, { "env2R", 0.079f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.498f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.521f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.131f },
            { "delayMix", 0.012f }, { "reverbMix", 0.077f }
        }
    });

    // 171: Formant Throat Bass
    presets.push_back({
        "Formant Throat Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.599f }, { "osc_punch", 0.649f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.351f }, { "unisonSpread", 0.641f }, { "osc2Mix", 0.508f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 4.268f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.666f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.269f }, { "filter1Model", 9.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 701.8f },
            { "filter1Res", 0.582f }, { "filter1EnvAmt", 0.444f }, { "filter1Drive", 0.815f }, { "characterMode", 1.0f },
            { "analogBoost", 0.582f }, { "eqLowGain", 2.274f }, { "env1A", 0.0038f }, { "env1D", 0.204f },
            { "env1S", 0.22f }, { "env1R", 0.153f }, { "env2A", 0.0064f }, { "env2D", 0.26f },
            { "env2S", 0.0f }, { "env2R", 0.072f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.467f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.507f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.208f },
            { "delayMix", 0.064f }, { "reverbMix", 0.137f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.626f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 890.9f }, { "filter2Res", 0.709f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 2.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.481f }
        }
    });

    // 172: Sub Foundation
    presets.push_back({
        "Sub Foundation", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.227f }, { "osc_punch", 0.411f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.636f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -1.655f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.569f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 13.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 348.9f },
            { "filter1Res", 0.325f }, { "filter1EnvAmt", 0.481f }, { "filter1Drive", 0.375f }, { "characterMode", 1.0f },
            { "analogBoost", 0.521f }, { "eqLowGain", 2.146f }, { "env1A", 0.0031f }, { "env1D", 0.23f },
            { "env1S", 0.36f }, { "env1R", 0.143f }, { "env2A", 0.0008f }, { "env2D", 0.33f },
            { "env2S", 0.19f }, { "env2R", 0.087f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.348f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.402f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.02f }
        }
    });

    // 173: Neon Accent Bass
    presets.push_back({
        "Neon Accent Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.636f }, { "osc_punch", 0.649f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.579f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 5.434f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.258f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 497.6f },
            { "filter1Res", 0.697f }, { "filter1EnvAmt", 0.647f }, { "filter1Drive", 0.463f }, { "characterMode", 0.0f },
            { "analogBoost", 0.229f }, { "eqLowGain", 1.823f }, { "env1A", 0.0025f }, { "env1D", 0.397f },
            { "env1S", 0.12f }, { "env1R", 0.119f }, { "env2A", 0.0073f }, { "env2D", 0.126f },
            { "env2S", 0.17f }, { "env2R", 0.106f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.479f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.515f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.051f },
            { "delayMix", 0.04f }, { "reverbMix", 0.061f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.423f }
        }
    });

    // 174: Tearing Viper Bass
    presets.push_back({
        "Tearing Viper Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.241f }, { "osc_punch", 0.407f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 2.0f },
            { "unisonDetune", 0.265f }, { "unisonSpread", 0.479f }, { "osc2Mix", 0.671f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 20.286f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.657f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.211f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 678.1f },
            { "filter1Res", 0.484f }, { "filter1EnvAmt", 0.236f }, { "filter1Drive", 0.61f }, { "characterMode", 2.0f },
            { "analogBoost", 0.591f }, { "eqLowGain", 3.807f }, { "env1A", 0.0038f }, { "env1D", 0.46f },
            { "env1S", 0.3f }, { "env1R", 0.147f }, { "env2A", 0.007f }, { "env2D", 0.166f },
            { "env2S", 0.12f }, { "env2R", 0.151f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.501f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.555f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.317f },
            { "delayMix", 0.084f }, { "reverbMix", 0.126f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.414f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 1452.2f }, { "filter2Res", 0.58f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 4.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 13.0f },
            { "mod3Amt", 0.658f }
        }
    });

    // 175: Punch Spike Low
    presets.push_back({
        "Punch Spike Low", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.08f }, { "osc_punch", 0.479f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.81f }, { "osc2Semi", -12.0f },
            { "osc2Fine", -4.612f }, { "osc3Mix", 0.426f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.384f }, { "subMix", 0.489f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 9.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 609.2f },
            { "filter1Res", 0.399f }, { "filter1EnvAmt", 0.757f }, { "filter1Drive", 0.397f }, { "characterMode", 3.0f },
            { "analogBoost", 0.419f }, { "eqLowGain", 3.9f }, { "env1A", 0.0026f }, { "env1D", 0.441f },
            { "env1S", 0.07f }, { "env1R", 0.177f }, { "env2A", 0.0076f }, { "env2D", 0.141f },
            { "env2S", 0.2f }, { "env2R", 0.15f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.506f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.402f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.121f },
            { "delayMix", 0.037f }, { "reverbMix", 0.143f }, { "distortionType", 1.0f }, { "distortionIntensity", 0.216f }
        }
    });

    // 176: Neon Tape Bass
    presets.push_back({
        "Neon Tape Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.224f }, { "osc_punch", 0.429f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.399f }, { "unisonSpread", 0.424f }, { "osc2Mix", 0.573f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 5.434f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.779f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 3.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 652.3f },
            { "filter1Res", 0.37f }, { "filter1EnvAmt", 0.605f }, { "filter1Drive", 0.353f }, { "characterMode", 2.0f },
            { "analogBoost", 0.585f }, { "eqLowGain", 2.121f }, { "env1A", 0.0035f }, { "env1D", 0.368f },
            { "env1S", 0.5f }, { "env1R", 0.067f }, { "env2A", 0.0071f }, { "env2D", 0.171f },
            { "env2S", 0.13f }, { "env2R", 0.135f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.456f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.611f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.272f },
            { "delayMix", 0.087f }, { "reverbMix", 0.171f }
        }
    });

    // 177: Sub-Zero Slam Bass
    presets.push_back({
        "Sub-Zero Slam Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.331f }, { "osc_punch", 0.651f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.269f }, { "unisonSpread", 0.639f }, { "osc2Mix", 0.81f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 8.913f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.769f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.294f }, { "filter1Model", 9.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 484.6f },
            { "filter1Res", 0.618f }, { "filter1EnvAmt", 0.51f }, { "filter1Drive", 0.555f }, { "characterMode", 1.0f },
            { "analogBoost", 0.551f }, { "eqLowGain", 4.153f }, { "env1A", 0.0027f }, { "env1D", 0.48f },
            { "env1S", 0.1f }, { "env1R", 0.076f }, { "env2A", 0.0024f }, { "env2D", 0.305f },
            { "env2S", 0.14f }, { "env2R", 0.113f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.41f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.444f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.233f },
            { "delayMix", 0.088f }, { "reverbMix", 0.117f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.561f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 726.9f }, { "filter2Res", 0.664f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 5.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.652f }
        }
    });

    // 178: Sub Cream Bass
    presets.push_back({
        "Sub Cream Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.602f }, { "osc_punch", 0.308f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.649f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 8.051f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.572f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.275f }, { "filter1Model", 13.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 162.2f },
            { "filter1Res", 0.277f }, { "filter1EnvAmt", 0.475f }, { "filter1Drive", 0.33f }, { "characterMode", 1.0f },
            { "analogBoost", 0.62f }, { "eqLowGain", 2.311f }, { "env1A", 0.0057f }, { "env1D", 0.423f },
            { "env1S", 0.62f }, { "env1R", 0.105f }, { "env2A", 0.0054f }, { "env2D", 0.343f },
            { "env2S", 0.03f }, { "env2R", 0.084f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.531f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.528f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.013f }
        }
    });

    // 179: Mutant Reso Bite
    presets.push_back({
        "Mutant Reso Bite", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.164f }, { "osc_punch", 0.396f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.476f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 0.902f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.367f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.232f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 766.1f },
            { "filter1Res", 0.822f }, { "filter1EnvAmt", 0.849f }, { "filter1Drive", 0.667f }, { "characterMode", 0.0f },
            { "analogBoost", 0.309f }, { "eqLowGain", 2.991f }, { "env1A", 0.0016f }, { "env1D", 0.419f },
            { "env1S", 0.48f }, { "env1R", 0.148f }, { "env2A", 0.0047f }, { "env2D", 0.246f },
            { "env2S", 0.13f }, { "env2R", 0.157f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.43f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.53f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.013f },
            { "delayMix", 0.094f }, { "reverbMix", 0.089f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.345f }
        }
    });

    // 180: Cyber Shatter Low
    presets.push_back({
        "Cyber Shatter Low", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.29f }, { "osc_punch", 0.722f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 2.0f },
            { "unisonDetune", 0.206f }, { "unisonSpread", 0.426f }, { "osc2Mix", 0.475f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 20.609f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.579f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.274f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 707.9f },
            { "filter1Res", 0.403f }, { "filter1EnvAmt", 0.191f }, { "filter1Drive", 0.632f }, { "characterMode", 2.0f },
            { "analogBoost", 0.457f }, { "eqLowGain", 2.667f }, { "env1A", 0.0056f }, { "env1D", 0.383f },
            { "env1S", 0.46f }, { "env1R", 0.088f }, { "env2A", 0.0054f }, { "env2D", 0.159f },
            { "env2S", 0.03f }, { "env2R", 0.079f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.352f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.503f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.239f },
            { "delayMix", 0.1f }, { "reverbMix", 0.065f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.521f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 844.3f }, { "filter2Res", 0.585f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 2.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 13.0f },
            { "mod3Amt", 0.525f }
        }
    });

    // 181: Lately House Bass
    presets.push_back({
        "Lately House Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.275f }, { "osc_punch", 0.421f }, { "osc_phase_init", 0.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.686f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 8.894f }, { "osc3Mix", 0.306f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.25f }, { "subMix", 0.622f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 9.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 975.8f },
            { "filter1Res", 0.214f }, { "filter1EnvAmt", 0.577f }, { "filter1Drive", 0.481f }, { "characterMode", 3.0f },
            { "analogBoost", 0.208f }, { "eqLowGain", 4.416f }, { "env1A", 0.0014f }, { "env1D", 0.183f },
            { "env1S", 0.04f }, { "env1R", 0.108f }, { "env2A", 0.006f }, { "env2D", 0.159f },
            { "env2S", 0.04f }, { "env2R", 0.139f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.572f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.533f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.183f },
            { "delayMix", 0.11f }, { "reverbMix", 0.097f }, { "distortionType", 1.0f }, { "distortionIntensity", 0.204f }
        }
    });

    // 182: Retro Saw Pulse
    presets.push_back({
        "Retro Saw Pulse", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.163f }, { "osc_punch", 0.553f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.405f }, { "unisonSpread", 0.612f }, { "osc2Mix", 0.55f }, { "osc2Semi", -12.0f },
            { "osc2Fine", -2.621f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.542f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 0.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 356.2f },
            { "filter1Res", 0.302f }, { "filter1EnvAmt", 0.699f }, { "filter1Drive", 0.318f }, { "characterMode", 2.0f },
            { "analogBoost", 0.531f }, { "eqLowGain", 4.014f }, { "env1A", 0.004f }, { "env1D", 0.361f },
            { "env1S", 0.14f }, { "env1R", 0.108f }, { "env2A", 0.0012f }, { "env2D", 0.198f },
            { "env2S", 0.14f }, { "env2R", 0.07f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.578f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.521f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.148f },
            { "delayMix", 0.01f }, { "reverbMix", 0.145f }
        }
    });

    // 183: Dub Yoi Bass
    presets.push_back({
        "Dub Yoi Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.488f }, { "osc_punch", 0.746f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.235f }, { "unisonSpread", 0.602f }, { "osc2Mix", 0.622f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 2.349f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.876f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.158f }, { "filter1Model", 9.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 757.1f },
            { "filter1Res", 0.621f }, { "filter1EnvAmt", 0.418f }, { "filter1Drive", 0.827f }, { "characterMode", 1.0f },
            { "analogBoost", 0.558f }, { "eqLowGain", 2.569f }, { "env1A", 0.0039f }, { "env1D", 0.433f },
            { "env1S", 0.37f }, { "env1R", 0.104f }, { "env2A", 0.006f }, { "env2D", 0.163f },
            { "env2S", 0.16f }, { "env2R", 0.134f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.562f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.544f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.192f },
            { "delayMix", 0.132f }, { "reverbMix", 0.116f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.495f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 788.4f }, { "filter2Res", 0.625f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 5.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.494f }
        }
    });

    // 184: Core Sub Woofer
    presets.push_back({
        "Core Sub Woofer", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.337f }, { "osc_punch", 0.564f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.587f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -1.241f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.661f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.131f }, { "filter1Model", 14.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 233.1f },
            { "filter1Res", 0.376f }, { "filter1EnvAmt", 0.607f }, { "filter1Drive", 0.413f }, { "characterMode", 1.0f },
            { "analogBoost", 0.454f }, { "eqLowGain", 1.886f }, { "env1A", 0.0032f }, { "env1D", 0.399f },
            { "env1S", 0.37f }, { "env1R", 0.175f }, { "env2A", 0.0018f }, { "env2D", 0.358f },
            { "env2S", 0.2f }, { "env2R", 0.13f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.387f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.412f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.009f }
        }
    });

    // 185: Liquid Accent Bass
    presets.push_back({
        "Liquid Accent Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.21f }, { "osc_punch", 0.584f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.511f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 5.118f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.455f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 561.0f },
            { "filter1Res", 0.751f }, { "filter1EnvAmt", 0.712f }, { "filter1Drive", 0.631f }, { "characterMode", 0.0f },
            { "analogBoost", 0.384f }, { "eqLowGain", 3.29f }, { "env1A", 0.0042f }, { "env1D", 0.391f },
            { "env1S", 0.2f }, { "env1R", 0.1f }, { "env2A", 0.0059f }, { "env2D", 0.132f },
            { "env2S", 0.14f }, { "env2R", 0.084f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.513f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.424f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.027f },
            { "delayMix", 0.144f }, { "reverbMix", 0.134f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.467f }
        }
    });

    // 186: Cyber Tectonic
    presets.push_back({
        "Cyber Tectonic", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.615f }, { "osc_punch", 0.416f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 2.0f },
            { "unisonDetune", 0.255f }, { "unisonSpread", 0.729f }, { "osc2Mix", 0.653f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 23.613f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.742f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.272f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 748.7f },
            { "filter1Res", 0.607f }, { "filter1EnvAmt", 0.174f }, { "filter1Drive", 0.575f }, { "characterMode", 2.0f },
            { "analogBoost", 0.581f }, { "eqLowGain", 4.34f }, { "env1A", 0.0041f }, { "env1D", 0.349f },
            { "env1S", 0.47f }, { "env1R", 0.174f }, { "env2A", 0.0037f }, { "env2D", 0.304f },
            { "env2S", 0.15f }, { "env2R", 0.097f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.321f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.619f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.366f },
            { "delayMix", 0.049f }, { "reverbMix", 0.099f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.491f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 1438.4f }, { "filter2Res", 0.701f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 1.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 13.0f },
            { "mod3Amt", 0.533f }
        }
    });

    // 187: Modern Slap Low
    presets.push_back({
        "Modern Slap Low", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.218f }, { "osc_punch", 0.547f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.804f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 4.025f }, { "osc3Mix", 0.353f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.334f }, { "subMix", 0.709f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 9.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 507.7f },
            { "filter1Res", 0.334f }, { "filter1EnvAmt", 0.582f }, { "filter1Drive", 0.46f }, { "characterMode", 3.0f },
            { "analogBoost", 0.398f }, { "eqLowGain", 4.463f }, { "env1A", 0.005f }, { "env1D", 0.203f },
            { "env1S", 0.04f }, { "env1R", 0.131f }, { "env2A", 0.0062f }, { "env2D", 0.325f },
            { "env2S", 0.12f }, { "env2R", 0.099f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.511f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.59f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.141f },
            { "delayMix", 0.036f }, { "reverbMix", 0.15f }, { "distortionType", 1.0f }, { "distortionIntensity", 0.222f }
        }
    });

    // 188: Retro Drive Low
    presets.push_back({
        "Retro Drive Low", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.38f }, { "osc_punch", 0.636f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.394f }, { "unisonSpread", 0.546f }, { "osc2Mix", 0.711f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 3.604f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.586f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.231f }, { "filter1Model", 4.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 509.7f },
            { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.733f }, { "filter1Drive", 0.431f }, { "characterMode", 2.0f },
            { "analogBoost", 0.418f }, { "eqLowGain", 1.936f }, { "env1A", 0.0023f }, { "env1D", 0.187f },
            { "env1S", 0.24f }, { "env1R", 0.089f }, { "env2A", 0.0022f }, { "env2D", 0.12f },
            { "env2S", 0.04f }, { "env2R", 0.104f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.521f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.382f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.199f },
            { "delayMix", 0.103f }, { "reverbMix", 0.155f }
        }
    });

    // 189: Wobble Grit Sub
    presets.push_back({
        "Wobble Grit Sub", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.314f }, { "osc_punch", 0.38f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.22f }, { "unisonSpread", 0.425f }, { "osc2Mix", 0.818f }, { "osc2Semi", -12.0f },
            { "osc2Fine", -5.644f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.841f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 790.4f },
            { "filter1Res", 0.612f }, { "filter1EnvAmt", 0.483f }, { "filter1Drive", 0.585f }, { "characterMode", 1.0f },
            { "analogBoost", 0.681f }, { "eqLowGain", 3.846f }, { "env1A", 0.0015f }, { "env1D", 0.437f },
            { "env1S", 0.47f }, { "env1R", 0.124f }, { "env2A", 0.0049f }, { "env2D", 0.157f },
            { "env2S", 0.18f }, { "env2R", 0.11f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.566f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.402f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.239f },
            { "delayMix", 0.008f }, { "reverbMix", 0.09f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.711f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 1084.3f }, { "filter2Res", 0.58f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 2.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.718f }
        }
    });

    // 190: Solid Moog Pulse
    presets.push_back({
        "Solid Moog Pulse", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.58f }, { "osc_punch", 0.578f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.454f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 5.339f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.569f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 13.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 232.2f },
            { "filter1Res", 0.383f }, { "filter1EnvAmt", 0.702f }, { "filter1Drive", 0.455f }, { "characterMode", 1.0f },
            { "analogBoost", 0.63f }, { "eqLowGain", 1.935f }, { "env1A", 0.0023f }, { "env1D", 0.271f },
            { "env1S", 0.28f }, { "env1R", 0.131f }, { "env2A", 0.001f }, { "env2D", 0.196f },
            { "env2S", 0.1f }, { "env2R", 0.083f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.519f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.61f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.028f }
        }
    });

    // 191: Mutant Squelcher
    presets.push_back({
        "Mutant Squelcher", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.473f }, { "osc_punch", 0.386f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.651f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -0.892f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.253f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.174f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 469.3f },
            { "filter1Res", 0.693f }, { "filter1EnvAmt", 0.716f }, { "filter1Drive", 0.778f }, { "characterMode", 0.0f },
            { "analogBoost", 0.301f }, { "eqLowGain", 3.065f }, { "env1A", 0.0012f }, { "env1D", 0.45f },
            { "env1S", 0.09f }, { "env1R", 0.083f }, { "env2A", 0.0056f }, { "env2D", 0.225f },
            { "env2S", 0.01f }, { "env2R", 0.122f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.365f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.574f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.03f },
            { "delayMix", 0.016f }, { "reverbMix", 0.052f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.315f }
        }
    });

    // 192: Warped Roller
    presets.push_back({
        "Warped Roller", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.612f }, { "osc_punch", 0.7f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 2.0f },
            { "unisonDetune", 0.357f }, { "unisonSpread", 0.467f }, { "osc2Mix", 0.796f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 19.406f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.621f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.209f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 860.9f },
            { "filter1Res", 0.614f }, { "filter1EnvAmt", 0.362f }, { "filter1Drive", 0.639f }, { "characterMode", 2.0f },
            { "analogBoost", 0.544f }, { "eqLowGain", 2.408f }, { "env1A", 0.0028f }, { "env1D", 0.266f },
            { "env1S", 0.39f }, { "env1R", 0.134f }, { "env2A", 0.0073f }, { "env2D", 0.258f },
            { "env2S", 0.12f }, { "env2R", 0.129f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.499f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.412f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.254f },
            { "delayMix", 0.103f }, { "reverbMix", 0.062f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.544f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 993.1f }, { "filter2Res", 0.689f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 2.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 13.0f },
            { "mod3Amt", 0.628f }
        }
    });

    // 193: Solid FM Bass
    presets.push_back({
        "Solid FM Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.476f }, { "osc_punch", 0.717f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.619f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -7.329f }, { "osc3Mix", 0.426f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.296f }, { "subMix", 0.658f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 9.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 1176.1f },
            { "filter1Res", 0.431f }, { "filter1EnvAmt", 0.73f }, { "filter1Drive", 0.25f }, { "characterMode", 3.0f },
            { "analogBoost", 0.398f }, { "eqLowGain", 4.026f }, { "env1A", 0.0014f }, { "env1D", 0.278f },
            { "env1S", 0.09f }, { "env1R", 0.169f }, { "env2A", 0.001f }, { "env2D", 0.24f },
            { "env2S", 0.13f }, { "env2R", 0.11f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.464f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.398f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.161f },
            { "delayMix", 0.048f }, { "reverbMix", 0.113f }, { "distortionType", 1.0f }, { "distortionIntensity", 0.221f }
        }
    });

    // 194: Midnight JP Bass I
    presets.push_back({
        "Midnight JP Bass I", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.548f }, { "osc_punch", 0.368f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.275f }, { "unisonSpread", 0.69f }, { "osc2Mix", 0.772f }, { "osc2Semi", -12.0f },
            { "osc2Fine", -8.585f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.564f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 0.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 527.3f },
            { "filter1Res", 0.516f }, { "filter1EnvAmt", 0.637f }, { "filter1Drive", 0.26f }, { "characterMode", 2.0f },
            { "analogBoost", 0.401f }, { "eqLowGain", 2.297f }, { "env1A", 0.0019f }, { "env1D", 0.324f },
            { "env1S", 0.51f }, { "env1R", 0.118f }, { "env2A", 0.0018f }, { "env2D", 0.157f },
            { "env2S", 0.08f }, { "env2R", 0.1f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.546f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.568f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.165f },
            { "delayMix", 0.022f }, { "reverbMix", 0.073f }
        }
    });

    // 195: Vokal Growler
    presets.push_back({
        "Vokal Growler", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.513f }, { "osc_punch", 0.458f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.189f }, { "unisonSpread", 0.653f }, { "osc2Mix", 0.635f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 6.752f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.697f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 833.3f },
            { "filter1Res", 0.653f }, { "filter1EnvAmt", 0.393f }, { "filter1Drive", 0.562f }, { "characterMode", 1.0f },
            { "analogBoost", 0.525f }, { "eqLowGain", 4.407f }, { "env1A", 0.0007f }, { "env1D", 0.317f },
            { "env1S", 0.31f }, { "env1R", 0.134f }, { "env2A", 0.003f }, { "env2D", 0.143f },
            { "env2S", 0.13f }, { "env2R", 0.116f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.345f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.408f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.171f },
            { "delayMix", 0.057f }, { "reverbMix", 0.141f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.577f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 1184.8f }, { "filter2Res", 0.689f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 4.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.705f }
        }
    });

    // 196: Creamy Wood Bass
    presets.push_back({
        "Creamy Wood Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.642f }, { "osc_punch", 0.473f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.599f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 1.951f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.703f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.262f }, { "filter1Model", 14.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 232.2f },
            { "filter1Res", 0.206f }, { "filter1EnvAmt", 0.564f }, { "filter1Drive", 0.382f }, { "characterMode", 1.0f },
            { "analogBoost", 0.523f }, { "eqLowGain", 2.319f }, { "env1A", 0.0042f }, { "env1D", 0.297f },
            { "env1S", 0.23f }, { "env1R", 0.174f }, { "env2A", 0.002f }, { "env2D", 0.177f },
            { "env2S", 0.19f }, { "env2R", 0.132f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.541f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.463f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.056f }
        }
    });

    // 197: Rave Reso Bite
    presets.push_back({
        "Rave Reso Bite", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.566f }, { "osc_punch", 0.403f }, { "osc_phase_init", 0.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.654f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 4.012f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.463f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.303f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 517.2f },
            { "filter1Res", 0.758f }, { "filter1EnvAmt", 0.849f }, { "filter1Drive", 0.754f }, { "characterMode", 0.0f },
            { "analogBoost", 0.387f }, { "eqLowGain", 3.62f }, { "env1A", 0.0021f }, { "env1D", 0.307f },
            { "env1S", 0.33f }, { "env1R", 0.112f }, { "env2A", 0.0078f }, { "env2D", 0.263f },
            { "env2S", 0.05f }, { "env2R", 0.139f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.555f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.578f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.049f },
            { "delayMix", 0.141f }, { "reverbMix", 0.136f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.424f }
        }
    });

    // 198: Dark Grid Bass
    presets.push_back({
        "Dark Grid Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.092f }, { "osc_punch", 0.487f }, { "osc_phase_init", 0.0f }, { "unisonVoices", 2.0f },
            { "unisonDetune", 0.402f }, { "unisonSpread", 0.595f }, { "osc2Mix", 0.491f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 18.101f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.764f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.084f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 638.8f },
            { "filter1Res", 0.524f }, { "filter1EnvAmt", 0.415f }, { "filter1Drive", 0.721f }, { "characterMode", 2.0f },
            { "analogBoost", 0.513f }, { "eqLowGain", 4.198f }, { "env1A", 0.0031f }, { "env1D", 0.315f },
            { "env1S", 0.32f }, { "env1R", 0.138f }, { "env2A", 0.0022f }, { "env2D", 0.206f },
            { "env2S", 0.22f }, { "env2R", 0.112f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.352f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.494f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.215f },
            { "delayMix", 0.088f }, { "reverbMix", 0.095f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.628f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 819.8f }, { "filter2Res", 0.574f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 2.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 13.0f },
            { "mod3Amt", 0.457f }
        }
    });

    // 199: Crisp Knocker
    presets.push_back({
        "Crisp Knocker", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.364f }, { "osc_punch", 0.534f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.586f }, { "osc2Semi", -12.0f },
            { "osc2Fine", -8.704f }, { "osc3Mix", 0.282f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.248f }, { "subMix", 0.582f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.315f }, { "filter1Model", 7.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 592.5f },
            { "filter1Res", 0.422f }, { "filter1EnvAmt", 0.678f }, { "filter1Drive", 0.331f }, { "characterMode", 3.0f },
            { "analogBoost", 0.359f }, { "eqLowGain", 2.863f }, { "env1A", 0.0057f }, { "env1D", 0.174f },
            { "env1S", 0.09f }, { "env1R", 0.147f }, { "env2A", 0.0015f }, { "env2D", 0.252f },
            { "env2S", 0.11f }, { "env2R", 0.146f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.43f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.507f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.188f },
            { "delayMix", 0.088f }, { "reverbMix", 0.064f }, { "distortionType", 1.0f }, { "distortionIntensity", 0.194f }
        }
    });

    // 200: Poly Night Bass
    presets.push_back({
        "Poly Night Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.35f }, { "osc_punch", 0.498f }, { "osc_phase_init", 0.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.315f }, { "unisonSpread", 0.353f }, { "osc2Mix", 0.788f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 3.38f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.539f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 3.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 532.4f },
            { "filter1Res", 0.457f }, { "filter1EnvAmt", 0.61f }, { "filter1Drive", 0.381f }, { "characterMode", 2.0f },
            { "analogBoost", 0.536f }, { "eqLowGain", 1.633f }, { "env1A", 0.0056f }, { "env1D", 0.243f },
            { "env1S", 0.57f }, { "env1R", 0.127f }, { "env2A", 0.0056f }, { "env2D", 0.302f },
            { "env2S", 0.01f }, { "env2R", 0.101f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.537f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.489f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.134f },
            { "delayMix", 0.086f }, { "reverbMix", 0.094f }
        }
    });

    // 201: Dub Howl Low
    presets.push_back({
        "Dub Howl Low", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.21f }, { "osc_punch", 0.73f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.195f }, { "unisonSpread", 0.689f }, { "osc2Mix", 0.739f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 6.918f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.618f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.171f }, { "filter1Model", 9.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 675.1f },
            { "filter1Res", 0.5f }, { "filter1EnvAmt", 0.426f }, { "filter1Drive", 0.646f }, { "characterMode", 1.0f },
            { "analogBoost", 0.579f }, { "eqLowGain", 3.559f }, { "env1A", 0.0042f }, { "env1D", 0.32f },
            { "env1S", 0.45f }, { "env1R", 0.178f }, { "env2A", 0.002f }, { "env2D", 0.181f },
            { "env2S", 0.0f }, { "env2R", 0.073f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.367f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.412f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.15f },
            { "delayMix", 0.017f }, { "reverbMix", 0.157f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.675f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 1127.7f }, { "filter2Res", 0.701f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 2.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.696f }
        }
    });

    // 202: Core Cream Bass
    presets.push_back({
        "Core Cream Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.594f }, { "osc_punch", 0.307f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.52f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 8.312f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.742f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 13.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 228.6f },
            { "filter1Res", 0.331f }, { "filter1EnvAmt", 0.607f }, { "filter1Drive", 0.563f }, { "characterMode", 1.0f },
            { "analogBoost", 0.514f }, { "eqLowGain", 3.542f }, { "env1A", 0.0026f }, { "env1D", 0.172f },
            { "env1S", 0.22f }, { "env1R", 0.06f }, { "env2A", 0.0073f }, { "env2D", 0.129f },
            { "env2S", 0.11f }, { "env2R", 0.061f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.538f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.421f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.003f }
        }
    });

    // 203: TB 303 Bass
    presets.push_back({
        "TB 303 Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.213f }, { "osc_punch", 0.75f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.671f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 2.741f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.492f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 347.8f },
            { "filter1Res", 0.748f }, { "filter1EnvAmt", 0.748f }, { "filter1Drive", 0.651f }, { "characterMode", 0.0f },
            { "analogBoost", 0.203f }, { "eqLowGain", 3.538f }, { "env1A", 0.0059f }, { "env1D", 0.223f },
            { "env1S", 0.38f }, { "env1R", 0.12f }, { "env2A", 0.0042f }, { "env2D", 0.213f },
            { "env2S", 0.21f }, { "env2R", 0.099f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.533f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.444f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.027f },
            { "delayMix", 0.074f }, { "reverbMix", 0.047f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.455f }
        }
    });

    // 204: Hyper Rumble
    presets.push_back({
        "Hyper Rumble", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.469f }, { "osc_punch", 0.653f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 2.0f },
            { "unisonDetune", 0.226f }, { "unisonSpread", 0.557f }, { "osc2Mix", 0.643f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 23.953f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.567f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.258f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 637.9f },
            { "filter1Res", 0.522f }, { "filter1EnvAmt", 0.222f }, { "filter1Drive", 0.651f }, { "characterMode", 2.0f },
            { "analogBoost", 0.483f }, { "eqLowGain", 4.33f }, { "env1A", 0.0024f }, { "env1D", 0.39f },
            { "env1S", 0.47f }, { "env1R", 0.115f }, { "env2A", 0.0011f }, { "env2D", 0.149f },
            { "env2S", 0.16f }, { "env2R", 0.102f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.478f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.584f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.336f },
            { "delayMix", 0.102f }, { "reverbMix", 0.086f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.497f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 941.8f }, { "filter2Res", 0.753f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 4.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 13.0f },
            { "mod3Amt", 0.567f }
        }
    });

    // 205: Modern Rubber Low
    presets.push_back({
        "Modern Rubber Low", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.452f }, { "osc_punch", 0.385f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.524f }, { "osc2Semi", -12.0f },
            { "osc2Fine", -7.91f }, { "osc3Mix", 0.389f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.193f }, { "subMix", 0.62f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.271f }, { "filter1Model", 9.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 532.3f },
            { "filter1Res", 0.224f }, { "filter1EnvAmt", 0.647f }, { "filter1Drive", 0.494f }, { "characterMode", 3.0f },
            { "analogBoost", 0.329f }, { "eqLowGain", 2.913f }, { "env1A", 0.0037f }, { "env1D", 0.283f },
            { "env1S", 0.07f }, { "env1R", 0.085f }, { "env2A", 0.006f }, { "env2D", 0.194f },
            { "env2S", 0.14f }, { "env2R", 0.081f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.365f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.607f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.219f },
            { "delayMix", 0.073f }, { "reverbMix", 0.127f }, { "distortionType", 1.0f }, { "distortionIntensity", 0.19f }
        }
    });

    // 206: Miami Octave Bass
    presets.push_back({
        "Miami Octave Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.484f }, { "osc_punch", 0.571f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.183f }, { "unisonSpread", 0.626f }, { "osc2Mix", 0.638f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 8.577f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.567f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.251f }, { "filter1Model", 0.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 512.6f },
            { "filter1Res", 0.537f }, { "filter1EnvAmt", 0.563f }, { "filter1Drive", 0.443f }, { "characterMode", 2.0f },
            { "analogBoost", 0.423f }, { "eqLowGain", 4.497f }, { "env1A", 0.0007f }, { "env1D", 0.391f },
            { "env1S", 0.63f }, { "env1R", 0.066f }, { "env2A", 0.0073f }, { "env2D", 0.284f },
            { "env2S", 0.05f }, { "env2R", 0.114f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.512f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.422f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.16f },
            { "delayMix", 0.125f }, { "reverbMix", 0.064f }
        }
    });

    // 207: Dub Yoi Bass I
    presets.push_back({
        "Dub Yoi Bass I", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.584f }, { "osc_punch", 0.284f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.193f }, { "unisonSpread", 0.721f }, { "osc2Mix", 0.781f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 4.404f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.807f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.111f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 487.0f },
            { "filter1Res", 0.517f }, { "filter1EnvAmt", 0.332f }, { "filter1Drive", 0.841f }, { "characterMode", 1.0f },
            { "analogBoost", 0.654f }, { "eqLowGain", 2.572f }, { "env1A", 0.0051f }, { "env1D", 0.403f },
            { "env1S", 0.32f }, { "env1R", 0.131f }, { "env2A", 0.005f }, { "env2D", 0.317f },
            { "env2S", 0.14f }, { "env2R", 0.108f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.444f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.547f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.145f },
            { "delayMix", 0.024f }, { "reverbMix", 0.127f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.615f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 1230.0f }, { "filter2Res", 0.589f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 5.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.626f }
        }
    });

    // 208: Warm Bottom End
    presets.push_back({
        "Warm Bottom End", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.354f }, { "osc_punch", 0.513f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.836f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -2.127f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.565f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.243f }, { "filter1Model", 13.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 410.4f },
            { "filter1Res", 0.418f }, { "filter1EnvAmt", 0.453f }, { "filter1Drive", 0.561f }, { "characterMode", 1.0f },
            { "analogBoost", 0.455f }, { "eqLowGain", 4.429f }, { "env1A", 0.0019f }, { "env1D", 0.182f },
            { "env1S", 0.28f }, { "env1R", 0.129f }, { "env2A", 0.0041f }, { "env2D", 0.214f },
            { "env2S", 0.07f }, { "env2R", 0.137f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.378f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.581f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.01f }
        }
    });

    // 209: Resonant Squelcher
    presets.push_back({
        "Resonant Squelcher", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.466f }, { "osc_punch", 0.653f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.487f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -1.572f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.258f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 745.0f },
            { "filter1Res", 0.794f }, { "filter1EnvAmt", 0.626f }, { "filter1Drive", 0.669f }, { "characterMode", 0.0f },
            { "analogBoost", 0.288f }, { "eqLowGain", 3.74f }, { "env1A", 0.0021f }, { "env1D", 0.358f },
            { "env1S", 0.33f }, { "env1R", 0.172f }, { "env2A", 0.0074f }, { "env2D", 0.202f },
            { "env2S", 0.06f }, { "env2R", 0.159f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.411f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.485f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.01f },
            { "delayMix", 0.154f }, { "reverbMix", 0.081f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.441f }
        }
    });

    // 210: Vortex Shatter Low
    presets.push_back({
        "Vortex Shatter Low", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.135f }, { "osc_punch", 0.654f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 2.0f },
            { "unisonDetune", 0.272f }, { "unisonSpread", 0.719f }, { "osc2Mix", 0.807f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 17.198f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.616f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.083f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 770.5f },
            { "filter1Res", 0.512f }, { "filter1EnvAmt", 0.386f }, { "filter1Drive", 0.567f }, { "characterMode", 2.0f },
            { "analogBoost", 0.469f }, { "eqLowGain", 2.734f }, { "env1A", 0.004f }, { "env1D", 0.442f },
            { "env1S", 0.13f }, { "env1R", 0.07f }, { "env2A", 0.0031f }, { "env2D", 0.165f },
            { "env2S", 0.21f }, { "env2R", 0.065f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.395f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.507f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.333f },
            { "delayMix", 0.032f }, { "reverbMix", 0.092f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.429f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 1149.1f }, { "filter2Res", 0.693f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 1.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 13.0f },
            { "mod3Amt", 0.457f }
        }
    });

    // 211: Crisp Click Sub
    presets.push_back({
        "Crisp Click Sub", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.633f }, { "osc_punch", 0.306f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.786f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 0.754f }, { "osc3Mix", 0.303f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.248f }, { "subMix", 0.617f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.257f }, { "filter1Model", 7.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 575.6f },
            { "filter1Res", 0.405f }, { "filter1EnvAmt", 0.599f }, { "filter1Drive", 0.462f }, { "characterMode", 3.0f },
            { "analogBoost", 0.337f }, { "eqLowGain", 4.068f }, { "env1A", 0.0008f }, { "env1D", 0.209f },
            { "env1S", 0.07f }, { "env1R", 0.088f }, { "env2A", 0.0014f }, { "env2D", 0.213f },
            { "env2S", 0.02f }, { "env2R", 0.133f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.534f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.406f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.212f },
            { "delayMix", 0.062f }, { "reverbMix", 0.137f }, { "distortionType", 1.0f }, { "distortionIntensity", 0.233f }
        }
    });

    // 212: Retro Saw Pulse I
    presets.push_back({
        "Retro Saw Pulse I", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.21f }, { "osc_punch", 0.641f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.4f }, { "unisonSpread", 0.578f }, { "osc2Mix", 0.455f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 7.809f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.627f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 4.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 454.0f },
            { "filter1Res", 0.455f }, { "filter1EnvAmt", 0.579f }, { "filter1Drive", 0.296f }, { "characterMode", 2.0f },
            { "analogBoost", 0.59f }, { "eqLowGain", 3.158f }, { "env1A", 0.0028f }, { "env1D", 0.233f },
            { "env1S", 0.26f }, { "env1R", 0.112f }, { "env2A", 0.0017f }, { "env2D", 0.122f },
            { "env2S", 0.06f }, { "env2R", 0.111f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.429f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.486f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.202f },
            { "delayMix", 0.153f }, { "reverbMix", 0.141f }
        }
    });

    // 213: Dub Talk Bass
    presets.push_back({
        "Dub Talk Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.614f }, { "osc_punch", 0.626f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.403f }, { "unisonSpread", 0.391f }, { "osc2Mix", 0.713f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 0.235f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.871f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 919.2f },
            { "filter1Res", 0.721f }, { "filter1EnvAmt", 0.551f }, { "filter1Drive", 0.78f }, { "characterMode", 1.0f },
            { "analogBoost", 0.563f }, { "eqLowGain", 2.118f }, { "env1A", 0.0032f }, { "env1D", 0.206f },
            { "env1S", 0.3f }, { "env1R", 0.088f }, { "env2A", 0.0032f }, { "env2D", 0.129f },
            { "env2S", 0.07f }, { "env2R", 0.133f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.373f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.47f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.223f },
            { "delayMix", 0.035f }, { "reverbMix", 0.133f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.566f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 1185.1f }, { "filter2Res", 0.686f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 5.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.62f }
        }
    });

    // 214: Pure Moog Pulse
    presets.push_back({
        "Pure Moog Pulse", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.595f }, { "osc_punch", 0.529f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.585f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -6.96f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.766f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 14.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 255.5f },
            { "filter1Res", 0.273f }, { "filter1EnvAmt", 0.55f }, { "filter1Drive", 0.333f }, { "characterMode", 1.0f },
            { "analogBoost", 0.607f }, { "eqLowGain", 2.982f }, { "env1A", 0.0018f }, { "env1D", 0.336f },
            { "env1S", 0.28f }, { "env1R", 0.107f }, { "env2A", 0.0015f }, { "env2D", 0.176f },
            { "env2S", 0.1f }, { "env2R", 0.088f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.51f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.582f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.04f }
        }
    });

    // 215: Acid Scream Low
    presets.push_back({
        "Acid Scream Low", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.646f }, { "osc_punch", 0.6f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.548f }, { "osc2Semi", -12.0f },
            { "osc2Fine", -8.743f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.445f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 659.5f },
            { "filter1Res", 0.84f }, { "filter1EnvAmt", 0.803f }, { "filter1Drive", 0.575f }, { "characterMode", 0.0f },
            { "analogBoost", 0.253f }, { "eqLowGain", 4.106f }, { "env1A", 0.0041f }, { "env1D", 0.253f },
            { "env1S", 0.21f }, { "env1R", 0.09f }, { "env2A", 0.0076f }, { "env2D", 0.258f },
            { "env2S", 0.08f }, { "env2R", 0.127f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.446f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.574f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.019f },
            { "delayMix", 0.199f }, { "reverbMix", 0.092f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.356f }
        }
    });

    // 216: Neuro Roller
    presets.push_back({
        "Neuro Roller", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.212f }, { "osc_punch", 0.383f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 2.0f },
            { "unisonDetune", 0.371f }, { "unisonSpread", 0.5f }, { "osc2Mix", 0.621f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 16.763f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.728f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.221f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 474.8f },
            { "filter1Res", 0.471f }, { "filter1EnvAmt", 0.342f }, { "filter1Drive", 0.701f }, { "characterMode", 2.0f },
            { "analogBoost", 0.468f }, { "eqLowGain", 2.301f }, { "env1A", 0.0047f }, { "env1D", 0.427f },
            { "env1S", 0.17f }, { "env1R", 0.066f }, { "env2A", 0.0036f }, { "env2D", 0.197f },
            { "env2S", 0.0f }, { "env2R", 0.151f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.529f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.56f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.185f },
            { "delayMix", 0.08f }, { "reverbMix", 0.061f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.436f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 1082.9f }, { "filter2Res", 0.687f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 2.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 13.0f },
            { "mod3Amt", 0.512f }
        }
    });

    // 217: Percussive Garage Bass
    presets.push_back({
        "Percussive Garage Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.333f }, { "osc_punch", 0.343f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.645f }, { "osc2Semi", -12.0f },
            { "osc2Fine", -2.666f }, { "osc3Mix", 0.276f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.384f }, { "subMix", 0.625f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.257f }, { "filter1Model", 7.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 641.5f },
            { "filter1Res", 0.202f }, { "filter1EnvAmt", 0.774f }, { "filter1Drive", 0.388f }, { "characterMode", 3.0f },
            { "analogBoost", 0.279f }, { "eqLowGain", 4.135f }, { "env1A", 0.0028f }, { "env1D", 0.276f },
            { "env1S", 0.2f }, { "env1R", 0.154f }, { "env2A", 0.0063f }, { "env2D", 0.31f },
            { "env2S", 0.12f }, { "env2R", 0.14f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.375f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.384f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.106f },
            { "delayMix", 0.032f }, { "reverbMix", 0.076f }, { "distortionType", 1.0f }, { "distortionIntensity", 0.27f }
        }
    });

    // 218: VCR Octave Bass
    presets.push_back({
        "VCR Octave Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.645f }, { "osc_punch", 0.707f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.418f }, { "unisonSpread", 0.49f }, { "osc2Mix", 0.558f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 6.348f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.561f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.183f }, { "filter1Model", 0.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 680.7f },
            { "filter1Res", 0.333f }, { "filter1EnvAmt", 0.577f }, { "filter1Drive", 0.363f }, { "characterMode", 2.0f },
            { "analogBoost", 0.487f }, { "eqLowGain", 2.192f }, { "env1A", 0.0055f }, { "env1D", 0.311f },
            { "env1S", 0.3f }, { "env1R", 0.149f }, { "env2A", 0.004f }, { "env2D", 0.173f },
            { "env2S", 0.01f }, { "env2R", 0.158f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.436f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.396f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.173f },
            { "delayMix", 0.016f }, { "reverbMix", 0.157f }
        }
    });

    // 219: Wobble Slam Bass
    presets.push_back({
        "Wobble Slam Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.64f }, { "osc_punch", 0.355f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.322f }, { "unisonSpread", 0.603f }, { "osc2Mix", 0.754f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 7.473f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.746f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 9.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 788.9f },
            { "filter1Res", 0.735f }, { "filter1EnvAmt", 0.397f }, { "filter1Drive", 0.602f }, { "characterMode", 1.0f },
            { "analogBoost", 0.482f }, { "eqLowGain", 1.663f }, { "env1A", 0.0041f }, { "env1D", 0.428f },
            { "env1S", 0.3f }, { "env1R", 0.107f }, { "env2A", 0.0029f }, { "env2D", 0.245f },
            { "env2S", 0.19f }, { "env2R", 0.106f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.324f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.595f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.128f },
            { "delayMix", 0.04f }, { "reverbMix", 0.068f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.707f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 703.8f }, { "filter2Res", 0.601f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 5.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.714f }
        }
    });

    // 220: Velvet Ladder Sub
    presets.push_back({
        "Velvet Ladder Sub", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.532f }, { "osc_punch", 0.365f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.479f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 7.177f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.645f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 13.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 351.4f },
            { "filter1Res", 0.223f }, { "filter1EnvAmt", 0.718f }, { "filter1Drive", 0.339f }, { "characterMode", 1.0f },
            { "analogBoost", 0.714f }, { "eqLowGain", 2.305f }, { "env1A", 0.0023f }, { "env1D", 0.478f },
            { "env1S", 0.62f }, { "env1R", 0.158f }, { "env2A", 0.002f }, { "env2D", 0.348f },
            { "env2S", 0.14f }, { "env2R", 0.094f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.533f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.466f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.06f }
        }
    });

    // 221: Rave Tweak Bass
    presets.push_back({
        "Rave Tweak Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.292f }, { "osc_punch", 0.634f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.849f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 5.575f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.34f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.159f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 468.7f },
            { "filter1Res", 0.758f }, { "filter1EnvAmt", 0.835f }, { "filter1Drive", 0.56f }, { "characterMode", 0.0f },
            { "analogBoost", 0.237f }, { "eqLowGain", 3.043f }, { "env1A", 0.0032f }, { "env1D", 0.264f },
            { "env1S", 0.28f }, { "env1R", 0.081f }, { "env2A", 0.0025f }, { "env2D", 0.253f },
            { "env2S", 0.02f }, { "env2R", 0.068f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.501f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.562f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.021f },
            { "delayMix", 0.194f }, { "reverbMix", 0.074f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.411f }
        }
    });

    // 222: Reese Crunch Sub
    presets.push_back({
        "Reese Crunch Sub", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.474f }, { "osc_punch", 0.509f }, { "osc_phase_init", 0.0f }, { "unisonVoices", 2.0f },
            { "unisonDetune", 0.417f }, { "unisonSpread", 0.561f }, { "osc2Mix", 0.591f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 13.236f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.742f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.264f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 782.8f },
            { "filter1Res", 0.496f }, { "filter1EnvAmt", 0.191f }, { "filter1Drive", 0.728f }, { "characterMode", 2.0f },
            { "analogBoost", 0.426f }, { "eqLowGain", 3.09f }, { "env1A", 0.0058f }, { "env1D", 0.307f },
            { "env1S", 0.19f }, { "env1R", 0.161f }, { "env2A", 0.0041f }, { "env2D", 0.159f },
            { "env2S", 0.14f }, { "env2R", 0.144f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.369f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.513f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.244f },
            { "delayMix", 0.081f }, { "reverbMix", 0.072f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.472f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 928.3f }, { "filter2Res", 0.761f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 1.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 13.0f },
            { "mod3Amt", 0.65f }
        }
    });

    // 223: Modern Spike Low
    presets.push_back({
        "Modern Spike Low", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.463f }, { "osc_punch", 0.69f }, { "osc_phase_init", 0.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.631f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 5.305f }, { "osc3Mix", 0.35f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.399f }, { "subMix", 0.507f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 9.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 517.3f },
            { "filter1Res", 0.384f }, { "filter1EnvAmt", 0.569f }, { "filter1Drive", 0.43f }, { "characterMode", 3.0f },
            { "analogBoost", 0.231f }, { "eqLowGain", 3.753f }, { "env1A", 0.0019f }, { "env1D", 0.239f },
            { "env1S", 0.19f }, { "env1R", 0.118f }, { "env2A", 0.0009f }, { "env2D", 0.122f },
            { "env2S", 0.15f }, { "env2R", 0.118f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.321f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.553f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.239f },
            { "delayMix", 0.145f }, { "reverbMix", 0.13f }, { "distortionType", 1.0f }, { "distortionIntensity", 0.235f }
        }
    });

    // 224: 80s Chase Bass
    presets.push_back({
        "80s Chase Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.499f }, { "osc_punch", 0.7f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.181f }, { "unisonSpread", 0.498f }, { "osc2Mix", 0.625f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 7.01f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.589f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.255f }, { "filter1Model", 0.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 378.6f },
            { "filter1Res", 0.359f }, { "filter1EnvAmt", 0.601f }, { "filter1Drive", 0.253f }, { "characterMode", 2.0f },
            { "analogBoost", 0.508f }, { "eqLowGain", 1.984f }, { "env1A", 0.0015f }, { "env1D", 0.305f },
            { "env1S", 0.36f }, { "env1R", 0.14f }, { "env2A", 0.0049f }, { "env2D", 0.259f },
            { "env2S", 0.03f }, { "env2R", 0.066f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.548f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.511f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.171f },
            { "delayMix", 0.026f }, { "reverbMix", 0.069f }
        }
    });

    // 225: Formant Growler
    presets.push_back({
        "Formant Growler", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.564f }, { "osc_punch", 0.418f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.377f }, { "unisonSpread", 0.737f }, { "osc2Mix", 0.46f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 1.016f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.778f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 761.4f },
            { "filter1Res", 0.593f }, { "filter1EnvAmt", 0.568f }, { "filter1Drive", 0.587f }, { "characterMode", 1.0f },
            { "analogBoost", 0.484f }, { "eqLowGain", 4.353f }, { "env1A", 0.0029f }, { "env1D", 0.468f },
            { "env1S", 0.44f }, { "env1R", 0.131f }, { "env2A", 0.0043f }, { "env2D", 0.147f },
            { "env2S", 0.1f }, { "env2R", 0.139f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.546f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.434f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.127f },
            { "delayMix", 0.087f }, { "reverbMix", 0.15f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.611f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 849.1f }, { "filter2Res", 0.658f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 5.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.694f }
        }
    });

    // 226: Heavy Mono Bass
    presets.push_back({
        "Heavy Mono Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.417f }, { "osc_punch", 0.532f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.542f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 7.122f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.799f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 14.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 179.7f },
            { "filter1Res", 0.377f }, { "filter1EnvAmt", 0.67f }, { "filter1Drive", 0.53f }, { "characterMode", 1.0f },
            { "analogBoost", 0.692f }, { "eqLowGain", 2.429f }, { "env1A", 0.0059f }, { "env1D", 0.333f },
            { "env1S", 0.09f }, { "env1R", 0.123f }, { "env2A", 0.0009f }, { "env2D", 0.251f },
            { "env2S", 0.12f }, { "env2R", 0.095f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.48f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.509f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.047f }
        }
    });

    // 227: Hydro Corrosion
    presets.push_back({
        "Hydro Corrosion", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.4f }, { "osc_punch", 0.722f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.786f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 7.812f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.381f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.189f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 578.4f },
            { "filter1Res", 0.71f }, { "filter1EnvAmt", 0.679f }, { "filter1Drive", 0.47f }, { "characterMode", 0.0f },
            { "analogBoost", 0.276f }, { "eqLowGain", 4.351f }, { "env1A", 0.0045f }, { "env1D", 0.244f },
            { "env1S", 0.42f }, { "env1R", 0.171f }, { "env2A", 0.0077f }, { "env2D", 0.317f },
            { "env2S", 0.13f }, { "env2R", 0.143f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.541f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.569f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.005f },
            { "delayMix", 0.215f }, { "reverbMix", 0.046f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.483f }
        }
    });

    // 228: Tearing Crunch Sub
    presets.push_back({
        "Tearing Crunch Sub", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.235f }, { "osc_punch", 0.564f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 2.0f },
            { "unisonDetune", 0.194f }, { "unisonSpread", 0.587f }, { "osc2Mix", 0.539f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 27.842f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.796f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.261f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 582.8f },
            { "filter1Res", 0.5f }, { "filter1EnvAmt", 0.307f }, { "filter1Drive", 0.613f }, { "characterMode", 2.0f },
            { "analogBoost", 0.384f }, { "eqLowGain", 4.263f }, { "env1A", 0.0029f }, { "env1D", 0.353f },
            { "env1S", 0.51f }, { "env1R", 0.072f }, { "env2A", 0.0042f }, { "env2D", 0.123f },
            { "env2S", 0.04f }, { "env2R", 0.112f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.437f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.461f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.281f },
            { "delayMix", 0.03f }, { "reverbMix", 0.138f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.426f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 1176.9f }, { "filter2Res", 0.734f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 2.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 13.0f },
            { "mod3Amt", 0.675f }
        }
    });

    // 229: Metallic Marimba Sub
    presets.push_back({
        "Metallic Marimba Sub", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.241f }, { "osc_punch", 0.741f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.846f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 3.751f }, { "osc3Mix", 0.323f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.227f }, { "subMix", 0.57f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 9.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 768.9f },
            { "filter1Res", 0.321f }, { "filter1EnvAmt", 0.671f }, { "filter1Drive", 0.417f }, { "characterMode", 3.0f },
            { "analogBoost", 0.224f }, { "eqLowGain", 1.959f }, { "env1A", 0.0014f }, { "env1D", 0.282f },
            { "env1S", 0.14f }, { "env1R", 0.151f }, { "env2A", 0.0053f }, { "env2D", 0.327f },
            { "env2S", 0.14f }, { "env2R", 0.076f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.569f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.384f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.189f },
            { "delayMix", 0.118f }, { "reverbMix", 0.057f }, { "distortionType", 1.0f }, { "distortionIntensity", 0.226f }
        }
    });

    // 230: Retro Octave Bass
    presets.push_back({
        "Retro Octave Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.457f }, { "osc_punch", 0.38f }, { "osc_phase_init", 0.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.337f }, { "unisonSpread", 0.497f }, { "osc2Mix", 0.79f }, { "osc2Semi", -12.0f },
            { "osc2Fine", -4.528f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.639f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 4.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 363.9f },
            { "filter1Res", 0.432f }, { "filter1EnvAmt", 0.684f }, { "filter1Drive", 0.424f }, { "characterMode", 2.0f },
            { "analogBoost", 0.389f }, { "eqLowGain", 2.228f }, { "env1A", 0.0059f }, { "env1D", 0.379f },
            { "env1S", 0.08f }, { "env1R", 0.163f }, { "env2A", 0.0013f }, { "env2D", 0.356f },
            { "env2S", 0.07f }, { "env2R", 0.143f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.532f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.439f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.236f },
            { "delayMix", 0.151f }, { "reverbMix", 0.18f }
        }
    });

    // 231: Riddim Growler
    presets.push_back({
        "Riddim Growler", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.536f }, { "osc_punch", 0.386f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.182f }, { "unisonSpread", 0.361f }, { "osc2Mix", 0.487f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 7.889f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.711f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 876.7f },
            { "filter1Res", 0.698f }, { "filter1EnvAmt", 0.463f }, { "filter1Drive", 0.558f }, { "characterMode", 1.0f },
            { "analogBoost", 0.553f }, { "eqLowGain", 1.71f }, { "env1A", 0.003f }, { "env1D", 0.227f },
            { "env1S", 0.18f }, { "env1R", 0.131f }, { "env2A", 0.0072f }, { "env2D", 0.132f },
            { "env2S", 0.2f }, { "env2R", 0.07f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.369f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.408f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.184f },
            { "delayMix", 0.058f }, { "reverbMix", 0.131f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.481f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 916.1f }, { "filter2Res", 0.691f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 2.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.655f }
        }
    });

    // 232: Deep Gravity Sub
    presets.push_back({
        "Deep Gravity Sub", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.081f }, { "osc_punch", 0.302f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.549f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -8.568f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.743f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 13.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 270.1f },
            { "filter1Res", 0.436f }, { "filter1EnvAmt", 0.55f }, { "filter1Drive", 0.292f }, { "characterMode", 1.0f },
            { "analogBoost", 0.552f }, { "eqLowGain", 4.208f }, { "env1A", 0.0022f }, { "env1D", 0.18f },
            { "env1S", 0.64f }, { "env1R", 0.075f }, { "env2A", 0.0032f }, { "env2D", 0.151f },
            { "env2S", 0.07f }, { "env2R", 0.12f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.475f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.56f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.021f }
        }
    });

    // 233: 303 Overdrive 303
    presets.push_back({
        "303 Overdrive 303", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.381f }, { "osc_punch", 0.469f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.529f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 3.501f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.315f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 370.1f },
            { "filter1Res", 0.863f }, { "filter1EnvAmt", 0.651f }, { "filter1Drive", 0.575f }, { "characterMode", 0.0f },
            { "analogBoost", 0.32f }, { "eqLowGain", 2.287f }, { "env1A", 0.004f }, { "env1D", 0.379f },
            { "env1S", 0.6f }, { "env1R", 0.116f }, { "env2A", 0.0045f }, { "env2D", 0.162f },
            { "env2S", 0.06f }, { "env2R", 0.079f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.554f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.588f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.023f },
            { "delayMix", 0.031f }, { "reverbMix", 0.098f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.451f }
        }
    });

    // 234: Gritty Notch Ripper
    presets.push_back({
        "Gritty Notch Ripper", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.332f }, { "osc_punch", 0.495f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 2.0f },
            { "unisonDetune", 0.392f }, { "unisonSpread", 0.621f }, { "osc2Mix", 0.722f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 14.698f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.599f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.085f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 893.7f },
            { "filter1Res", 0.461f }, { "filter1EnvAmt", 0.25f }, { "filter1Drive", 0.632f }, { "characterMode", 2.0f },
            { "analogBoost", 0.386f }, { "eqLowGain", 2.091f }, { "env1A", 0.0045f }, { "env1D", 0.455f },
            { "env1S", 0.1f }, { "env1R", 0.143f }, { "env2A", 0.0055f }, { "env2D", 0.122f },
            { "env2S", 0.09f }, { "env2R", 0.155f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.548f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.41f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.197f },
            { "delayMix", 0.109f }, { "reverbMix", 0.128f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.512f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 1489.9f }, { "filter2Res", 0.704f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 1.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 13.0f },
            { "mod3Amt", 0.604f }
        }
    });

    // 235: Modern Rubber Low I
    presets.push_back({
        "Modern Rubber Low I", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.281f }, { "osc_punch", 0.67f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.796f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 8.793f }, { "osc3Mix", 0.449f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.193f }, { "subMix", 0.698f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.115f }, { "filter1Model", 7.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 1085.5f },
            { "filter1Res", 0.366f }, { "filter1EnvAmt", 0.568f }, { "filter1Drive", 0.4f }, { "characterMode", 3.0f },
            { "analogBoost", 0.242f }, { "eqLowGain", 3.908f }, { "env1A", 0.0008f }, { "env1D", 0.455f },
            { "env1S", 0.15f }, { "env1R", 0.092f }, { "env2A", 0.0035f }, { "env2D", 0.245f },
            { "env2S", 0.17f }, { "env2R", 0.093f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.44f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.574f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.147f },
            { "delayMix", 0.008f }, { "reverbMix", 0.102f }, { "distortionType", 1.0f }, { "distortionIntensity", 0.254f }
        }
    });

    // 236: Jupiter Night Bass
    presets.push_back({
        "Jupiter Night Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.238f }, { "osc_punch", 0.37f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.282f }, { "unisonSpread", 0.415f }, { "osc2Mix", 0.631f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 2.134f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.576f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.198f }, { "filter1Model", 4.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 573.7f },
            { "filter1Res", 0.464f }, { "filter1EnvAmt", 0.537f }, { "filter1Drive", 0.264f }, { "characterMode", 2.0f },
            { "analogBoost", 0.585f }, { "eqLowGain", 2.694f }, { "env1A", 0.0015f }, { "env1D", 0.214f },
            { "env1S", 0.42f }, { "env1R", 0.103f }, { "env2A", 0.0019f }, { "env2D", 0.277f },
            { "env2S", 0.07f }, { "env2R", 0.134f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.382f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.189f },
            { "delayMix", 0.119f }, { "reverbMix", 0.094f }
        }
    });

    // 237: Sub-Zero Quake
    presets.push_back({
        "Sub-Zero Quake", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.417f }, { "osc_punch", 0.607f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.306f }, { "unisonSpread", 0.474f }, { "osc2Mix", 0.54f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 6.221f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.841f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.092f }, { "filter1Model", 9.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 501.3f },
            { "filter1Res", 0.56f }, { "filter1EnvAmt", 0.368f }, { "filter1Drive", 0.797f }, { "characterMode", 1.0f },
            { "analogBoost", 0.709f }, { "eqLowGain", 3.785f }, { "env1A", 0.0044f }, { "env1D", 0.315f },
            { "env1S", 0.51f }, { "env1R", 0.075f }, { "env2A", 0.0006f }, { "env2D", 0.332f },
            { "env2S", 0.04f }, { "env2R", 0.098f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.404f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.519f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.151f },
            { "delayMix", 0.091f }, { "reverbMix", 0.062f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.711f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 706.2f }, { "filter2Res", 0.646f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 5.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.613f }
        }
    });

    // 238: Deep Sub Woofer
    presets.push_back({
        "Deep Sub Woofer", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.422f }, { "osc_punch", 0.347f }, { "osc_phase_init", 0.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.602f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -4.24f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.775f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.116f }, { "filter1Model", 14.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 338.3f },
            { "filter1Res", 0.266f }, { "filter1EnvAmt", 0.477f }, { "filter1Drive", 0.282f }, { "characterMode", 1.0f },
            { "analogBoost", 0.734f }, { "eqLowGain", 1.653f }, { "env1A", 0.004f }, { "env1D", 0.314f },
            { "env1S", 0.31f }, { "env1R", 0.103f }, { "env2A", 0.0043f }, { "env2D", 0.281f },
            { "env2S", 0.22f }, { "env2R", 0.102f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.409f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.393f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.002f }
        }
    });

    // 239: Spiky Reso Bite
    presets.push_back({
        "Spiky Reso Bite", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.505f }, { "osc_punch", 0.637f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.516f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 7.31f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.359f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.3f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 333.0f },
            { "filter1Res", 0.696f }, { "filter1EnvAmt", 0.813f }, { "filter1Drive", 0.704f }, { "characterMode", 0.0f },
            { "analogBoost", 0.372f }, { "eqLowGain", 4.399f }, { "env1A", 0.0027f }, { "env1D", 0.35f },
            { "env1S", 0.37f }, { "env1R", 0.168f }, { "env2A", 0.004f }, { "env2D", 0.355f },
            { "env2S", 0.06f }, { "env2R", 0.139f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.338f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.546f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.004f },
            { "delayMix", 0.184f }, { "reverbMix", 0.049f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.445f }
        }
    });

    // 240: Warped Viper Bass
    presets.push_back({
        "Warped Viper Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.403f }, { "osc_punch", 0.399f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 2.0f },
            { "unisonDetune", 0.363f }, { "unisonSpread", 0.468f }, { "osc2Mix", 0.666f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 18.066f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.663f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.174f }, { "filter1Model", 15.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 462.4f },
            { "filter1Res", 0.492f }, { "filter1EnvAmt", 0.228f }, { "filter1Drive", 0.718f }, { "characterMode", 2.0f },
            { "analogBoost", 0.523f }, { "eqLowGain", 1.749f }, { "env1A", 0.0056f }, { "env1D", 0.439f },
            { "env1S", 0.16f }, { "env1R", 0.148f }, { "env2A", 0.0066f }, { "env2D", 0.219f },
            { "env2S", 0.17f }, { "env2R", 0.108f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.572f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.256f },
            { "delayMix", 0.113f }, { "reverbMix", 0.159f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.591f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 1237.5f }, { "filter2Res", 0.741f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 1.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 13.0f },
            { "mod3Amt", 0.587f }
        }
    });

    // 241: Woody Pluck Bass
    presets.push_back({
        "Woody Pluck Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.568f }, { "osc_punch", 0.721f }, { "osc_phase_init", 0.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.719f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 6.854f }, { "osc3Mix", 0.34f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.395f }, { "subMix", 0.622f }, { "subShape", 1.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 9.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 681.1f },
            { "filter1Res", 0.334f }, { "filter1EnvAmt", 0.592f }, { "filter1Drive", 0.27f }, { "characterMode", 3.0f },
            { "analogBoost", 0.438f }, { "eqLowGain", 4.066f }, { "env1A", 0.0028f }, { "env1D", 0.167f },
            { "env1S", 0.04f }, { "env1R", 0.064f }, { "env2A", 0.0073f }, { "env2D", 0.16f },
            { "env2S", 0.08f }, { "env2R", 0.108f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.448f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.582f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.089f },
            { "delayMix", 0.06f }, { "reverbMix", 0.063f }, { "distortionType", 1.0f }, { "distortionIntensity", 0.261f }
        }
    });

    // 242: Laser Roller Bass
    presets.push_back({
        "Laser Roller Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.523f }, { "osc_punch", 0.514f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.34f }, { "unisonSpread", 0.363f }, { "osc2Mix", 0.655f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 7.939f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.618f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.121f }, { "filter1Model", 3.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 712.3f },
            { "filter1Res", 0.476f }, { "filter1EnvAmt", 0.612f }, { "filter1Drive", 0.289f }, { "characterMode", 2.0f },
            { "analogBoost", 0.572f }, { "eqLowGain", 3.85f }, { "env1A", 0.003f }, { "env1D", 0.429f },
            { "env1S", 0.11f }, { "env1R", 0.06f }, { "env2A", 0.0029f }, { "env2D", 0.271f },
            { "env2S", 0.15f }, { "env2R", 0.105f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.491f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.393f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.28f },
            { "delayMix", 0.12f }, { "reverbMix", 0.162f }
        }
    });

    // 243: Riddim Growler I
    presets.push_back({
        "Riddim Growler I", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.461f }, { "osc_punch", 0.315f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 1.0f },
            { "unisonDetune", 0.259f }, { "unisonSpread", 0.729f }, { "osc2Mix", 0.842f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 6.05f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.713f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 6.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 862.2f },
            { "filter1Res", 0.652f }, { "filter1EnvAmt", 0.408f }, { "filter1Drive", 0.838f }, { "characterMode", 1.0f },
            { "analogBoost", 0.582f }, { "eqLowGain", 3.479f }, { "env1A", 0.0006f }, { "env1D", 0.313f },
            { "env1S", 0.28f }, { "env1R", 0.084f }, { "env2A", 0.0059f }, { "env2D", 0.304f },
            { "env2S", 0.1f }, { "env2R", 0.085f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.469f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.492f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.165f },
            { "delayMix", 0.007f }, { "reverbMix", 0.157f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.483f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 1286.4f }, { "filter2Res", 0.645f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 3.0f }, { "mod3Src", 4.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.683f }
        }
    });

    // 244: Warm Moog Pulse
    presets.push_back({
        "Warm Moog Pulse", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.082f }, { "osc_punch", 0.663f }, { "osc_phase_init", 1.0f }, { "unisonVoices", 0.0f },
            { "unisonDetune", 0.0f }, { "unisonSpread", 0.0f }, { "osc2Mix", 0.526f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 3.715f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f }, { "osc3Semi", 0.0f },
            { "xmodOsc3Pitch", 0.0f }, { "subMix", 0.83f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.0f }, { "filter1Model", 14.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 312.0f },
            { "filter1Res", 0.433f }, { "filter1EnvAmt", 0.622f }, { "filter1Drive", 0.558f }, { "characterMode", 1.0f },
            { "analogBoost", 0.625f }, { "eqLowGain", 2.795f }, { "env1A", 0.0049f }, { "env1D", 0.213f },
            { "env1S", 0.45f }, { "env1R", 0.16f }, { "env2A", 0.003f }, { "env2D", 0.122f },
            { "env2S", 0.18f }, { "env2R", 0.144f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.561f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.491f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.0f },
            { "delayMix", 0.0f }, { "reverbMix", 0.049f }
        }
    });

    // 245: Apex Unison
    presets.push_back({
        "Apex Unison", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.485f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.255f }, { "unisonSpread", 0.917f },
            { "osc2Mix", 0.561f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.907f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 7.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 4688.5f }, { "filter1Res", 0.225f }, { "filter1EnvAmt", 0.46f },
            { "filter1Drive", 0.222f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.78f }, { "env1A", 0.0038f },
            { "env1D", 0.353f }, { "env1S", 0.88f }, { "env1R", 0.26f }, { "env2A", 0.0159f },
            { "env2D", 0.352f }, { "env2S", 0.43f }, { "env2R", 0.175f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.106f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.388f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.254f }, { "delayMix", 0.23f }, { "delayTime", 313.9f }, { "delayFeedback", 0.452f },
            { "reverbMix", 0.378f }, { "reverbDecay", 3.58f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 7.0f },
            { "hypersaw_detune", 0.327f }, { "hypersaw_sub_mix", 0.245f }
        }
    });

    // 246: Electric Blade
    presets.push_back({
        "Electric Blade", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.453f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.699f }, { "osc2Semi", 7.0f }, { "osc2Fine", 3.467f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.325f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1133f }, { "filter1Model", 0.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3391.5f }, { "filter1Res", 0.51f }, { "filter1EnvAmt", 0.462f },
            { "filter1Drive", 0.303f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.91f }, { "env1A", 0.0058f },
            { "env1D", 0.476f }, { "env1S", 0.8f }, { "env1R", 0.259f }, { "env2A", 0.0051f },
            { "env2D", 0.361f }, { "env2S", 0.46f }, { "env2R", 0.226f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.197f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.47f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.186f }, { "delayMix", 0.276f }, { "delayTime", 368.3f }, { "delayFeedback", 0.359f },
            { "reverbMix", 0.362f }, { "reverbDecay", 2.93f }
        }
    });

    // 247: Velvet Whistle
    presets.push_back({
        "Velvet Whistle", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.645f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.832f }, { "osc2Semi", 12.0f }, { "osc2Fine", -6.345f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2594f }, { "filter1Model", 13.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 2342.2f }, { "filter1Res", 0.452f }, { "filter1EnvAmt", 0.275f },
            { "filter1Drive", 0.424f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.14f }, { "env1A", 0.0227f },
            { "env1D", 0.483f }, { "env1S", 0.67f }, { "env1R", 0.22f }, { "env2A", 0.0142f },
            { "env2D", 0.378f }, { "env2S", 0.47f }, { "env2R", 0.248f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.206f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.495f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.317f }, { "delayMix", 0.291f }, { "delayTime", 392.8f }, { "delayFeedback", 0.379f },
            { "reverbMix", 0.218f }, { "reverbDecay", 2.12f }
        }
    });

    // 248: Formant Call
    presets.push_back({
        "Formant Call", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.332f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.33f }, { "unisonSpread", 0.706f },
            { "osc2Mix", 0.723f }, { "osc2Semi", 0.0f }, { "osc2Fine", 11.227f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0726f }, { "filter1Model", 16.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 2799.7f }, { "filter1Res", 0.481f }, { "filter1EnvAmt", 0.417f },
            { "filter1Drive", 0.462f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.72f }, { "env1A", 0.0158f },
            { "env1D", 0.407f }, { "env1S", 0.8f }, { "env1R", 0.313f }, { "env2A", 0.0062f },
            { "env2D", 0.283f }, { "env2S", 0.38f }, { "env2R", 0.148f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.176f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.399f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.255f }, { "delayMix", 0.354f }, { "delayTime", 316.1f }, { "delayFeedback", 0.303f },
            { "reverbMix", 0.211f }, { "reverbDecay", 2.66f }, { "wt_formant_shift", -0.117f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1350.1f }, { "filter2Res", 0.618f }
        }
    });

    // 249: Metal Wreck
    presets.push_back({
        "Metal Wreck", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.566f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.603f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.654f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1885f }, { "filter1Model", 8.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3083.1f }, { "filter1Res", 0.62f }, { "filter1EnvAmt", 0.638f },
            { "filter1Drive", 0.766f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.73f }, { "env1A", 0.0237f },
            { "env1D", 0.462f }, { "env1S", 0.56f }, { "env1R", 0.298f }, { "env2A", 0.0054f },
            { "env2D", 0.407f }, { "env2S", 0.25f }, { "env2R", 0.135f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.195f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.466f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.301f }, { "delayTime", 270.4f }, { "delayFeedback", 0.288f },
            { "reverbMix", 0.338f }, { "reverbDecay", 2.41f }, { "distortionType", 8.0f }, { "distortionIntensity", 0.4f },
            { "ringModMix", 0.166f }
        }
    });

    // 250: Titanium Unison
    presets.push_back({
        "Titanium Unison", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.368f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.285f }, { "unisonSpread", 0.833f },
            { "osc2Mix", 0.716f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.416f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 7.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 4963.3f }, { "filter1Res", 0.266f }, { "filter1EnvAmt", 0.519f },
            { "filter1Drive", 0.333f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.58f }, { "env1A", 0.0183f },
            { "env1D", 0.317f }, { "env1S", 0.69f }, { "env1R", 0.349f }, { "env2A", 0.0112f },
            { "env2D", 0.288f }, { "env2S", 0.32f }, { "env2R", 0.211f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.175f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.528f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.22f }, { "delayMix", 0.34f }, { "delayTime", 419.0f }, { "delayFeedback", 0.452f },
            { "reverbMix", 0.184f }, { "reverbDecay", 2.41f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 7.0f },
            { "hypersaw_detune", 0.478f }, { "hypersaw_sub_mix", 0.294f }
        }
    });

    // 251: Tearing Prophet Lead
    presets.push_back({
        "Tearing Prophet Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.307f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.691f }, { "osc2Semi", 7.0f }, { "osc2Fine", 9.647f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.38f }, { "monoMode", 1.0f }, { "portamentoTime", 0.177f }, { "filter1Model", 3.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 6078.9f }, { "filter1Res", 0.344f }, { "filter1EnvAmt", 0.483f },
            { "filter1Drive", 0.358f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.9f }, { "env1A", 0.0031f },
            { "env1D", 0.349f }, { "env1S", 0.62f }, { "env1R", 0.185f }, { "env2A", 0.0097f },
            { "env2D", 0.239f }, { "env2S", 0.42f }, { "env2R", 0.206f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.168f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.45f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.295f }, { "delayMix", 0.208f }, { "delayTime", 308.9f }, { "delayFeedback", 0.287f },
            { "reverbMix", 0.281f }, { "reverbDecay", 2.85f }
        }
    });

    // 252: Vintage Soloist
    presets.push_back({
        "Vintage Soloist", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.476f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.602f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.559f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1947f }, { "filter1Model", 14.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 1824.5f }, { "filter1Res", 0.464f }, { "filter1EnvAmt", 0.353f },
            { "filter1Drive", 0.251f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.94f }, { "env1A", 0.0123f },
            { "env1D", 0.524f }, { "env1S", 0.85f }, { "env1R", 0.216f }, { "env2A", 0.02f },
            { "env2D", 0.348f }, { "env2S", 0.51f }, { "env2R", 0.17f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.116f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.527f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.418f }, { "delayMix", 0.35f }, { "delayTime", 377.3f }, { "delayFeedback", 0.433f },
            { "reverbMix", 0.272f }, { "reverbDecay", 2.23f }
        }
    });

    // 253: Morph Talker
    presets.push_back({
        "Morph Talker", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.27f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.399f }, { "unisonSpread", 0.758f },
            { "osc2Mix", 0.69f }, { "osc2Semi", 0.0f }, { "osc2Fine", -11.734f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0757f }, { "filter1Model", 9.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 2562.4f }, { "filter1Res", 0.321f }, { "filter1EnvAmt", 0.409f },
            { "filter1Drive", 0.492f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.0f }, { "env1A", 0.0168f },
            { "env1D", 0.445f }, { "env1S", 0.81f }, { "env1R", 0.264f }, { "env2A", 0.0121f },
            { "env2D", 0.415f }, { "env2S", 0.26f }, { "env2R", 0.226f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.136f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.547f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.258f }, { "delayMix", 0.281f }, { "delayTime", 417.3f }, { "delayFeedback", 0.374f },
            { "reverbMix", 0.262f }, { "reverbDecay", 3.27f }, { "wt_formant_shift", -0.193f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1066.7f }, { "filter2Res", 0.544f }
        }
    });

    // 254: Grime Spike
    presets.push_back({
        "Grime Spike", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.417f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.771f }, { "osc2Semi", 0.0f }, { "osc2Fine", 0.593f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.167f }, { "filter1Model", 15.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3916.4f }, { "filter1Res", 0.575f }, { "filter1EnvAmt", 0.539f },
            { "filter1Drive", 0.666f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.12f }, { "env1A", 0.0104f },
            { "env1D", 0.479f }, { "env1S", 0.59f }, { "env1R", 0.236f }, { "env2A", 0.0107f },
            { "env2D", 0.285f }, { "env2S", 0.49f }, { "env2R", 0.124f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.196f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.434f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.235f }, { "delayTime", 276.0f }, { "delayFeedback", 0.372f },
            { "reverbMix", 0.36f }, { "reverbDecay", 2.01f }, { "distortionType", 6.0f }, { "distortionIntensity", 0.418f },
            { "ringModMix", 0.218f }
        }
    });

    // 255: Titanium Stack
    presets.push_back({
        "Titanium Stack", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.222f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.267f }, { "unisonSpread", 0.81f },
            { "osc2Mix", 0.746f }, { "osc2Semi", 0.0f }, { "osc2Fine", -8.349f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 6.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 5221.1f }, { "filter1Res", 0.315f }, { "filter1EnvAmt", 0.415f },
            { "filter1Drive", 0.337f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.39f }, { "env1A", 0.0086f },
            { "env1D", 0.469f }, { "env1S", 0.71f }, { "env1R", 0.216f }, { "env2A", 0.008f },
            { "env2D", 0.239f }, { "env2S", 0.35f }, { "env2R", 0.17f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.111f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.419f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.32f }, { "delayMix", 0.205f }, { "delayTime", 398.9f }, { "delayFeedback", 0.459f },
            { "reverbMix", 0.289f }, { "reverbDecay", 2.23f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 9.0f },
            { "hypersaw_detune", 0.379f }, { "hypersaw_sub_mix", 0.315f }
        }
    });

    // 256: Jupiter Surge
    presets.push_back({
        "Jupiter Surge", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.604f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.736f }, { "osc2Semi", 7.0f }, { "osc2Fine", -9.592f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.403f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1249f }, { "filter1Model", 3.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 6482.6f }, { "filter1Res", 0.478f }, { "filter1EnvAmt", 0.46f },
            { "filter1Drive", 0.325f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.16f }, { "env1A", 0.0066f },
            { "env1D", 0.329f }, { "env1S", 0.75f }, { "env1R", 0.151f }, { "env2A", 0.0027f },
            { "env2D", 0.186f }, { "env2S", 0.23f }, { "env2R", 0.144f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.155f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.538f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.237f }, { "delayMix", 0.229f }, { "delayTime", 307.9f }, { "delayFeedback", 0.437f },
            { "reverbMix", 0.305f }, { "reverbDecay", 2.85f }
        }
    });

    // 257: Golden Theremin
    presets.push_back({
        "Golden Theremin", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.204f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.831f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.759f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2215f }, { "filter1Model", 14.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3382.6f }, { "filter1Res", 0.373f }, { "filter1EnvAmt", 0.452f },
            { "filter1Drive", 0.37f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 6.11f }, { "env1A", 0.0105f },
            { "env1D", 0.397f }, { "env1S", 0.63f }, { "env1R", 0.238f }, { "env2A", 0.0143f },
            { "env2D", 0.449f }, { "env2S", 0.24f }, { "env2R", 0.139f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.1f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.461f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.251f }, { "delayMix", 0.199f }, { "delayTime", 260.2f }, { "delayFeedback", 0.334f },
            { "reverbMix", 0.245f }, { "reverbDecay", 1.67f }
        }
    });

    // 258: Resonant Chorus Lead
    presets.push_back({
        "Resonant Chorus Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.45f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.353f }, { "unisonSpread", 0.919f },
            { "osc2Mix", 0.725f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.069f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0946f }, { "filter1Model", 9.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 2215.9f }, { "filter1Res", 0.449f }, { "filter1EnvAmt", 0.457f },
            { "filter1Drive", 0.333f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.98f }, { "env1A", 0.0245f },
            { "env1D", 0.522f }, { "env1S", 0.75f }, { "env1R", 0.287f }, { "env2A", 0.0152f },
            { "env2D", 0.381f }, { "env2S", 0.33f }, { "env2R", 0.209f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.211f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.396f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.237f }, { "delayMix", 0.289f }, { "delayTime", 296.7f }, { "delayFeedback", 0.364f },
            { "reverbMix", 0.254f }, { "reverbDecay", 3.74f }, { "wt_formant_shift", -0.281f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1052.9f }, { "filter2Res", 0.555f }
        }
    });

    // 259: Industrial Wreck
    presets.push_back({
        "Industrial Wreck", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.267f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.843f }, { "osc2Semi", 12.0f }, { "osc2Fine", 11.218f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.16f }, { "filter1Model", 8.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 4141.7f }, { "filter1Res", 0.697f }, { "filter1EnvAmt", 0.537f },
            { "filter1Drive", 0.819f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.2f }, { "env1A", 0.0179f },
            { "env1D", 0.52f }, { "env1S", 0.84f }, { "env1R", 0.143f }, { "env2A", 0.0198f },
            { "env2D", 0.278f }, { "env2S", 0.34f }, { "env2R", 0.222f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.114f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.462f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.294f }, { "delayTime", 273.8f }, { "delayFeedback", 0.297f },
            { "reverbMix", 0.292f }, { "reverbDecay", 3.02f }, { "distortionType", 6.0f }, { "distortionIntensity", 0.398f },
            { "ringModMix", 0.167f }
        }
    });

    // 260: Euphoric Beam
    presets.push_back({
        "Euphoric Beam", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.268f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.249f }, { "unisonSpread", 0.709f },
            { "osc2Mix", 0.827f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.146f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 6.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 7069.5f }, { "filter1Res", 0.247f }, { "filter1EnvAmt", 0.471f },
            { "filter1Drive", 0.408f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.89f }, { "env1A", 0.0194f },
            { "env1D", 0.413f }, { "env1S", 0.83f }, { "env1R", 0.308f }, { "env2A", 0.0086f },
            { "env2D", 0.241f }, { "env2S", 0.25f }, { "env2R", 0.227f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.22f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.444f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.34f }, { "delayMix", 0.2f }, { "delayTime", 317.2f }, { "delayFeedback", 0.422f },
            { "reverbMix", 0.305f }, { "reverbDecay", 3.42f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 6.0f },
            { "hypersaw_detune", 0.34f }, { "hypersaw_sub_mix", 0.292f }
        }
    });

    // 261: Cutting Prophet Lead
    presets.push_back({
        "Cutting Prophet Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.62f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.575f }, { "osc2Semi", 7.0f }, { "osc2Fine", 7.024f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.432f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1544f }, { "filter1Model", 0.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 4812.5f }, { "filter1Res", 0.475f }, { "filter1EnvAmt", 0.504f },
            { "filter1Drive", 0.39f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.8f }, { "env1A", 0.0121f },
            { "env1D", 0.246f }, { "env1S", 0.66f }, { "env1R", 0.245f }, { "env2A", 0.0059f },
            { "env2D", 0.286f }, { "env2S", 0.51f }, { "env2R", 0.252f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.133f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.396f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.375f }, { "delayMix", 0.205f }, { "delayTime", 378.1f }, { "delayFeedback", 0.31f },
            { "reverbMix", 0.255f }, { "reverbDecay", 3.37f }
        }
    });

    // 262: Vintage Lyric
    presets.push_back({
        "Vintage Lyric", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.19f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.743f }, { "osc2Semi", 0.0f }, { "osc2Fine", 11.829f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2055f }, { "filter1Model", 14.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3852.8f }, { "filter1Res", 0.246f }, { "filter1EnvAmt", 0.425f },
            { "filter1Drive", 0.261f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.9f }, { "env1A", 0.0104f },
            { "env1D", 0.533f }, { "env1S", 0.69f }, { "env1R", 0.147f }, { "env2A", 0.0137f },
            { "env2D", 0.394f }, { "env2S", 0.21f }, { "env2R", 0.256f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.131f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.573f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.297f }, { "delayMix", 0.195f }, { "delayTime", 289.4f }, { "delayFeedback", 0.295f },
            { "reverbMix", 0.343f }, { "reverbDecay", 3.08f }
        }
    });

    // 263: Formant Vox Lead
    presets.push_back({
        "Formant Vox Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.381f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.305f }, { "unisonSpread", 0.695f },
            { "osc2Mix", 0.802f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.504f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0908f }, { "filter1Model", 9.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 2203.6f }, { "filter1Res", 0.317f }, { "filter1EnvAmt", 0.58f },
            { "filter1Drive", 0.483f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 6.05f }, { "env1A", 0.0173f },
            { "env1D", 0.421f }, { "env1S", 0.78f }, { "env1R", 0.333f }, { "env2A", 0.0097f },
            { "env2D", 0.355f }, { "env2S", 0.42f }, { "env2R", 0.234f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.144f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.494f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.238f }, { "delayMix", 0.212f }, { "delayTime", 365.1f }, { "delayFeedback", 0.297f },
            { "reverbMix", 0.252f }, { "reverbDecay", 3.56f }, { "wt_formant_shift", 0.385f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1449.2f }, { "filter2Res", 0.655f }
        }
    });

    // 264: Plasma Voltage
    presets.push_back({
        "Plasma Voltage", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.668f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.679f }, { "osc2Semi", 0.0f }, { "osc2Fine", -3.161f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2038f }, { "filter1Model", 8.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 2482.4f }, { "filter1Res", 0.745f }, { "filter1EnvAmt", 0.486f },
            { "filter1Drive", 0.706f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.72f }, { "env1A", 0.0144f },
            { "env1D", 0.288f }, { "env1S", 0.6f }, { "env1R", 0.261f }, { "env2A", 0.0168f },
            { "env2D", 0.346f }, { "env2S", 0.41f }, { "env2R", 0.239f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.165f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.548f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.313f }, { "delayTime", 272.6f }, { "delayFeedback", 0.337f },
            { "reverbMix", 0.251f }, { "reverbDecay", 2.74f }, { "distortionType", 6.0f }, { "distortionIntensity", 0.666f },
            { "ringModMix", 0.142f }
        }
    });

    // 265: Mainstage Saw Lead
    presets.push_back({
        "Mainstage Saw Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.399f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.33f }, { "unisonSpread", 0.705f },
            { "osc2Mix", 0.822f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.245f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 7.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 7915.9f }, { "filter1Res", 0.261f }, { "filter1EnvAmt", 0.494f },
            { "filter1Drive", 0.427f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 6.0f }, { "env1A", 0.0154f },
            { "env1D", 0.522f }, { "env1S", 0.63f }, { "env1R", 0.318f }, { "env2A", 0.0083f },
            { "env2D", 0.388f }, { "env2S", 0.41f }, { "env2R", 0.202f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.142f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.457f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.252f }, { "delayMix", 0.294f }, { "delayTime", 282.5f }, { "delayFeedback", 0.327f },
            { "reverbMix", 0.325f }, { "reverbDecay", 1.67f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 8.0f },
            { "hypersaw_detune", 0.475f }, { "hypersaw_sub_mix", 0.215f }
        }
    });

    // 266: Arena Stinger
    presets.push_back({
        "Arena Stinger", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.568f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.793f }, { "osc2Semi", 7.0f }, { "osc2Fine", 9.208f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.5f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1777f }, { "filter1Model", 3.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 5977.3f }, { "filter1Res", 0.475f }, { "filter1EnvAmt", 0.63f },
            { "filter1Drive", 0.489f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.83f }, { "env1A", 0.02f },
            { "env1D", 0.349f }, { "env1S", 0.56f }, { "env1R", 0.279f }, { "env2A", 0.0025f },
            { "env2D", 0.429f }, { "env2S", 0.42f }, { "env2R", 0.169f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.178f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.45f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.394f }, { "delayMix", 0.188f }, { "delayTime", 409.4f }, { "delayFeedback", 0.342f },
            { "reverbMix", 0.293f }, { "reverbDecay", 3.34f }
        }
    });

    // 267: Analog Mini Lead
    presets.push_back({
        "Analog Mini Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.35f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.764f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.036f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2268f }, { "filter1Model", 13.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 4124.8f }, { "filter1Res", 0.288f }, { "filter1EnvAmt", 0.376f },
            { "filter1Drive", 0.436f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.1f }, { "env1A", 0.0107f },
            { "env1D", 0.421f }, { "env1S", 0.59f }, { "env1R", 0.312f }, { "env2A", 0.0035f },
            { "env2D", 0.449f }, { "env2S", 0.26f }, { "env2R", 0.262f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.154f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.418f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.299f }, { "delayMix", 0.224f }, { "delayTime", 358.2f }, { "delayFeedback", 0.328f },
            { "reverbMix", 0.276f }, { "reverbDecay", 2.62f }
        }
    });

    // 268: Morph Formant Lead
    presets.push_back({
        "Morph Formant Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.388f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.352f }, { "unisonSpread", 0.83f },
            { "osc2Mix", 0.692f }, { "osc2Semi", 0.0f }, { "osc2Fine", -2.649f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.1038f }, { "filter1Model", 16.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 3249.1f }, { "filter1Res", 0.383f }, { "filter1EnvAmt", 0.45f },
            { "filter1Drive", 0.445f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 6.08f }, { "env1A", 0.0134f },
            { "env1D", 0.296f }, { "env1S", 0.84f }, { "env1R", 0.242f }, { "env2A", 0.0156f },
            { "env2D", 0.242f }, { "env2S", 0.23f }, { "env2R", 0.273f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.192f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.398f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.245f }, { "delayMix", 0.32f }, { "delayTime", 270.2f }, { "delayFeedback", 0.306f },
            { "reverbMix", 0.213f }, { "reverbDecay", 2.88f }, { "wt_formant_shift", 0.224f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 975.5f }, { "filter2Res", 0.611f }
        }
    });

    // 269: Cyber Reactor
    presets.push_back({
        "Cyber Reactor", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.49f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.641f }, { "osc2Semi", 0.0f }, { "osc2Fine", -3.137f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1704f }, { "filter1Model", 8.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 2634.4f }, { "filter1Res", 0.564f }, { "filter1EnvAmt", 0.59f },
            { "filter1Drive", 0.777f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.42f }, { "env1A", 0.0083f },
            { "env1D", 0.468f }, { "env1S", 0.74f }, { "env1R", 0.207f }, { "env2A", 0.0083f },
            { "env2D", 0.274f }, { "env2S", 0.19f }, { "env2R", 0.252f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.114f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.509f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.199f }, { "delayTime", 281.7f }, { "delayFeedback", 0.436f },
            { "reverbMix", 0.36f }, { "reverbDecay", 3.72f }, { "distortionType", 8.0f }, { "distortionIntensity", 0.44f },
            { "ringModMix", 0.188f }
        }
    });

    // 270: Solar Beam
    presets.push_back({
        "Solar Beam", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.563f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.266f }, { "unisonSpread", 0.744f },
            { "osc2Mix", 0.589f }, { "osc2Semi", 0.0f }, { "osc2Fine", -8.93f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 7.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 7091.0f }, { "filter1Res", 0.188f }, { "filter1EnvAmt", 0.442f },
            { "filter1Drive", 0.378f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.74f }, { "env1A", 0.0086f },
            { "env1D", 0.222f }, { "env1S", 0.82f }, { "env1R", 0.207f }, { "env2A", 0.006f },
            { "env2D", 0.203f }, { "env2S", 0.35f }, { "env2R", 0.232f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.21f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.438f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.25f }, { "delayMix", 0.235f }, { "delayTime", 406.7f }, { "delayFeedback", 0.348f },
            { "reverbMix", 0.194f }, { "reverbDecay", 1.63f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 9.0f },
            { "hypersaw_detune", 0.327f }, { "hypersaw_sub_mix", 0.205f }
        }
    });

    // 271: High-Gain Blade
    presets.push_back({
        "High-Gain Blade", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.536f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.7f }, { "osc2Semi", 7.0f }, { "osc2Fine", -0.047f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.429f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1511f }, { "filter1Model", 3.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 4707.1f }, { "filter1Res", 0.539f }, { "filter1EnvAmt", 0.544f },
            { "filter1Drive", 0.319f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.93f }, { "env1A", 0.0074f },
            { "env1D", 0.402f }, { "env1S", 0.75f }, { "env1R", 0.301f }, { "env2A", 0.0089f },
            { "env2D", 0.27f }, { "env2S", 0.29f }, { "env2R", 0.236f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.156f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.412f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.252f }, { "delayMix", 0.294f }, { "delayTime", 374.0f }, { "delayFeedback", 0.375f },
            { "reverbMix", 0.18f }, { "reverbDecay", 3.44f }
        }
    });

    // 272: Glide Breeze
    presets.push_back({
        "Glide Breeze", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.197f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.81f }, { "osc2Semi", 0.0f }, { "osc2Fine", -6.543f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2176f }, { "filter1Model", 13.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 2027.5f }, { "filter1Res", 0.269f }, { "filter1EnvAmt", 0.283f },
            { "filter1Drive", 0.21f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.65f }, { "env1A", 0.0107f },
            { "env1D", 0.371f }, { "env1S", 0.62f }, { "env1R", 0.158f }, { "env2A", 0.0149f },
            { "env2D", 0.241f }, { "env2S", 0.51f }, { "env2R", 0.218f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.178f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.406f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.218f }, { "delayMix", 0.308f }, { "delayTime", 292.5f }, { "delayFeedback", 0.307f },
            { "reverbMix", 0.3f }, { "reverbDecay", 3.48f }
        }
    });

    // 273: Future Signal
    presets.push_back({
        "Future Signal", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.404f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.382f }, { "unisonSpread", 0.799f },
            { "osc2Mix", 0.85f }, { "osc2Semi", 0.0f }, { "osc2Fine", -4.571f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0807f }, { "filter1Model", 16.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 5267.1f }, { "filter1Res", 0.301f }, { "filter1EnvAmt", 0.539f },
            { "filter1Drive", 0.328f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.84f }, { "env1A", 0.0225f },
            { "env1D", 0.413f }, { "env1S", 0.75f }, { "env1R", 0.269f }, { "env2A", 0.0177f },
            { "env2D", 0.421f }, { "env2S", 0.38f }, { "env2R", 0.263f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.166f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.435f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.272f }, { "delayMix", 0.354f }, { "delayTime", 383.0f }, { "delayFeedback", 0.326f },
            { "reverbMix", 0.255f }, { "reverbDecay", 3.72f }, { "wt_formant_shift", 0.058f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1598.8f }, { "filter2Res", 0.53f }
        }
    });

    // 274: Metal Crusher
    presets.push_back({
        "Metal Crusher", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.57f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.676f }, { "osc2Semi", 0.0f }, { "osc2Fine", 1.374f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1509f }, { "filter1Model", 8.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 2755.9f }, { "filter1Res", 0.532f }, { "filter1EnvAmt", 0.634f },
            { "filter1Drive", 0.718f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.57f }, { "env1A", 0.0201f },
            { "env1D", 0.541f }, { "env1S", 0.76f }, { "env1R", 0.191f }, { "env2A", 0.011f },
            { "env2D", 0.383f }, { "env2S", 0.43f }, { "env2R", 0.254f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.21f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.577f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.292f }, { "delayTime", 299.6f }, { "delayFeedback", 0.362f },
            { "reverbMix", 0.35f }, { "reverbDecay", 1.66f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.444f },
            { "ringModMix", 0.133f }
        }
    });

    // 275: Solar Supernova
    presets.push_back({
        "Solar Supernova", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.275f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.338f }, { "unisonSpread", 0.898f },
            { "osc2Mix", 0.655f }, { "osc2Semi", 0.0f }, { "osc2Fine", -4.534f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 7.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 6312.9f }, { "filter1Res", 0.285f }, { "filter1EnvAmt", 0.332f },
            { "filter1Drive", 0.416f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.86f }, { "env1A", 0.0172f },
            { "env1D", 0.263f }, { "env1S", 0.84f }, { "env1R", 0.238f }, { "env2A", 0.0165f },
            { "env2D", 0.384f }, { "env2S", 0.41f }, { "env2R", 0.142f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.163f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.487f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.328f }, { "delayMix", 0.293f }, { "delayTime", 264.6f }, { "delayFeedback", 0.351f },
            { "reverbMix", 0.344f }, { "reverbDecay", 2.64f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 7.0f },
            { "hypersaw_detune", 0.367f }, { "hypersaw_sub_mix", 0.158f }
        }
    });

    // 276: Arena Laser Sync
    presets.push_back({
        "Arena Laser Sync", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.304f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.775f }, { "osc2Semi", 7.0f }, { "osc2Fine", 3.791f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.315f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1604f }, { "filter1Model", 0.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3240.0f }, { "filter1Res", 0.528f }, { "filter1EnvAmt", 0.449f },
            { "filter1Drive", 0.3f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.35f }, { "env1A", 0.0129f },
            { "env1D", 0.349f }, { "env1S", 0.72f }, { "env1R", 0.208f }, { "env2A", 0.0132f },
            { "env2D", 0.42f }, { "env2S", 0.27f }, { "env2R", 0.202f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.113f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.561f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.353f }, { "delayMix", 0.315f }, { "delayTime", 382.0f }, { "delayFeedback", 0.306f },
            { "reverbMix", 0.331f }, { "reverbDecay", 1.97f }
        }
    });

    // 277: Classic Singer
    presets.push_back({
        "Classic Singer", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.207f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.677f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.877f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2501f }, { "filter1Model", 13.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 1621.9f }, { "filter1Res", 0.418f }, { "filter1EnvAmt", 0.366f },
            { "filter1Drive", 0.433f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 6.0f }, { "env1A", 0.0064f },
            { "env1D", 0.481f }, { "env1S", 0.85f }, { "env1R", 0.159f }, { "env2A", 0.0046f },
            { "env2D", 0.229f }, { "env2S", 0.29f }, { "env2R", 0.259f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.126f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.578f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.208f }, { "delayMix", 0.344f }, { "delayTime", 267.0f }, { "delayFeedback", 0.292f },
            { "reverbMix", 0.203f }, { "reverbDecay", 3.78f }
        }
    });

    // 278: Choir Talker
    presets.push_back({
        "Choir Talker", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.185f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.262f }, { "unisonSpread", 0.828f },
            { "osc2Mix", 0.603f }, { "osc2Semi", 0.0f }, { "osc2Fine", 0.871f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0892f }, { "filter1Model", 9.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 4198.0f }, { "filter1Res", 0.509f }, { "filter1EnvAmt", 0.468f },
            { "filter1Drive", 0.437f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.81f }, { "env1A", 0.0183f },
            { "env1D", 0.378f }, { "env1S", 0.8f }, { "env1R", 0.308f }, { "env2A", 0.0102f },
            { "env2D", 0.294f }, { "env2S", 0.25f }, { "env2R", 0.198f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.17f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.405f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.286f }, { "delayMix", 0.21f }, { "delayTime", 323.6f }, { "delayFeedback", 0.437f },
            { "reverbMix", 0.375f }, { "reverbDecay", 3.29f }, { "wt_formant_shift", -0.271f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 972.6f }, { "filter2Res", 0.52f }
        }
    });

    // 279: Circuit Voltage
    presets.push_back({
        "Circuit Voltage", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.401f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.8f }, { "osc2Semi", 0.0f }, { "osc2Fine", -4.328f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2027f }, { "filter1Model", 8.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 4118.7f }, { "filter1Res", 0.577f }, { "filter1EnvAmt", 0.445f },
            { "filter1Drive", 0.764f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.38f }, { "env1A", 0.0163f },
            { "env1D", 0.293f }, { "env1S", 0.63f }, { "env1R", 0.171f }, { "env2A", 0.0059f },
            { "env2D", 0.38f }, { "env2S", 0.41f }, { "env2R", 0.125f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.115f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.394f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.255f }, { "delayTime", 310.1f }, { "delayFeedback", 0.447f },
            { "reverbMix", 0.374f }, { "reverbDecay", 3.68f }, { "distortionType", 8.0f }, { "distortionIntensity", 0.455f },
            { "ringModMix", 0.165f }
        }
    });

    // 280: Festival Tearer
    presets.push_back({
        "Festival Tearer", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.285f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.388f }, { "unisonSpread", 0.722f },
            { "osc2Mix", 0.791f }, { "osc2Semi", 12.0f }, { "osc2Fine", -4.129f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 6.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 8151.0f }, { "filter1Res", 0.223f }, { "filter1EnvAmt", 0.318f },
            { "filter1Drive", 0.386f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.84f }, { "env1A", 0.0204f },
            { "env1D", 0.35f }, { "env1S", 0.77f }, { "env1R", 0.201f }, { "env2A", 0.0024f },
            { "env2D", 0.264f }, { "env2S", 0.31f }, { "env2R", 0.226f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.199f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.532f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.389f }, { "delayMix", 0.263f }, { "delayTime", 294.7f }, { "delayFeedback", 0.364f },
            { "reverbMix", 0.373f }, { "reverbDecay", 3.08f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 8.0f },
            { "hypersaw_detune", 0.463f }, { "hypersaw_sub_mix", 0.239f }
        }
    });

    // 281: Cutting Solo
    presets.push_back({
        "Cutting Solo", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.456f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.838f }, { "osc2Semi", 7.0f }, { "osc2Fine", 4.434f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.472f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1436f }, { "filter1Model", 3.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 6544.0f }, { "filter1Res", 0.513f }, { "filter1EnvAmt", 0.415f },
            { "filter1Drive", 0.461f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.88f }, { "env1A", 0.0232f },
            { "env1D", 0.528f }, { "env1S", 0.55f }, { "env1R", 0.308f }, { "env2A", 0.0053f },
            { "env2D", 0.413f }, { "env2S", 0.39f }, { "env2R", 0.163f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.203f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.497f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.233f }, { "delayMix", 0.332f }, { "delayTime", 375.1f }, { "delayFeedback", 0.29f },
            { "reverbMix", 0.239f }, { "reverbDecay", 1.92f }
        }
    });

    // 282: Golden Mono Lead
    presets.push_back({
        "Golden Mono Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.324f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.754f }, { "osc2Semi", 0.0f }, { "osc2Fine", -1.647f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2541f }, { "filter1Model", 13.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3113.1f }, { "filter1Res", 0.415f }, { "filter1EnvAmt", 0.397f },
            { "filter1Drive", 0.342f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.66f }, { "env1A", 0.0237f },
            { "env1D", 0.318f }, { "env1S", 0.64f }, { "env1R", 0.288f }, { "env2A", 0.0066f },
            { "env2D", 0.325f }, { "env2S", 0.34f }, { "env2R", 0.135f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.149f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.427f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.213f }, { "delayMix", 0.277f }, { "delayTime", 269.3f }, { "delayFeedback", 0.301f },
            { "reverbMix", 0.303f }, { "reverbDecay", 3.03f }
        }
    });

    // 283: Cyber Voice Box
    presets.push_back({
        "Cyber Voice Box", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.356f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.419f }, { "unisonSpread", 0.819f },
            { "osc2Mix", 0.696f }, { "osc2Semi", 0.0f }, { "osc2Fine", 2.15f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0813f }, { "filter1Model", 16.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 5311.0f }, { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.458f },
            { "filter1Drive", 0.41f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.91f }, { "env1A", 0.0223f },
            { "env1D", 0.26f }, { "env1S", 0.65f }, { "env1R", 0.174f }, { "env2A", 0.0094f },
            { "env2D", 0.391f }, { "env2S", 0.2f }, { "env2R", 0.228f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.176f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.46f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.18f }, { "delayMix", 0.194f }, { "delayTime", 342.0f }, { "delayFeedback", 0.308f },
            { "reverbMix", 0.297f }, { "reverbDecay", 3.52f }, { "wt_formant_shift", -0.346f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 950.5f }, { "filter2Res", 0.631f }
        }
    });

    // 284: Nasty Shredder
    presets.push_back({
        "Nasty Shredder", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.423f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.619f }, { "osc2Semi", 12.0f }, { "osc2Fine", -0.855f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1646f }, { "filter1Model", 15.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 2729.9f }, { "filter1Res", 0.763f }, { "filter1EnvAmt", 0.43f },
            { "filter1Drive", 0.689f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.47f }, { "env1A", 0.0205f },
            { "env1D", 0.246f }, { "env1S", 0.86f }, { "env1R", 0.314f }, { "env2A", 0.0069f },
            { "env2D", 0.218f }, { "env2S", 0.29f }, { "env2R", 0.259f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.155f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.536f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.303f }, { "delayTime", 382.8f }, { "delayFeedback", 0.452f },
            { "reverbMix", 0.325f }, { "reverbDecay", 3.12f }, { "distortionType", 6.0f }, { "distortionIntensity", 0.443f },
            { "ringModMix", 0.176f }
        }
    });

    // 285: Titanium Wave Lead
    presets.push_back({
        "Titanium Wave Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.4f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.421f }, { "unisonSpread", 0.857f },
            { "osc2Mix", 0.704f }, { "osc2Semi", 0.0f }, { "osc2Fine", -2.228f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 6.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 7161.3f }, { "filter1Res", 0.325f }, { "filter1EnvAmt", 0.295f },
            { "filter1Drive", 0.479f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.96f }, { "env1A", 0.0156f },
            { "env1D", 0.431f }, { "env1S", 0.82f }, { "env1R", 0.345f }, { "env2A", 0.0065f },
            { "env2D", 0.19f }, { "env2S", 0.31f }, { "env2R", 0.18f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.162f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.483f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.18f }, { "delayMix", 0.291f }, { "delayTime", 306.7f }, { "delayFeedback", 0.32f },
            { "reverbMix", 0.312f }, { "reverbDecay", 3.47f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 8.0f },
            { "hypersaw_detune", 0.326f }, { "hypersaw_sub_mix", 0.256f }
        }
    });

    // 286: Sharp Screamer
    presets.push_back({
        "Sharp Screamer", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.345f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.725f }, { "osc2Semi", 7.0f }, { "osc2Fine", 4.078f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.289f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1371f }, { "filter1Model", 3.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 5616.8f }, { "filter1Res", 0.45f }, { "filter1EnvAmt", 0.472f },
            { "filter1Drive", 0.395f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.89f }, { "env1A", 0.0233f },
            { "env1D", 0.332f }, { "env1S", 0.62f }, { "env1R", 0.343f }, { "env2A", 0.0187f },
            { "env2D", 0.306f }, { "env2S", 0.33f }, { "env2R", 0.21f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.143f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.496f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.372f }, { "delayMix", 0.203f }, { "delayTime", 270.9f }, { "delayFeedback", 0.421f },
            { "reverbMix", 0.284f }, { "reverbDecay", 2.21f }
        }
    });

    // 287: Liquid Whistle
    presets.push_back({
        "Liquid Whistle", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.502f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.732f }, { "osc2Semi", 0.0f }, { "osc2Fine", 2.291f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1621f }, { "filter1Model", 14.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 2240.8f }, { "filter1Res", 0.459f }, { "filter1EnvAmt", 0.362f },
            { "filter1Drive", 0.226f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 6.12f }, { "env1A", 0.019f },
            { "env1D", 0.385f }, { "env1S", 0.6f }, { "env1R", 0.239f }, { "env2A", 0.0135f },
            { "env2D", 0.22f }, { "env2S", 0.35f }, { "env2R", 0.189f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.175f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.453f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.412f }, { "delayMix", 0.289f }, { "delayTime", 339.3f }, { "delayFeedback", 0.38f },
            { "reverbMix", 0.326f }, { "reverbDecay", 2.9f }
        }
    });

    // 288: Future Call
    presets.push_back({
        "Future Call", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.429f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.392f }, { "unisonSpread", 0.763f },
            { "osc2Mix", 0.746f }, { "osc2Semi", 0.0f }, { "osc2Fine", -10.121f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0934f }, { "filter1Model", 9.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 2901.3f }, { "filter1Res", 0.5f }, { "filter1EnvAmt", 0.357f },
            { "filter1Drive", 0.446f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 6.14f }, { "env1A", 0.0157f },
            { "env1D", 0.498f }, { "env1S", 0.64f }, { "env1R", 0.207f }, { "env2A", 0.0182f },
            { "env2D", 0.309f }, { "env2S", 0.28f }, { "env2R", 0.265f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.19f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.569f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.396f }, { "delayMix", 0.264f }, { "delayTime", 342.3f }, { "delayFeedback", 0.459f },
            { "reverbMix", 0.373f }, { "reverbDecay", 1.84f }, { "wt_formant_shift", 0.17f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1774.9f }, { "filter2Res", 0.575f }
        }
    });

    // 289: Dark Sawtooth
    presets.push_back({
        "Dark Sawtooth", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.64f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.837f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.176f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1139f }, { "filter1Model", 8.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 2136.1f }, { "filter1Res", 0.677f }, { "filter1EnvAmt", 0.489f },
            { "filter1Drive", 0.618f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.65f }, { "env1A", 0.0146f },
            { "env1D", 0.221f }, { "env1S", 0.78f }, { "env1R", 0.187f }, { "env2A", 0.0098f },
            { "env2D", 0.323f }, { "env2S", 0.19f }, { "env2R", 0.204f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.168f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.579f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.258f }, { "delayTime", 356.1f }, { "delayFeedback", 0.308f },
            { "reverbMix", 0.287f }, { "reverbDecay", 2.65f }, { "distortionType", 6.0f }, { "distortionIntensity", 0.456f },
            { "ringModMix", 0.197f }
        }
    });

    // 290: Super Skyline
    presets.push_back({
        "Super Skyline", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.41f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.36f }, { "unisonSpread", 0.861f },
            { "osc2Mix", 0.594f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.065f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 7.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 7430.4f }, { "filter1Res", 0.277f }, { "filter1EnvAmt", 0.466f },
            { "filter1Drive", 0.312f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.8f }, { "env1A", 0.015f },
            { "env1D", 0.383f }, { "env1S", 0.57f }, { "env1R", 0.297f }, { "env2A", 0.009f },
            { "env2D", 0.237f }, { "env2S", 0.28f }, { "env2R", 0.169f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.173f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.489f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.363f }, { "delayMix", 0.315f }, { "delayTime", 267.5f }, { "delayFeedback", 0.44f },
            { "reverbMix", 0.221f }, { "reverbDecay", 3.76f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 9.0f },
            { "hypersaw_detune", 0.424f }, { "hypersaw_sub_mix", 0.327f }
        }
    });

    // 291: Voltage Stinger
    presets.push_back({
        "Voltage Stinger", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.526f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.833f }, { "osc2Semi", 7.0f }, { "osc2Fine", -9.151f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.509f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1077f }, { "filter1Model", 3.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 4149.5f }, { "filter1Res", 0.487f }, { "filter1EnvAmt", 0.628f },
            { "filter1Drive", 0.559f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.13f }, { "env1A", 0.0187f },
            { "env1D", 0.225f }, { "env1S", 0.76f }, { "env1R", 0.143f }, { "env2A", 0.0062f },
            { "env2D", 0.321f }, { "env2S", 0.48f }, { "env2R", 0.189f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.216f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.455f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.225f }, { "delayMix", 0.344f }, { "delayTime", 305.2f }, { "delayFeedback", 0.344f },
            { "reverbMix", 0.378f }, { "reverbDecay", 3.68f }
        }
    });

    // 292: Smooth Mono Lead
    presets.push_back({
        "Smooth Mono Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.545f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.776f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.719f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2079f }, { "filter1Model", 13.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 4329.2f }, { "filter1Res", 0.253f }, { "filter1EnvAmt", 0.375f },
            { "filter1Drive", 0.328f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.99f }, { "env1A", 0.023f },
            { "env1D", 0.259f }, { "env1S", 0.68f }, { "env1R", 0.157f }, { "env2A", 0.0062f },
            { "env2D", 0.273f }, { "env2S", 0.44f }, { "env2R", 0.163f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.136f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.503f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.195f }, { "delayMix", 0.258f }, { "delayTime", 369.4f }, { "delayFeedback", 0.317f },
            { "reverbMix", 0.203f }, { "reverbDecay", 3.66f }
        }
    });

    // 293: Daft Resonator
    presets.push_back({
        "Daft Resonator", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.286f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.275f }, { "unisonSpread", 0.899f },
            { "osc2Mix", 0.691f }, { "osc2Semi", 0.0f }, { "osc2Fine", -11.774f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0707f }, { "filter1Model", 16.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 4488.6f }, { "filter1Res", 0.461f }, { "filter1EnvAmt", 0.54f },
            { "filter1Drive", 0.303f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.66f }, { "env1A", 0.0174f },
            { "env1D", 0.281f }, { "env1S", 0.58f }, { "env1R", 0.197f }, { "env2A", 0.0108f },
            { "env2D", 0.191f }, { "env2S", 0.32f }, { "env2R", 0.256f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.131f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.523f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.262f }, { "delayMix", 0.346f }, { "delayTime", 327.6f }, { "delayFeedback", 0.323f },
            { "reverbMix", 0.368f }, { "reverbDecay", 2.49f }, { "wt_formant_shift", -0.255f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1699.1f }, { "filter2Res", 0.632f }
        }
    });

    // 294: Industrial Noise Lead
    presets.push_back({
        "Industrial Noise Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.441f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.742f }, { "osc2Semi", 12.0f }, { "osc2Fine", 7.025f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2075f }, { "filter1Model", 15.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3136.8f }, { "filter1Res", 0.637f }, { "filter1EnvAmt", 0.612f },
            { "filter1Drive", 0.817f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.34f }, { "env1A", 0.0181f },
            { "env1D", 0.285f }, { "env1S", 0.64f }, { "env1R", 0.246f }, { "env2A", 0.0048f },
            { "env2D", 0.275f }, { "env2S", 0.45f }, { "env2R", 0.188f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.112f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.408f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.264f }, { "delayTime", 276.3f }, { "delayFeedback", 0.427f },
            { "reverbMix", 0.368f }, { "reverbDecay", 2.34f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.479f },
            { "ringModMix", 0.167f }
        }
    });

    // 295: Super Riff Lead
    presets.push_back({
        "Super Riff Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.292f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.382f }, { "unisonSpread", 0.735f },
            { "osc2Mix", 0.694f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.892f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 7.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 6051.4f }, { "filter1Res", 0.244f }, { "filter1EnvAmt", 0.34f },
            { "filter1Drive", 0.232f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.93f }, { "env1A", 0.0084f },
            { "env1D", 0.474f }, { "env1S", 0.88f }, { "env1R", 0.216f }, { "env2A", 0.0054f },
            { "env2D", 0.282f }, { "env2S", 0.26f }, { "env2R", 0.192f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.131f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.525f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.182f }, { "delayMix", 0.306f }, { "delayTime", 273.2f }, { "delayFeedback", 0.448f },
            { "reverbMix", 0.363f }, { "reverbDecay", 3.71f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 8.0f },
            { "hypersaw_detune", 0.548f }, { "hypersaw_sub_mix", 0.306f }
        }
    });

    // 296: Rock Prophet Lead
    presets.push_back({
        "Rock Prophet Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.501f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.582f }, { "osc2Semi", 7.0f }, { "osc2Fine", 6.898f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.548f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1337f }, { "filter1Model", 3.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 6186.8f }, { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.551f },
            { "filter1Drive", 0.397f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 6.18f }, { "env1A", 0.0159f },
            { "env1D", 0.513f }, { "env1S", 0.8f }, { "env1R", 0.348f }, { "env2A", 0.0176f },
            { "env2D", 0.285f }, { "env2S", 0.26f }, { "env2R", 0.266f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.12f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.405f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.378f }, { "delayMix", 0.244f }, { "delayTime", 264.9f }, { "delayFeedback", 0.359f },
            { "reverbMix", 0.282f }, { "reverbDecay", 1.97f }
        }
    });

    // 297: Warm Curve
    presets.push_back({
        "Warm Curve", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.531f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.782f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.151f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1923f }, { "filter1Model", 14.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 2591.3f }, { "filter1Res", 0.367f }, { "filter1EnvAmt", 0.253f },
            { "filter1Drive", 0.244f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.85f }, { "env1A", 0.015f },
            { "env1D", 0.371f }, { "env1S", 0.77f }, { "env1R", 0.167f }, { "env2A", 0.0169f },
            { "env2D", 0.343f }, { "env2S", 0.2f }, { "env2R", 0.137f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.141f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.455f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.416f }, { "delayMix", 0.355f }, { "delayTime", 358.2f }, { "delayFeedback", 0.328f },
            { "reverbMix", 0.364f }, { "reverbDecay", 3.12f }
        }
    });

    // 298: Formant Chant
    presets.push_back({
        "Formant Chant", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.35f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.37f }, { "unisonSpread", 0.902f },
            { "osc2Mix", 0.601f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.591f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0588f }, { "filter1Model", 9.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 3284.5f }, { "filter1Res", 0.492f }, { "filter1EnvAmt", 0.444f },
            { "filter1Drive", 0.382f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.82f }, { "env1A", 0.0227f },
            { "env1D", 0.378f }, { "env1S", 0.74f }, { "env1R", 0.143f }, { "env2A", 0.0181f },
            { "env2D", 0.261f }, { "env2S", 0.31f }, { "env2R", 0.263f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.1f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.5f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.343f }, { "delayMix", 0.274f }, { "delayTime", 276.5f }, { "delayFeedback", 0.332f },
            { "reverbMix", 0.328f }, { "reverbDecay", 3.33f }, { "wt_formant_shift", 0.254f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1726.2f }, { "filter2Res", 0.574f }
        }
    });

    // 299: Distorted Spike
    presets.push_back({
        "Distorted Spike", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.247f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.744f }, { "osc2Semi", 0.0f }, { "osc2Fine", -1.136f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2027f }, { "filter1Model", 15.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 2376.2f }, { "filter1Res", 0.601f }, { "filter1EnvAmt", 0.674f },
            { "filter1Drive", 0.641f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.72f }, { "env1A", 0.0095f },
            { "env1D", 0.384f }, { "env1S", 0.71f }, { "env1R", 0.247f }, { "env2A", 0.0078f },
            { "env2D", 0.356f }, { "env2S", 0.41f }, { "env2R", 0.254f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.159f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.547f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.343f }, { "delayTime", 387.7f }, { "delayFeedback", 0.411f },
            { "reverbMix", 0.249f }, { "reverbDecay", 2.95f }, { "distortionType", 6.0f }, { "distortionIntensity", 0.627f },
            { "ringModMix", 0.299f }
        }
    });

    // 300: Festival Skyline
    presets.push_back({
        "Festival Skyline", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.539f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.261f }, { "unisonSpread", 0.779f },
            { "osc2Mix", 0.74f }, { "osc2Semi", 0.0f }, { "osc2Fine", -11.593f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 7.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 7853.3f }, { "filter1Res", 0.235f }, { "filter1EnvAmt", 0.355f },
            { "filter1Drive", 0.39f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.94f }, { "env1A", 0.019f },
            { "env1D", 0.326f }, { "env1S", 0.71f }, { "env1R", 0.299f }, { "env2A", 0.0156f },
            { "env2D", 0.428f }, { "env2S", 0.34f }, { "env2R", 0.151f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.17f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.553f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.158f }, { "delayMix", 0.286f }, { "delayTime", 368.3f }, { "delayFeedback", 0.436f },
            { "reverbMix", 0.188f }, { "reverbDecay", 2.29f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 9.0f },
            { "hypersaw_detune", 0.329f }, { "hypersaw_sub_mix", 0.239f }
        }
    });

    // 301: Razor Surge
    presets.push_back({
        "Razor Surge", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.206f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.839f }, { "osc2Semi", 7.0f }, { "osc2Fine", -2.35f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.465f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1648f }, { "filter1Model", 0.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3236.2f }, { "filter1Res", 0.426f }, { "filter1EnvAmt", 0.483f },
            { "filter1Drive", 0.44f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.41f }, { "env1A", 0.004f },
            { "env1D", 0.237f }, { "env1S", 0.59f }, { "env1R", 0.159f }, { "env2A", 0.0159f },
            { "env2D", 0.184f }, { "env2S", 0.35f }, { "env2R", 0.242f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.213f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.576f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.33f }, { "delayMix", 0.268f }, { "delayTime", 347.6f }, { "delayFeedback", 0.343f },
            { "reverbMix", 0.355f }, { "reverbDecay", 2.69f }
        }
    });

    // 302: Vintage Breeze
    presets.push_back({
        "Vintage Breeze", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.323f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.796f }, { "osc2Semi", 0.0f }, { "osc2Fine", -1.684f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2805f }, { "filter1Model", 13.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 1816.2f }, { "filter1Res", 0.461f }, { "filter1EnvAmt", 0.277f },
            { "filter1Drive", 0.278f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.63f }, { "env1A", 0.0103f },
            { "env1D", 0.442f }, { "env1S", 0.73f }, { "env1R", 0.182f }, { "env2A", 0.0106f },
            { "env2D", 0.256f }, { "env2S", 0.38f }, { "env2R", 0.129f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.191f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.533f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.239f }, { "delayMix", 0.304f }, { "delayTime", 307.1f }, { "delayFeedback", 0.41f },
            { "reverbMix", 0.226f }, { "reverbDecay", 2.24f }
        }
    });

    // 303: Morph Siren
    presets.push_back({
        "Morph Siren", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.495f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.326f }, { "unisonSpread", 0.821f },
            { "osc2Mix", 0.58f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.115f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0621f }, { "filter1Model", 9.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 5368.6f }, { "filter1Res", 0.518f }, { "filter1EnvAmt", 0.474f },
            { "filter1Drive", 0.406f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.82f }, { "env1A", 0.0154f },
            { "env1D", 0.352f }, { "env1S", 0.68f }, { "env1R", 0.241f }, { "env2A", 0.0066f },
            { "env2D", 0.295f }, { "env2S", 0.41f }, { "env2R", 0.175f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.212f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.539f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.304f }, { "delayMix", 0.307f }, { "delayTime", 292.5f }, { "delayFeedback", 0.373f },
            { "reverbMix", 0.234f }, { "reverbDecay", 2.35f }, { "wt_formant_shift", -0.036f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1211.2f }, { "filter2Res", 0.639f }
        }
    });

    // 304: Grime Reactor
    presets.push_back({
        "Grime Reactor", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.351f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.577f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1702f }, { "filter1Model", 15.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 1552.4f }, { "filter1Res", 0.584f }, { "filter1EnvAmt", 0.488f },
            { "filter1Drive", 0.807f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.73f }, { "env1A", 0.0144f },
            { "env1D", 0.237f }, { "env1S", 0.84f }, { "env1R", 0.22f }, { "env2A", 0.0086f },
            { "env2D", 0.315f }, { "env2S", 0.25f }, { "env2R", 0.207f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.212f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.482f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.278f }, { "delayTime", 308.2f }, { "delayFeedback", 0.349f },
            { "reverbMix", 0.191f }, { "reverbDecay", 3.3f }, { "distortionType", 8.0f }, { "distortionIntensity", 0.555f },
            { "ringModMix", 0.269f }
        }
    });

    // 305: Titanium Riff Lead
    presets.push_back({
        "Titanium Riff Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.482f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.376f }, { "unisonSpread", 0.713f },
            { "osc2Mix", 0.727f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.156f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 6.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 9329.8f }, { "filter1Res", 0.3f }, { "filter1EnvAmt", 0.453f },
            { "filter1Drive", 0.321f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.01f }, { "env1A", 0.0173f },
            { "env1D", 0.442f }, { "env1S", 0.77f }, { "env1R", 0.25f }, { "env2A", 0.0039f },
            { "env2D", 0.393f }, { "env2S", 0.51f }, { "env2R", 0.17f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.119f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.405f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.351f }, { "delayMix", 0.252f }, { "delayTime", 303.5f }, { "delayFeedback", 0.396f },
            { "reverbMix", 0.343f }, { "reverbDecay", 3.77f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 8.0f },
            { "hypersaw_detune", 0.447f }, { "hypersaw_sub_mix", 0.315f }
        }
    });

    // 306: Electric Ripper
    presets.push_back({
        "Electric Ripper", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.626f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.683f }, { "osc2Semi", 7.0f }, { "osc2Fine", -8.884f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.499f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1401f }, { "filter1Model", 0.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 4277.3f }, { "filter1Res", 0.409f }, { "filter1EnvAmt", 0.407f },
            { "filter1Drive", 0.425f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 6.1f }, { "env1A", 0.0076f },
            { "env1D", 0.276f }, { "env1S", 0.59f }, { "env1R", 0.253f }, { "env2A", 0.0199f },
            { "env2D", 0.284f }, { "env2S", 0.51f }, { "env2R", 0.217f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.143f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.448f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.255f }, { "delayMix", 0.222f }, { "delayTime", 292.3f }, { "delayFeedback", 0.419f },
            { "reverbMix", 0.216f }, { "reverbDecay", 3.65f }
        }
    });

    // 307: Legato Breeze
    presets.push_back({
        "Legato Breeze", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.45f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.774f }, { "osc2Semi", 0.0f }, { "osc2Fine", 0.511f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1617f }, { "filter1Model", 14.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 2835.6f }, { "filter1Res", 0.35f }, { "filter1EnvAmt", 0.315f },
            { "filter1Drive", 0.29f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.31f }, { "env1A", 0.0135f },
            { "env1D", 0.539f }, { "env1S", 0.57f }, { "env1R", 0.317f }, { "env2A", 0.0029f },
            { "env2D", 0.192f }, { "env2S", 0.44f }, { "env2R", 0.233f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.126f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.394f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.252f }, { "delayMix", 0.311f }, { "delayTime", 412.9f }, { "delayFeedback", 0.459f },
            { "reverbMix", 0.199f }, { "reverbDecay", 2.34f }
        }
    });

    // 308: Neon Voice Box
    presets.push_back({
        "Neon Voice Box", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.386f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.37f }, { "unisonSpread", 0.843f },
            { "osc2Mix", 0.641f }, { "osc2Semi", 12.0f }, { "osc2Fine", 3.047f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0708f }, { "filter1Model", 16.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 2983.6f }, { "filter1Res", 0.477f }, { "filter1EnvAmt", 0.546f },
            { "filter1Drive", 0.376f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.3f }, { "env1A", 0.0206f },
            { "env1D", 0.265f }, { "env1S", 0.78f }, { "env1R", 0.304f }, { "env2A", 0.0053f },
            { "env2D", 0.399f }, { "env2S", 0.52f }, { "env2R", 0.19f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.188f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.443f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.358f }, { "delayMix", 0.184f }, { "delayTime", 416.8f }, { "delayFeedback", 0.328f },
            { "reverbMix", 0.335f }, { "reverbDecay", 3.78f }, { "wt_formant_shift", -0.325f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1456.3f }, { "filter2Res", 0.627f }
        }
    });

    // 309: Overdriven Alarm
    presets.push_back({
        "Overdriven Alarm", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.268f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.714f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.332f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1987f }, { "filter1Model", 8.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 4163.8f }, { "filter1Res", 0.778f }, { "filter1EnvAmt", 0.562f },
            { "filter1Drive", 0.707f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.55f }, { "env1A", 0.0221f },
            { "env1D", 0.274f }, { "env1S", 0.73f }, { "env1R", 0.206f }, { "env2A", 0.016f },
            { "env2D", 0.334f }, { "env2S", 0.27f }, { "env2R", 0.223f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.147f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.497f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.324f }, { "delayTime", 363.6f }, { "delayFeedback", 0.333f },
            { "reverbMix", 0.205f }, { "reverbDecay", 2.92f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.676f },
            { "ringModMix", 0.226f }
        }
    });

    // 310: Ultraviolet Saw Lead
    presets.push_back({
        "Ultraviolet Saw Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.65f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.429f }, { "unisonSpread", 0.792f },
            { "osc2Mix", 0.819f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.836f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 6.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 9349.1f }, { "filter1Res", 0.208f }, { "filter1EnvAmt", 0.396f },
            { "filter1Drive", 0.413f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.39f }, { "env1A", 0.0222f },
            { "env1D", 0.544f }, { "env1S", 0.67f }, { "env1R", 0.312f }, { "env2A", 0.011f },
            { "env2D", 0.244f }, { "env2S", 0.2f }, { "env2R", 0.271f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.111f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.444f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.287f }, { "delayMix", 0.222f }, { "delayTime", 314.5f }, { "delayFeedback", 0.309f },
            { "reverbMix", 0.295f }, { "reverbDecay", 3.19f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 8.0f },
            { "hypersaw_detune", 0.383f }, { "hypersaw_sub_mix", 0.27f }
        }
    });

    // 311: Biting Sync Lead
    presets.push_back({
        "Biting Sync Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.216f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.758f }, { "osc2Semi", 7.0f }, { "osc2Fine", -3.061f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.316f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1173f }, { "filter1Model", 3.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3774.2f }, { "filter1Res", 0.371f }, { "filter1EnvAmt", 0.626f },
            { "filter1Drive", 0.377f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.99f }, { "env1A", 0.0091f },
            { "env1D", 0.243f }, { "env1S", 0.66f }, { "env1R", 0.17f }, { "env2A", 0.0036f },
            { "env2D", 0.429f }, { "env2S", 0.4f }, { "env2R", 0.205f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.211f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.536f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.19f }, { "delayMix", 0.288f }, { "delayTime", 400.4f }, { "delayFeedback", 0.434f },
            { "reverbMix", 0.222f }, { "reverbDecay", 1.86f }
        }
    });

    // 312: Liquid Breeze
    presets.push_back({
        "Liquid Breeze", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.249f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.799f }, { "osc2Semi", 0.0f }, { "osc2Fine", 11.187f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2363f }, { "filter1Model", 14.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3263.7f }, { "filter1Res", 0.451f }, { "filter1EnvAmt", 0.262f },
            { "filter1Drive", 0.312f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 6.08f }, { "env1A", 0.0184f },
            { "env1D", 0.372f }, { "env1S", 0.72f }, { "env1R", 0.294f }, { "env2A", 0.0143f },
            { "env2D", 0.372f }, { "env2S", 0.3f }, { "env2R", 0.272f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.159f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.437f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.267f }, { "delayMix", 0.266f }, { "delayTime", 331.4f }, { "delayFeedback", 0.286f },
            { "reverbMix", 0.37f }, { "reverbDecay", 3.27f }
        }
    });

    // 313: Cyber Siren
    presets.push_back({
        "Cyber Siren", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.446f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.376f }, { "unisonSpread", 0.878f },
            { "osc2Mix", 0.57f }, { "osc2Semi", 12.0f }, { "osc2Fine", -7.288f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.092f }, { "filter1Model", 16.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 3511.9f }, { "filter1Res", 0.507f }, { "filter1EnvAmt", 0.383f },
            { "filter1Drive", 0.383f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.07f }, { "env1A", 0.0111f },
            { "env1D", 0.274f }, { "env1S", 0.62f }, { "env1R", 0.267f }, { "env2A", 0.0083f },
            { "env2D", 0.357f }, { "env2S", 0.22f }, { "env2R", 0.175f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.186f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.504f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.268f }, { "delayMix", 0.292f }, { "delayTime", 356.8f }, { "delayFeedback", 0.31f },
            { "reverbMix", 0.326f }, { "reverbDecay", 3.44f }, { "wt_formant_shift", 0.054f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1707.6f }, { "filter2Res", 0.56f }
        }
    });

    // 314: Dystopian Noise Lead
    presets.push_back({
        "Dystopian Noise Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.429f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.67f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.143f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.169f }, { "filter1Model", 15.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 1714.7f }, { "filter1Res", 0.548f }, { "filter1EnvAmt", 0.572f },
            { "filter1Drive", 0.751f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.87f }, { "env1A", 0.0082f },
            { "env1D", 0.517f }, { "env1S", 0.76f }, { "env1R", 0.264f }, { "env2A", 0.0101f },
            { "env2D", 0.202f }, { "env2S", 0.47f }, { "env2R", 0.258f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.177f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.414f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.216f }, { "delayTime", 364.3f }, { "delayFeedback", 0.343f },
            { "reverbMix", 0.359f }, { "reverbDecay", 2.03f }, { "distortionType", 6.0f }, { "distortionIntensity", 0.502f },
            { "ringModMix", 0.193f }
        }
    });

    // 315: Ultraviolet Tearer
    presets.push_back({
        "Ultraviolet Tearer", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.536f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.308f }, { "unisonSpread", 0.864f },
            { "osc2Mix", 0.766f }, { "osc2Semi", 0.0f }, { "osc2Fine", -3.44f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 6.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 8375.2f }, { "filter1Res", 0.337f }, { "filter1EnvAmt", 0.293f },
            { "filter1Drive", 0.224f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.73f }, { "env1A", 0.0208f },
            { "env1D", 0.363f }, { "env1S", 0.82f }, { "env1R", 0.249f }, { "env2A", 0.015f },
            { "env2D", 0.213f }, { "env2S", 0.32f }, { "env2R", 0.193f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.154f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.482f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.255f }, { "delayMix", 0.271f }, { "delayTime", 308.3f }, { "delayFeedback", 0.322f },
            { "reverbMix", 0.264f }, { "reverbDecay", 2.73f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 8.0f },
            { "hypersaw_detune", 0.383f }, { "hypersaw_sub_mix", 0.236f }
        }
    });

    // 316: Voltage Prophet Lead
    presets.push_back({
        "Voltage Prophet Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.205f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.588f }, { "osc2Semi", 7.0f }, { "osc2Fine", 0.226f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.519f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1154f }, { "filter1Model", 3.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 5553.3f }, { "filter1Res", 0.422f }, { "filter1EnvAmt", 0.642f },
            { "filter1Drive", 0.516f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.67f }, { "env1A", 0.0083f },
            { "env1D", 0.292f }, { "env1S", 0.59f }, { "env1R", 0.33f }, { "env2A", 0.0027f },
            { "env2D", 0.257f }, { "env2S", 0.39f }, { "env2R", 0.178f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.175f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.547f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.377f }, { "delayMix", 0.269f }, { "delayTime", 402.0f }, { "delayFeedback", 0.438f },
            { "reverbMix", 0.192f }, { "reverbDecay", 3.59f }
        }
    });

    // 317: Classic Glide
    presets.push_back({
        "Classic Glide", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.276f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.758f }, { "osc2Semi", 0.0f }, { "osc2Fine", 11.213f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1945f }, { "filter1Model", 14.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 4342.8f }, { "filter1Res", 0.305f }, { "filter1EnvAmt", 0.372f },
            { "filter1Drive", 0.323f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 6.17f }, { "env1A", 0.0158f },
            { "env1D", 0.485f }, { "env1S", 0.82f }, { "env1R", 0.295f }, { "env2A", 0.0187f },
            { "env2D", 0.193f }, { "env2S", 0.52f }, { "env2R", 0.259f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.193f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.425f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.279f }, { "delayMix", 0.299f }, { "delayTime", 369.2f }, { "delayFeedback", 0.293f },
            { "reverbMix", 0.228f }, { "reverbDecay", 3.19f }
        }
    });

    // 318: Choir Siren
    presets.push_back({
        "Choir Siren", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.28f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.423f }, { "unisonSpread", 0.743f },
            { "osc2Mix", 0.788f }, { "osc2Semi", 0.0f }, { "osc2Fine", -3.72f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.1009f }, { "filter1Model", 16.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 4433.4f }, { "filter1Res", 0.308f }, { "filter1EnvAmt", 0.473f },
            { "filter1Drive", 0.417f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.23f }, { "env1A", 0.0226f },
            { "env1D", 0.242f }, { "env1S", 0.66f }, { "env1R", 0.143f }, { "env2A", 0.016f },
            { "env2D", 0.341f }, { "env2S", 0.49f }, { "env2R", 0.129f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.161f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.432f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.318f }, { "delayMix", 0.188f }, { "delayTime", 371.1f }, { "delayFeedback", 0.43f },
            { "reverbMix", 0.364f }, { "reverbDecay", 2.76f }, { "wt_formant_shift", -0.26f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1120.6f }, { "filter2Res", 0.529f }
        }
    });

    // 319: Brutal Crusher
    presets.push_back({
        "Brutal Crusher", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.41f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.666f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.411f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1726f }, { "filter1Model", 15.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3426.9f }, { "filter1Res", 0.707f }, { "filter1EnvAmt", 0.466f },
            { "filter1Drive", 0.679f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.31f }, { "env1A", 0.0111f },
            { "env1D", 0.322f }, { "env1S", 0.61f }, { "env1R", 0.28f }, { "env2A", 0.0041f },
            { "env2D", 0.254f }, { "env2S", 0.29f }, { "env2R", 0.212f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.205f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.467f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.301f }, { "delayTime", 334.3f }, { "delayFeedback", 0.348f },
            { "reverbMix", 0.193f }, { "reverbDecay", 3.63f }, { "distortionType", 8.0f }, { "distortionIntensity", 0.47f },
            { "ringModMix", 0.148f }
        }
    });

    // 320: Trance Wave Lead
    presets.push_back({
        "Trance Wave Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.23f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.435f }, { "unisonSpread", 0.692f },
            { "osc2Mix", 0.798f }, { "osc2Semi", 12.0f }, { "osc2Fine", 11.919f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 6.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 4621.8f }, { "filter1Res", 0.216f }, { "filter1EnvAmt", 0.379f },
            { "filter1Drive", 0.376f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.92f }, { "env1A", 0.0144f },
            { "env1D", 0.382f }, { "env1S", 0.68f }, { "env1R", 0.295f }, { "env2A", 0.0041f },
            { "env2D", 0.416f }, { "env2S", 0.42f }, { "env2R", 0.166f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.146f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.529f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.201f }, { "delayMix", 0.246f }, { "delayTime", 261.3f }, { "delayFeedback", 0.347f },
            { "reverbMix", 0.342f }, { "reverbDecay", 2.15f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 8.0f },
            { "hypersaw_detune", 0.38f }, { "hypersaw_sub_mix", 0.212f }
        }
    });

    // 321: Screaming Edge
    presets.push_back({
        "Screaming Edge", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.377f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.778f }, { "osc2Semi", 7.0f }, { "osc2Fine", 2.425f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.371f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1289f }, { "filter1Model", 0.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3419.1f }, { "filter1Res", 0.509f }, { "filter1EnvAmt", 0.595f },
            { "filter1Drive", 0.358f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.82f }, { "env1A", 0.007f },
            { "env1D", 0.271f }, { "env1S", 0.86f }, { "env1R", 0.243f }, { "env2A", 0.0092f },
            { "env2D", 0.259f }, { "env2S", 0.41f }, { "env2R", 0.15f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.103f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.521f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.27f }, { "delayMix", 0.323f }, { "delayTime", 391.5f }, { "delayFeedback", 0.36f },
            { "reverbMix", 0.341f }, { "reverbDecay", 1.84f }
        }
    });

    // 322: Diva Lyric
    presets.push_back({
        "Diva Lyric", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.67f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.621f }, { "osc2Semi", 0.0f }, { "osc2Fine", 11.709f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1747f }, { "filter1Model", 14.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3708.4f }, { "filter1Res", 0.408f }, { "filter1EnvAmt", 0.366f },
            { "filter1Drive", 0.389f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.17f }, { "env1A", 0.024f },
            { "env1D", 0.344f }, { "env1S", 0.71f }, { "env1R", 0.225f }, { "env2A", 0.0158f },
            { "env2D", 0.259f }, { "env2S", 0.27f }, { "env2R", 0.267f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.21f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.537f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.243f }, { "delayMix", 0.316f }, { "delayTime", 346.4f }, { "delayFeedback", 0.288f },
            { "reverbMix", 0.256f }, { "reverbDecay", 2.28f }
        }
    });

    // 323: Prism Prism
    presets.push_back({
        "Prism Prism", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.264f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.388f }, { "unisonSpread", 0.748f },
            { "osc2Mix", 0.598f }, { "osc2Semi", 12.0f }, { "osc2Fine", -3.199f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.101f }, { "filter1Model", 9.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 4923.7f }, { "filter1Res", 0.411f }, { "filter1EnvAmt", 0.393f },
            { "filter1Drive", 0.32f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.94f }, { "env1A", 0.0215f },
            { "env1D", 0.491f }, { "env1S", 0.58f }, { "env1R", 0.143f }, { "env2A", 0.0044f },
            { "env2D", 0.369f }, { "env2S", 0.29f }, { "env2R", 0.189f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.158f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.393f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.22f }, { "delayMix", 0.239f }, { "delayTime", 316.8f }, { "delayFeedback", 0.292f },
            { "reverbMix", 0.223f }, { "reverbDecay", 2.19f }, { "wt_formant_shift", -0.065f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1248.4f }, { "filter2Res", 0.676f }
        }
    });

    // 324: Acid Noise Lead
    presets.push_back({
        "Acid Noise Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.431f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.674f }, { "osc2Semi", 12.0f }, { "osc2Fine", -1.253f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1291f }, { "filter1Model", 8.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3544.4f }, { "filter1Res", 0.661f }, { "filter1EnvAmt", 0.529f },
            { "filter1Drive", 0.557f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.64f }, { "env1A", 0.0024f },
            { "env1D", 0.527f }, { "env1S", 0.72f }, { "env1R", 0.15f }, { "env2A", 0.019f },
            { "env2D", 0.23f }, { "env2S", 0.43f }, { "env2R", 0.191f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.162f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.449f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.182f }, { "delayTime", 268.6f }, { "delayFeedback", 0.458f },
            { "reverbMix", 0.34f }, { "reverbDecay", 1.67f }, { "distortionType", 8.0f }, { "distortionIntensity", 0.669f },
            { "ringModMix", 0.314f }
        }
    });

    // 325: Euphoric Aurora
    presets.push_back({
        "Euphoric Aurora", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.643f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.32f }, { "unisonSpread", 0.91f },
            { "osc2Mix", 0.692f }, { "osc2Semi", 0.0f }, { "osc2Fine", 1.982f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 7.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 6836.6f }, { "filter1Res", 0.302f }, { "filter1EnvAmt", 0.282f },
            { "filter1Drive", 0.476f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.98f }, { "env1A", 0.0153f },
            { "env1D", 0.403f }, { "env1S", 0.68f }, { "env1R", 0.227f }, { "env2A", 0.0031f },
            { "env2D", 0.323f }, { "env2S", 0.44f }, { "env2R", 0.168f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.203f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.544f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.288f }, { "delayMix", 0.341f }, { "delayTime", 298.5f }, { "delayFeedback", 0.443f },
            { "reverbMix", 0.353f }, { "reverbDecay", 3.67f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 8.0f },
            { "hypersaw_detune", 0.389f }, { "hypersaw_sub_mix", 0.255f }
        }
    });

    // 326: Voltage Surge
    presets.push_back({
        "Voltage Surge", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.367f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.703f }, { "osc2Semi", 7.0f }, { "osc2Fine", -9.633f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.458f }, { "monoMode", 1.0f }, { "portamentoTime", 0.0993f }, { "filter1Model", 3.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 6303.4f }, { "filter1Res", 0.491f }, { "filter1EnvAmt", 0.461f },
            { "filter1Drive", 0.359f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 6.08f }, { "env1A", 0.013f },
            { "env1D", 0.282f }, { "env1S", 0.56f }, { "env1R", 0.26f }, { "env2A", 0.0086f },
            { "env2D", 0.258f }, { "env2S", 0.42f }, { "env2R", 0.249f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.107f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.577f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.25f }, { "delayMix", 0.222f }, { "delayTime", 306.4f }, { "delayFeedback", 0.295f },
            { "reverbMix", 0.194f }, { "reverbDecay", 3.46f }
        }
    });

    // 327: Vintage Tone
    presets.push_back({
        "Vintage Tone", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.51f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.557f }, { "osc2Semi", 0.0f }, { "osc2Fine", -8.311f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2761f }, { "filter1Model", 14.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3303.5f }, { "filter1Res", 0.413f }, { "filter1EnvAmt", 0.331f },
            { "filter1Drive", 0.334f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.03f }, { "env1A", 0.0164f },
            { "env1D", 0.296f }, { "env1S", 0.72f }, { "env1R", 0.185f }, { "env2A", 0.0046f },
            { "env2D", 0.286f }, { "env2S", 0.24f }, { "env2R", 0.247f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.216f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.577f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.392f }, { "delayMix", 0.33f }, { "delayTime", 321.0f }, { "delayFeedback", 0.315f },
            { "reverbMix", 0.21f }, { "reverbDecay", 3.46f }
        }
    });

    // 328: Morph Siren I
    presets.push_back({
        "Morph Siren I", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.261f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.265f }, { "unisonSpread", 0.851f },
            { "osc2Mix", 0.676f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.142f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0866f }, { "filter1Model", 9.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 3197.8f }, { "filter1Res", 0.356f }, { "filter1EnvAmt", 0.422f },
            { "filter1Drive", 0.498f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.87f }, { "env1A", 0.0128f },
            { "env1D", 0.528f }, { "env1S", 0.73f }, { "env1R", 0.227f }, { "env2A", 0.0044f },
            { "env2D", 0.388f }, { "env2S", 0.45f }, { "env2R", 0.238f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.132f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.568f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.327f }, { "delayMix", 0.212f }, { "delayTime", 343.1f }, { "delayFeedback", 0.374f },
            { "reverbMix", 0.3f }, { "reverbDecay", 3.02f }, { "wt_formant_shift", -0.343f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1441.7f }, { "filter2Res", 0.606f }
        }
    });

    // 329: Plasma Reactor
    presets.push_back({
        "Plasma Reactor", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.484f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.658f }, { "osc2Semi", 0.0f }, { "osc2Fine", -7.937f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1386f }, { "filter1Model", 8.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3073.8f }, { "filter1Res", 0.751f }, { "filter1EnvAmt", 0.65f },
            { "filter1Drive", 0.643f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.32f }, { "env1A", 0.0132f },
            { "env1D", 0.38f }, { "env1S", 0.56f }, { "env1R", 0.181f }, { "env2A", 0.0179f },
            { "env2D", 0.334f }, { "env2S", 0.38f }, { "env2R", 0.205f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.2f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.474f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.216f }, { "delayTime", 316.8f }, { "delayFeedback", 0.356f },
            { "reverbMix", 0.256f }, { "reverbDecay", 3.55f }, { "distortionType", 8.0f }, { "distortionIntensity", 0.512f },
            { "ringModMix", 0.275f }
        }
    });

    // 330: Super Supernova
    presets.push_back({
        "Super Supernova", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.467f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.343f }, { "unisonSpread", 0.715f },
            { "osc2Mix", 0.623f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.246f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 7.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3828.5f }, { "filter1Res", 0.207f }, { "filter1EnvAmt", 0.44f },
            { "filter1Drive", 0.355f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.66f }, { "env1A", 0.0235f },
            { "env1D", 0.549f }, { "env1S", 0.76f }, { "env1R", 0.209f }, { "env2A", 0.0177f },
            { "env2D", 0.357f }, { "env2S", 0.25f }, { "env2R", 0.139f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.191f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.537f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.331f }, { "delayMix", 0.323f }, { "delayTime", 322.0f }, { "delayFeedback", 0.321f },
            { "reverbMix", 0.222f }, { "reverbDecay", 3.16f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 6.0f },
            { "hypersaw_detune", 0.488f }, { "hypersaw_sub_mix", 0.17f }
        }
    });

    // 331: Arena Ripper
    presets.push_back({
        "Arena Ripper", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.383f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.692f }, { "osc2Semi", 7.0f }, { "osc2Fine", -1.113f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.354f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1037f }, { "filter1Model", 0.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 4287.5f }, { "filter1Res", 0.459f }, { "filter1EnvAmt", 0.629f },
            { "filter1Drive", 0.476f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.16f }, { "env1A", 0.0082f },
            { "env1D", 0.439f }, { "env1S", 0.78f }, { "env1R", 0.338f }, { "env2A", 0.0045f },
            { "env2D", 0.388f }, { "env2S", 0.32f }, { "env2R", 0.154f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.139f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.406f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.382f }, { "delayMix", 0.283f }, { "delayTime", 284.4f }, { "delayFeedback", 0.422f },
            { "reverbMix", 0.272f }, { "reverbDecay", 2.98f }
        }
    });

    // 332: Smooth Theremin
    presets.push_back({
        "Smooth Theremin", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.563f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.63f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.972f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2279f }, { "filter1Model", 13.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3764.3f }, { "filter1Res", 0.326f }, { "filter1EnvAmt", 0.401f },
            { "filter1Drive", 0.346f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 6.04f }, { "env1A", 0.0102f },
            { "env1D", 0.381f }, { "env1S", 0.56f }, { "env1R", 0.307f }, { "env2A", 0.0073f },
            { "env2D", 0.218f }, { "env2S", 0.28f }, { "env2R", 0.216f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.126f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.382f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.33f }, { "delayMix", 0.276f }, { "delayTime", 417.9f }, { "delayFeedback", 0.426f },
            { "reverbMix", 0.303f }, { "reverbDecay", 2.75f }
        }
    });

    // 333: Morph Hook
    presets.push_back({
        "Morph Hook", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.274f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.406f }, { "unisonSpread", 0.768f },
            { "osc2Mix", 0.663f }, { "osc2Semi", 0.0f }, { "osc2Fine", 2.163f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0803f }, { "filter1Model", 16.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 3146.3f }, { "filter1Res", 0.488f }, { "filter1EnvAmt", 0.567f },
            { "filter1Drive", 0.291f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 6.05f }, { "env1A", 0.0205f },
            { "env1D", 0.277f }, { "env1S", 0.64f }, { "env1R", 0.162f }, { "env2A", 0.0198f },
            { "env2D", 0.362f }, { "env2S", 0.4f }, { "env2R", 0.161f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.138f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.486f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.369f }, { "delayMix", 0.29f }, { "delayTime", 400.3f }, { "delayFeedback", 0.455f },
            { "reverbMix", 0.34f }, { "reverbDecay", 2.46f }, { "wt_formant_shift", 0.057f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1619.1f }, { "filter2Res", 0.605f }
        }
    });

    // 334: Grime Alarm
    presets.push_back({
        "Grime Alarm", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.239f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.555f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.95f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1582f }, { "filter1Model", 8.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 2460.6f }, { "filter1Res", 0.734f }, { "filter1EnvAmt", 0.58f },
            { "filter1Drive", 0.807f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.97f }, { "env1A", 0.0192f },
            { "env1D", 0.376f }, { "env1S", 0.86f }, { "env1R", 0.229f }, { "env2A", 0.0165f },
            { "env2D", 0.258f }, { "env2S", 0.31f }, { "env2R", 0.191f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.169f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.393f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.204f }, { "delayTime", 288.0f }, { "delayFeedback", 0.29f },
            { "reverbMix", 0.23f }, { "reverbDecay", 2.99f }, { "distortionType", 8.0f }, { "distortionIntensity", 0.409f },
            { "ringModMix", 0.274f }
        }
    });

    // 335: Solar Beam I
    presets.push_back({
        "Solar Beam I", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.209f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.345f }, { "unisonSpread", 0.795f },
            { "osc2Mix", 0.755f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.346f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 6.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 6088.5f }, { "filter1Res", 0.224f }, { "filter1EnvAmt", 0.488f },
            { "filter1Drive", 0.351f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.37f }, { "env1A", 0.0235f },
            { "env1D", 0.357f }, { "env1S", 0.6f }, { "env1R", 0.279f }, { "env2A", 0.0047f },
            { "env2D", 0.315f }, { "env2S", 0.44f }, { "env2R", 0.145f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.155f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.573f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.394f }, { "delayMix", 0.299f }, { "delayTime", 282.5f }, { "delayFeedback", 0.431f },
            { "reverbMix", 0.187f }, { "reverbDecay", 3.46f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 6.0f },
            { "hypersaw_detune", 0.33f }, { "hypersaw_sub_mix", 0.333f }
        }
    });

    // 336: Cutting Stinger
    presets.push_back({
        "Cutting Stinger", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.505f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.607f }, { "osc2Semi", 7.0f }, { "osc2Fine", 2.594f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.49f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1638f }, { "filter1Model", 3.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 6472.7f }, { "filter1Res", 0.455f }, { "filter1EnvAmt", 0.463f },
            { "filter1Drive", 0.39f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.52f }, { "env1A", 0.0241f },
            { "env1D", 0.389f }, { "env1S", 0.65f }, { "env1R", 0.293f }, { "env2A", 0.0197f },
            { "env2D", 0.364f }, { "env2S", 0.38f }, { "env2R", 0.156f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.138f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.575f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.304f }, { "delayMix", 0.318f }, { "delayTime", 313.1f }, { "delayFeedback", 0.42f },
            { "reverbMix", 0.202f }, { "reverbDecay", 3.17f }
        }
    });

    // 337: Diva Breeze
    presets.push_back({
        "Diva Breeze", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.358f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.656f }, { "osc2Semi", 12.0f }, { "osc2Fine", 3.722f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2226f }, { "filter1Model", 13.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3849.6f }, { "filter1Res", 0.249f }, { "filter1EnvAmt", 0.359f },
            { "filter1Drive", 0.403f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.79f }, { "env1A", 0.0086f },
            { "env1D", 0.548f }, { "env1S", 0.71f }, { "env1R", 0.316f }, { "env2A", 0.0145f },
            { "env2D", 0.357f }, { "env2S", 0.29f }, { "env2R", 0.121f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.198f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.531f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.152f }, { "delayMix", 0.259f }, { "delayTime", 369.4f }, { "delayFeedback", 0.439f },
            { "reverbMix", 0.242f }, { "reverbDecay", 2.24f }
        }
    });

    // 338: Daft Talker
    presets.push_back({
        "Daft Talker", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.491f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.308f }, { "unisonSpread", 0.798f },
            { "osc2Mix", 0.619f }, { "osc2Semi", 0.0f }, { "osc2Fine", -4.035f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0677f }, { "filter1Model", 16.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 2914.2f }, { "filter1Res", 0.366f }, { "filter1EnvAmt", 0.475f },
            { "filter1Drive", 0.392f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.77f }, { "env1A", 0.0158f },
            { "env1D", 0.243f }, { "env1S", 0.84f }, { "env1R", 0.237f }, { "env2A", 0.0194f },
            { "env2D", 0.298f }, { "env2S", 0.43f }, { "env2R", 0.178f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.107f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.52f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.298f }, { "delayMix", 0.356f }, { "delayTime", 295.9f }, { "delayFeedback", 0.369f },
            { "reverbMix", 0.246f }, { "reverbDecay", 2.5f }, { "wt_formant_shift", -0.11f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1554.2f }, { "filter2Res", 0.584f }
        }
    });

    // 339: Acid Shredder
    presets.push_back({
        "Acid Shredder", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.578f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.828f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.891f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1784f }, { "filter1Model", 15.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 2804.1f }, { "filter1Res", 0.623f }, { "filter1EnvAmt", 0.536f },
            { "filter1Drive", 0.739f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 6.07f }, { "env1A", 0.0199f },
            { "env1D", 0.505f }, { "env1S", 0.79f }, { "env1R", 0.22f }, { "env2A", 0.015f },
            { "env2D", 0.391f }, { "env2S", 0.47f }, { "env2R", 0.189f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.149f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.381f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.239f }, { "delayTime", 388.3f }, { "delayFeedback", 0.397f },
            { "reverbMix", 0.22f }, { "reverbDecay", 3.16f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.572f },
            { "ringModMix", 0.296f }
        }
    });

    // 340: Nova Skyline
    presets.push_back({
        "Nova Skyline", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.651f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.378f }, { "unisonSpread", 0.904f },
            { "osc2Mix", 0.685f }, { "osc2Semi", 12.0f }, { "osc2Fine", -4.253f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 7.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 5442.2f }, { "filter1Res", 0.317f }, { "filter1EnvAmt", 0.52f },
            { "filter1Drive", 0.248f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.64f }, { "env1A", 0.0042f },
            { "env1D", 0.355f }, { "env1S", 0.84f }, { "env1R", 0.329f }, { "env2A", 0.0175f },
            { "env2D", 0.205f }, { "env2S", 0.41f }, { "env2R", 0.277f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.152f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.464f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.164f }, { "delayMix", 0.336f }, { "delayTime", 390.4f }, { "delayFeedback", 0.46f },
            { "reverbMix", 0.181f }, { "reverbDecay", 1.73f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 9.0f },
            { "hypersaw_detune", 0.357f }, { "hypersaw_sub_mix", 0.211f }
        }
    });

    // 341: Biting Laser Sync
    presets.push_back({
        "Biting Laser Sync", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.296f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.683f }, { "osc2Semi", 7.0f }, { "osc2Fine", 6.198f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.317f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1065f }, { "filter1Model", 0.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 2613.9f }, { "filter1Res", 0.388f }, { "filter1EnvAmt", 0.464f },
            { "filter1Drive", 0.313f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.8f }, { "env1A", 0.0178f },
            { "env1D", 0.39f }, { "env1S", 0.66f }, { "env1R", 0.254f }, { "env2A", 0.0172f },
            { "env2D", 0.248f }, { "env2S", 0.34f }, { "env2R", 0.252f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.175f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.39f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.157f }, { "delayMix", 0.339f }, { "delayTime", 331.4f }, { "delayFeedback", 0.292f },
            { "reverbMix", 0.339f }, { "reverbDecay", 1.71f }
        }
    });

    // 342: Singing Singer
    presets.push_back({
        "Singing Singer", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.302f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.763f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.742f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1663f }, { "filter1Model", 13.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 4221.1f }, { "filter1Res", 0.412f }, { "filter1EnvAmt", 0.37f },
            { "filter1Drive", 0.437f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.48f }, { "env1A", 0.0133f },
            { "env1D", 0.492f }, { "env1S", 0.69f }, { "env1R", 0.172f }, { "env2A", 0.0066f },
            { "env2D", 0.36f }, { "env2S", 0.37f }, { "env2R", 0.162f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.103f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.567f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.403f }, { "delayMix", 0.249f }, { "delayTime", 385.2f }, { "delayFeedback", 0.388f },
            { "reverbMix", 0.364f }, { "reverbDecay", 3.33f }
        }
    });

    // 343: Formant Siren
    presets.push_back({
        "Formant Siren", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.366f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.384f }, { "unisonSpread", 0.829f },
            { "osc2Mix", 0.599f }, { "osc2Semi", 0.0f }, { "osc2Fine", -3.492f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0643f }, { "filter1Model", 16.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 2228.0f }, { "filter1Res", 0.326f }, { "filter1EnvAmt", 0.4f },
            { "filter1Drive", 0.481f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.83f }, { "env1A", 0.0185f },
            { "env1D", 0.529f }, { "env1S", 0.66f }, { "env1R", 0.338f }, { "env2A", 0.0176f },
            { "env2D", 0.213f }, { "env2S", 0.18f }, { "env2R", 0.279f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.149f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.436f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.395f }, { "delayMix", 0.342f }, { "delayTime", 389.2f }, { "delayFeedback", 0.424f },
            { "reverbMix", 0.247f }, { "reverbDecay", 1.86f }, { "wt_formant_shift", 0.042f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1247.7f }, { "filter2Res", 0.66f }
        }
    });

    // 344: Nasty Crusher
    presets.push_back({
        "Nasty Crusher", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.413f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.752f }, { "osc2Semi", 0.0f }, { "osc2Fine", 1.183f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.113f }, { "filter1Model", 15.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 1822.1f }, { "filter1Res", 0.624f }, { "filter1EnvAmt", 0.425f },
            { "filter1Drive", 0.723f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.89f }, { "env1A", 0.0227f },
            { "env1D", 0.413f }, { "env1S", 0.76f }, { "env1R", 0.166f }, { "env2A", 0.0028f },
            { "env2D", 0.326f }, { "env2S", 0.48f }, { "env2R", 0.223f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.158f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.578f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.226f }, { "delayTime", 411.7f }, { "delayFeedback", 0.454f },
            { "reverbMix", 0.224f }, { "reverbDecay", 1.66f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.442f },
            { "ringModMix", 0.269f }
        }
    });

    // 345: Festival Aurora
    presets.push_back({
        "Festival Aurora", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.382f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.358f }, { "unisonSpread", 0.858f },
            { "osc2Mix", 0.689f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.526f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 7.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 8395.4f }, { "filter1Res", 0.293f }, { "filter1EnvAmt", 0.326f },
            { "filter1Drive", 0.45f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.04f }, { "env1A", 0.0064f },
            { "env1D", 0.386f }, { "env1S", 0.59f }, { "env1R", 0.347f }, { "env2A", 0.0091f },
            { "env2D", 0.269f }, { "env2S", 0.29f }, { "env2R", 0.137f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.106f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.54f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.414f }, { "delayMix", 0.191f }, { "delayTime", 397.9f }, { "delayFeedback", 0.342f },
            { "reverbMix", 0.23f }, { "reverbDecay", 1.81f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 7.0f },
            { "hypersaw_detune", 0.345f }, { "hypersaw_sub_mix", 0.203f }
        }
    });

    // 346: Rock Stinger
    presets.push_back({
        "Rock Stinger", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.525f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.781f }, { "osc2Semi", 7.0f }, { "osc2Fine", -1.209f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.304f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1047f }, { "filter1Model", 0.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 2973.7f }, { "filter1Res", 0.349f }, { "filter1EnvAmt", 0.544f },
            { "filter1Drive", 0.311f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.64f }, { "env1A", 0.0108f },
            { "env1D", 0.49f }, { "env1S", 0.87f }, { "env1R", 0.19f }, { "env2A", 0.0035f },
            { "env2D", 0.192f }, { "env2S", 0.39f }, { "env2R", 0.247f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.121f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.427f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.228f }, { "delayMix", 0.273f }, { "delayTime", 286.1f }, { "delayFeedback", 0.432f },
            { "reverbMix", 0.224f }, { "reverbDecay", 3.35f }
        }
    });

    // 347: Legato Curve
    presets.push_back({
        "Legato Curve", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.346f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.731f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.038f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2121f }, { "filter1Model", 14.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 2402.6f }, { "filter1Res", 0.339f }, { "filter1EnvAmt", 0.378f },
            { "filter1Drive", 0.27f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.36f }, { "env1A", 0.0045f },
            { "env1D", 0.355f }, { "env1S", 0.79f }, { "env1R", 0.148f }, { "env2A", 0.0161f },
            { "env2D", 0.224f }, { "env2S", 0.32f }, { "env2R", 0.185f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.148f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.432f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.177f }, { "delayMix", 0.309f }, { "delayTime", 329.2f }, { "delayFeedback", 0.364f },
            { "reverbMix", 0.357f }, { "reverbDecay", 2.02f }
        }
    });

    // 348: Vocal Formant Lead
    presets.push_back({
        "Vocal Formant Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.341f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.248f }, { "unisonSpread", 0.85f },
            { "osc2Mix", 0.695f }, { "osc2Semi", 0.0f }, { "osc2Fine", -4.672f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0966f }, { "filter1Model", 16.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 2500.5f }, { "filter1Res", 0.408f }, { "filter1EnvAmt", 0.512f },
            { "filter1Drive", 0.465f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.68f }, { "env1A", 0.0083f },
            { "env1D", 0.354f }, { "env1S", 0.66f }, { "env1R", 0.243f }, { "env2A", 0.0114f },
            { "env2D", 0.424f }, { "env2S", 0.31f }, { "env2R", 0.139f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.121f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.532f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.358f }, { "delayMix", 0.318f }, { "delayTime", 411.2f }, { "delayFeedback", 0.399f },
            { "reverbMix", 0.264f }, { "reverbDecay", 2.96f }, { "wt_formant_shift", 0.267f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1462.7f }, { "filter2Res", 0.56f }
        }
    });

    // 349: Plasma Shredder
    presets.push_back({
        "Plasma Shredder", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.211f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.604f }, { "osc2Semi", 12.0f }, { "osc2Fine", -11.997f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1694f }, { "filter1Model", 8.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3618.7f }, { "filter1Res", 0.54f }, { "filter1EnvAmt", 0.632f },
            { "filter1Drive", 0.74f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.39f }, { "env1A", 0.014f },
            { "env1D", 0.291f }, { "env1S", 0.69f }, { "env1R", 0.182f }, { "env2A", 0.0177f },
            { "env2D", 0.396f }, { "env2S", 0.49f }, { "env2R", 0.149f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.184f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.433f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.225f }, { "delayTime", 349.8f }, { "delayFeedback", 0.456f },
            { "reverbMix", 0.249f }, { "reverbDecay", 1.89f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.631f },
            { "ringModMix", 0.257f }
        }
    });

    // 350: Stadium Wave Lead
    presets.push_back({
        "Stadium Wave Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.297f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.277f }, { "unisonSpread", 0.696f },
            { "osc2Mix", 0.823f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.065f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 7.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3877.4f }, { "filter1Res", 0.227f }, { "filter1EnvAmt", 0.303f },
            { "filter1Drive", 0.428f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.73f }, { "env1A", 0.0039f },
            { "env1D", 0.26f }, { "env1S", 0.63f }, { "env1R", 0.321f }, { "env2A", 0.0096f },
            { "env2D", 0.265f }, { "env2S", 0.23f }, { "env2R", 0.192f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.176f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.557f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.383f }, { "delayMix", 0.319f }, { "delayTime", 396.7f }, { "delayFeedback", 0.379f },
            { "reverbMix", 0.334f }, { "reverbDecay", 2.66f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 8.0f },
            { "hypersaw_detune", 0.461f }, { "hypersaw_sub_mix", 0.215f }
        }
    });

    // 351: Cutting Blade
    presets.push_back({
        "Cutting Blade", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.544f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.834f }, { "osc2Semi", 7.0f }, { "osc2Fine", -3.562f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.319f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1242f }, { "filter1Model", 3.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 5902.0f }, { "filter1Res", 0.479f }, { "filter1EnvAmt", 0.568f },
            { "filter1Drive", 0.49f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 6.08f }, { "env1A", 0.0057f },
            { "env1D", 0.268f }, { "env1S", 0.7f }, { "env1R", 0.212f }, { "env2A", 0.0103f },
            { "env2D", 0.194f }, { "env2S", 0.46f }, { "env2R", 0.158f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.12f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.432f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.259f }, { "delayMix", 0.208f }, { "delayTime", 410.0f }, { "delayFeedback", 0.296f },
            { "reverbMix", 0.203f }, { "reverbDecay", 3.44f }
        }
    });

    // 352: Diva Curve
    presets.push_back({
        "Diva Curve", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.54f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.686f }, { "osc2Semi", 0.0f }, { "osc2Fine", -8.232f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2072f }, { "filter1Model", 13.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 2987.2f }, { "filter1Res", 0.443f }, { "filter1EnvAmt", 0.361f },
            { "filter1Drive", 0.363f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.06f }, { "env1A", 0.0091f },
            { "env1D", 0.444f }, { "env1S", 0.6f }, { "env1R", 0.153f }, { "env2A", 0.017f },
            { "env2D", 0.201f }, { "env2S", 0.41f }, { "env2R", 0.276f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.158f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.515f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.368f }, { "delayMix", 0.309f }, { "delayTime", 299.6f }, { "delayFeedback", 0.397f },
            { "reverbMix", 0.296f }, { "reverbDecay", 2.65f }
        }
    });

    // 353: Harmonic Formant Lead
    presets.push_back({
        "Harmonic Formant Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.288f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.373f }, { "unisonSpread", 0.857f },
            { "osc2Mix", 0.554f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.63f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.06f }, { "filter1Model", 16.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 2421.8f }, { "filter1Res", 0.45f }, { "filter1EnvAmt", 0.508f },
            { "filter1Drive", 0.366f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.13f }, { "env1A", 0.0062f },
            { "env1D", 0.332f }, { "env1S", 0.7f }, { "env1R", 0.182f }, { "env2A", 0.0147f },
            { "env2D", 0.22f }, { "env2S", 0.39f }, { "env2R", 0.171f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.142f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.473f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.373f }, { "delayMix", 0.35f }, { "delayTime", 406.1f }, { "delayFeedback", 0.324f },
            { "reverbMix", 0.195f }, { "reverbDecay", 2.85f }, { "wt_formant_shift", -0.337f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1619.3f }, { "filter2Res", 0.529f }
        }
    });

    // 354: Distorted Wreck
    presets.push_back({
        "Distorted Wreck", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.184f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.766f }, { "osc2Semi", 0.0f }, { "osc2Fine", 2.377f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.2042f }, { "filter1Model", 15.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3836.2f }, { "filter1Res", 0.594f }, { "filter1EnvAmt", 0.512f },
            { "filter1Drive", 0.822f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.8f }, { "env1A", 0.015f },
            { "env1D", 0.393f }, { "env1S", 0.79f }, { "env1R", 0.208f }, { "env2A", 0.003f },
            { "env2D", 0.227f }, { "env2S", 0.38f }, { "env2R", 0.201f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.164f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.555f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.299f }, { "delayTime", 265.7f }, { "delayFeedback", 0.409f },
            { "reverbMix", 0.183f }, { "reverbDecay", 2.07f }, { "distortionType", 6.0f }, { "distortionIntensity", 0.626f },
            { "ringModMix", 0.291f }
        }
    });

    // 355: Festival Stack
    presets.push_back({
        "Festival Stack", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.289f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.392f }, { "unisonSpread", 0.896f },
            { "osc2Mix", 0.591f }, { "osc2Semi", 0.0f }, { "osc2Fine", -8.551f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0f }, { "filter1Model", 7.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 7787.0f }, { "filter1Res", 0.245f }, { "filter1EnvAmt", 0.433f },
            { "filter1Drive", 0.227f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.14f }, { "env1A", 0.017f },
            { "env1D", 0.504f }, { "env1S", 0.87f }, { "env1R", 0.27f }, { "env2A", 0.0193f },
            { "env2D", 0.448f }, { "env2S", 0.47f }, { "env2R", 0.183f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.136f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.539f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.29f }, { "delayMix", 0.259f }, { "delayTime", 270.5f }, { "delayFeedback", 0.351f },
            { "reverbMix", 0.243f }, { "reverbDecay", 1.73f }, { "hypersaw_enable", 1.0f }, { "hypersaw_density", 9.0f },
            { "hypersaw_detune", 0.472f }, { "hypersaw_sub_mix", 0.331f }
        }
    });

    // 356: Sharp Sync Lead
    presets.push_back({
        "Sharp Sync Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.352f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.748f }, { "osc2Semi", 7.0f }, { "osc2Fine", -4.509f }, { "oscSync", 1.0f },
            { "xmodEnv2Pitch", 0.489f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1165f }, { "filter1Model", 0.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 5790.4f }, { "filter1Res", 0.452f }, { "filter1EnvAmt", 0.617f },
            { "filter1Drive", 0.467f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.77f }, { "env1A", 0.0077f },
            { "env1D", 0.358f }, { "env1S", 0.79f }, { "env1R", 0.348f }, { "env2A", 0.0198f },
            { "env2D", 0.189f }, { "env2S", 0.23f }, { "env2R", 0.129f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.193f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.418f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.405f }, { "delayMix", 0.188f }, { "delayTime", 307.0f }, { "delayFeedback", 0.371f },
            { "reverbMix", 0.352f }, { "reverbDecay", 3.49f }
        }
    });

    // 357: Diva Curve I
    presets.push_back({
        "Diva Curve I", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.235f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.728f }, { "osc2Semi", 0.0f }, { "osc2Fine", 1.306f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.205f }, { "filter1Model", 13.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 2590.7f }, { "filter1Res", 0.377f }, { "filter1EnvAmt", 0.33f },
            { "filter1Drive", 0.258f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.81f }, { "env1A", 0.0121f },
            { "env1D", 0.242f }, { "env1S", 0.76f }, { "env1R", 0.157f }, { "env2A", 0.0039f },
            { "env2D", 0.23f }, { "env2S", 0.3f }, { "env2R", 0.227f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.189f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.488f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.203f }, { "delayMix", 0.336f }, { "delayTime", 305.9f }, { "delayFeedback", 0.432f },
            { "reverbMix", 0.288f }, { "reverbDecay", 3.05f }
        }
    });

    // 358: Daft Call
    presets.push_back({
        "Daft Call", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 6.0f },
            { "wavePos", 0.516f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.381f }, { "unisonSpread", 0.744f },
            { "osc2Mix", 0.806f }, { "osc2Semi", 0.0f }, { "osc2Fine", 3.069f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 0.0f }, { "portamentoTime", 0.0565f }, { "filter1Model", 16.0f },
            { "filterRouting", 1.0f }, { "filter1Cutoff", 3764.4f }, { "filter1Res", 0.52f }, { "filter1EnvAmt", 0.365f },
            { "filter1Drive", 0.424f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 6.19f }, { "env1A", 0.0078f },
            { "env1D", 0.259f }, { "env1S", 0.74f }, { "env1R", 0.29f }, { "env2A", 0.0104f },
            { "env2D", 0.323f }, { "env2S", 0.2f }, { "env2R", 0.166f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.178f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.486f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.298f }, { "delayMix", 0.239f }, { "delayTime", 409.2f }, { "delayFeedback", 0.282f },
            { "reverbMix", 0.273f }, { "reverbDecay", 2.72f }, { "wt_formant_shift", 0.067f }, { "filter2Mode", 8.0f },
            { "filter2Cutoff", 1101.0f }, { "filter2Res", 0.621f }
        }
    });

    // 359: Dystopian Wreck
    presets.push_back({
        "Dystopian Wreck", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.206f }, { "unisonVoices", 0.0f }, { "unisonDetune", 0.0f }, { "unisonSpread", 0.25f },
            { "osc2Mix", 0.838f }, { "osc2Semi", 0.0f }, { "osc2Fine", -4.979f }, { "oscSync", 0.0f },
            { "xmodEnv2Pitch", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.1936f }, { "filter1Model", 8.0f },
            { "filterRouting", 0.0f }, { "filter1Cutoff", 3607.2f }, { "filter1Res", 0.564f }, { "filter1EnvAmt", 0.648f },
            { "filter1Drive", 0.619f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.77f }, { "env1A", 0.0181f },
            { "env1D", 0.266f }, { "env1S", 0.56f }, { "env1R", 0.335f }, { "env2A", 0.0038f },
            { "env2D", 0.203f }, { "env2S", 0.51f }, { "env2R", 0.24f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.144f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.498f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.263f }, { "delayTime", 406.4f }, { "delayFeedback", 0.344f },
            { "reverbMix", 0.336f }, { "reverbDecay", 3.62f }, { "distortionType", 8.0f }, { "distortionIntensity", 0.57f },
            { "ringModMix", 0.171f }
        }
    });

}

} // namespace Redtails::Synth
