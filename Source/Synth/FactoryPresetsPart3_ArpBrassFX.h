#pragma once
#include <JuceHeader.h>
#include <vector>
#include <map>

namespace Redtails::Synth {

// HyperION16 Mega Bank Part 3: 65 Arp / Seq + 45 Brass + 45 FX / Atmos (155 Presets, Indices 615-769)
inline void appendFactoryPresetsPart3_ArpBrassFX(std::vector<FactoryPreset>& presets)
{
    presets.reserve(presets.size() + 155);

    // 615: Motorik Grid
    presets.push_back({
        "Motorik Grid", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.411f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.182f }, { "unisonSpread", 0.777f },
            { "osc2Mix", 0.669f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.872f }, { "subMix", 0.484f },
            { "subShape", 1.0f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 771.6f }, { "filter1Res", 0.518f },
            { "filter1EnvAmt", 0.519f }, { "filter1Drive", 0.221f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.142f }, { "arpNoteLength", 0.455f }, { "env1A", 0.0027f },
            { "env1D", 0.226f }, { "env1S", 0.13f }, { "env1R", 0.146f }, { "env2A", 0.0039f },
            { "env2D", 0.238f }, { "env2S", 0.06f }, { "env2R", 0.107f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.488f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.431f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.282f }, { "delayMix", 0.326f }, { "delayTime", 384.3f }, { "delayFeedback", 0.349f },
            { "reverbMix", 0.297f }, { "reverbDecay", 2.39f }
        }
    });

    // 616: Astral Wave
    presets.push_back({
        "Astral Wave", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.411f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.206f }, { "unisonSpread", 0.894f },
            { "osc2Mix", 0.76f }, { "osc2Semi", 12.0f }, { "osc2Fine", -3.149f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 1638.8f }, { "filter1Res", 0.276f },
            { "filter1EnvAmt", 0.483f }, { "filter1Drive", 0.374f }, { "arpMode", 3.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.096f }, { "arpNoteLength", 0.385f }, { "env1A", 0.001f },
            { "env1D", 0.185f }, { "env1S", 0.1f }, { "env1R", 0.183f }, { "env2A", 0.0024f },
            { "env2D", 0.21f }, { "env2S", 0.03f }, { "env2R", 0.145f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.464f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.363f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.292f }, { "delayMix", 0.309f }, { "delayTime", 371.8f }, { "delayFeedback", 0.343f },
            { "reverbMix", 0.295f }, { "reverbDecay", 3.84f }
        }
    });

    // 617: Dream Droplets
    presets.push_back({
        "Dream Droplets", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.419f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.289f }, { "unisonSpread", 0.791f },
            { "osc2Mix", 0.762f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.827f }, { "subMix", 0.373f },
            { "subShape", 1.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 3148.6f }, { "filter1Res", 0.403f },
            { "filter1EnvAmt", 0.557f }, { "filter1Drive", 0.403f }, { "arpMode", 5.0f }, { "arpRate", 3.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.159f }, { "arpNoteLength", 0.618f }, { "env1A", 0.0032f },
            { "env1D", 0.245f }, { "env1S", 0.07f }, { "env1R", 0.168f }, { "env2A", 0.0034f },
            { "env2D", 0.148f }, { "env2S", 0.05f }, { "env2R", 0.09f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.451f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.403f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.189f }, { "delayMix", 0.36f }, { "delayTime", 253.0f }, { "delayFeedback", 0.374f },
            { "reverbMix", 0.206f }, { "reverbDecay", 3.0f }
        }
    });

    // 618: 16th Ostinato
    presets.push_back({
        "16th Ostinato", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.521f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.248f }, { "unisonSpread", 0.833f },
            { "osc2Mix", 0.778f }, { "osc2Semi", 12.0f }, { "osc2Fine", -4.416f }, { "subMix", 0.376f },
            { "subShape", 1.0f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 1015.3f }, { "filter1Res", 0.474f },
            { "filter1EnvAmt", 0.615f }, { "filter1Drive", 0.295f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 1.0f }, { "arpSwing", 0.211f }, { "arpNoteLength", 0.38f }, { "env1A", 0.0032f },
            { "env1D", 0.186f }, { "env1S", 0.08f }, { "env1R", 0.12f }, { "env2A", 0.0029f },
            { "env2D", 0.185f }, { "env2S", 0.08f }, { "env2R", 0.137f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.518f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.415f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.244f }, { "delayMix", 0.293f }, { "delayTime", 302.7f }, { "delayFeedback", 0.443f },
            { "reverbMix", 0.218f }, { "reverbDecay", 2.29f }
        }
    });

    // 619: Rave Cascade
    presets.push_back({
        "Rave Cascade", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.458f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.292f }, { "unisonSpread", 0.689f },
            { "osc2Mix", 0.765f }, { "osc2Semi", 12.0f }, { "osc2Fine", 0.923f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 1324.1f }, { "filter1Res", 0.286f },
            { "filter1EnvAmt", 0.68f }, { "filter1Drive", 0.401f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.119f }, { "arpNoteLength", 0.486f }, { "env1A", 0.0018f },
            { "env1D", 0.248f }, { "env1S", 0.15f }, { "env1R", 0.119f }, { "env2A", 0.0026f },
            { "env2D", 0.204f }, { "env2S", 0.08f }, { "env2R", 0.158f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.516f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.414f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.201f }, { "delayMix", 0.416f }, { "delayTime", 344.1f }, { "delayFeedback", 0.419f },
            { "reverbMix", 0.345f }, { "reverbDecay", 3.77f }
        }
    });

    // 620: Celestial Mirage
    presets.push_back({
        "Celestial Mirage", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.54f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.21f }, { "unisonSpread", 0.661f },
            { "osc2Mix", 0.517f }, { "osc2Semi", 12.0f }, { "osc2Fine", 1.415f }, { "subMix", 0.364f },
            { "subShape", 1.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 1830.6f }, { "filter1Res", 0.457f },
            { "filter1EnvAmt", 0.669f }, { "filter1Drive", 0.326f }, { "arpMode", 3.0f }, { "arpRate", 3.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.098f }, { "arpNoteLength", 0.492f }, { "env1A", 0.0039f },
            { "env1D", 0.282f }, { "env1S", 0.06f }, { "env1R", 0.115f }, { "env2A", 0.0007f },
            { "env2D", 0.286f }, { "env2S", 0.02f }, { "env2R", 0.135f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.469f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.422f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.357f }, { "delayMix", 0.424f }, { "delayTime", 296.3f }, { "delayFeedback", 0.43f },
            { "reverbMix", 0.238f }, { "reverbDecay", 2.41f }
        }
    });

    // 621: Kraut Arp
    presets.push_back({
        "Kraut Arp", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.571f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.206f }, { "unisonSpread", 0.686f },
            { "osc2Mix", 0.774f }, { "osc2Semi", 12.0f }, { "osc2Fine", -5.262f }, { "subMix", 0.391f },
            { "subShape", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 589.3f }, { "filter1Res", 0.429f },
            { "filter1EnvAmt", 0.546f }, { "filter1Drive", 0.31f }, { "arpMode", 4.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 1.0f }, { "arpSwing", 0.069f }, { "arpNoteLength", 0.586f }, { "env1A", 0.0019f },
            { "env1D", 0.186f }, { "env1S", 0.18f }, { "env1R", 0.136f }, { "env2A", 0.0015f },
            { "env2D", 0.247f }, { "env2S", 0.02f }, { "env2R", 0.136f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.611f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.43f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.345f }, { "delayMix", 0.315f }, { "delayTime", 380.6f }, { "delayFeedback", 0.437f },
            { "reverbMix", 0.252f }, { "reverbDecay", 2.15f }
        }
    });

    // 622: Solar Gate
    presets.push_back({
        "Solar Gate", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.428f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.273f }, { "unisonSpread", 0.698f },
            { "osc2Mix", 0.611f }, { "osc2Semi", 0.0f }, { "osc2Fine", 3.196f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 1390.4f }, { "filter1Res", 0.292f },
            { "filter1EnvAmt", 0.558f }, { "filter1Drive", 0.388f }, { "arpMode", 3.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.23f }, { "arpNoteLength", 0.606f }, { "env1A", 0.0038f },
            { "env1D", 0.288f }, { "env1S", 0.16f }, { "env1R", 0.195f }, { "env2A", 0.0007f },
            { "env2D", 0.166f }, { "env2S", 0.01f }, { "env2R", 0.189f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.595f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.388f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.332f }, { "delayMix", 0.351f }, { "delayTime", 254.9f }, { "delayFeedback", 0.431f },
            { "reverbMix", 0.209f }, { "reverbDecay", 3.33f }
        }
    });

    // 623: Shimmer Spiral
    presets.push_back({
        "Shimmer Spiral", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.424f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.282f }, { "unisonSpread", 0.899f },
            { "osc2Mix", 0.705f }, { "osc2Semi", 12.0f }, { "osc2Fine", -8.827f }, { "subMix", 0.378f },
            { "subShape", 1.0f }, { "filter1Model", 2.0f }, { "filter1Cutoff", 1448.0f }, { "filter1Res", 0.355f },
            { "filter1EnvAmt", 0.608f }, { "filter1Drive", 0.329f }, { "arpMode", 5.0f }, { "arpRate", 3.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.049f }, { "arpNoteLength", 0.386f }, { "env1A", 0.0008f },
            { "env1D", 0.224f }, { "env1S", 0.07f }, { "env1R", 0.192f }, { "env2A", 0.0039f },
            { "env2D", 0.17f }, { "env2S", 0.08f }, { "env2R", 0.178f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.63f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.301f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.363f }, { "delayMix", 0.371f }, { "delayTime", 251.7f }, { "delayFeedback", 0.442f },
            { "reverbMix", 0.226f }, { "reverbDecay", 3.73f }
        }
    });

    // 624: Kraut Clock
    presets.push_back({
        "Kraut Clock", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.203f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.202f }, { "unisonSpread", 0.85f },
            { "osc2Mix", 0.739f }, { "osc2Semi", 0.0f }, { "osc2Fine", -6.962f }, { "subMix", 0.487f },
            { "subShape", 1.0f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 1136.2f }, { "filter1Res", 0.374f },
            { "filter1EnvAmt", 0.55f }, { "filter1Drive", 0.413f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.143f }, { "arpNoteLength", 0.608f }, { "env1A", 0.0037f },
            { "env1D", 0.198f }, { "env1S", 0.08f }, { "env1R", 0.114f }, { "env2A", 0.0006f },
            { "env2D", 0.214f }, { "env2S", 0.05f }, { "env2R", 0.17f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.451f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.289f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.191f }, { "delayMix", 0.28f }, { "delayTime", 320.7f }, { "delayFeedback", 0.412f },
            { "reverbMix", 0.274f }, { "reverbDecay", 1.82f }
        }
    });

    // 625: Solar Surge
    presets.push_back({
        "Solar Surge", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.513f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.184f }, { "unisonSpread", 0.699f },
            { "osc2Mix", 0.651f }, { "osc2Semi", 12.0f }, { "osc2Fine", 1.664f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 2794.8f }, { "filter1Res", 0.288f },
            { "filter1EnvAmt", 0.518f }, { "filter1Drive", 0.26f }, { "arpMode", 6.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.213f }, { "arpNoteLength", 0.436f }, { "env1A", 0.0037f },
            { "env1D", 0.154f }, { "env1S", 0.12f }, { "env1R", 0.086f }, { "env2A", 0.0019f },
            { "env2D", 0.28f }, { "env2S", 0.02f }, { "env2R", 0.155f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.619f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.356f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.278f }, { "delayMix", 0.288f }, { "delayTime", 325.7f }, { "delayFeedback", 0.506f },
            { "reverbMix", 0.276f }, { "reverbDecay", 3.62f }
        }
    });

    // 626: Crystal Patterns
    presets.push_back({
        "Crystal Patterns", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.205f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.333f }, { "unisonSpread", 0.889f },
            { "osc2Mix", 0.548f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.919f }, { "subMix", 0.471f },
            { "subShape", 1.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 1476.4f }, { "filter1Res", 0.393f },
            { "filter1EnvAmt", 0.544f }, { "filter1Drive", 0.426f }, { "arpMode", 3.0f }, { "arpRate", 7.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.147f }, { "arpNoteLength", 0.489f }, { "env1A", 0.0028f },
            { "env1D", 0.328f }, { "env1S", 0.15f }, { "env1R", 0.14f }, { "env2A", 0.0015f },
            { "env2D", 0.178f }, { "env2S", 0.02f }, { "env2R", 0.086f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.617f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.391f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.273f }, { "delayMix", 0.42f }, { "delayTime", 273.6f }, { "delayFeedback", 0.439f },
            { "reverbMix", 0.352f }, { "reverbDecay", 2.37f }
        }
    });

    // 627: Voltage Motion
    presets.push_back({
        "Voltage Motion", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.364f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.253f }, { "unisonSpread", 0.729f },
            { "osc2Mix", 0.695f }, { "osc2Semi", 0.0f }, { "osc2Fine", -8.74f }, { "subMix", 0.251f },
            { "subShape", 1.0f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 614.7f }, { "filter1Res", 0.509f },
            { "filter1EnvAmt", 0.489f }, { "filter1Drive", 0.286f }, { "arpMode", 4.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.124f }, { "arpNoteLength", 0.527f }, { "env1A", 0.0028f },
            { "env1D", 0.145f }, { "env1S", 0.1f }, { "env1R", 0.117f }, { "env2A", 0.004f },
            { "env2D", 0.274f }, { "env2S", 0.08f }, { "env2R", 0.187f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.618f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.341f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.241f }, { "delayMix", 0.436f }, { "delayTime", 364.3f }, { "delayFeedback", 0.439f },
            { "reverbMix", 0.353f }, { "reverbDecay", 3.67f }
        }
    });

    // 628: Trance Energy
    presets.push_back({
        "Trance Energy", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.349f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.271f }, { "unisonSpread", 0.855f },
            { "osc2Mix", 0.647f }, { "osc2Semi", 0.0f }, { "osc2Fine", -3.443f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 975.8f }, { "filter1Res", 0.475f },
            { "filter1EnvAmt", 0.504f }, { "filter1Drive", 0.437f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.047f }, { "arpNoteLength", 0.454f }, { "env1A", 0.0037f },
            { "env1D", 0.234f }, { "env1S", 0.07f }, { "env1R", 0.114f }, { "env2A", 0.0039f },
            { "env2D", 0.287f }, { "env2S", 0.08f }, { "env2R", 0.178f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.541f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.335f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.188f }, { "delayMix", 0.435f }, { "delayTime", 283.8f }, { "delayFeedback", 0.341f },
            { "reverbMix", 0.254f }, { "reverbDecay", 2.73f }
        }
    });

    // 629: Starlight Cascade
    presets.push_back({
        "Starlight Cascade", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.386f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.244f }, { "unisonSpread", 0.717f },
            { "osc2Mix", 0.589f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.911f }, { "subMix", 0.429f },
            { "subShape", 1.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 1599.6f }, { "filter1Res", 0.519f },
            { "filter1EnvAmt", 0.562f }, { "filter1Drive", 0.308f }, { "arpMode", 3.0f }, { "arpRate", 7.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.057f }, { "arpNoteLength", 0.366f }, { "env1A", 0.001f },
            { "env1D", 0.266f }, { "env1S", 0.15f }, { "env1R", 0.119f }, { "env2A", 0.0031f },
            { "env2D", 0.147f }, { "env2S", 0.1f }, { "env2R", 0.198f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.53f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.317f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.269f }, { "delayMix", 0.319f }, { "delayTime", 331.6f }, { "delayFeedback", 0.515f },
            { "reverbMix", 0.316f }, { "reverbDecay", 3.05f }
        }
    });

    // 630: Sequencer Motion
    presets.push_back({
        "Sequencer Motion", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.281f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.319f }, { "unisonSpread", 0.696f },
            { "osc2Mix", 0.769f }, { "osc2Semi", 0.0f }, { "osc2Fine", 2.173f }, { "subMix", 0.426f },
            { "subShape", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 788.7f }, { "filter1Res", 0.407f },
            { "filter1EnvAmt", 0.503f }, { "filter1Drive", 0.229f }, { "arpMode", 4.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.233f }, { "arpNoteLength", 0.434f }, { "env1A", 0.003f },
            { "env1D", 0.326f }, { "env1S", 0.08f }, { "env1R", 0.17f }, { "env2A", 0.0009f },
            { "env2D", 0.204f }, { "env2S", 0.06f }, { "env2R", 0.081f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.478f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.416f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.357f }, { "delayMix", 0.345f }, { "delayTime", 270.2f }, { "delayFeedback", 0.451f },
            { "reverbMix", 0.295f }, { "reverbDecay", 3.92f }
        }
    });

    // 631: Neon Gate
    presets.push_back({
        "Neon Gate", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.222f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.254f }, { "unisonSpread", 0.751f },
            { "osc2Mix", 0.536f }, { "osc2Semi", 12.0f }, { "osc2Fine", -5.487f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 1723.6f }, { "filter1Res", 0.371f },
            { "filter1EnvAmt", 0.585f }, { "filter1Drive", 0.404f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.093f }, { "arpNoteLength", 0.47f }, { "env1A", 0.0014f },
            { "env1D", 0.256f }, { "env1S", 0.05f }, { "env1R", 0.193f }, { "env2A", 0.0039f },
            { "env2D", 0.255f }, { "env2S", 0.01f }, { "env2R", 0.191f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.493f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.399f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.289f }, { "delayMix", 0.381f }, { "delayTime", 345.7f }, { "delayFeedback", 0.409f },
            { "reverbMix", 0.257f }, { "reverbDecay", 3.03f }
        }
    });

    // 632: Triplet Patterns
    presets.push_back({
        "Triplet Patterns", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.487f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.236f }, { "unisonSpread", 0.788f },
            { "osc2Mix", 0.507f }, { "osc2Semi", 0.0f }, { "osc2Fine", 0.548f }, { "subMix", 0.345f },
            { "subShape", 1.0f }, { "filter1Model", 2.0f }, { "filter1Cutoff", 3058.1f }, { "filter1Res", 0.309f },
            { "filter1EnvAmt", 0.608f }, { "filter1Drive", 0.357f }, { "arpMode", 5.0f }, { "arpRate", 3.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.174f }, { "arpNoteLength", 0.47f }, { "env1A", 0.003f },
            { "env1D", 0.158f }, { "env1S", 0.09f }, { "env1R", 0.155f }, { "env2A", 0.0023f },
            { "env2D", 0.213f }, { "env2S", 0.11f }, { "env2R", 0.123f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.625f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.449f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.282f }, { "delayMix", 0.402f }, { "delayTime", 282.7f }, { "delayFeedback", 0.484f },
            { "reverbMix", 0.283f }, { "reverbDecay", 2.12f }
        }
    });

    // 633: 16th Pattern
    presets.push_back({
        "16th Pattern", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.605f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.201f }, { "unisonSpread", 0.881f },
            { "osc2Mix", 0.646f }, { "osc2Semi", 0.0f }, { "osc2Fine", 1.276f }, { "subMix", 0.389f },
            { "subShape", 1.0f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 863.6f }, { "filter1Res", 0.374f },
            { "filter1EnvAmt", 0.592f }, { "filter1Drive", 0.263f }, { "arpMode", 4.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.1f }, { "arpNoteLength", 0.532f }, { "env1A", 0.0017f },
            { "env1D", 0.259f }, { "env1S", 0.14f }, { "env1R", 0.115f }, { "env2A", 0.0028f },
            { "env2D", 0.299f }, { "env2S", 0.02f }, { "env2R", 0.175f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.466f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.294f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.325f }, { "delayMix", 0.28f }, { "delayTime", 378.1f }, { "delayFeedback", 0.357f },
            { "reverbMix", 0.214f }, { "reverbDecay", 2.77f }
        }
    });

    // 634: Laser Matrix
    presets.push_back({
        "Laser Matrix", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.486f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.312f }, { "unisonSpread", 0.873f },
            { "osc2Mix", 0.647f }, { "osc2Semi", 12.0f }, { "osc2Fine", 7.983f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 2634.1f }, { "filter1Res", 0.313f },
            { "filter1EnvAmt", 0.61f }, { "filter1Drive", 0.266f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.176f }, { "arpNoteLength", 0.536f }, { "env1A", 0.0035f },
            { "env1D", 0.175f }, { "env1S", 0.09f }, { "env1R", 0.145f }, { "env2A", 0.0015f },
            { "env2D", 0.204f }, { "env2S", 0.02f }, { "env2R", 0.192f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.55f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.43f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.192f }, { "delayMix", 0.33f }, { "delayTime", 279.8f }, { "delayFeedback", 0.466f },
            { "reverbMix", 0.257f }, { "reverbDecay", 3.15f }
        }
    });

    // 635: Starlight Mirage
    presets.push_back({
        "Starlight Mirage", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.286f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.331f }, { "unisonSpread", 0.876f },
            { "osc2Mix", 0.751f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.934f }, { "subMix", 0.4f },
            { "subShape", 1.0f }, { "filter1Model", 2.0f }, { "filter1Cutoff", 2432.9f }, { "filter1Res", 0.466f },
            { "filter1EnvAmt", 0.682f }, { "filter1Drive", 0.386f }, { "arpMode", 5.0f }, { "arpRate", 6.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.058f }, { "arpNoteLength", 0.526f }, { "env1A", 0.0026f },
            { "env1D", 0.311f }, { "env1S", 0.11f }, { "env1R", 0.115f }, { "env2A", 0.0009f },
            { "env2D", 0.174f }, { "env2S", 0.08f }, { "env2R", 0.166f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.538f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.301f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.243f }, { "delayMix", 0.406f }, { "delayTime", 330.6f }, { "delayFeedback", 0.443f },
            { "reverbMix", 0.235f }, { "reverbDecay", 2.82f }
        }
    });

    // 636: Hypnotic Clock
    presets.push_back({
        "Hypnotic Clock", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.417f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.203f }, { "unisonSpread", 0.668f },
            { "osc2Mix", 0.619f }, { "osc2Semi", 0.0f }, { "osc2Fine", -1.896f }, { "subMix", 0.411f },
            { "subShape", 1.0f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 1120.6f }, { "filter1Res", 0.287f },
            { "filter1EnvAmt", 0.618f }, { "filter1Drive", 0.256f }, { "arpMode", 3.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.238f }, { "arpNoteLength", 0.597f }, { "env1A", 0.0029f },
            { "env1D", 0.183f }, { "env1S", 0.14f }, { "env1R", 0.125f }, { "env2A", 0.0033f },
            { "env2D", 0.28f }, { "env2S", 0.04f }, { "env2R", 0.179f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.484f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.323f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.229f }, { "delayMix", 0.291f }, { "delayTime", 255.4f }, { "delayFeedback", 0.342f },
            { "reverbMix", 0.216f }, { "reverbDecay", 2.78f }
        }
    });

    // 637: Neon Spark
    presets.push_back({
        "Neon Spark", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.498f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.331f }, { "unisonSpread", 0.841f },
            { "osc2Mix", 0.649f }, { "osc2Semi", 12.0f }, { "osc2Fine", 0.708f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 1500.6f }, { "filter1Res", 0.319f },
            { "filter1EnvAmt", 0.484f }, { "filter1Drive", 0.264f }, { "arpMode", 3.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.045f }, { "arpNoteLength", 0.465f }, { "env1A", 0.0012f },
            { "env1D", 0.253f }, { "env1S", 0.07f }, { "env1R", 0.149f }, { "env2A", 0.0019f },
            { "env2D", 0.13f }, { "env2S", 0.0f }, { "env2R", 0.171f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.569f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.363f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.332f }, { "delayMix", 0.295f }, { "delayTime", 294.5f }, { "delayFeedback", 0.515f },
            { "reverbMix", 0.301f }, { "reverbDecay", 3.29f }
        }
    });

    // 638: Glass Drift
    presets.push_back({
        "Glass Drift", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.605f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.249f }, { "unisonSpread", 0.777f },
            { "osc2Mix", 0.693f }, { "osc2Semi", 0.0f }, { "osc2Fine", 0.219f }, { "subMix", 0.418f },
            { "subShape", 1.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 2643.5f }, { "filter1Res", 0.331f },
            { "filter1EnvAmt", 0.484f }, { "filter1Drive", 0.364f }, { "arpMode", 5.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.002f }, { "arpNoteLength", 0.559f }, { "env1A", 0.001f },
            { "env1D", 0.214f }, { "env1S", 0.1f }, { "env1R", 0.154f }, { "env2A", 0.0032f },
            { "env2D", 0.204f }, { "env2S", 0.04f }, { "env2R", 0.155f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.52f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.318f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.309f }, { "delayMix", 0.403f }, { "delayTime", 381.3f }, { "delayFeedback", 0.518f },
            { "reverbMix", 0.227f }, { "reverbDecay", 3.28f }
        }
    });

    // 639: Modular Motion
    presets.push_back({
        "Modular Motion", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.59f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.221f }, { "unisonSpread", 0.773f },
            { "osc2Mix", 0.555f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.784f }, { "subMix", 0.31f },
            { "subShape", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 539.2f }, { "filter1Res", 0.422f },
            { "filter1EnvAmt", 0.551f }, { "filter1Drive", 0.427f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.062f }, { "arpNoteLength", 0.368f }, { "env1A", 0.0021f },
            { "env1D", 0.162f }, { "env1S", 0.07f }, { "env1R", 0.142f }, { "env2A", 0.0026f },
            { "env2D", 0.218f }, { "env2S", 0.04f }, { "env2R", 0.153f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.531f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.422f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.226f }, { "delayMix", 0.32f }, { "delayTime", 342.8f }, { "delayFeedback", 0.517f },
            { "reverbMix", 0.301f }, { "reverbDecay", 3.55f }
        }
    });

    // 640: Neon Arp
    presets.push_back({
        "Neon Arp", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.604f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.211f }, { "unisonSpread", 0.761f },
            { "osc2Mix", 0.668f }, { "osc2Semi", 0.0f }, { "osc2Fine", -2.917f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 1521.1f }, { "filter1Res", 0.354f },
            { "filter1EnvAmt", 0.546f }, { "filter1Drive", 0.345f }, { "arpMode", 3.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.136f }, { "arpNoteLength", 0.553f }, { "env1A", 0.0011f },
            { "env1D", 0.327f }, { "env1S", 0.04f }, { "env1R", 0.207f }, { "env2A", 0.0026f },
            { "env2D", 0.277f }, { "env2S", 0.08f }, { "env2R", 0.112f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.59f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.366f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.352f }, { "delayMix", 0.315f }, { "delayTime", 339.3f }, { "delayFeedback", 0.352f },
            { "reverbMix", 0.336f }, { "reverbDecay", 2.8f }
        }
    });

    // 641: Echo Drift
    presets.push_back({
        "Echo Drift", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.291f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.198f }, { "unisonSpread", 0.85f },
            { "osc2Mix", 0.588f }, { "osc2Semi", 0.0f }, { "osc2Fine", -2.271f }, { "subMix", 0.458f },
            { "subShape", 1.0f }, { "filter1Model", 2.0f }, { "filter1Cutoff", 3403.4f }, { "filter1Res", 0.39f },
            { "filter1EnvAmt", 0.601f }, { "filter1Drive", 0.275f }, { "arpMode", 5.0f }, { "arpRate", 6.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.2f }, { "arpNoteLength", 0.362f }, { "env1A", 0.0038f },
            { "env1D", 0.282f }, { "env1S", 0.12f }, { "env1R", 0.192f }, { "env2A", 0.0038f },
            { "env2D", 0.183f }, { "env2S", 0.1f }, { "env2R", 0.111f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.464f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.392f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.309f }, { "delayMix", 0.288f }, { "delayTime", 277.3f }, { "delayFeedback", 0.439f },
            { "reverbMix", 0.261f }, { "reverbDecay", 2.24f }
        }
    });

    // 642: Analog Stepper
    presets.push_back({
        "Analog Stepper", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.615f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.187f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.6f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.518f }, { "subMix", 0.368f },
            { "subShape", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 1228.3f }, { "filter1Res", 0.362f },
            { "filter1EnvAmt", 0.649f }, { "filter1Drive", 0.259f }, { "arpMode", 3.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.093f }, { "arpNoteLength", 0.518f }, { "env1A", 0.0018f },
            { "env1D", 0.318f }, { "env1S", 0.07f }, { "env1R", 0.192f }, { "env2A", 0.0021f },
            { "env2D", 0.159f }, { "env2S", 0.11f }, { "env2R", 0.109f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.548f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.32f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.235f }, { "delayMix", 0.312f }, { "delayTime", 342.5f }, { "delayFeedback", 0.463f },
            { "reverbMix", 0.251f }, { "reverbDecay", 2.91f }
        }
    });

    // 643: Euphoric Chords
    presets.push_back({
        "Euphoric Chords", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.434f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.216f }, { "unisonSpread", 0.694f },
            { "osc2Mix", 0.606f }, { "osc2Semi", 12.0f }, { "osc2Fine", 5.482f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 1188.1f }, { "filter1Res", 0.273f },
            { "filter1EnvAmt", 0.562f }, { "filter1Drive", 0.24f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.067f }, { "arpNoteLength", 0.396f }, { "env1A", 0.0018f },
            { "env1D", 0.332f }, { "env1S", 0.06f }, { "env1R", 0.103f }, { "env2A", 0.0032f },
            { "env2D", 0.294f }, { "env2S", 0.02f }, { "env2R", 0.168f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.484f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.448f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.219f }, { "delayMix", 0.312f }, { "delayTime", 274.3f }, { "delayFeedback", 0.426f },
            { "reverbMix", 0.31f }, { "reverbDecay", 3.08f }
        }
    });

    // 644: Ambient Cascade
    presets.push_back({
        "Ambient Cascade", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.338f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.247f }, { "unisonSpread", 0.885f },
            { "osc2Mix", 0.648f }, { "osc2Semi", 0.0f }, { "osc2Fine", -6.508f }, { "subMix", 0.443f },
            { "subShape", 1.0f }, { "filter1Model", 2.0f }, { "filter1Cutoff", 2517.7f }, { "filter1Res", 0.491f },
            { "filter1EnvAmt", 0.566f }, { "filter1Drive", 0.412f }, { "arpMode", 5.0f }, { "arpRate", 6.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.231f }, { "arpNoteLength", 0.512f }, { "env1A", 0.0028f },
            { "env1D", 0.304f }, { "env1S", 0.15f }, { "env1R", 0.145f }, { "env2A", 0.0032f },
            { "env2D", 0.198f }, { "env2S", 0.03f }, { "env2R", 0.174f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.596f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.387f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.19f }, { "delayMix", 0.284f }, { "delayTime", 295.7f }, { "delayFeedback", 0.454f },
            { "reverbMix", 0.231f }, { "reverbDecay", 2.85f }
        }
    });

    // 645: Tangerine Runner
    presets.push_back({
        "Tangerine Runner", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.404f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.333f }, { "unisonSpread", 0.759f },
            { "osc2Mix", 0.679f }, { "osc2Semi", 12.0f }, { "osc2Fine", -0.811f }, { "subMix", 0.435f },
            { "subShape", 1.0f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 495.1f }, { "filter1Res", 0.456f },
            { "filter1EnvAmt", 0.674f }, { "filter1Drive", 0.228f }, { "arpMode", 4.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 1.0f }, { "arpSwing", 0.12f }, { "arpNoteLength", 0.479f }, { "env1A", 0.0013f },
            { "env1D", 0.154f }, { "env1S", 0.15f }, { "env1R", 0.226f }, { "env2A", 0.0032f },
            { "env2D", 0.211f }, { "env2S", 0.03f }, { "env2R", 0.191f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.6f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.314f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.213f }, { "delayMix", 0.402f }, { "delayTime", 279.6f }, { "delayFeedback", 0.373f },
            { "reverbMix", 0.356f }, { "reverbDecay", 3.81f }
        }
    });

    // 646: Neon Chords
    presets.push_back({
        "Neon Chords", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.259f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.33f }, { "unisonSpread", 0.655f },
            { "osc2Mix", 0.701f }, { "osc2Semi", 12.0f }, { "osc2Fine", 3.207f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 1146.4f }, { "filter1Res", 0.463f },
            { "filter1EnvAmt", 0.515f }, { "filter1Drive", 0.22f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.234f }, { "arpNoteLength", 0.522f }, { "env1A", 0.0014f },
            { "env1D", 0.267f }, { "env1S", 0.11f }, { "env1R", 0.155f }, { "env2A", 0.0018f },
            { "env2D", 0.169f }, { "env2S", 0.01f }, { "env2R", 0.117f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.481f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.398f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.241f }, { "delayMix", 0.313f }, { "delayTime", 276.0f }, { "delayFeedback", 0.463f },
            { "reverbMix", 0.362f }, { "reverbDecay", 2.7f }
        }
    });

    // 647: Lunar Arp
    presets.push_back({
        "Lunar Arp", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.481f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.211f }, { "unisonSpread", 0.681f },
            { "osc2Mix", 0.604f }, { "osc2Semi", 0.0f }, { "osc2Fine", -7.733f }, { "subMix", 0.378f },
            { "subShape", 1.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 1905.7f }, { "filter1Res", 0.285f },
            { "filter1EnvAmt", 0.52f }, { "filter1Drive", 0.215f }, { "arpMode", 3.0f }, { "arpRate", 7.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.0f }, { "arpNoteLength", 0.413f }, { "env1A", 0.0019f },
            { "env1D", 0.309f }, { "env1S", 0.1f }, { "env1R", 0.238f }, { "env2A", 0.0039f },
            { "env2D", 0.277f }, { "env2S", 0.05f }, { "env2R", 0.168f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.469f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.299f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.261f }, { "delayMix", 0.387f }, { "delayTime", 294.9f }, { "delayFeedback", 0.37f },
            { "reverbMix", 0.291f }, { "reverbDecay", 2.09f }
        }
    });

    // 648: Step Motion
    presets.push_back({
        "Step Motion", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.515f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.267f }, { "unisonSpread", 0.661f },
            { "osc2Mix", 0.759f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.796f }, { "subMix", 0.425f },
            { "subShape", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 983.1f }, { "filter1Res", 0.298f },
            { "filter1EnvAmt", 0.618f }, { "filter1Drive", 0.393f }, { "arpMode", 3.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.117f }, { "arpNoteLength", 0.381f }, { "env1A", 0.0027f },
            { "env1D", 0.151f }, { "env1S", 0.17f }, { "env1R", 0.127f }, { "env2A", 0.002f },
            { "env2D", 0.295f }, { "env2S", 0.03f }, { "env2R", 0.173f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.471f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.437f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.209f }, { "delayMix", 0.368f }, { "delayTime", 301.8f }, { "delayFeedback", 0.343f },
            { "reverbMix", 0.202f }, { "reverbDecay", 1.82f }
        }
    });

    // 649: Nova Matrix
    presets.push_back({
        "Nova Matrix", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.469f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.873f },
            { "osc2Mix", 0.738f }, { "osc2Semi", 0.0f }, { "osc2Fine", 0.256f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 1988.9f }, { "filter1Res", 0.507f },
            { "filter1EnvAmt", 0.648f }, { "filter1Drive", 0.319f }, { "arpMode", 3.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.228f }, { "arpNoteLength", 0.528f }, { "env1A", 0.0021f },
            { "env1D", 0.218f }, { "env1S", 0.11f }, { "env1R", 0.235f }, { "env2A", 0.0008f },
            { "env2D", 0.296f }, { "env2S", 0.06f }, { "env2R", 0.144f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.576f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.316f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.194f }, { "delayMix", 0.409f }, { "delayTime", 299.6f }, { "delayFeedback", 0.461f },
            { "reverbMix", 0.258f }, { "reverbDecay", 3.04f }
        }
    });

    // 650: Shimmer Constellation
    presets.push_back({
        "Shimmer Constellation", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.611f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.34f }, { "unisonSpread", 0.792f },
            { "osc2Mix", 0.534f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.141f }, { "subMix", 0.274f },
            { "subShape", 1.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 3006.8f }, { "filter1Res", 0.393f },
            { "filter1EnvAmt", 0.664f }, { "filter1Drive", 0.405f }, { "arpMode", 3.0f }, { "arpRate", 7.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.08f }, { "arpNoteLength", 0.37f }, { "env1A", 0.0028f },
            { "env1D", 0.208f }, { "env1S", 0.12f }, { "env1R", 0.189f }, { "env2A", 0.0007f },
            { "env2D", 0.15f }, { "env2S", 0.05f }, { "env2R", 0.175f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.544f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.289f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.237f }, { "delayMix", 0.288f }, { "delayTime", 374.2f }, { "delayFeedback", 0.432f },
            { "reverbMix", 0.29f }, { "reverbDecay", 2.22f }
        }
    });

    // 651: 16th Pulse
    presets.push_back({
        "16th Pulse", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.479f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.252f }, { "unisonSpread", 0.731f },
            { "osc2Mix", 0.756f }, { "osc2Semi", 12.0f }, { "osc2Fine", -7.797f }, { "subMix", 0.399f },
            { "subShape", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 1109.6f }, { "filter1Res", 0.317f },
            { "filter1EnvAmt", 0.683f }, { "filter1Drive", 0.2f }, { "arpMode", 3.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 1.0f }, { "arpSwing", 0.073f }, { "arpNoteLength", 0.561f }, { "env1A", 0.0013f },
            { "env1D", 0.306f }, { "env1S", 0.15f }, { "env1R", 0.136f }, { "env2A", 0.002f },
            { "env2D", 0.285f }, { "env2S", 0.12f }, { "env2R", 0.115f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.562f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.344f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.217f }, { "delayMix", 0.356f }, { "delayTime", 307.2f }, { "delayFeedback", 0.491f },
            { "reverbMix", 0.219f }, { "reverbDecay", 3.39f }
        }
    });

    // 652: Rave Chords
    presets.push_back({
        "Rave Chords", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.298f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.229f }, { "unisonSpread", 0.73f },
            { "osc2Mix", 0.777f }, { "osc2Semi", 12.0f }, { "osc2Fine", 4.104f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 1565.3f }, { "filter1Res", 0.433f },
            { "filter1EnvAmt", 0.551f }, { "filter1Drive", 0.262f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.031f }, { "arpNoteLength", 0.531f }, { "env1A", 0.0009f },
            { "env1D", 0.265f }, { "env1S", 0.1f }, { "env1R", 0.162f }, { "env2A", 0.0008f },
            { "env2D", 0.15f }, { "env2S", 0.12f }, { "env2R", 0.153f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.505f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.322f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.387f }, { "delayMix", 0.42f }, { "delayTime", 347.7f }, { "delayFeedback", 0.428f },
            { "reverbMix", 0.28f }, { "reverbDecay", 2.27f }
        }
    });

    // 653: Ambient Droplets
    presets.push_back({
        "Ambient Droplets", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.37f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.192f }, { "unisonSpread", 0.69f },
            { "osc2Mix", 0.704f }, { "osc2Semi", 0.0f }, { "osc2Fine", -3.136f }, { "subMix", 0.42f },
            { "subShape", 1.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 2309.5f }, { "filter1Res", 0.331f },
            { "filter1EnvAmt", 0.485f }, { "filter1Drive", 0.281f }, { "arpMode", 3.0f }, { "arpRate", 3.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.192f }, { "arpNoteLength", 0.592f }, { "env1A", 0.0016f },
            { "env1D", 0.146f }, { "env1S", 0.16f }, { "env1R", 0.175f }, { "env2A", 0.0027f },
            { "env2D", 0.188f }, { "env2S", 0.06f }, { "env2R", 0.136f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.63f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.406f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.248f }, { "delayMix", 0.381f }, { "delayTime", 256.8f }, { "delayFeedback", 0.495f },
            { "reverbMix", 0.279f }, { "reverbDecay", 3.71f }
        }
    });

    // 654: 16th Pulse I
    presets.push_back({
        "16th Pulse I", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.458f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.229f }, { "unisonSpread", 0.884f },
            { "osc2Mix", 0.586f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.962f }, { "subMix", 0.317f },
            { "subShape", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 897.9f }, { "filter1Res", 0.28f },
            { "filter1EnvAmt", 0.583f }, { "filter1Drive", 0.383f }, { "arpMode", 3.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.014f }, { "arpNoteLength", 0.504f }, { "env1A", 0.0019f },
            { "env1D", 0.211f }, { "env1S", 0.18f }, { "env1R", 0.184f }, { "env2A", 0.0007f },
            { "env2D", 0.185f }, { "env2S", 0.03f }, { "env2R", 0.173f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.483f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.413f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.278f }, { "delayMix", 0.352f }, { "delayTime", 336.1f }, { "delayFeedback", 0.475f },
            { "reverbMix", 0.278f }, { "reverbDecay", 3.47f }
        }
    });

    // 655: Euphoric Trance Arp
    presets.push_back({
        "Euphoric Trance Arp", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.612f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.214f }, { "unisonSpread", 0.776f },
            { "osc2Mix", 0.601f }, { "osc2Semi", 0.0f }, { "osc2Fine", -3.481f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 1724.1f }, { "filter1Res", 0.515f },
            { "filter1EnvAmt", 0.574f }, { "filter1Drive", 0.229f }, { "arpMode", 3.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.101f }, { "arpNoteLength", 0.478f }, { "env1A", 0.0025f },
            { "env1D", 0.285f }, { "env1S", 0.16f }, { "env1R", 0.206f }, { "env2A", 0.0039f },
            { "env2D", 0.203f }, { "env2S", 0.1f }, { "env2R", 0.086f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.528f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.406f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.226f }, { "delayMix", 0.313f }, { "delayTime", 263.9f }, { "delayFeedback", 0.488f },
            { "reverbMix", 0.265f }, { "reverbDecay", 3.69f }
        }
    });

    // 656: Lunar Droplets
    presets.push_back({
        "Lunar Droplets", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.22f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.309f }, { "unisonSpread", 0.887f },
            { "osc2Mix", 0.638f }, { "osc2Semi", 0.0f }, { "osc2Fine", 3.582f }, { "subMix", 0.369f },
            { "subShape", 1.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 2630.9f }, { "filter1Res", 0.43f },
            { "filter1EnvAmt", 0.513f }, { "filter1Drive", 0.238f }, { "arpMode", 5.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.155f }, { "arpNoteLength", 0.403f }, { "env1A", 0.0029f },
            { "env1D", 0.152f }, { "env1S", 0.06f }, { "env1R", 0.142f }, { "env2A", 0.0011f },
            { "env2D", 0.129f }, { "env2S", 0.05f }, { "env2R", 0.09f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.618f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.383f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.236f }, { "delayMix", 0.389f }, { "delayTime", 363.6f }, { "delayFeedback", 0.379f },
            { "reverbMix", 0.24f }, { "reverbDecay", 3.08f }
        }
    });

    // 657: Sequencer Stepper
    presets.push_back({
        "Sequencer Stepper", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.62f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.238f }, { "unisonSpread", 0.874f },
            { "osc2Mix", 0.724f }, { "osc2Semi", 12.0f }, { "osc2Fine", -1.518f }, { "subMix", 0.49f },
            { "subShape", 1.0f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 1166.1f }, { "filter1Res", 0.359f },
            { "filter1EnvAmt", 0.547f }, { "filter1Drive", 0.274f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 1.0f }, { "arpSwing", 0.195f }, { "arpNoteLength", 0.48f }, { "env1A", 0.0018f },
            { "env1D", 0.282f }, { "env1S", 0.1f }, { "env1R", 0.23f }, { "env2A", 0.0026f },
            { "env2D", 0.198f }, { "env2S", 0.08f }, { "env2R", 0.174f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.578f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.413f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.308f }, { "delayMix", 0.364f }, { "delayTime", 260.9f }, { "delayFeedback", 0.401f },
            { "reverbMix", 0.219f }, { "reverbDecay", 2.97f }
        }
    });

    // 658: Euphoric Gate
    presets.push_back({
        "Euphoric Gate", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.357f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.297f }, { "unisonSpread", 0.816f },
            { "osc2Mix", 0.547f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.672f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 2575.6f }, { "filter1Res", 0.305f },
            { "filter1EnvAmt", 0.644f }, { "filter1Drive", 0.357f }, { "arpMode", 6.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.184f }, { "arpNoteLength", 0.548f }, { "env1A", 0.002f },
            { "env1D", 0.32f }, { "env1S", 0.07f }, { "env1R", 0.205f }, { "env2A", 0.0038f },
            { "env2D", 0.289f }, { "env2S", 0.1f }, { "env2R", 0.146f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.532f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.447f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.288f }, { "delayMix", 0.398f }, { "delayTime", 312.3f }, { "delayFeedback", 0.445f },
            { "reverbMix", 0.365f }, { "reverbDecay", 3.38f }
        }
    });

    // 659: Euclidean Spiral
    presets.push_back({
        "Euclidean Spiral", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.595f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.205f }, { "unisonSpread", 0.673f },
            { "osc2Mix", 0.693f }, { "osc2Semi", 12.0f }, { "osc2Fine", 1.816f }, { "subMix", 0.272f },
            { "subShape", 1.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 1966.4f }, { "filter1Res", 0.373f },
            { "filter1EnvAmt", 0.535f }, { "filter1Drive", 0.234f }, { "arpMode", 3.0f }, { "arpRate", 7.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.053f }, { "arpNoteLength", 0.592f }, { "env1A", 0.0019f },
            { "env1D", 0.197f }, { "env1S", 0.13f }, { "env1R", 0.231f }, { "env2A", 0.0018f },
            { "env2D", 0.258f }, { "env2S", 0.08f }, { "env2R", 0.167f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.5f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.284f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.209f }, { "delayMix", 0.312f }, { "delayTime", 339.2f }, { "delayFeedback", 0.409f },
            { "reverbMix", 0.33f }, { "reverbDecay", 2.99f }
        }
    });

    // 660: Step Clock
    presets.push_back({
        "Step Clock", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.327f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.29f }, { "unisonSpread", 0.685f },
            { "osc2Mix", 0.679f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.209f }, { "subMix", 0.322f },
            { "subShape", 1.0f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 793.4f }, { "filter1Res", 0.486f },
            { "filter1EnvAmt", 0.616f }, { "filter1Drive", 0.4f }, { "arpMode", 4.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.135f }, { "arpNoteLength", 0.385f }, { "env1A", 0.0032f },
            { "env1D", 0.183f }, { "env1S", 0.11f }, { "env1R", 0.133f }, { "env2A", 0.0024f },
            { "env2D", 0.208f }, { "env2S", 0.02f }, { "env2R", 0.161f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.47f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.335f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.277f }, { "delayMix", 0.423f }, { "delayTime", 310.4f }, { "delayFeedback", 0.479f },
            { "reverbMix", 0.336f }, { "reverbDecay", 3.65f }
        }
    });

    // 661: Neon Spark I
    presets.push_back({
        "Neon Spark I", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.272f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.29f }, { "unisonSpread", 0.795f },
            { "osc2Mix", 0.55f }, { "osc2Semi", 12.0f }, { "osc2Fine", -6.572f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 1729.3f }, { "filter1Res", 0.338f },
            { "filter1EnvAmt", 0.65f }, { "filter1Drive", 0.396f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.058f }, { "arpNoteLength", 0.447f }, { "env1A", 0.0014f },
            { "env1D", 0.275f }, { "env1S", 0.18f }, { "env1R", 0.239f }, { "env2A", 0.0039f },
            { "env2D", 0.267f }, { "env2S", 0.01f }, { "env2R", 0.17f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.612f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.354f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.395f }, { "delayMix", 0.344f }, { "delayTime", 295.8f }, { "delayFeedback", 0.513f },
            { "reverbMix", 0.346f }, { "reverbDecay", 2.55f }
        }
    });

    // 662: Shimmer Arp
    presets.push_back({
        "Shimmer Arp", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.351f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.208f }, { "unisonSpread", 0.693f },
            { "osc2Mix", 0.665f }, { "osc2Semi", 0.0f }, { "osc2Fine", -4.998f }, { "subMix", 0.39f },
            { "subShape", 1.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 2200.6f }, { "filter1Res", 0.343f },
            { "filter1EnvAmt", 0.554f }, { "filter1Drive", 0.241f }, { "arpMode", 5.0f }, { "arpRate", 3.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.235f }, { "arpNoteLength", 0.395f }, { "env1A", 0.0038f },
            { "env1D", 0.213f }, { "env1S", 0.11f }, { "env1R", 0.215f }, { "env2A", 0.0035f },
            { "env2D", 0.277f }, { "env2S", 0.02f }, { "env2R", 0.191f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.554f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.305f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.253f }, { "delayMix", 0.371f }, { "delayTime", 301.3f }, { "delayFeedback", 0.462f },
            { "reverbMix", 0.324f }, { "reverbDecay", 3.7f }
        }
    });

    // 663: Tangerine Line
    presets.push_back({
        "Tangerine Line", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.579f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.279f }, { "unisonSpread", 0.781f },
            { "osc2Mix", 0.661f }, { "osc2Semi", 0.0f }, { "osc2Fine", -2.966f }, { "subMix", 0.355f },
            { "subShape", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 915.9f }, { "filter1Res", 0.481f },
            { "filter1EnvAmt", 0.591f }, { "filter1Drive", 0.371f }, { "arpMode", 4.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 1.0f }, { "arpSwing", 0.2f }, { "arpNoteLength", 0.455f }, { "env1A", 0.0007f },
            { "env1D", 0.162f }, { "env1S", 0.09f }, { "env1R", 0.092f }, { "env2A", 0.0014f },
            { "env2D", 0.159f }, { "env2S", 0.04f }, { "env2R", 0.107f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.51f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.359f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.257f }, { "delayMix", 0.436f }, { "delayTime", 337.9f }, { "delayFeedback", 0.343f },
            { "reverbMix", 0.23f }, { "reverbDecay", 2.88f }
        }
    });

    // 664: Rave Trance Arp
    presets.push_back({
        "Rave Trance Arp", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.448f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.323f }, { "unisonSpread", 0.847f },
            { "osc2Mix", 0.574f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.467f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 1243.6f }, { "filter1Res", 0.483f },
            { "filter1EnvAmt", 0.524f }, { "filter1Drive", 0.294f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.23f }, { "arpNoteLength", 0.542f }, { "env1A", 0.0038f },
            { "env1D", 0.256f }, { "env1S", 0.18f }, { "env1R", 0.099f }, { "env2A", 0.0017f },
            { "env2D", 0.199f }, { "env2S", 0.04f }, { "env2R", 0.197f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.559f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.379f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.386f }, { "delayMix", 0.406f }, { "delayTime", 359.3f }, { "delayFeedback", 0.464f },
            { "reverbMix", 0.284f }, { "reverbDecay", 1.96f }
        }
    });

    // 665: Lunar Cascade
    presets.push_back({
        "Lunar Cascade", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.203f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.192f }, { "unisonSpread", 0.876f },
            { "osc2Mix", 0.592f }, { "osc2Semi", 0.0f }, { "osc2Fine", -0.489f }, { "subMix", 0.473f },
            { "subShape", 1.0f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 2291.5f }, { "filter1Res", 0.267f },
            { "filter1EnvAmt", 0.611f }, { "filter1Drive", 0.305f }, { "arpMode", 5.0f }, { "arpRate", 7.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.073f }, { "arpNoteLength", 0.471f }, { "env1A", 0.0024f },
            { "env1D", 0.171f }, { "env1S", 0.1f }, { "env1R", 0.132f }, { "env2A", 0.0027f },
            { "env2D", 0.281f }, { "env2S", 0.09f }, { "env2R", 0.186f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.609f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.373f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.305f }, { "delayMix", 0.347f }, { "delayTime", 257.4f }, { "delayFeedback", 0.423f },
            { "reverbMix", 0.291f }, { "reverbDecay", 3.02f }
        }
    });

    // 666: Step Pulse
    presets.push_back({
        "Step Pulse", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.475f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.208f }, { "unisonSpread", 0.732f },
            { "osc2Mix", 0.508f }, { "osc2Semi", 12.0f }, { "osc2Fine", -7.81f }, { "subMix", 0.365f },
            { "subShape", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 561.1f }, { "filter1Res", 0.423f },
            { "filter1EnvAmt", 0.48f }, { "filter1Drive", 0.353f }, { "arpMode", 4.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.182f }, { "arpNoteLength", 0.406f }, { "env1A", 0.0012f },
            { "env1D", 0.143f }, { "env1S", 0.1f }, { "env1R", 0.113f }, { "env2A", 0.0015f },
            { "env2D", 0.149f }, { "env2S", 0.11f }, { "env2R", 0.199f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.547f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.396f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.292f }, { "delayMix", 0.287f }, { "delayTime", 268.6f }, { "delayFeedback", 0.428f },
            { "reverbMix", 0.334f }, { "reverbDecay", 2.3f }
        }
    });

    // 667: Nova Energy
    presets.push_back({
        "Nova Energy", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.601f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.306f }, { "unisonSpread", 0.695f },
            { "osc2Mix", 0.758f }, { "osc2Semi", 12.0f }, { "osc2Fine", 5.178f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 2682.7f }, { "filter1Res", 0.321f },
            { "filter1EnvAmt", 0.602f }, { "filter1Drive", 0.411f }, { "arpMode", 6.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.178f }, { "arpNoteLength", 0.592f }, { "env1A", 0.0028f },
            { "env1D", 0.212f }, { "env1S", 0.09f }, { "env1R", 0.121f }, { "env2A", 0.0034f },
            { "env2D", 0.135f }, { "env2S", 0.09f }, { "env2R", 0.189f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.548f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.449f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.259f }, { "delayMix", 0.414f }, { "delayTime", 295.1f }, { "delayFeedback", 0.406f },
            { "reverbMix", 0.215f }, { "reverbDecay", 2.72f }
        }
    });

    // 668: Prism Drift
    presets.push_back({
        "Prism Drift", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.311f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.218f }, { "unisonSpread", 0.654f },
            { "osc2Mix", 0.618f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.108f }, { "subMix", 0.439f },
            { "subShape", 1.0f }, { "filter1Model", 2.0f }, { "filter1Cutoff", 2511.4f }, { "filter1Res", 0.47f },
            { "filter1EnvAmt", 0.507f }, { "filter1Drive", 0.213f }, { "arpMode", 5.0f }, { "arpRate", 7.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.194f }, { "arpNoteLength", 0.45f }, { "env1A", 0.0009f },
            { "env1D", 0.327f }, { "env1S", 0.1f }, { "env1R", 0.148f }, { "env2A", 0.0035f },
            { "env2D", 0.244f }, { "env2S", 0.09f }, { "env2R", 0.143f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.642f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.361f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.185f }, { "delayMix", 0.328f }, { "delayTime", 269.9f }, { "delayFeedback", 0.433f },
            { "reverbMix", 0.335f }, { "reverbDecay", 3.64f }
        }
    });

    // 669: Magnetic Cycle
    presets.push_back({
        "Magnetic Cycle", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.316f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.261f }, { "unisonSpread", 0.855f },
            { "osc2Mix", 0.674f }, { "osc2Semi", 0.0f }, { "osc2Fine", -7.145f }, { "subMix", 0.486f },
            { "subShape", 1.0f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 1217.5f }, { "filter1Res", 0.396f },
            { "filter1EnvAmt", 0.583f }, { "filter1Drive", 0.231f }, { "arpMode", 3.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.082f }, { "arpNoteLength", 0.426f }, { "env1A", 0.0039f },
            { "env1D", 0.319f }, { "env1S", 0.17f }, { "env1R", 0.101f }, { "env2A", 0.0008f },
            { "env2D", 0.161f }, { "env2S", 0.05f }, { "env2R", 0.179f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.545f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.343f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.234f }, { "delayMix", 0.311f }, { "delayTime", 260.4f }, { "delayFeedback", 0.416f },
            { "reverbMix", 0.316f }, { "reverbDecay", 3.79f }
        }
    });

    // 670: Trance Stepper
    presets.push_back({
        "Trance Stepper", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.521f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.236f }, { "unisonSpread", 0.797f },
            { "osc2Mix", 0.543f }, { "osc2Semi", 0.0f }, { "osc2Fine", 1.552f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 2467.6f }, { "filter1Res", 0.51f },
            { "filter1EnvAmt", 0.67f }, { "filter1Drive", 0.271f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.176f }, { "arpNoteLength", 0.45f }, { "env1A", 0.0024f },
            { "env1D", 0.225f }, { "env1S", 0.07f }, { "env1R", 0.203f }, { "env2A", 0.0037f },
            { "env2D", 0.232f }, { "env2S", 0.03f }, { "env2R", 0.152f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.569f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.427f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.222f }, { "delayMix", 0.405f }, { "delayTime", 296.1f }, { "delayFeedback", 0.362f },
            { "reverbMix", 0.285f }, { "reverbDecay", 3.74f }
        }
    });

    // 671: Echo Patterns
    presets.push_back({
        "Echo Patterns", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.348f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.233f }, { "unisonSpread", 0.859f },
            { "osc2Mix", 0.527f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.2f }, { "subMix", 0.393f },
            { "subShape", 1.0f }, { "filter1Model", 2.0f }, { "filter1Cutoff", 3328.7f }, { "filter1Res", 0.495f },
            { "filter1EnvAmt", 0.699f }, { "filter1Drive", 0.276f }, { "arpMode", 5.0f }, { "arpRate", 6.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.122f }, { "arpNoteLength", 0.437f }, { "env1A", 0.002f },
            { "env1D", 0.279f }, { "env1S", 0.17f }, { "env1R", 0.132f }, { "env2A", 0.002f },
            { "env2D", 0.136f }, { "env2S", 0.12f }, { "env2R", 0.134f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.565f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.438f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.377f }, { "delayMix", 0.418f }, { "delayTime", 382.7f }, { "delayFeedback", 0.466f },
            { "reverbMix", 0.204f }, { "reverbDecay", 3.75f }
        }
    });

    // 672: Sequencer Motion I
    presets.push_back({
        "Sequencer Motion I", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.396f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.228f }, { "unisonSpread", 0.836f },
            { "osc2Mix", 0.684f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.432f }, { "subMix", 0.255f },
            { "subShape", 1.0f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 677.0f }, { "filter1Res", 0.424f },
            { "filter1EnvAmt", 0.65f }, { "filter1Drive", 0.249f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.026f }, { "arpNoteLength", 0.583f }, { "env1A", 0.0026f },
            { "env1D", 0.273f }, { "env1S", 0.17f }, { "env1R", 0.13f }, { "env2A", 0.0022f },
            { "env2D", 0.227f }, { "env2S", 0.09f }, { "env2R", 0.173f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.566f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.332f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.372f }, { "delayMix", 0.31f }, { "delayTime", 373.4f }, { "delayFeedback", 0.493f },
            { "reverbMix", 0.236f }, { "reverbDecay", 3.57f }
        }
    });

    // 673: Neon Chords I
    presets.push_back({
        "Neon Chords I", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.609f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.184f }, { "unisonSpread", 0.733f },
            { "osc2Mix", 0.553f }, { "osc2Semi", 0.0f }, { "osc2Fine", -1.216f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 2604.2f }, { "filter1Res", 0.514f },
            { "filter1EnvAmt", 0.539f }, { "filter1Drive", 0.251f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.019f }, { "arpNoteLength", 0.417f }, { "env1A", 0.0025f },
            { "env1D", 0.325f }, { "env1S", 0.08f }, { "env1R", 0.133f }, { "env2A", 0.0006f },
            { "env2D", 0.237f }, { "env2S", 0.09f }, { "env2R", 0.105f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.506f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.372f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.362f }, { "delayMix", 0.353f }, { "delayTime", 340.9f }, { "delayFeedback", 0.401f },
            { "reverbMix", 0.369f }, { "reverbDecay", 2.83f }
        }
    });

    // 674: Crystal Bloom
    presets.push_back({
        "Crystal Bloom", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.433f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.315f }, { "unisonSpread", 0.678f },
            { "osc2Mix", 0.757f }, { "osc2Semi", 12.0f }, { "osc2Fine", 0.753f }, { "subMix", 0.375f },
            { "subShape", 1.0f }, { "filter1Model", 2.0f }, { "filter1Cutoff", 3473.4f }, { "filter1Res", 0.433f },
            { "filter1EnvAmt", 0.66f }, { "filter1Drive", 0.335f }, { "arpMode", 3.0f }, { "arpRate", 6.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.046f }, { "arpNoteLength", 0.572f }, { "env1A", 0.001f },
            { "env1D", 0.186f }, { "env1S", 0.06f }, { "env1R", 0.207f }, { "env2A", 0.0036f },
            { "env2D", 0.217f }, { "env2S", 0.0f }, { "env2R", 0.09f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.452f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.382f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.283f }, { "delayMix", 0.33f }, { "delayTime", 356.3f }, { "delayFeedback", 0.398f },
            { "reverbMix", 0.296f }, { "reverbDecay", 3.64f }
        }
    });

    // 675: Clockwork Arp
    presets.push_back({
        "Clockwork Arp", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.258f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.223f }, { "unisonSpread", 0.685f },
            { "osc2Mix", 0.685f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.734f }, { "subMix", 0.259f },
            { "subShape", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 1002.0f }, { "filter1Res", 0.494f },
            { "filter1EnvAmt", 0.691f }, { "filter1Drive", 0.212f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 1.0f }, { "arpSwing", 0.017f }, { "arpNoteLength", 0.4f }, { "env1A", 0.0014f },
            { "env1D", 0.185f }, { "env1S", 0.09f }, { "env1R", 0.234f }, { "env2A", 0.0022f },
            { "env2D", 0.174f }, { "env2S", 0.02f }, { "env2R", 0.128f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.524f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.404f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.243f }, { "delayMix", 0.44f }, { "delayTime", 383.8f }, { "delayFeedback", 0.418f },
            { "reverbMix", 0.243f }, { "reverbDecay", 2.43f }
        }
    });

    // 676: Quantum Arp
    presets.push_back({
        "Quantum Arp", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.2f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.225f }, { "unisonSpread", 0.774f },
            { "osc2Mix", 0.755f }, { "osc2Semi", 0.0f }, { "osc2Fine", -3.112f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 1059.0f }, { "filter1Res", 0.456f },
            { "filter1EnvAmt", 0.529f }, { "filter1Drive", 0.26f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.154f }, { "arpNoteLength", 0.423f }, { "env1A", 0.0033f },
            { "env1D", 0.319f }, { "env1S", 0.17f }, { "env1R", 0.094f }, { "env2A", 0.0017f },
            { "env2D", 0.286f }, { "env2S", 0.0f }, { "env2R", 0.149f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.478f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.375f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.365f }, { "delayMix", 0.294f }, { "delayTime", 352.3f }, { "delayFeedback", 0.371f },
            { "reverbMix", 0.298f }, { "reverbDecay", 1.97f }
        }
    });

    // 677: Shimmer Mirage
    presets.push_back({
        "Shimmer Mirage", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.404f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.262f }, { "unisonSpread", 0.828f },
            { "osc2Mix", 0.715f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.274f }, { "subMix", 0.282f },
            { "subShape", 1.0f }, { "filter1Model", 2.0f }, { "filter1Cutoff", 3444.7f }, { "filter1Res", 0.325f },
            { "filter1EnvAmt", 0.683f }, { "filter1Drive", 0.412f }, { "arpMode", 5.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.108f }, { "arpNoteLength", 0.487f }, { "env1A", 0.0011f },
            { "env1D", 0.244f }, { "env1S", 0.14f }, { "env1R", 0.096f }, { "env2A", 0.0019f },
            { "env2D", 0.297f }, { "env2S", 0.04f }, { "env2R", 0.178f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.635f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.371f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.338f }, { "delayMix", 0.388f }, { "delayTime", 269.9f }, { "delayFeedback", 0.481f },
            { "reverbMix", 0.332f }, { "reverbDecay", 3.78f }
        }
    });

    // 678: Clockwork Grid
    presets.push_back({
        "Clockwork Grid", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.508f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.215f }, { "unisonSpread", 0.738f },
            { "osc2Mix", 0.62f }, { "osc2Semi", 0.0f }, { "osc2Fine", 2.686f }, { "subMix", 0.356f },
            { "subShape", 1.0f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 863.8f }, { "filter1Res", 0.264f },
            { "filter1EnvAmt", 0.648f }, { "filter1Drive", 0.221f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpSwing", 0.105f }, { "arpNoteLength", 0.541f }, { "env1A", 0.0025f },
            { "env1D", 0.185f }, { "env1S", 0.09f }, { "env1R", 0.222f }, { "env2A", 0.0007f },
            { "env2D", 0.234f }, { "env2S", 0.04f }, { "env2R", 0.198f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.594f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.445f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.268f }, { "delayMix", 0.42f }, { "delayTime", 372.2f }, { "delayFeedback", 0.382f },
            { "reverbMix", 0.287f }, { "reverbDecay", 3.17f }
        }
    });

    // 679: HyperSaw Energy
    presets.push_back({
        "HyperSaw Energy", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.452f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.274f }, { "unisonSpread", 0.882f },
            { "osc2Mix", 0.574f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.987f }, { "subMix", 0.0f },
            { "subShape", 1.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 1092.7f }, { "filter1Res", 0.307f },
            { "filter1EnvAmt", 0.561f }, { "filter1Drive", 0.351f }, { "arpMode", 3.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 3.0f }, { "arpSwing", 0.233f }, { "arpNoteLength", 0.584f }, { "env1A", 0.0037f },
            { "env1D", 0.163f }, { "env1S", 0.04f }, { "env1R", 0.089f }, { "env2A", 0.002f },
            { "env2D", 0.188f }, { "env2S", 0.06f }, { "env2R", 0.091f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.483f }, { "mod2Src", 12.0f }, { "mod2Dst", 19.0f },
            { "mod2Amt", 0.347f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.394f }, { "delayMix", 0.316f }, { "delayTime", 386.4f }, { "delayFeedback", 0.51f },
            { "reverbMix", 0.211f }, { "reverbDecay", 3.97f }
        }
    });

    // 680: Grand Horns
    presets.push_back({
        "Grand Horns", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.331f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.315f }, { "unisonSpread", 0.588f },
            { "osc2Mix", 0.884f }, { "osc2Semi", 0.0f }, { "osc2Fine", 15.091f }, { "vintageDrift", 0.523f },
            { "voiceSpread", 0.748f }, { "filter1Model", 4.0f }, { "filter1Cutoff", 2205.9f }, { "filter1Res", 0.287f },
            { "filter1EnvAmt", 0.56f }, { "filter1Drive", 0.396f }, { "env1A", 0.02f }, { "env1D", 0.841f },
            { "env1S", 0.71f }, { "env1R", 0.243f }, { "env2A", 0.025f }, { "env2D", 0.566f },
            { "env2S", 0.62f }, { "env2R", 0.478f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.448f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.437f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.293f },
            { "delayMix", 0.092f }, { "reverbMix", 0.322f }, { "reverbDecay", 4.02f }
        }
    });

    // 681: CS-80 Brass Swell I
    presets.push_back({
        "CS-80 Brass Swell I", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.262f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.337f }, { "unisonSpread", 0.584f },
            { "osc2Mix", 0.814f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.816f }, { "vintageDrift", 0.529f },
            { "voiceSpread", 0.623f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 1450.8f }, { "filter1Res", 0.415f },
            { "filter1EnvAmt", 0.493f }, { "filter1Drive", 0.321f }, { "env1A", 0.028f }, { "env1D", 0.772f },
            { "env1S", 0.82f }, { "env1R", 0.268f }, { "env2A", 0.054f }, { "env2D", 0.425f },
            { "env2S", 0.49f }, { "env2R", 0.301f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.49f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.348f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.394f },
            { "delayMix", 0.181f }, { "reverbMix", 0.388f }, { "reverbDecay", 4.53f }
        }
    });

    // 682: Bold Anthem Brass
    presets.push_back({
        "Bold Anthem Brass", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.209f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.266f }, { "unisonSpread", 0.629f },
            { "osc2Mix", 0.79f }, { "osc2Semi", 0.0f }, { "osc2Fine", 13.744f }, { "vintageDrift", 0.442f },
            { "voiceSpread", 0.746f }, { "filter1Model", 3.0f }, { "filter1Cutoff", 2704.1f }, { "filter1Res", 0.301f },
            { "filter1EnvAmt", 0.524f }, { "filter1Drive", 0.324f }, { "env1A", 0.031f }, { "env1D", 0.512f },
            { "env1S", 0.73f }, { "env1R", 0.322f }, { "env2A", 0.055f }, { "env2D", 0.786f },
            { "env2S", 0.62f }, { "env2R", 0.386f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.485f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.49f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.358f },
            { "delayMix", 0.138f }, { "reverbMix", 0.361f }, { "reverbDecay", 3.95f }
        }
    });

    // 683: Noir Brass Swell
    presets.push_back({
        "Noir Brass Swell", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.277f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.304f }, { "unisonSpread", 0.793f },
            { "osc2Mix", 0.78f }, { "osc2Semi", 0.0f }, { "osc2Fine", 13.889f }, { "vintageDrift", 0.56f },
            { "voiceSpread", 0.684f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 2219.3f }, { "filter1Res", 0.338f },
            { "filter1EnvAmt", 0.497f }, { "filter1Drive", 0.355f }, { "env1A", 0.097f }, { "env1D", 0.687f },
            { "env1S", 0.83f }, { "env1R", 0.628f }, { "env2A", 0.157f }, { "env2D", 0.837f },
            { "env2S", 0.68f }, { "env2R", 0.353f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.486f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.405f },
            { "delayMix", 0.185f }, { "reverbMix", 0.335f }, { "reverbDecay", 4.51f }
        }
    });

    // 684: Analog Ensemble
    presets.push_back({
        "Analog Ensemble", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.302f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.334f }, { "unisonSpread", 0.671f },
            { "osc2Mix", 0.86f }, { "osc2Semi", 0.0f }, { "osc2Fine", 14.375f }, { "vintageDrift", 0.494f },
            { "voiceSpread", 0.696f }, { "filter1Model", 4.0f }, { "filter1Cutoff", 2065.6f }, { "filter1Res", 0.265f },
            { "filter1EnvAmt", 0.618f }, { "filter1Drive", 0.364f }, { "env1A", 0.018f }, { "env1D", 0.763f },
            { "env1S", 0.82f }, { "env1R", 0.456f }, { "env2A", 0.033f }, { "env2D", 0.799f },
            { "env2S", 0.68f }, { "env2R", 0.309f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.509f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.445f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.287f },
            { "delayMix", 0.201f }, { "reverbMix", 0.379f }, { "reverbDecay", 1.82f }
        }
    });

    // 685: Warm Brass Swell
    presets.push_back({
        "Warm Brass Swell", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.289f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.243f }, { "unisonSpread", 0.606f },
            { "osc2Mix", 0.787f }, { "osc2Semi", 0.0f }, { "osc2Fine", 11.978f }, { "vintageDrift", 0.619f },
            { "voiceSpread", 0.727f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 2021.0f }, { "filter1Res", 0.325f },
            { "filter1EnvAmt", 0.581f }, { "filter1Drive", 0.346f }, { "env1A", 0.073f }, { "env1D", 0.42f },
            { "env1S", 0.71f }, { "env1R", 0.357f }, { "env2A", 0.066f }, { "env2D", 0.803f },
            { "env2S", 0.64f }, { "env2R", 0.394f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.485f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.489f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.392f },
            { "delayMix", 0.131f }, { "reverbMix", 0.327f }, { "reverbDecay", 2.03f }
        }
    });

    // 686: Golden Anthem Brass
    presets.push_back({
        "Golden Anthem Brass", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.306f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.241f }, { "unisonSpread", 0.762f },
            { "osc2Mix", 0.774f }, { "osc2Semi", 0.0f }, { "osc2Fine", 13.005f }, { "vintageDrift", 0.502f },
            { "voiceSpread", 0.681f }, { "filter1Model", 4.0f }, { "filter1Cutoff", 3514.2f }, { "filter1Res", 0.246f },
            { "filter1EnvAmt", 0.575f }, { "filter1Drive", 0.318f }, { "env1A", 0.043f }, { "env1D", 0.668f },
            { "env1S", 0.81f }, { "env1R", 0.275f }, { "env2A", 0.031f }, { "env2D", 0.811f },
            { "env2S", 0.65f }, { "env2R", 0.39f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.562f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.396f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.321f },
            { "delayMix", 0.184f }, { "reverbMix", 0.245f }, { "reverbDecay", 3.99f }
        }
    });

    // 687: Blade Trombone
    presets.push_back({
        "Blade Trombone", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.282f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.327f }, { "unisonSpread", 0.634f },
            { "osc2Mix", 0.818f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.87f }, { "vintageDrift", 0.491f },
            { "voiceSpread", 0.625f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 1579.1f }, { "filter1Res", 0.356f },
            { "filter1EnvAmt", 0.633f }, { "filter1Drive", 0.372f }, { "env1A", 0.129f }, { "env1D", 0.757f },
            { "env1S", 0.79f }, { "env1R", 0.383f }, { "env2A", 0.129f }, { "env2D", 0.847f },
            { "env2S", 0.67f }, { "env2R", 0.229f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.513f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.452f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.356f },
            { "delayMix", 0.138f }, { "reverbMix", 0.251f }, { "reverbDecay", 4.46f }
        }
    });

    // 688: Grand Brass
    presets.push_back({
        "Grand Brass", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.324f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.245f }, { "unisonSpread", 0.77f },
            { "osc2Mix", 0.861f }, { "osc2Semi", 0.0f }, { "osc2Fine", 12.394f }, { "vintageDrift", 0.605f },
            { "voiceSpread", 0.632f }, { "filter1Model", 3.0f }, { "filter1Cutoff", 4140.1f }, { "filter1Res", 0.278f },
            { "filter1EnvAmt", 0.569f }, { "filter1Drive", 0.411f }, { "env1A", 0.041f }, { "env1D", 0.948f },
            { "env1S", 0.84f }, { "env1R", 0.299f }, { "env2A", 0.027f }, { "env2D", 0.742f },
            { "env2S", 0.67f }, { "env2R", 0.225f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.43f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.391f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.399f },
            { "delayMix", 0.11f }, { "reverbMix", 0.319f }, { "reverbDecay", 3.29f }
        }
    });

    // 689: Symphonic Ensemble
    presets.push_back({
        "Symphonic Ensemble", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.29f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.251f }, { "unisonSpread", 0.588f },
            { "osc2Mix", 0.827f }, { "osc2Semi", 0.0f }, { "osc2Fine", 15.515f }, { "vintageDrift", 0.413f },
            { "voiceSpread", 0.675f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 1724.5f }, { "filter1Res", 0.261f },
            { "filter1EnvAmt", 0.519f }, { "filter1Drive", 0.232f }, { "env1A", 0.117f }, { "env1D", 0.675f },
            { "env1S", 0.71f }, { "env1R", 0.4f }, { "env2A", 0.088f }, { "env2D", 0.839f },
            { "env2S", 0.59f }, { "env2R", 0.404f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.525f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.515f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.347f },
            { "delayMix", 0.177f }, { "reverbMix", 0.431f }, { "reverbDecay", 3.45f }
        }
    });

    // 690: Stadium Brass
    presets.push_back({
        "Stadium Brass", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.336f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.288f }, { "unisonSpread", 0.759f },
            { "osc2Mix", 0.865f }, { "osc2Semi", 0.0f }, { "osc2Fine", 12.007f }, { "vintageDrift", 0.547f },
            { "voiceSpread", 0.68f }, { "filter1Model", 3.0f }, { "filter1Cutoff", 2923.2f }, { "filter1Res", 0.252f },
            { "filter1EnvAmt", 0.6f }, { "filter1Drive", 0.347f }, { "env1A", 0.018f }, { "env1D", 0.45f },
            { "env1S", 0.83f }, { "env1R", 0.595f }, { "env2A", 0.052f }, { "env2D", 0.726f },
            { "env2S", 0.54f }, { "env2R", 0.319f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.556f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.337f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.35f },
            { "delayMix", 0.171f }, { "reverbMix", 0.242f }, { "reverbDecay", 3.72f }
        }
    });

    // 691: Velvet Horn
    presets.push_back({
        "Velvet Horn", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.358f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.332f }, { "unisonSpread", 0.751f },
            { "osc2Mix", 0.86f }, { "osc2Semi", 0.0f }, { "osc2Fine", 15.197f }, { "vintageDrift", 0.599f },
            { "voiceSpread", 0.629f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 1401.9f }, { "filter1Res", 0.336f },
            { "filter1EnvAmt", 0.512f }, { "filter1Drive", 0.317f }, { "env1A", 0.113f }, { "env1D", 0.639f },
            { "env1S", 0.69f }, { "env1R", 0.579f }, { "env2A", 0.157f }, { "env2D", 0.4f },
            { "env2S", 0.68f }, { "env2R", 0.35f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.47f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.433f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.372f },
            { "delayMix", 0.176f }, { "reverbMix", 0.395f }, { "reverbDecay", 3.78f }
        }
    });

    // 692: Power Synth Brass
    presets.push_back({
        "Power Synth Brass", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.324f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.288f }, { "unisonSpread", 0.653f },
            { "osc2Mix", 0.785f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.277f }, { "vintageDrift", 0.511f },
            { "voiceSpread", 0.79f }, { "filter1Model", 4.0f }, { "filter1Cutoff", 2680.7f }, { "filter1Res", 0.332f },
            { "filter1EnvAmt", 0.602f }, { "filter1Drive", 0.291f }, { "env1A", 0.019f }, { "env1D", 0.704f },
            { "env1S", 0.76f }, { "env1R", 0.605f }, { "env2A", 0.036f }, { "env2D", 0.754f },
            { "env2S", 0.5f }, { "env2R", 0.336f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.467f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.517f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.409f },
            { "delayMix", 0.165f }, { "reverbMix", 0.345f }, { "reverbDecay", 3.25f }
        }
    });

    // 693: Heavy Chords
    presets.push_back({
        "Heavy Chords", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.208f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.321f }, { "unisonSpread", 0.622f },
            { "osc2Mix", 0.874f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.701f }, { "vintageDrift", 0.441f },
            { "voiceSpread", 0.731f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 1494.2f }, { "filter1Res", 0.371f },
            { "filter1EnvAmt", 0.517f }, { "filter1Drive", 0.235f }, { "env1A", 0.039f }, { "env1D", 0.857f },
            { "env1S", 0.77f }, { "env1R", 0.649f }, { "env2A", 0.053f }, { "env2D", 0.576f },
            { "env2S", 0.51f }, { "env2R", 0.497f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.53f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.448f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.442f },
            { "delayMix", 0.096f }, { "reverbMix", 0.377f }, { "reverbDecay", 3.54f }
        }
    });

    // 694: Stadium Ensemble
    presets.push_back({
        "Stadium Ensemble", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.228f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.33f }, { "unisonSpread", 0.733f },
            { "osc2Mix", 0.886f }, { "osc2Semi", 0.0f }, { "osc2Fine", 11.663f }, { "vintageDrift", 0.519f },
            { "voiceSpread", 0.738f }, { "filter1Model", 4.0f }, { "filter1Cutoff", 2093.0f }, { "filter1Res", 0.264f },
            { "filter1EnvAmt", 0.432f }, { "filter1Drive", 0.251f }, { "env1A", 0.043f }, { "env1D", 0.694f },
            { "env1S", 0.71f }, { "env1R", 0.545f }, { "env2A", 0.03f }, { "env2D", 0.507f },
            { "env2S", 0.55f }, { "env2R", 0.478f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.428f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.334f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.447f },
            { "delayMix", 0.188f }, { "reverbMix", 0.43f }, { "reverbDecay", 4.38f }
        }
    });

    // 695: Warm Chords
    presets.push_back({
        "Warm Chords", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.253f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.218f }, { "unisonSpread", 0.646f },
            { "osc2Mix", 0.883f }, { "osc2Semi", 0.0f }, { "osc2Fine", 13.56f }, { "vintageDrift", 0.499f },
            { "voiceSpread", 0.657f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 2031.9f }, { "filter1Res", 0.304f },
            { "filter1EnvAmt", 0.456f }, { "filter1Drive", 0.406f }, { "env1A", 0.108f }, { "env1D", 0.842f },
            { "env1S", 0.74f }, { "env1R", 0.363f }, { "env2A", 0.06f }, { "env2D", 0.818f },
            { "env2S", 0.63f }, { "env2R", 0.299f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.519f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.349f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.391f },
            { "delayMix", 0.116f }, { "reverbMix", 0.421f }, { "reverbDecay", 4.35f }
        }
    });

    // 696: Super Section
    presets.push_back({
        "Super Section", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.256f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.316f }, { "unisonSpread", 0.751f },
            { "osc2Mix", 0.878f }, { "osc2Semi", 0.0f }, { "osc2Fine", 15.69f }, { "vintageDrift", 0.444f },
            { "voiceSpread", 0.706f }, { "filter1Model", 4.0f }, { "filter1Cutoff", 3453.4f }, { "filter1Res", 0.223f },
            { "filter1EnvAmt", 0.543f }, { "filter1Drive", 0.318f }, { "env1A", 0.033f }, { "env1D", 0.465f },
            { "env1S", 0.73f }, { "env1R", 0.527f }, { "env2A", 0.035f }, { "env2D", 0.791f },
            { "env2S", 0.52f }, { "env2R", 0.412f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.549f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.398f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.352f },
            { "delayMix", 0.142f }, { "reverbMix", 0.359f }, { "reverbDecay", 2.1f }
        }
    });

    // 697: Noir Braam
    presets.push_back({
        "Noir Braam", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.246f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.248f }, { "unisonSpread", 0.765f },
            { "osc2Mix", 0.81f }, { "osc2Semi", 0.0f }, { "osc2Fine", 15.293f }, { "vintageDrift", 0.538f },
            { "voiceSpread", 0.645f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 1770.1f }, { "filter1Res", 0.427f },
            { "filter1EnvAmt", 0.488f }, { "filter1Drive", 0.249f }, { "env1A", 0.117f }, { "env1D", 0.703f },
            { "env1S", 0.76f }, { "env1R", 0.438f }, { "env2A", 0.059f }, { "env2D", 0.813f },
            { "env2S", 0.5f }, { "env2R", 0.568f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.544f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.357f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.409f },
            { "delayMix", 0.185f }, { "reverbMix", 0.445f }, { "reverbDecay", 3.38f }
        }
    });

    // 698: Classic Fanfare
    presets.push_back({
        "Classic Fanfare", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.227f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.212f }, { "unisonSpread", 0.651f },
            { "osc2Mix", 0.771f }, { "osc2Semi", 0.0f }, { "osc2Fine", 13.615f }, { "vintageDrift", 0.447f },
            { "voiceSpread", 0.711f }, { "filter1Model", 4.0f }, { "filter1Cutoff", 4071.6f }, { "filter1Res", 0.332f },
            { "filter1EnvAmt", 0.567f }, { "filter1Drive", 0.395f }, { "env1A", 0.041f }, { "env1D", 0.444f },
            { "env1S", 0.79f }, { "env1R", 0.406f }, { "env2A", 0.053f }, { "env2D", 0.467f },
            { "env2S", 0.5f }, { "env2R", 0.442f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.512f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.476f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.359f },
            { "delayMix", 0.177f }, { "reverbMix", 0.437f }, { "reverbDecay", 2.35f }
        }
    });

    // 699: Majestic Trombone
    presets.push_back({
        "Majestic Trombone", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.188f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.243f }, { "unisonSpread", 0.746f },
            { "osc2Mix", 0.864f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.413f }, { "vintageDrift", 0.441f },
            { "voiceSpread", 0.793f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 1492.7f }, { "filter1Res", 0.419f },
            { "filter1EnvAmt", 0.579f }, { "filter1Drive", 0.383f }, { "env1A", 0.052f }, { "env1D", 0.847f },
            { "env1S", 0.75f }, { "env1R", 0.471f }, { "env2A", 0.14f }, { "env2D", 0.803f },
            { "env2S", 0.59f }, { "env2R", 0.572f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.516f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.325f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.287f },
            { "delayMix", 0.179f }, { "reverbMix", 0.305f }, { "reverbDecay", 2.41f }
        }
    });

    // 700: Analog Ensemble I
    presets.push_back({
        "Analog Ensemble I", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.235f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.266f }, { "unisonSpread", 0.685f },
            { "osc2Mix", 0.821f }, { "osc2Semi", 0.0f }, { "osc2Fine", 12.953f }, { "vintageDrift", 0.458f },
            { "voiceSpread", 0.634f }, { "filter1Model", 4.0f }, { "filter1Cutoff", 3312.9f }, { "filter1Res", 0.223f },
            { "filter1EnvAmt", 0.596f }, { "filter1Drive", 0.418f }, { "env1A", 0.033f }, { "env1D", 0.731f },
            { "env1S", 0.73f }, { "env1R", 0.546f }, { "env2A", 0.028f }, { "env2D", 0.692f },
            { "env2S", 0.52f }, { "env2R", 0.461f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.467f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.487f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.306f },
            { "delayMix", 0.171f }, { "reverbMix", 0.445f }, { "reverbDecay", 2.75f }
        }
    });

    // 701: Symphonic Horn
    presets.push_back({
        "Symphonic Horn", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.301f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.221f }, { "unisonSpread", 0.686f },
            { "osc2Mix", 0.841f }, { "osc2Semi", 0.0f }, { "osc2Fine", 14.243f }, { "vintageDrift", 0.577f },
            { "voiceSpread", 0.779f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 1296.1f }, { "filter1Res", 0.34f },
            { "filter1EnvAmt", 0.626f }, { "filter1Drive", 0.245f }, { "env1A", 0.097f }, { "env1D", 0.665f },
            { "env1S", 0.78f }, { "env1R", 0.58f }, { "env2A", 0.086f }, { "env2D", 0.578f },
            { "env2S", 0.63f }, { "env2R", 0.514f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.444f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.428f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.372f },
            { "delayMix", 0.173f }, { "reverbMix", 0.318f }, { "reverbDecay", 3.25f }
        }
    });

    // 702: Poly Horns
    presets.push_back({
        "Poly Horns", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.307f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.248f }, { "unisonSpread", 0.666f },
            { "osc2Mix", 0.883f }, { "osc2Semi", 0.0f }, { "osc2Fine", 12.39f }, { "vintageDrift", 0.416f },
            { "voiceSpread", 0.778f }, { "filter1Model", 4.0f }, { "filter1Cutoff", 3302.1f }, { "filter1Res", 0.215f },
            { "filter1EnvAmt", 0.506f }, { "filter1Drive", 0.398f }, { "env1A", 0.028f }, { "env1D", 0.424f },
            { "env1S", 0.8f }, { "env1R", 0.617f }, { "env2A", 0.046f }, { "env2D", 0.484f },
            { "env2S", 0.56f }, { "env2R", 0.399f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.434f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.426f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.362f },
            { "delayMix", 0.132f }, { "reverbMix", 0.301f }, { "reverbDecay", 2.34f }
        }
    });

    // 703: Epic Ensemble
    presets.push_back({
        "Epic Ensemble", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.191f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.33f }, { "unisonSpread", 0.721f },
            { "osc2Mix", 0.885f }, { "osc2Semi", 0.0f }, { "osc2Fine", 12.748f }, { "vintageDrift", 0.552f },
            { "voiceSpread", 0.749f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 1542.4f }, { "filter1Res", 0.317f },
            { "filter1EnvAmt", 0.463f }, { "filter1Drive", 0.346f }, { "env1A", 0.032f }, { "env1D", 0.827f },
            { "env1S", 0.75f }, { "env1R", 0.273f }, { "env2A", 0.157f }, { "env2D", 0.585f },
            { "env2S", 0.57f }, { "env2R", 0.378f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.548f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.492f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.293f },
            { "delayMix", 0.125f }, { "reverbMix", 0.448f }, { "reverbDecay", 2.2f }
        }
    });

    // 704: Grand Stabs
    presets.push_back({
        "Grand Stabs", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.322f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.331f }, { "unisonSpread", 0.599f },
            { "osc2Mix", 0.888f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.501f }, { "vintageDrift", 0.571f },
            { "voiceSpread", 0.764f }, { "filter1Model", 3.0f }, { "filter1Cutoff", 3015.1f }, { "filter1Res", 0.337f },
            { "filter1EnvAmt", 0.61f }, { "filter1Drive", 0.286f }, { "env1A", 0.016f }, { "env1D", 0.668f },
            { "env1S", 0.81f }, { "env1R", 0.476f }, { "env2A", 0.024f }, { "env2D", 0.544f },
            { "env2S", 0.66f }, { "env2R", 0.561f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.457f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.328f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.439f },
            { "delayMix", 0.156f }, { "reverbMix", 0.356f }, { "reverbDecay", 4.07f }
        }
    });

    // 705: Symphonic Braam
    presets.push_back({
        "Symphonic Braam", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.223f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.211f }, { "unisonSpread", 0.696f },
            { "osc2Mix", 0.798f }, { "osc2Semi", 0.0f }, { "osc2Fine", 13.906f }, { "vintageDrift", 0.565f },
            { "voiceSpread", 0.732f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 1670.5f }, { "filter1Res", 0.268f },
            { "filter1EnvAmt", 0.478f }, { "filter1Drive", 0.427f }, { "env1A", 0.092f }, { "env1D", 0.91f },
            { "env1S", 0.68f }, { "env1R", 0.551f }, { "env2A", 0.045f }, { "env2D", 0.836f },
            { "env2S", 0.62f }, { "env2R", 0.302f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.508f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.396f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.286f },
            { "delayMix", 0.115f }, { "reverbMix", 0.45f }, { "reverbDecay", 2.08f }
        }
    });

    // 706: Power Horns
    presets.push_back({
        "Power Horns", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.246f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.29f }, { "unisonSpread", 0.818f },
            { "osc2Mix", 0.776f }, { "osc2Semi", 0.0f }, { "osc2Fine", 11.802f }, { "vintageDrift", 0.432f },
            { "voiceSpread", 0.682f }, { "filter1Model", 3.0f }, { "filter1Cutoff", 2337.0f }, { "filter1Res", 0.281f },
            { "filter1EnvAmt", 0.485f }, { "filter1Drive", 0.418f }, { "env1A", 0.017f }, { "env1D", 0.616f },
            { "env1S", 0.73f }, { "env1R", 0.535f }, { "env2A", 0.041f }, { "env2D", 0.582f },
            { "env2S", 0.61f }, { "env2R", 0.415f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.544f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.416f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.374f },
            { "delayMix", 0.174f }, { "reverbMix", 0.406f }, { "reverbDecay", 3.84f }
        }
    });

    // 707: CS-80 Fanfare
    presets.push_back({
        "CS-80 Fanfare", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.186f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.266f }, { "unisonSpread", 0.805f },
            { "osc2Mix", 0.874f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.232f }, { "vintageDrift", 0.449f },
            { "voiceSpread", 0.76f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 2069.7f }, { "filter1Res", 0.431f },
            { "filter1EnvAmt", 0.646f }, { "filter1Drive", 0.345f }, { "env1A", 0.087f }, { "env1D", 0.706f },
            { "env1S", 0.81f }, { "env1R", 0.622f }, { "env2A", 0.13f }, { "env2D", 0.611f },
            { "env2S", 0.54f }, { "env2R", 0.346f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.543f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.475f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.344f },
            { "delayMix", 0.159f }, { "reverbMix", 0.273f }, { "reverbDecay", 2.87f }
        }
    });

    // 708: Poly Trumpets
    presets.push_back({
        "Poly Trumpets", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.217f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.25f }, { "unisonSpread", 0.593f },
            { "osc2Mix", 0.897f }, { "osc2Semi", 0.0f }, { "osc2Fine", 13.815f }, { "vintageDrift", 0.438f },
            { "voiceSpread", 0.665f }, { "filter1Model", 4.0f }, { "filter1Cutoff", 2012.1f }, { "filter1Res", 0.252f },
            { "filter1EnvAmt", 0.466f }, { "filter1Drive", 0.294f }, { "env1A", 0.026f }, { "env1D", 0.799f },
            { "env1S", 0.84f }, { "env1R", 0.251f }, { "env2A", 0.036f }, { "env2D", 0.4f },
            { "env2S", 0.53f }, { "env2R", 0.525f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.445f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.475f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.321f },
            { "delayMix", 0.219f }, { "reverbMix", 0.248f }, { "reverbDecay", 3.46f }
        }
    });

    // 709: CS-80 Chords
    presets.push_back({
        "CS-80 Chords", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.315f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.233f }, { "unisonSpread", 0.707f },
            { "osc2Mix", 0.826f }, { "osc2Semi", 0.0f }, { "osc2Fine", 14.11f }, { "vintageDrift", 0.393f },
            { "voiceSpread", 0.689f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 1292.4f }, { "filter1Res", 0.352f },
            { "filter1EnvAmt", 0.608f }, { "filter1Drive", 0.416f }, { "env1A", 0.105f }, { "env1D", 0.778f },
            { "env1S", 0.82f }, { "env1R", 0.408f }, { "env2A", 0.053f }, { "env2D", 0.596f },
            { "env2S", 0.55f }, { "env2R", 0.342f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.57f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.411f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.38f },
            { "delayMix", 0.108f }, { "reverbMix", 0.281f }, { "reverbDecay", 2.73f }
        }
    });

    // 710: Golden Section
    presets.push_back({
        "Golden Section", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.24f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.221f }, { "unisonSpread", 0.596f },
            { "osc2Mix", 0.765f }, { "osc2Semi", 0.0f }, { "osc2Fine", 15.501f }, { "vintageDrift", 0.507f },
            { "voiceSpread", 0.682f }, { "filter1Model", 4.0f }, { "filter1Cutoff", 2279.5f }, { "filter1Res", 0.318f },
            { "filter1EnvAmt", 0.57f }, { "filter1Drive", 0.42f }, { "env1A", 0.021f }, { "env1D", 0.587f },
            { "env1S", 0.69f }, { "env1R", 0.327f }, { "env2A", 0.023f }, { "env2D", 0.557f },
            { "env2S", 0.67f }, { "env2R", 0.424f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.524f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.34f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.379f },
            { "delayMix", 0.152f }, { "reverbMix", 0.262f }, { "reverbDecay", 2.51f }
        }
    });

    // 711: Heavy Horn
    presets.push_back({
        "Heavy Horn", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.242f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.296f }, { "unisonSpread", 0.751f },
            { "osc2Mix", 0.874f }, { "osc2Semi", 0.0f }, { "osc2Fine", 13.66f }, { "vintageDrift", 0.514f },
            { "voiceSpread", 0.747f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 1430.8f }, { "filter1Res", 0.362f },
            { "filter1EnvAmt", 0.535f }, { "filter1Drive", 0.236f }, { "env1A", 0.135f }, { "env1D", 0.739f },
            { "env1S", 0.81f }, { "env1R", 0.351f }, { "env2A", 0.095f }, { "env2D", 0.402f },
            { "env2S", 0.63f }, { "env2R", 0.435f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.579f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.328f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.447f },
            { "delayMix", 0.177f }, { "reverbMix", 0.407f }, { "reverbDecay", 2.63f }
        }
    });

    // 712: Analog Synth Brass
    presets.push_back({
        "Analog Synth Brass", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.322f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.32f }, { "unisonSpread", 0.779f },
            { "osc2Mix", 0.811f }, { "osc2Semi", 0.0f }, { "osc2Fine", 15.387f }, { "vintageDrift", 0.435f },
            { "voiceSpread", 0.611f }, { "filter1Model", 4.0f }, { "filter1Cutoff", 2672.1f }, { "filter1Res", 0.332f },
            { "filter1EnvAmt", 0.587f }, { "filter1Drive", 0.231f }, { "env1A", 0.026f }, { "env1D", 0.897f },
            { "env1S", 0.69f }, { "env1R", 0.385f }, { "env2A", 0.02f }, { "env2D", 0.745f },
            { "env2S", 0.65f }, { "env2R", 0.548f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.537f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.457f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.332f },
            { "delayMix", 0.122f }, { "reverbMix", 0.347f }, { "reverbDecay", 4.21f }
        }
    });

    // 713: Cyber Ensemble
    presets.push_back({
        "Cyber Ensemble", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.358f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.31f }, { "unisonSpread", 0.772f },
            { "osc2Mix", 0.793f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.966f }, { "vintageDrift", 0.598f },
            { "voiceSpread", 0.707f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 1110.9f }, { "filter1Res", 0.426f },
            { "filter1EnvAmt", 0.624f }, { "filter1Drive", 0.342f }, { "env1A", 0.085f }, { "env1D", 0.467f },
            { "env1S", 0.79f }, { "env1R", 0.465f }, { "env2A", 0.042f }, { "env2D", 0.749f },
            { "env2S", 0.52f }, { "env2R", 0.453f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.526f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.487f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.395f },
            { "delayMix", 0.12f }, { "reverbMix", 0.368f }, { "reverbDecay", 3.75f }
        }
    });

    // 714: 80s Horns
    presets.push_back({
        "80s Horns", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.281f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.335f }, { "unisonSpread", 0.816f },
            { "osc2Mix", 0.763f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.666f }, { "vintageDrift", 0.407f },
            { "voiceSpread", 0.621f }, { "filter1Model", 4.0f }, { "filter1Cutoff", 2579.5f }, { "filter1Res", 0.283f },
            { "filter1EnvAmt", 0.619f }, { "filter1Drive", 0.236f }, { "env1A", 0.026f }, { "env1D", 0.573f },
            { "env1S", 0.84f }, { "env1R", 0.636f }, { "env2A", 0.033f }, { "env2D", 0.802f },
            { "env2S", 0.51f }, { "env2R", 0.297f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.474f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.34f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.326f },
            { "delayMix", 0.08f }, { "reverbMix", 0.418f }, { "reverbDecay", 4.55f }
        }
    });

    // 715: CS-80 Synth Horn
    presets.push_back({
        "CS-80 Synth Horn", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.228f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.237f }, { "unisonSpread", 0.651f },
            { "osc2Mix", 0.846f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.893f }, { "vintageDrift", 0.521f },
            { "voiceSpread", 0.686f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 2115.4f }, { "filter1Res", 0.388f },
            { "filter1EnvAmt", 0.529f }, { "filter1Drive", 0.431f }, { "env1A", 0.025f }, { "env1D", 0.684f },
            { "env1S", 0.78f }, { "env1R", 0.412f }, { "env2A", 0.153f }, { "env2D", 0.538f },
            { "env2S", 0.57f }, { "env2R", 0.237f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.531f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.422f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.333f },
            { "delayMix", 0.17f }, { "reverbMix", 0.292f }, { "reverbDecay", 2.75f }
        }
    });

    // 716: Golden Trumpets
    presets.push_back({
        "Golden Trumpets", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.335f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.33f }, { "unisonSpread", 0.772f },
            { "osc2Mix", 0.805f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.345f }, { "vintageDrift", 0.425f },
            { "voiceSpread", 0.708f }, { "filter1Model", 4.0f }, { "filter1Cutoff", 3855.7f }, { "filter1Res", 0.254f },
            { "filter1EnvAmt", 0.433f }, { "filter1Drive", 0.265f }, { "env1A", 0.022f }, { "env1D", 0.668f },
            { "env1S", 0.74f }, { "env1R", 0.434f }, { "env2A", 0.05f }, { "env2D", 0.43f },
            { "env2S", 0.54f }, { "env2R", 0.487f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.528f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.367f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.384f },
            { "delayMix", 0.093f }, { "reverbMix", 0.418f }, { "reverbDecay", 2.17f }
        }
    });

    // 717: Epic Call
    presets.push_back({
        "Epic Call", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.287f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.272f }, { "unisonSpread", 0.792f },
            { "osc2Mix", 0.837f }, { "osc2Semi", 0.0f }, { "osc2Fine", 15.573f }, { "vintageDrift", 0.417f },
            { "voiceSpread", 0.629f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 2200.8f }, { "filter1Res", 0.355f },
            { "filter1EnvAmt", 0.478f }, { "filter1Drive", 0.417f }, { "env1A", 0.027f }, { "env1D", 0.907f },
            { "env1S", 0.74f }, { "env1R", 0.278f }, { "env2A", 0.155f }, { "env2D", 0.756f },
            { "env2S", 0.54f }, { "env2R", 0.447f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.443f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.487f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.419f },
            { "delayMix", 0.099f }, { "reverbMix", 0.391f }, { "reverbDecay", 3.44f }
        }
    });

    // 718: Power Synth Brass I
    presets.push_back({
        "Power Synth Brass I", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.338f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.249f }, { "unisonSpread", 0.773f },
            { "osc2Mix", 0.859f }, { "osc2Semi", 0.0f }, { "osc2Fine", 15.363f }, { "vintageDrift", 0.407f },
            { "voiceSpread", 0.727f }, { "filter1Model", 3.0f }, { "filter1Cutoff", 2983.7f }, { "filter1Res", 0.253f },
            { "filter1EnvAmt", 0.468f }, { "filter1Drive", 0.345f }, { "env1A", 0.022f }, { "env1D", 0.73f },
            { "env1S", 0.77f }, { "env1R", 0.453f }, { "env2A", 0.02f }, { "env2D", 0.812f },
            { "env2S", 0.59f }, { "env2R", 0.246f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.442f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.402f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.373f },
            { "delayMix", 0.151f }, { "reverbMix", 0.364f }, { "reverbDecay", 4.24f }
        }
    });

    // 719: Epic Trombone
    presets.push_back({
        "Epic Trombone", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.294f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.317f }, { "unisonSpread", 0.725f },
            { "osc2Mix", 0.825f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.401f }, { "vintageDrift", 0.493f },
            { "voiceSpread", 0.721f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 1952.4f }, { "filter1Res", 0.341f },
            { "filter1EnvAmt", 0.612f }, { "filter1Drive", 0.235f }, { "env1A", 0.126f }, { "env1D", 0.64f },
            { "env1S", 0.72f }, { "env1R", 0.49f }, { "env2A", 0.052f }, { "env2D", 0.639f },
            { "env2S", 0.64f }, { "env2R", 0.429f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.453f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.372f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.445f },
            { "delayMix", 0.098f }, { "reverbMix", 0.344f }, { "reverbDecay", 3.34f }
        }
    });

    // 720: Classic Synth Brass
    presets.push_back({
        "Classic Synth Brass", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.324f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.288f }, { "unisonSpread", 0.626f },
            { "osc2Mix", 0.79f }, { "osc2Semi", 0.0f }, { "osc2Fine", 11.096f }, { "vintageDrift", 0.616f },
            { "voiceSpread", 0.788f }, { "filter1Model", 4.0f }, { "filter1Cutoff", 1953.9f }, { "filter1Res", 0.251f },
            { "filter1EnvAmt", 0.584f }, { "filter1Drive", 0.28f }, { "env1A", 0.025f }, { "env1D", 0.492f },
            { "env1S", 0.82f }, { "env1R", 0.331f }, { "env2A", 0.04f }, { "env2D", 0.454f },
            { "env2S", 0.64f }, { "env2R", 0.395f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.469f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.506f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.291f },
            { "delayMix", 0.127f }, { "reverbMix", 0.254f }, { "reverbDecay", 1.84f }
        }
    });

    // 721: Symphonic Ensemble I
    presets.push_back({
        "Symphonic Ensemble I", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.356f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.309f }, { "unisonSpread", 0.765f },
            { "osc2Mix", 0.827f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.889f }, { "vintageDrift", 0.429f },
            { "voiceSpread", 0.726f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 1464.1f }, { "filter1Res", 0.264f },
            { "filter1EnvAmt", 0.476f }, { "filter1Drive", 0.439f }, { "env1A", 0.027f }, { "env1D", 0.745f },
            { "env1S", 0.7f }, { "env1R", 0.374f }, { "env2A", 0.08f }, { "env2D", 0.693f },
            { "env2S", 0.55f }, { "env2R", 0.456f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.539f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.5f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.391f },
            { "delayMix", 0.169f }, { "reverbMix", 0.29f }, { "reverbDecay", 4.52f }
        }
    });

    // 722: Classic Trumpets
    presets.push_back({
        "Classic Trumpets", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.311f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.32f }, { "unisonSpread", 0.584f },
            { "osc2Mix", 0.894f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.627f }, { "vintageDrift", 0.532f },
            { "voiceSpread", 0.754f }, { "filter1Model", 4.0f }, { "filter1Cutoff", 3344.2f }, { "filter1Res", 0.338f },
            { "filter1EnvAmt", 0.513f }, { "filter1Drive", 0.266f }, { "env1A", 0.014f }, { "env1D", 0.421f },
            { "env1S", 0.83f }, { "env1R", 0.567f }, { "env2A", 0.047f }, { "env2D", 0.543f },
            { "env2S", 0.52f }, { "env2R", 0.305f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.574f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.387f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.402f },
            { "delayMix", 0.118f }, { "reverbMix", 0.258f }, { "reverbDecay", 1.83f }
        }
    });

    // 723: Blade Fanfare
    presets.push_back({
        "Blade Fanfare", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.292f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.203f }, { "unisonSpread", 0.777f },
            { "osc2Mix", 0.788f }, { "osc2Semi", 0.0f }, { "osc2Fine", 14.404f }, { "vintageDrift", 0.416f },
            { "voiceSpread", 0.69f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 1788.4f }, { "filter1Res", 0.43f },
            { "filter1EnvAmt", 0.547f }, { "filter1Drive", 0.398f }, { "env1A", 0.071f }, { "env1D", 0.633f },
            { "env1S", 0.71f }, { "env1R", 0.465f }, { "env2A", 0.076f }, { "env2D", 0.398f },
            { "env2S", 0.56f }, { "env2R", 0.49f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.578f }, { "mod2Src", 9.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.409f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.357f },
            { "delayMix", 0.122f }, { "reverbMix", 0.309f }, { "reverbDecay", 3.32f }
        }
    });

    // 724: 80s Fanfare
    presets.push_back({
        "80s Fanfare", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.188f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.248f }, { "unisonSpread", 0.779f },
            { "osc2Mix", 0.9f }, { "osc2Semi", 0.0f }, { "osc2Fine", 14.335f }, { "vintageDrift", 0.506f },
            { "voiceSpread", 0.611f }, { "filter1Model", 3.0f }, { "filter1Cutoff", 2117.7f }, { "filter1Res", 0.261f },
            { "filter1EnvAmt", 0.524f }, { "filter1Drive", 0.243f }, { "env1A", 0.029f }, { "env1D", 0.58f },
            { "env1S", 0.78f }, { "env1R", 0.55f }, { "env2A", 0.026f }, { "env2D", 0.668f },
            { "env2S", 0.66f }, { "env2R", 0.571f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.529f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.366f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.318f },
            { "delayMix", 0.18f }, { "reverbMix", 0.246f }, { "reverbDecay", 2.89f }
        }
    });

    // 725: Time Horizon
    presets.push_back({
        "Time Horizon", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.752f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.54f }, { "unisonSpread", 0.9f },
            { "osc2Mix", 0.828f }, { "osc2Semi", 19.0f }, { "osc2Fine", -11.47f }, { "ringModMix", 0.166f },
            { "noiseLevel", 0.534f }, { "noiseColor", 0.707f }, { "filter1Model", 16.0f }, { "filter1Cutoff", 1160.8f },
            { "filter1Res", 0.456f }, { "filter1EnvAmt", 0.013f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.19f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.52f }, { "env1A", 1.17f },
            { "env1D", 3.481f }, { "env1S", 0.89f }, { "env1R", 1.914f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.777f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.599f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.62f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.388f },
            { "delayMix", 0.517f }, { "delayTime", 321.2f }, { "delayFeedback", 0.551f }, { "fx_delay_tape_mode", 3.0f },
            { "fx_delay_fdbk_200", 1.123f }, { "reverbType", 3.0f }, { "reverbMix", 0.53f }, { "reverbDecay", 11.41f },
            { "reverbSize", 2.37f }
        }
    });

    // 726: Sci-Fi Matrix
    presets.push_back({
        "Sci-Fi Matrix", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.599f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.419f }, { "unisonSpread", 0.94f },
            { "osc2Mix", 0.844f }, { "osc2Semi", -12.0f }, { "osc2Fine", -3.903f }, { "ringModMix", 0.699f },
            { "noiseLevel", 0.311f }, { "noiseColor", 0.658f }, { "filter1Model", 5.0f }, { "filter1Cutoff", 1785.9f },
            { "filter1Res", 0.76f }, { "filter1EnvAmt", 0.077f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 13.49f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.14f }, { "env1A", 0.869f },
            { "env1D", 2.829f }, { "env1S", 0.81f }, { "env1R", 2.422f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.721f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.483f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.366f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.265f },
            { "delayMix", 0.424f }, { "delayTime", 431.2f }, { "delayFeedback", 0.755f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.71f }, { "reverbDecay", 11.35f },
            { "reverbSize", 2.26f }
        }
    });

    // 727: Void Ambience
    presets.push_back({
        "Void Ambience", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.74f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.472f }, { "unisonSpread", 0.822f },
            { "osc2Mix", 0.673f }, { "osc2Semi", 7.0f }, { "osc2Fine", 14.55f }, { "ringModMix", 0.119f },
            { "noiseLevel", 0.476f }, { "noiseColor", 0.763f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 1200.0f },
            { "filter1Res", 0.694f }, { "filter1EnvAmt", 0.138f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.48f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.3f }, { "env1A", 0.986f },
            { "env1D", 4.344f }, { "env1S", 0.68f }, { "env1R", 2.159f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.694f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.585f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.415f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.463f },
            { "delayMix", 0.536f }, { "delayTime", 423.6f }, { "delayFeedback", 0.599f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.744f }, { "reverbDecay", 7.43f },
            { "reverbSize", 1.66f }
        }
    });

    // 728: Tape Pulse
    presets.push_back({
        "Tape Pulse", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.786f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.417f }, { "unisonSpread", 0.929f },
            { "osc2Mix", 0.794f }, { "osc2Semi", 7.0f }, { "osc2Fine", 18.77f }, { "ringModMix", 0.245f },
            { "noiseLevel", 0.562f }, { "noiseColor", 0.641f }, { "filter1Model", 16.0f }, { "filter1Cutoff", 2256.0f },
            { "filter1Res", 0.731f }, { "filter1EnvAmt", -0.175f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.62f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.22f }, { "env1A", 1.619f },
            { "env1D", 2.826f }, { "env1S", 0.78f }, { "env1R", 3.581f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.477f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.636f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.47f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.422f },
            { "delayMix", 0.588f }, { "delayTime", 373.7f }, { "delayFeedback", 0.739f }, { "fx_delay_tape_mode", 3.0f },
            { "fx_delay_fdbk_200", 0.984f }, { "reverbType", 3.0f }, { "reverbMix", 0.714f }, { "reverbDecay", 13.02f },
            { "reverbSize", 1.87f }
        }
    });

    // 729: Sci-Fi Matrix I
    presets.push_back({
        "Sci-Fi Matrix I", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.713f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.438f }, { "unisonSpread", 0.898f },
            { "osc2Mix", 0.607f }, { "osc2Semi", -12.0f }, { "osc2Fine", 6.802f }, { "ringModMix", 0.645f },
            { "noiseLevel", 0.388f }, { "noiseColor", 0.73f }, { "filter1Model", 5.0f }, { "filter1Cutoff", 593.8f },
            { "filter1Res", 0.666f }, { "filter1EnvAmt", 0.281f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 15.6f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.38f }, { "env1A", 0.548f },
            { "env1D", 3.359f }, { "env1S", 0.75f }, { "env1R", 4.439f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.535f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.656f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.556f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.446f },
            { "delayMix", 0.453f }, { "delayTime", 643.1f }, { "delayFeedback", 0.694f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.672f }, { "reverbDecay", 11.25f },
            { "reverbSize", 1.79f }
        }
    });

    // 730: Sub Tension
    presets.push_back({
        "Sub Tension", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.594f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.357f }, { "unisonSpread", 0.843f },
            { "osc2Mix", 0.735f }, { "osc2Semi", 19.0f }, { "osc2Fine", -20.251f }, { "ringModMix", 0.038f },
            { "noiseLevel", 0.382f }, { "noiseColor", 0.718f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 2054.5f },
            { "filter1Res", 0.608f }, { "filter1EnvAmt", 0.14f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.47f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.52f }, { "env1A", 0.497f },
            { "env1D", 2.979f }, { "env1S", 0.77f }, { "env1R", 2.225f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.537f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.688f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.408f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.359f },
            { "delayMix", 0.616f }, { "delayTime", 382.4f }, { "delayFeedback", 0.562f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.664f }, { "reverbDecay", 6.82f },
            { "reverbSize", 1.55f }
        }
    });

    // 731: Cosmic Delay FX
    presets.push_back({
        "Cosmic Delay FX", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.833f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.423f }, { "unisonSpread", 0.928f },
            { "osc2Mix", 0.705f }, { "osc2Semi", 7.0f }, { "osc2Fine", -1.421f }, { "ringModMix", 0.203f },
            { "noiseLevel", 0.622f }, { "noiseColor", 0.817f }, { "filter1Model", 8.0f }, { "filter1Cutoff", 1365.3f },
            { "filter1Res", 0.706f }, { "filter1EnvAmt", -0.207f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.42f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.35f }, { "env1A", 0.46f },
            { "env1D", 3.784f }, { "env1S", 0.69f }, { "env1R", 4.402f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.609f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.715f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.548f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.256f },
            { "delayMix", 0.478f }, { "delayTime", 493.5f }, { "delayFeedback", 0.682f }, { "fx_delay_tape_mode", 3.0f },
            { "fx_delay_fdbk_200", 0.915f }, { "reverbType", 3.0f }, { "reverbMix", 0.615f }, { "reverbDecay", 9.18f },
            { "reverbSize", 1.58f }
        }
    });

    // 732: Binary Emitter
    presets.push_back({
        "Binary Emitter", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.797f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.431f }, { "unisonSpread", 0.947f },
            { "osc2Mix", 0.758f }, { "osc2Semi", 7.0f }, { "osc2Fine", -8.785f }, { "ringModMix", 0.45f },
            { "noiseLevel", 0.405f }, { "noiseColor", 0.355f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 642.3f },
            { "filter1Res", 0.683f }, { "filter1EnvAmt", 0.117f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 14.08f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.16f }, { "env1A", 1.169f },
            { "env1D", 4.07f }, { "env1S", 0.67f }, { "env1R", 4.042f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.736f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.535f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.596f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.386f },
            { "delayMix", 0.446f }, { "delayTime", 652.5f }, { "delayFeedback", 0.587f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.716f }, { "reverbDecay", 9.78f },
            { "reverbSize", 1.79f }
        }
    });

    // 733: Atmospheric Soundscape
    presets.push_back({
        "Atmospheric Soundscape", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.635f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.284f }, { "unisonSpread", 0.871f },
            { "osc2Mix", 0.779f }, { "osc2Semi", 19.0f }, { "osc2Fine", 0.436f }, { "ringModMix", 0.024f },
            { "noiseLevel", 0.641f }, { "noiseColor", 0.665f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 1796.1f },
            { "filter1Res", 0.756f }, { "filter1EnvAmt", 0.643f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.46f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.49f }, { "env1A", 0.437f },
            { "env1D", 4.445f }, { "env1S", 0.7f }, { "env1R", 4.678f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.639f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.48f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.392f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.222f },
            { "delayMix", 0.505f }, { "delayTime", 296.6f }, { "delayFeedback", 0.575f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.69f }, { "reverbDecay", 7.63f },
            { "reverbSize", 1.78f }
        }
    });

    // 734: Warp Signal
    presets.push_back({
        "Warp Signal", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.742f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.329f }, { "unisonSpread", 0.999f },
            { "osc2Mix", 0.858f }, { "osc2Semi", 12.0f }, { "osc2Fine", -7.568f }, { "ringModMix", 0.119f },
            { "noiseLevel", 0.475f }, { "noiseColor", 0.409f }, { "filter1Model", 8.0f }, { "filter1Cutoff", 784.2f },
            { "filter1Res", 0.756f }, { "filter1EnvAmt", 0.009f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.31f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.2f }, { "env1A", 1.098f },
            { "env1D", 3.828f }, { "env1S", 0.89f }, { "env1R", 4.212f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.772f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.661f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.586f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.482f },
            { "delayMix", 0.412f }, { "delayTime", 408.3f }, { "delayFeedback", 0.775f }, { "fx_delay_tape_mode", 3.0f },
            { "fx_delay_fdbk_200", 0.988f }, { "reverbType", 3.0f }, { "reverbMix", 0.716f }, { "reverbDecay", 8.21f },
            { "reverbSize", 1.83f }
        }
    });

    // 735: Binary Machine
    presets.push_back({
        "Binary Machine", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.824f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.425f }, { "unisonSpread", 0.895f },
            { "osc2Mix", 0.62f }, { "osc2Semi", 19.0f }, { "osc2Fine", 18.517f }, { "ringModMix", 0.363f },
            { "noiseLevel", 0.466f }, { "noiseColor", 0.471f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 1551.8f },
            { "filter1Res", 0.467f }, { "filter1EnvAmt", 0.436f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 5.31f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.24f }, { "env1A", 1.387f },
            { "env1D", 2.515f }, { "env1S", 0.84f }, { "env1R", 4.756f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.735f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.5f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.508f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.411f },
            { "delayMix", 0.604f }, { "delayTime", 561.0f }, { "delayFeedback", 0.544f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.54f }, { "reverbDecay", 11.02f },
            { "reverbSize", 1.58f }
        }
    });

    // 736: Deep Tension I
    presets.push_back({
        "Deep Tension I", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.584f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.354f }, { "unisonSpread", 0.87f },
            { "osc2Mix", 0.856f }, { "osc2Semi", 7.0f }, { "osc2Fine", 14.579f }, { "ringModMix", 0.187f },
            { "noiseLevel", 0.614f }, { "noiseColor", 0.516f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 2370.9f },
            { "filter1Res", 0.529f }, { "filter1EnvAmt", 0.302f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.61f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.28f }, { "env1A", 1.22f },
            { "env1D", 1.775f }, { "env1S", 0.68f }, { "env1R", 2.918f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.623f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.481f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.642f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.271f },
            { "delayMix", 0.517f }, { "delayTime", 525.6f }, { "delayFeedback", 0.697f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.53f }, { "reverbDecay", 10.14f },
            { "reverbSize", 1.59f }
        }
    });

    // 737: Time Transmission
    presets.push_back({
        "Time Transmission", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.397f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.321f }, { "unisonSpread", 1.0f },
            { "osc2Mix", 0.709f }, { "osc2Semi", 7.0f }, { "osc2Fine", -21.032f }, { "ringModMix", 0.056f },
            { "noiseLevel", 0.413f }, { "noiseColor", 0.752f }, { "filter1Model", 8.0f }, { "filter1Cutoff", 2512.4f },
            { "filter1Res", 0.79f }, { "filter1EnvAmt", -0.19f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.35f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.35f }, { "env1A", 0.51f },
            { "env1D", 3.805f }, { "env1S", 0.88f }, { "env1R", 4.117f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.649f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.747f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.396f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.302f },
            { "delayMix", 0.617f }, { "delayTime", 673.4f }, { "delayFeedback", 0.55f }, { "fx_delay_tape_mode", 3.0f },
            { "fx_delay_fdbk_200", 0.829f }, { "reverbType", 3.0f }, { "reverbMix", 0.666f }, { "reverbDecay", 10.5f },
            { "reverbSize", 1.75f }
        }
    });

    // 738: Android Emitter
    presets.push_back({
        "Android Emitter", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.449f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.327f }, { "unisonSpread", 0.989f },
            { "osc2Mix", 0.868f }, { "osc2Semi", -12.0f }, { "osc2Fine", -7.009f }, { "ringModMix", 0.399f },
            { "noiseLevel", 0.382f }, { "noiseColor", 0.775f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 1631.8f },
            { "filter1Res", 0.683f }, { "filter1EnvAmt", 0.283f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 14.83f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.22f }, { "env1A", 0.916f },
            { "env1D", 3.593f }, { "env1S", 0.82f }, { "env1R", 2.736f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.571f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.473f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.374f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.361f },
            { "delayMix", 0.44f }, { "delayTime", 510.6f }, { "delayFeedback", 0.776f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.625f }, { "reverbDecay", 7.81f },
            { "reverbSize", 1.97f }
        }
    });

    // 739: Dark Drone
    presets.push_back({
        "Dark Drone", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.662f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.419f }, { "unisonSpread", 0.994f },
            { "osc2Mix", 0.698f }, { "osc2Semi", 12.0f }, { "osc2Fine", 10.968f }, { "ringModMix", 0.153f },
            { "noiseLevel", 0.354f }, { "noiseColor", 0.83f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 2182.8f },
            { "filter1Res", 0.773f }, { "filter1EnvAmt", -0.338f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.41f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.15f }, { "env1A", 1.376f },
            { "env1D", 1.76f }, { "env1S", 0.78f }, { "env1R", 2.017f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.568f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.659f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.458f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.307f },
            { "delayMix", 0.611f }, { "delayTime", 590.0f }, { "delayFeedback", 0.634f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.542f }, { "reverbDecay", 10.1f },
            { "reverbSize", 2.38f }
        }
    });

    // 740: Dub Signal
    presets.push_back({
        "Dub Signal", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.443f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.365f }, { "unisonSpread", 0.843f },
            { "osc2Mix", 0.67f }, { "osc2Semi", 19.0f }, { "osc2Fine", -24.848f }, { "ringModMix", 0.062f },
            { "noiseLevel", 0.558f }, { "noiseColor", 0.634f }, { "filter1Model", 8.0f }, { "filter1Cutoff", 1269.8f },
            { "filter1Res", 0.743f }, { "filter1EnvAmt", 0.038f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.49f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.21f }, { "env1A", 0.345f },
            { "env1D", 2.639f }, { "env1S", 0.83f }, { "env1R", 2.902f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.752f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.47f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.59f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.292f },
            { "delayMix", 0.496f }, { "delayTime", 489.7f }, { "delayFeedback", 0.581f }, { "fx_delay_tape_mode", 3.0f },
            { "fx_delay_fdbk_200", 0.988f }, { "reverbType", 3.0f }, { "reverbMix", 0.606f }, { "reverbDecay", 11.08f },
            { "reverbSize", 2.33f }
        }
    });

    // 741: Geiger Data
    presets.push_back({
        "Geiger Data", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.757f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.521f }, { "unisonSpread", 0.941f },
            { "osc2Mix", 0.841f }, { "osc2Semi", 12.0f }, { "osc2Fine", 17.039f }, { "ringModMix", 0.49f },
            { "noiseLevel", 0.554f }, { "noiseColor", 0.829f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 2033.3f },
            { "filter1Res", 0.74f }, { "filter1EnvAmt", 0.493f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 9.3f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.29f }, { "env1A", 0.422f },
            { "env1D", 1.523f }, { "env1S", 0.81f }, { "env1R", 4.881f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.657f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.655f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.63f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.317f },
            { "delayMix", 0.603f }, { "delayTime", 671.9f }, { "delayFeedback", 0.685f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.547f }, { "reverbDecay", 8.15f },
            { "reverbSize", 1.91f }
        }
    });

    // 742: Wind Ambience
    presets.push_back({
        "Wind Ambience", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.406f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.412f }, { "unisonSpread", 0.881f },
            { "osc2Mix", 0.716f }, { "osc2Semi", 19.0f }, { "osc2Fine", -17.149f }, { "ringModMix", 0.039f },
            { "noiseLevel", 0.322f }, { "noiseColor", 0.278f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 2057.7f },
            { "filter1Res", 0.677f }, { "filter1EnvAmt", -0.446f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.55f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.13f }, { "env1A", 0.704f },
            { "env1D", 1.957f }, { "env1S", 0.85f }, { "env1R", 2.464f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.742f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.706f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.409f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.407f },
            { "delayMix", 0.416f }, { "delayTime", 448.3f }, { "delayFeedback", 0.528f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.723f }, { "reverbDecay", 10.92f },
            { "reverbSize", 2.22f }
        }
    });

    // 743: Tape Delay FX
    presets.push_back({
        "Tape Delay FX", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.376f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.358f }, { "unisonSpread", 0.987f },
            { "osc2Mix", 0.629f }, { "osc2Semi", 12.0f }, { "osc2Fine", -8.999f }, { "ringModMix", 0.216f },
            { "noiseLevel", 0.355f }, { "noiseColor", 0.637f }, { "filter1Model", 16.0f }, { "filter1Cutoff", 767.2f },
            { "filter1Res", 0.569f }, { "filter1EnvAmt", -0.3f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.54f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.47f }, { "env1A", 0.817f },
            { "env1D", 3.189f }, { "env1S", 0.67f }, { "env1R", 2.584f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.772f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.657f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.569f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.292f },
            { "delayMix", 0.441f }, { "delayTime", 613.2f }, { "delayFeedback", 0.736f }, { "fx_delay_tape_mode", 3.0f },
            { "fx_delay_fdbk_200", 0.829f }, { "reverbType", 3.0f }, { "reverbMix", 0.729f }, { "reverbDecay", 10.15f },
            { "reverbSize", 2.09f }
        }
    });

    // 744: Satellite Machine
    presets.push_back({
        "Satellite Machine", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.517f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.411f }, { "unisonSpread", 0.997f },
            { "osc2Mix", 0.675f }, { "osc2Semi", -12.0f }, { "osc2Fine", 24.423f }, { "ringModMix", 0.419f },
            { "noiseLevel", 0.592f }, { "noiseColor", 0.464f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 716.5f },
            { "filter1Res", 0.529f }, { "filter1EnvAmt", 0.351f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 9.93f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.46f }, { "env1A", 1.503f },
            { "env1D", 4.013f }, { "env1S", 0.87f }, { "env1R", 2.438f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.681f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.502f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.459f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.519f },
            { "delayMix", 0.522f }, { "delayTime", 679.0f }, { "delayFeedback", 0.583f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.653f }, { "reverbDecay", 7.77f },
            { "reverbSize", 1.91f }
        }
    });

    // 745: Atmospheric Texture
    presets.push_back({
        "Atmospheric Texture", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.557f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.346f }, { "unisonSpread", 0.959f },
            { "osc2Mix", 0.868f }, { "osc2Semi", -12.0f }, { "osc2Fine", 17.062f }, { "ringModMix", 0.237f },
            { "noiseLevel", 0.626f }, { "noiseColor", 0.56f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 2293.7f },
            { "filter1Res", 0.505f }, { "filter1EnvAmt", 0.451f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.52f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.31f }, { "env1A", 1.694f },
            { "env1D", 4.163f }, { "env1S", 0.88f }, { "env1R", 3.277f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.46f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.516f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.646f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.262f },
            { "delayMix", 0.613f }, { "delayTime", 396.9f }, { "delayFeedback", 0.626f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.742f }, { "reverbDecay", 5.98f },
            { "reverbSize", 1.94f }
        }
    });

    // 746: Space Loop
    presets.push_back({
        "Space Loop", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.433f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.446f }, { "unisonSpread", 0.889f },
            { "osc2Mix", 0.603f }, { "osc2Semi", -12.0f }, { "osc2Fine", 1.221f }, { "ringModMix", 0.125f },
            { "noiseLevel", 0.383f }, { "noiseColor", 0.708f }, { "filter1Model", 8.0f }, { "filter1Cutoff", 496.2f },
            { "filter1Res", 0.603f }, { "filter1EnvAmt", -0.1f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.59f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.52f }, { "env1A", 1.092f },
            { "env1D", 2.23f }, { "env1S", 0.84f }, { "env1R", 2.88f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.745f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.467f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.49f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.488f },
            { "delayMix", 0.396f }, { "delayTime", 642.5f }, { "delayFeedback", 0.611f }, { "fx_delay_tape_mode", 3.0f },
            { "fx_delay_fdbk_200", 1.109f }, { "reverbType", 3.0f }, { "reverbMix", 0.513f }, { "reverbDecay", 6.68f },
            { "reverbSize", 2.04f }
        }
    });

    // 747: Binary Reactor
    presets.push_back({
        "Binary Reactor", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.508f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.441f }, { "unisonSpread", 0.886f },
            { "osc2Mix", 0.773f }, { "osc2Semi", 19.0f }, { "osc2Fine", 14.479f }, { "ringModMix", 0.686f },
            { "noiseLevel", 0.484f }, { "noiseColor", 0.679f }, { "filter1Model", 5.0f }, { "filter1Cutoff", 2161.8f },
            { "filter1Res", 0.623f }, { "filter1EnvAmt", -0.008f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 12.75f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.29f }, { "env1A", 1.166f },
            { "env1D", 4.289f }, { "env1S", 0.84f }, { "env1R", 3.546f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.476f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.498f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.484f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.469f },
            { "delayMix", 0.389f }, { "delayTime", 660.1f }, { "delayFeedback", 0.6f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.701f }, { "reverbDecay", 8.6f },
            { "reverbSize", 2.24f }
        }
    });

    // 748: Thunder Atmosphere
    presets.push_back({
        "Thunder Atmosphere", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.578f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.327f }, { "unisonSpread", 0.984f },
            { "osc2Mix", 0.834f }, { "osc2Semi", -12.0f }, { "osc2Fine", -0.739f }, { "ringModMix", 0.083f },
            { "noiseLevel", 0.613f }, { "noiseColor", 0.576f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 2268.1f },
            { "filter1Res", 0.553f }, { "filter1EnvAmt", 0.563f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.26f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.2f }, { "env1A", 1.591f },
            { "env1D", 4.329f }, { "env1S", 0.76f }, { "env1R", 2.276f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.663f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.723f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.511f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.319f },
            { "delayMix", 0.442f }, { "delayTime", 648.2f }, { "delayFeedback", 0.659f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.575f }, { "reverbDecay", 6.35f },
            { "reverbSize", 1.57f }
        }
    });

    // 749: Vortex Echoes
    presets.push_back({
        "Vortex Echoes", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.654f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.368f }, { "unisonSpread", 0.907f },
            { "osc2Mix", 0.715f }, { "osc2Semi", 7.0f }, { "osc2Fine", 11.438f }, { "ringModMix", 0.133f },
            { "noiseLevel", 0.384f }, { "noiseColor", 0.628f }, { "filter1Model", 8.0f }, { "filter1Cutoff", 1819.0f },
            { "filter1Res", 0.798f }, { "filter1EnvAmt", -0.088f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.26f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.24f }, { "env1A", 0.689f },
            { "env1D", 1.59f }, { "env1S", 0.8f }, { "env1R", 2.644f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.525f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.442f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.387f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.449f },
            { "delayMix", 0.42f }, { "delayTime", 480.5f }, { "delayFeedback", 0.529f }, { "fx_delay_tape_mode", 3.0f },
            { "fx_delay_fdbk_200", 0.808f }, { "reverbType", 3.0f }, { "reverbMix", 0.736f }, { "reverbDecay", 7.53f },
            { "reverbSize", 1.58f }
        }
    });

    // 750: Telemetry Reactor
    presets.push_back({
        "Telemetry Reactor", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.732f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.385f }, { "unisonSpread", 0.979f },
            { "osc2Mix", 0.694f }, { "osc2Semi", 7.0f }, { "osc2Fine", 12.267f }, { "ringModMix", 0.598f },
            { "noiseLevel", 0.332f }, { "noiseColor", 0.619f }, { "filter1Model", 5.0f }, { "filter1Cutoff", 2182.4f },
            { "filter1Res", 0.693f }, { "filter1EnvAmt", -0.122f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 12.13f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.46f }, { "env1A", 0.968f },
            { "env1D", 2.513f }, { "env1S", 0.84f }, { "env1R", 3.163f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.519f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.427f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.467f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.313f },
            { "delayMix", 0.452f }, { "delayTime", 478.3f }, { "delayFeedback", 0.628f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.63f }, { "reverbDecay", 10.06f },
            { "reverbSize", 1.81f }
        }
    });

    // 751: Tectonic Ambience
    presets.push_back({
        "Tectonic Ambience", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.459f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.518f }, { "unisonSpread", 0.838f },
            { "osc2Mix", 0.649f }, { "osc2Semi", 19.0f }, { "osc2Fine", 3.93f }, { "ringModMix", 0.061f },
            { "noiseLevel", 0.596f }, { "noiseColor", 0.35f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 1977.6f },
            { "filter1Res", 0.783f }, { "filter1EnvAmt", 0.138f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.46f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.15f }, { "env1A", 1.713f },
            { "env1D", 3.37f }, { "env1S", 0.69f }, { "env1R", 4.374f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.536f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.472f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.47f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.304f },
            { "delayMix", 0.386f }, { "delayTime", 513.1f }, { "delayFeedback", 0.774f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.633f }, { "reverbDecay", 9.04f },
            { "reverbSize", 2.28f }
        }
    });

    // 752: Spiral Delay FX
    presets.push_back({
        "Spiral Delay FX", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.693f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.406f }, { "unisonSpread", 0.828f },
            { "osc2Mix", 0.639f }, { "osc2Semi", 19.0f }, { "osc2Fine", -15.931f }, { "ringModMix", 0.061f },
            { "noiseLevel", 0.462f }, { "noiseColor", 0.398f }, { "filter1Model", 16.0f }, { "filter1Cutoff", 688.2f },
            { "filter1Res", 0.507f }, { "filter1EnvAmt", -0.307f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.56f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.43f }, { "env1A", 1.755f },
            { "env1D", 3.727f }, { "env1S", 0.85f }, { "env1R", 2.507f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.634f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.462f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.407f },
            { "delayMix", 0.436f }, { "delayTime", 345.2f }, { "delayFeedback", 0.522f }, { "fx_delay_tape_mode", 3.0f },
            { "fx_delay_fdbk_200", 0.858f }, { "reverbType", 3.0f }, { "reverbMix", 0.737f }, { "reverbDecay", 10.39f },
            { "reverbSize", 2.36f }
        }
    });

    // 753: Sci-Fi Reactor
    presets.push_back({
        "Sci-Fi Reactor", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.546f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.369f }, { "unisonSpread", 0.898f },
            { "osc2Mix", 0.756f }, { "osc2Semi", 19.0f }, { "osc2Fine", -16.511f }, { "ringModMix", 0.681f },
            { "noiseLevel", 0.524f }, { "noiseColor", 0.295f }, { "filter1Model", 5.0f }, { "filter1Cutoff", 834.0f },
            { "filter1Res", 0.796f }, { "filter1EnvAmt", 0.311f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 10.05f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.31f }, { "env1A", 1.04f },
            { "env1D", 2.872f }, { "env1S", 0.67f }, { "env1R", 1.998f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.586f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.441f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.383f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.291f },
            { "delayMix", 0.607f }, { "delayTime", 538.3f }, { "delayFeedback", 0.712f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.579f }, { "reverbDecay", 12.74f },
            { "reverbSize", 1.78f }
        }
    });

    // 754: Abyssal Soundscape
    presets.push_back({
        "Abyssal Soundscape", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.661f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.487f }, { "unisonSpread", 0.963f },
            { "osc2Mix", 0.682f }, { "osc2Semi", -12.0f }, { "osc2Fine", 8.777f }, { "ringModMix", 0.17f },
            { "noiseLevel", 0.494f }, { "noiseColor", 0.748f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 1272.0f },
            { "filter1Res", 0.453f }, { "filter1EnvAmt", 0.277f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.33f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.26f }, { "env1A", 1.146f },
            { "env1D", 4.341f }, { "env1S", 0.81f }, { "env1R", 3.228f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.578f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.498f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.372f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.381f },
            { "delayMix", 0.491f }, { "delayTime", 532.5f }, { "delayFeedback", 0.674f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.641f }, { "reverbDecay", 13.69f },
            { "reverbSize", 1.66f }
        }
    });

    // 755: Time Portal
    presets.push_back({
        "Time Portal", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.698f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.406f }, { "unisonSpread", 0.907f },
            { "osc2Mix", 0.652f }, { "osc2Semi", 19.0f }, { "osc2Fine", -17.956f }, { "ringModMix", 0.024f },
            { "noiseLevel", 0.634f }, { "noiseColor", 0.688f }, { "filter1Model", 16.0f }, { "filter1Cutoff", 1654.5f },
            { "filter1Res", 0.503f }, { "filter1EnvAmt", -0.299f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.46f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.46f }, { "env1A", 0.333f },
            { "env1D", 2.974f }, { "env1S", 0.77f }, { "env1R", 3.883f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.536f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.556f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.506f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.493f },
            { "delayMix", 0.39f }, { "delayTime", 471.2f }, { "delayFeedback", 0.56f }, { "fx_delay_tape_mode", 3.0f },
            { "fx_delay_fdbk_200", 1.119f }, { "reverbType", 3.0f }, { "reverbMix", 0.774f }, { "reverbDecay", 9.36f },
            { "reverbSize", 1.8f }
        }
    });

    // 756: Binary Machine I
    presets.push_back({
        "Binary Machine I", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.607f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.342f }, { "unisonSpread", 0.863f },
            { "osc2Mix", 0.833f }, { "osc2Semi", 12.0f }, { "osc2Fine", 13.943f }, { "ringModMix", 0.482f },
            { "noiseLevel", 0.534f }, { "noiseColor", 0.527f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 1373.7f },
            { "filter1Res", 0.599f }, { "filter1EnvAmt", 0.209f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 10.77f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.51f }, { "env1A", 1.164f },
            { "env1D", 4.216f }, { "env1S", 0.74f }, { "env1R", 5.028f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.76f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.631f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.454f },
            { "delayMix", 0.434f }, { "delayTime", 384.2f }, { "delayFeedback", 0.759f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.628f }, { "reverbDecay", 9.62f },
            { "reverbSize", 1.97f }
        }
    });

    // 757: Haunted Riser
    presets.push_back({
        "Haunted Riser", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.834f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.381f }, { "unisonSpread", 0.891f },
            { "osc2Mix", 0.781f }, { "osc2Semi", 19.0f }, { "osc2Fine", 16.837f }, { "ringModMix", 0.115f },
            { "noiseLevel", 0.552f }, { "noiseColor", 0.347f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 648.8f },
            { "filter1Res", 0.514f }, { "filter1EnvAmt", -0.423f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.62f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.4f }, { "env1A", 0.371f },
            { "env1D", 1.778f }, { "env1S", 0.71f }, { "env1R", 3.794f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.522f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.554f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.641f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.351f },
            { "delayMix", 0.441f }, { "delayTime", 662.0f }, { "delayFeedback", 0.585f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.65f }, { "reverbDecay", 5.54f },
            { "reverbSize", 2.09f }
        }
    });

    // 758: Doppler Signal
    presets.push_back({
        "Doppler Signal", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.455f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.428f }, { "unisonSpread", 0.944f },
            { "osc2Mix", 0.64f }, { "osc2Semi", 19.0f }, { "osc2Fine", 21.366f }, { "ringModMix", 0.02f },
            { "noiseLevel", 0.343f }, { "noiseColor", 0.776f }, { "filter1Model", 8.0f }, { "filter1Cutoff", 2189.3f },
            { "filter1Res", 0.628f }, { "filter1EnvAmt", 0.146f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.52f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.39f }, { "env1A", 1.543f },
            { "env1D", 3.716f }, { "env1S", 0.81f }, { "env1R", 2.139f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.701f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.629f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.434f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.457f },
            { "delayMix", 0.48f }, { "delayTime", 517.6f }, { "delayFeedback", 0.584f }, { "fx_delay_tape_mode", 3.0f },
            { "fx_delay_fdbk_200", 1.0f }, { "reverbType", 3.0f }, { "reverbMix", 0.718f }, { "reverbDecay", 10.67f },
            { "reverbSize", 1.62f }
        }
    });

    // 759: Sci-Fi Data
    presets.push_back({
        "Sci-Fi Data", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.834f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.396f }, { "unisonSpread", 1.0f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 19.0f }, { "osc2Fine", 16.635f }, { "ringModMix", 0.549f },
            { "noiseLevel", 0.597f }, { "noiseColor", 0.505f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 462.6f },
            { "filter1Res", 0.534f }, { "filter1EnvAmt", -0.304f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 15.99f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.34f }, { "env1A", 1.051f },
            { "env1D", 2.91f }, { "env1S", 0.78f }, { "env1R", 4.872f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.631f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.623f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.538f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.512f },
            { "delayMix", 0.552f }, { "delayTime", 286.3f }, { "delayFeedback", 0.706f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.496f }, { "reverbDecay", 7.86f },
            { "reverbSize", 1.55f }
        }
    });

    // 760: Atmospheric Riser
    presets.push_back({
        "Atmospheric Riser", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.564f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.283f }, { "unisonSpread", 0.995f },
            { "osc2Mix", 0.848f }, { "osc2Semi", 7.0f }, { "osc2Fine", 1.621f }, { "ringModMix", 0.25f },
            { "noiseLevel", 0.439f }, { "noiseColor", 0.735f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 1605.6f },
            { "filter1Res", 0.489f }, { "filter1EnvAmt", 0.615f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.17f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.19f }, { "env1A", 1.1f },
            { "env1D", 2.673f }, { "env1S", 0.82f }, { "env1R", 1.95f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.503f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.464f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.385f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.501f },
            { "delayMix", 0.61f }, { "delayTime", 405.1f }, { "delayFeedback", 0.771f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.72f }, { "reverbDecay", 13.58f },
            { "reverbSize", 1.51f }
        }
    });

    // 761: Warp Delay FX
    presets.push_back({
        "Warp Delay FX", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.679f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.355f }, { "unisonSpread", 0.866f },
            { "osc2Mix", 0.766f }, { "osc2Semi", 7.0f }, { "osc2Fine", 11.165f }, { "ringModMix", 0.167f },
            { "noiseLevel", 0.59f }, { "noiseColor", 0.466f }, { "filter1Model", 8.0f }, { "filter1Cutoff", 2538.6f },
            { "filter1Res", 0.812f }, { "filter1EnvAmt", -0.067f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.33f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.35f }, { "env1A", 0.581f },
            { "env1D", 3.625f }, { "env1S", 0.86f }, { "env1R", 4.226f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.628f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.659f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.434f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.378f },
            { "delayMix", 0.446f }, { "delayTime", 478.4f }, { "delayFeedback", 0.701f }, { "fx_delay_tape_mode", 3.0f },
            { "fx_delay_fdbk_200", 1.106f }, { "reverbType", 3.0f }, { "reverbMix", 0.508f }, { "reverbDecay", 10.36f },
            { "reverbSize", 2.04f }
        }
    });

    // 762: Satellite Reactor
    presets.push_back({
        "Satellite Reactor", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.647f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.526f }, { "unisonSpread", 0.919f },
            { "osc2Mix", 0.769f }, { "osc2Semi", 7.0f }, { "osc2Fine", 24.483f }, { "ringModMix", 0.544f },
            { "noiseLevel", 0.439f }, { "noiseColor", 0.609f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 1866.8f },
            { "filter1Res", 0.59f }, { "filter1EnvAmt", -0.335f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 6.87f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.44f }, { "env1A", 0.912f },
            { "env1D", 3.292f }, { "env1S", 0.83f }, { "env1R", 3.147f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.672f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.585f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.37f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.272f },
            { "delayMix", 0.575f }, { "delayTime", 443.7f }, { "delayFeedback", 0.734f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.511f }, { "reverbDecay", 6.37f },
            { "reverbSize", 1.58f }
        }
    });

    // 763: Sub Ambience
    presets.push_back({
        "Sub Ambience", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.662f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.423f }, { "unisonSpread", 0.866f },
            { "osc2Mix", 0.686f }, { "osc2Semi", 7.0f }, { "osc2Fine", -22.064f }, { "ringModMix", 0.031f },
            { "noiseLevel", 0.422f }, { "noiseColor", 0.64f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 941.0f },
            { "filter1Res", 0.595f }, { "filter1EnvAmt", -0.155f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.3f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.38f }, { "env1A", 0.437f },
            { "env1D", 3.884f }, { "env1S", 0.71f }, { "env1R", 5.169f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.733f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.741f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.43f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.281f },
            { "delayMix", 0.509f }, { "delayTime", 367.7f }, { "delayFeedback", 0.756f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.635f }, { "reverbDecay", 8.46f },
            { "reverbSize", 2.0f }
        }
    });

    // 764: Cosmic Storm
    presets.push_back({
        "Cosmic Storm", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.699f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.46f }, { "unisonSpread", 0.913f },
            { "osc2Mix", 0.864f }, { "osc2Semi", 7.0f }, { "osc2Fine", 15.309f }, { "ringModMix", 0.231f },
            { "noiseLevel", 0.273f }, { "noiseColor", 0.814f }, { "filter1Model", 16.0f }, { "filter1Cutoff", 2452.0f },
            { "filter1Res", 0.807f }, { "filter1EnvAmt", -0.124f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.36f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.24f }, { "env1A", 0.294f },
            { "env1D", 1.63f }, { "env1S", 0.87f }, { "env1R", 2.055f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.505f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.55f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.525f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.291f },
            { "delayMix", 0.553f }, { "delayTime", 668.1f }, { "delayFeedback", 0.694f }, { "fx_delay_tape_mode", 3.0f },
            { "fx_delay_fdbk_200", 1.025f }, { "reverbType", 3.0f }, { "reverbMix", 0.731f }, { "reverbDecay", 5.93f },
            { "reverbSize", 2.0f }
        }
    });

    // 765: Laser Noise
    presets.push_back({
        "Laser Noise", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.542f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.496f }, { "unisonSpread", 0.963f },
            { "osc2Mix", 0.683f }, { "osc2Semi", 19.0f }, { "osc2Fine", 15.613f }, { "ringModMix", 0.572f },
            { "noiseLevel", 0.513f }, { "noiseColor", 0.312f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 2232.7f },
            { "filter1Res", 0.638f }, { "filter1EnvAmt", -0.314f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 8.31f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.24f }, { "env1A", 1.373f },
            { "env1D", 2.187f }, { "env1S", 0.68f }, { "env1R", 2.169f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.765f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.596f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.591f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.222f },
            { "delayMix", 0.519f }, { "delayTime", 610.9f }, { "delayFeedback", 0.714f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.763f }, { "reverbDecay", 13.31f },
            { "reverbSize", 1.72f }
        }
    });

    // 766: Cinematic Soundscape
    presets.push_back({
        "Cinematic Soundscape", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.577f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.396f }, { "unisonSpread", 0.948f },
            { "osc2Mix", 0.663f }, { "osc2Semi", 19.0f }, { "osc2Fine", -6.163f }, { "ringModMix", 0.21f },
            { "noiseLevel", 0.308f }, { "noiseColor", 0.701f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 768.5f },
            { "filter1Res", 0.635f }, { "filter1EnvAmt", -0.13f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.34f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.35f }, { "env1A", 1.594f },
            { "env1D", 1.809f }, { "env1S", 0.77f }, { "env1R", 3.486f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.596f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.5f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.551f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.42f },
            { "delayMix", 0.451f }, { "delayTime", 557.6f }, { "delayFeedback", 0.74f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.725f }, { "reverbDecay", 7.66f },
            { "reverbSize", 2.1f }
        }
    });

    // 767: Alien Drift
    presets.push_back({
        "Alien Drift", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.442f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.45f }, { "unisonSpread", 0.886f },
            { "osc2Mix", 0.617f }, { "osc2Semi", -12.0f }, { "osc2Fine", -6.947f }, { "ringModMix", 0.217f },
            { "noiseLevel", 0.418f }, { "noiseColor", 0.317f }, { "filter1Model", 8.0f }, { "filter1Cutoff", 503.3f },
            { "filter1Res", 0.813f }, { "filter1EnvAmt", 0.345f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.6f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.44f }, { "env1A", 1.51f },
            { "env1D", 3.581f }, { "env1S", 0.73f }, { "env1R", 3.279f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.647f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.454f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.435f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.392f },
            { "delayMix", 0.582f }, { "delayTime", 648.7f }, { "delayFeedback", 0.722f }, { "fx_delay_tape_mode", 3.0f },
            { "fx_delay_fdbk_200", 1.063f }, { "reverbType", 3.0f }, { "reverbMix", 0.496f }, { "reverbDecay", 6.03f },
            { "reverbSize", 1.75f }
        }
    });

    // 768: Circuit Machine
    presets.push_back({
        "Circuit Machine", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.569f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.351f }, { "unisonSpread", 0.997f },
            { "osc2Mix", 0.83f }, { "osc2Semi", 19.0f }, { "osc2Fine", 16.403f }, { "ringModMix", 0.575f },
            { "noiseLevel", 0.589f }, { "noiseColor", 0.83f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 1326.9f },
            { "filter1Res", 0.559f }, { "filter1EnvAmt", -0.054f }, { "lfo1Wave", 6.0f }, { "lfo1Rate", 13.18f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.27f }, { "env1A", 1.702f },
            { "env1D", 2.435f }, { "env1S", 0.7f }, { "env1R", 3.42f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.607f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.746f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.571f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.415f },
            { "delayMix", 0.414f }, { "delayTime", 320.7f }, { "delayFeedback", 0.771f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.704f }, { "reverbDecay", 7.45f },
            { "reverbSize", 1.56f }
        }
    });

    // 769: Tectonic Soundscape
    presets.push_back({
        "Tectonic Soundscape", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.759f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.512f }, { "unisonSpread", 0.949f },
            { "osc2Mix", 0.761f }, { "osc2Semi", 7.0f }, { "osc2Fine", -13.941f }, { "ringModMix", 0.163f },
            { "noiseLevel", 0.331f }, { "noiseColor", 0.388f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 2192.8f },
            { "filter1Res", 0.766f }, { "filter1EnvAmt", -0.294f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.61f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.37f }, { "env1A", 0.345f },
            { "env1D", 2.629f }, { "env1S", 0.74f }, { "env1R", 2.338f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.664f }, { "mod2Src", 5.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.523f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.534f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.366f },
            { "delayMix", 0.615f }, { "delayTime", 439.3f }, { "delayFeedback", 0.533f }, { "fx_delay_tape_mode", 1.0f },
            { "fx_delay_fdbk_200", 0.45f }, { "reverbType", 3.0f }, { "reverbMix", 0.512f }, { "reverbDecay", 5.84f },
            { "reverbSize", 2.27f }
        }
    });

}

} // namespace Redtails::Synth
