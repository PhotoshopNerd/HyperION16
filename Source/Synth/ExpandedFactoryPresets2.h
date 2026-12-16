#pragma once
#include <JuceHeader.h>
#include <vector>
#include <map>

namespace Redtails::Synth {

// =============================================================================
// HyperION16 Second Factory Preset Expansion (+100 Presets -> 230 Total w/ Exp 1)
//   Rebuilt Bank 2 + 10 New Iconic Presets per Section
//   Part A (130-154): 25 Classic Yamaha DX7 FM Icons
//   Part B (155-179): 25 Classic Roland Jupiter-8 Analog Icons
//   Part C (180-204): 25 Sequential Prophet-VS Vector Synthesis Icons
//   Part D (205-229): 25 Cinematic SFX, Risers, Braams & Trailer Impacts
//
// Mod Sources: 0=Off, 1=Env1, 2=Env2, 3=Env3, 4=LFO1, 5=LFO2, 6=LFO3,
//              7=Vel, 8=ModWheel, 9=AT, 10=KeyTrack, 11=Anim1, 12=Anim2
// Mod Dests:   0=Off, 1=Osc1Pitch, 2=Osc1WavePos, 3=Osc2Pitch, 4=Osc3Pitch,
//              5=UnisonDetune, 6=Osc2Mix, 7=Osc3Mix, 8=SubMix, 9=F1Cutoff,
//              10=F1Res, 11=F1Drive, 12=SEMMorph, 13=F2Cutoff, 14=F2Res,
//              15=VoiceSpread, 16=LFO1Rate, 17=LFO2Rate, 18=ChorusMix,
//              19=DelayMix, 20=PhaserMix, 21=ReverbMix, 22=MasterGain
// =============================================================================

inline void appendExpandedFactoryPresets2(std::vector<FactoryPreset>& presets)
{
    presets.reserve(presets.size() + 100);


    // =========================================================================
    // PART A: 25 CLASSIC YAMAHA DX7 FM ICONS (15 Rebuilt + 10 New)
    // =========================================================================

    // 130: DX7 E.Piano 1 Full Tines
    presets.push_back({
        "DX7 E.Piano 1 Full Tines", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.36f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.46f }, { "osc2Semi", 12.0f },
            { "osc2Fine", 4.5f }, { "osc3Mix", 0.38f }, { "osc3_mode", 5.0f }, { "osc3Semi", 0.0f },
            { "osc3Fine", -3.5f }, { "osc_fm_mode", 0.0f }, { "osc_fm_amount", 0.28f }, { "xmodOsc3Pitch", 0.14f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 4900.0f }, { "filter1Res", 0.12f }, { "filter1EnvAmt", 0.42f },
            { "env1A", 0.001f }, { "env1D", 2.1f }, { "env1S", 0.16f }, { "env1R", 1.05f },
            { "env2A", 0.001f }, { "env2D", 0.28f }, { "env2S", 0.05f }, { "env2R", 0.32f },
            { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.62f }, { "mod2Src", 7.0f },
            { "mod2Dst", 2.0f }, { "mod2Amt", 0.4f }, { "mod3Src", 11.0f }, { "mod3Dst", 18.0f },
            { "mod3Amt", 0.45f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.5f }, { "chorusRate", 0.58f }, { "delayMix", 0.16f }, { "delayTime", 340.0f },
            { "reverbMix", 0.34f }, { "reverbDecay", 2.9f }
        }
    });

    // 131: DX7 Lately Bass
    presets.push_back({
        "DX7 Lately Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.48f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.72f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 2.5f }, { "osc3Mix", 0.48f }, { "osc3_mode", 5.0f }, { "osc3Semi", 0.0f },
            { "osc3Fine", -2.0f }, { "osc_fm_mode", 1.0f }, { "osc_fm_amount", 0.5f }, { "xmodOsc3Pitch", 0.4f },
            { "subMix", 0.62f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.68f },
            { "osc_phase_init", 1.0f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 540.0f }, { "filter1Res", 0.3f },
            { "filter1EnvAmt", 0.76f }, { "filter1Drive", 0.38f }, { "env1A", 0.001f }, { "env1D", 0.27f },
            { "env1S", 0.3f }, { "env1R", 0.085f }, { "env2A", 0.001f }, { "env2D", 0.135f },
            { "env2S", 0.03f }, { "env2R", 0.07f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.58f }, { "mod2Src", 2.0f }, { "mod2Dst", 2.0f }, { "mod2Amt", 0.46f },
            { "mod3Src", 11.0f }, { "mod3Dst", 9.0f }, { "mod3Amt", 0.48f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 17.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.06f }, { "delayMix", 0.0f },
            { "reverbMix", 0.05f }
        }
    });

    // 132: DX7 Solid Sub Bass
    presets.push_back({
        "DX7 Solid Sub Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.4f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.56f }, { "osc2Semi", 0.0f },
            { "osc2Fine", -3.5f }, { "osc3Mix", 0.44f }, { "osc3_mode", 5.0f }, { "osc3Semi", -12.0f },
            { "osc_fm_mode", 0.0f }, { "osc_fm_amount", 0.42f }, { "xmodEnv2Pitch", 0.38f }, { "subMix", 0.68f },
            { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.62f }, { "osc_phase_init", 1.0f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 440.0f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.7f },
            { "filter1Drive", 0.34f }, { "env1A", 0.001f }, { "env1D", 0.32f }, { "env1S", 0.4f },
            { "env1R", 0.1f }, { "env2A", 0.001f }, { "env2D", 0.115f }, { "env2S", 0.02f },
            { "env2R", 0.07f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.54f },
            { "mod2Src", 2.0f }, { "mod2Dst", 2.0f }, { "mod2Amt", 0.36f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.5f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f },
            { "softKnob3Func", 42.0f }, { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.04f }
        }
    });

    // 133: DX7 Tubular Bells
    presets.push_back({
        "DX7 Tubular Bells", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.54f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.13f }, { "unisonSpread", 0.78f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 19.0f }, { "osc2Fine", 12.0f }, { "osc3Mix", 0.48f },
            { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f }, { "osc3Fine", -6.0f }, { "osc_fm_mode", 1.0f },
            { "osc_fm_amount", 0.56f }, { "ringModMix", 0.28f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 6600.0f },
            { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.36f }, { "env1A", 0.001f }, { "env1D", 2.8f },
            { "env1S", 0.04f }, { "env1R", 2.6f }, { "env2A", 0.001f }, { "env2D", 0.42f },
            { "env2S", 0.0f }, { "env2R", 0.38f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.48f }, { "mod2Src", 2.0f }, { "mod2Dst", 2.0f }, { "mod2Amt", 0.34f },
            { "mod3Src", 11.0f }, { "mod3Dst", 2.0f }, { "mod3Amt", 0.48f }, { "softKnob1Func", 17.0f },
            { "softKnob2Func", 91.0f }, { "softKnob3Func", 94.0f }, { "chorusMix", 0.32f }, { "delayMix", 0.34f },
            { "delayTime", 415.0f }, { "delayFeedback", 0.38f }, { "reverbType", 3.0f }, { "reverbMix", 0.56f },
            { "reverbDecay", 6.6f }
        }
    });

    // 134: DX7 Marimba Wood
    presets.push_back({
        "DX7 Marimba Wood", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.28f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.52f }, { "osc2Semi", 24.0f },
            { "osc2Fine", 2.5f }, { "osc3Mix", 0.34f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "osc_fm_mode", 0.0f }, { "osc_fm_amount", 0.38f }, { "osc_punch", 0.48f }, { "filter1Model", 11.0f },
            { "filter1Cutoff", 2300.0f }, { "filter1Res", 0.34f }, { "filter1EnvAmt", 0.56f }, { "env1A", 0.001f },
            { "env1D", 0.32f }, { "env1S", 0.0f }, { "env1R", 0.26f }, { "env2A", 0.001f },
            { "env2D", 0.048f }, { "env2S", 0.0f }, { "env2R", 0.045f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.58f }, { "mod2Src", 2.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.4f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.4f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.14f },
            { "delayMix", 0.28f }, { "delayTime", 270.0f }, { "reverbMix", 0.28f }, { "reverbDecay", 2.4f }
        }
    });

    // 135: DX7 Brass 1 Fanfare
    presets.push_back({
        "DX7 Brass 1 Fanfare", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 3.0f },
            { "wavePos", 0.44f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.19f }, { "unisonSpread", 0.66f },
            { "osc2Mix", 0.74f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.5f }, { "osc3Mix", 0.42f },
            { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f }, { "osc3Fine", -4.0f }, { "osc_fm_mode", 1.0f },
            { "osc_fm_amount", 0.4f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 2500.0f }, { "filter1Res", 0.26f },
            { "filter1EnvAmt", 0.58f }, { "filter1Drive", 0.22f }, { "env1A", 0.024f }, { "env1D", 0.44f },
            { "env1S", 0.74f }, { "env1R", 0.25f }, { "env2A", 0.038f }, { "env2D", 0.36f },
            { "env2S", 0.52f }, { "env2R", 0.21f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.52f }, { "mod2Src", 9.0f }, { "mod2Dst", 2.0f }, { "mod2Amt", 0.32f },
            { "mod3Src", 11.0f }, { "mod3Dst", 9.0f }, { "mod3Amt", 0.48f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.38f }, { "delayMix", 0.14f },
            { "reverbMix", 0.3f }, { "reverbDecay", 2.8f }
        }
    });

    // 136: DX7 Jazz Organ Drawbars
    presets.push_back({
        "DX7 Jazz Organ Drawbars", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.4f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.62f }, { "osc2Semi", 12.0f },
            { "osc2Fine", 4.5f }, { "osc3Mix", 0.38f }, { "osc3_mode", 5.0f }, { "osc3Semi", 19.0f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 5400.0f }, { "filter1Res", 0.18f }, { "filter1Drive", 0.32f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 6.0f }, { "env1A", 0.002f }, { "env1D", 0.11f },
            { "env1S", 0.94f }, { "env1R", 0.08f }, { "env2A", 0.001f }, { "env2D", 0.038f },
            { "env2S", 0.0f }, { "env2R", 0.028f }, { "mod1Src", 8.0f }, { "mod1Dst", 16.0f },
            { "mod1Amt", 0.6f }, { "mod2Src", 4.0f }, { "mod2Dst", 1.0f }, { "mod2Amt", 0.08f },
            { "mod3Src", 11.0f }, { "mod3Dst", 18.0f }, { "mod3Amt", 0.44f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.58f }, { "chorusRate", 1.55f },
            { "reverbMix", 0.28f }, { "reverbDecay", 2.5f }
        }
    });

    // 137: DX7 Clavinet Funk
    presets.push_back({
        "DX7 Clavinet Funk", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.66f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.58f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 3.5f }, { "osc3Mix", 0.36f }, { "osc3_mode", 3.0f }, { "osc3Semi", 12.0f },
            { "osc_fm_mode", 1.0f }, { "osc_fm_amount", 0.46f }, { "osc_punch", 0.54f }, { "filter1Model", 9.0f },
            { "filter1Cutoff", 1400.0f }, { "filter1Res", 0.38f }, { "filter1EnvAmt", 0.68f }, { "filter1Drive", 0.38f },
            { "env1A", 0.001f }, { "env1D", 0.26f }, { "env1S", 0.08f }, { "env1R", 0.1f },
            { "env2A", 0.001f }, { "env2D", 0.165f }, { "env2S", 0.03f }, { "env2R", 0.085f },
            { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.62f }, { "mod2Src", 2.0f },
            { "mod2Dst", 2.0f }, { "mod2Amt", 0.36f }, { "mod3Src", 11.0f }, { "mod3Dst", 20.0f },
            { "mod3Amt", 0.48f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 12.0f },
            { "phaserMix", 0.3f }, { "phaserRate", 0.52f }, { "reverbMix", 0.14f }
        }
    });

    // 138: DX7 Harp Glissando
    presets.push_back({
        "DX7 Harp Glissando", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.3f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.11f }, { "unisonSpread", 0.8f },
            { "osc2Mix", 0.52f }, { "osc2Semi", 12.0f }, { "osc2Fine", 3.5f }, { "osc3Mix", 0.26f },
            { "osc3_mode", 5.0f }, { "osc3Semi", 24.0f }, { "osc_fm_mode", 0.0f }, { "osc_fm_amount", 0.24f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 5100.0f }, { "filter1Res", 0.16f }, { "filter1EnvAmt", 0.44f },
            { "env1A", 0.002f }, { "env1D", 1.65f }, { "env1S", 0.04f }, { "env1R", 1.45f },
            { "env2A", 0.001f }, { "env2D", 0.24f }, { "env2S", 0.02f }, { "env2R", 0.22f },
            { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.5f }, { "mod2Src", 10.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.28f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f },
            { "mod3Amt", 0.38f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.32f }, { "delayMix", 0.36f }, { "delayTime", 345.0f }, { "delayFeedback", 0.34f },
            { "reverbMix", 0.46f }, { "reverbDecay", 4.4f }
        }
    });

    // 139: DX7 Voice Ooh Choir
    presets.push_back({
        "DX7 Voice Ooh Choir", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.46f }, { "wt_formant_shift", 0.14f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.18f },
            { "unisonSpread", 0.86f }, { "osc2Mix", 0.64f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.5f },
            { "osc3Mix", 0.32f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f }, { "noiseLevel", 0.09f },
            { "noiseColor", 0.62f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 2200.0f }, { "filter1Res", 0.24f },
            { "filter1EnvAmt", 0.3f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.7f }, { "env1A", 0.36f },
            { "env1D", 0.98f }, { "env1S", 0.86f }, { "env1R", 1.5f }, { "mod1Src", 4.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.05f }, { "mod2Src", 8.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.46f }, { "mod3Src", 11.0f }, { "mod3Dst", 9.0f }, { "mod3Amt", 0.46f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.48f },
            { "reverbType", 3.0f }, { "reverbMix", 0.5f }, { "reverbDecay", 5.0f }
        }
    });

    // 140: DX7 Harmonica Reed
    presets.push_back({
        "DX7 Harmonica Reed", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.5f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.5f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 5.5f }, { "osc_fm_mode", 0.0f }, { "osc_fm_amount", 0.3f }, { "noiseLevel", 0.14f },
            { "noiseColor", 0.56f }, { "monoMode", 1.0f }, { "portamentoTime", 0.08f }, { "filter1Model", 10.0f },
            { "filter1Cutoff", 3300.0f }, { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.38f }, { "filter1Drive", 0.2f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.6f }, { "env1A", 0.028f }, { "env1D", 0.34f },
            { "env1S", 0.84f }, { "env1R", 0.2f }, { "mod1Src", 8.0f }, { "mod1Dst", 1.0f },
            { "mod1Amt", 0.16f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.46f },
            { "mod3Src", 9.0f }, { "mod3Dst", 9.0f }, { "mod3Amt", 0.34f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.24f }, { "delayMix", 0.22f },
            { "delayTime", 310.0f }, { "reverbMix", 0.3f }
        }
    });

    // 141: DX7 Koto Pluck
    presets.push_back({
        "DX7 Koto Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.58f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.56f }, { "osc2Semi", 12.0f },
            { "osc2Fine", 6.5f }, { "osc_fm_mode", 1.0f }, { "osc_fm_amount", 0.48f }, { "xmodEnv2Pitch", 0.26f },
            { "osc_punch", 0.44f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 3100.0f }, { "filter1Res", 0.4f },
            { "filter1EnvAmt", 0.56f }, { "env1A", 0.001f }, { "env1D", 0.54f }, { "env1S", 0.0f },
            { "env1R", 0.4f }, { "env2A", 0.001f }, { "env2D", 0.06f }, { "env2S", 0.0f },
            { "env2R", 0.048f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.54f },
            { "mod2Src", 2.0f }, { "mod2Dst", 2.0f }, { "mod2Amt", 0.38f }, { "mod3Src", 11.0f },
            { "mod3Dst", 2.0f }, { "mod3Amt", 0.44f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "delayMix", 0.3f }, { "delayTime", 315.0f }, { "delayFeedback", 0.32f },
            { "reverbMix", 0.36f }, { "reverbDecay", 3.2f }
        }
    });

    // 142: DX7 Analog Brass 80s
    presets.push_back({
        "DX7 Analog Brass 80s", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.38f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.76f },
            { "osc2Mix", 0.72f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.5f }, { "osc3Mix", 0.34f },
            { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f }, { "osc_fm_mode", 0.0f }, { "osc_fm_amount", 0.22f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 2100.0f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.52f },
            { "env1A", 0.042f }, { "env1D", 0.5f }, { "env1S", 0.78f }, { "env1R", 0.38f },
            { "env2A", 0.052f }, { "env2D", 0.46f }, { "env2S", 0.56f }, { "env2R", 0.3f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.5f }, { "mod2Src", 8.0f },
            { "mod2Dst", 2.0f }, { "mod2Amt", 0.36f }, { "mod3Src", 7.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.4f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.5f }, { "delayMix", 0.18f }, { "reverbMix", 0.36f }, { "reverbDecay", 3.4f }
        }
    });

    // 143: DX7 Synth Bass 2
    presets.push_back({
        "DX7 Synth Bass 2", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.46f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.68f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 4.5f }, { "osc_fm_mode", 1.0f }, { "osc_fm_amount", 0.4f }, { "subMix", 0.54f },
            { "subShape", 2.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.56f }, { "osc_phase_init", 1.0f },
            { "filter1Model", 6.0f }, { "filter1Cutoff", 600.0f }, { "filter1Res", 0.4f }, { "filter1EnvAmt", 0.7f },
            { "filter1Drive", 0.4f }, { "env1A", 0.001f }, { "env1D", 0.25f }, { "env1S", 0.24f },
            { "env1R", 0.085f }, { "env2A", 0.001f }, { "env2D", 0.17f }, { "env2S", 0.05f },
            { "env2R", 0.075f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.54f },
            { "mod2Src", 2.0f }, { "mod2Dst", 2.0f }, { "mod2Amt", 0.36f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.5f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 12.0f }, { "chorusMix", 0.1f }, { "reverbMix", 0.07f }
        }
    });

    // 144: DX7 Celeste Music Box
    presets.push_back({
        "DX7 Celeste Music Box", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.24f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.09f }, { "unisonSpread", 0.74f },
            { "osc2Mix", 0.48f }, { "osc2Semi", 24.0f }, { "osc2Fine", 3.5f }, { "osc_fm_mode", 0.0f },
            { "osc_fm_amount", 0.22f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 5900.0f }, { "filter1Res", 0.14f },
            { "filter1EnvAmt", 0.34f }, { "env1A", 0.001f }, { "env1D", 1.45f }, { "env1S", 0.04f },
            { "env1R", 1.3f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.44f },
            { "mod2Src", 10.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.24f }, { "mod3Src", 11.0f },
            { "mod3Dst", 21.0f }, { "mod3Amt", 0.36f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.28f }, { "delayMix", 0.32f }, { "delayTime", 365.0f },
            { "reverbMix", 0.5f }, { "reverbDecay", 4.8f }
        }
    });

    // 145: DX7 Bass 1 Slap
    presets.push_back({
        "DX7 Bass 1 Slap", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.58f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.7f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 4.0f }, { "osc3Mix", 0.42f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "osc_fm_mode", 1.0f }, { "osc_fm_amount", 0.54f }, { "xmodEnv2Pitch", 0.22f }, { "subMix", 0.52f },
            { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.74f }, { "osc_phase_init", 1.0f },
            { "filter1Model", 9.0f }, { "filter1Cutoff", 780.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.78f },
            { "filter1Drive", 0.42f }, { "env1A", 0.001f }, { "env1D", 0.24f }, { "env1S", 0.22f },
            { "env1R", 0.08f }, { "env2A", 0.001f }, { "env2D", 0.095f }, { "env2S", 0.02f },
            { "env2R", 0.06f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.64f },
            { "mod2Src", 2.0f }, { "mod2Dst", 2.0f }, { "mod2Amt", 0.52f }, { "mod3Src", 11.0f },
            { "mod3Dst", 11.0f }, { "mod3Amt", 0.42f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 12.0f }, { "chorusMix", 0.08f }, { "reverbMix", 0.08f }
        }
    });

    // 146: DX7 Kalimba Thumb
    presets.push_back({
        "DX7 Kalimba Thumb", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.42f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.46f }, { "osc2Semi", 19.0f },
            { "osc2Fine", 5.0f }, { "osc3Mix", 0.32f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "osc_fm_mode", 0.0f }, { "osc_fm_amount", 0.36f }, { "osc_punch", 0.52f }, { "filter1Model", 11.0f },
            { "filter1Cutoff", 2900.0f }, { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.48f }, { "env1A", 0.001f },
            { "env1D", 0.62f }, { "env1S", 0.0f }, { "env1R", 0.48f }, { "env2A", 0.001f },
            { "env2D", 0.075f }, { "env2S", 0.0f }, { "env2R", 0.06f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.54f }, { "mod2Src", 2.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.38f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.22f },
            { "delayMix", 0.32f }, { "delayTime", 295.0f }, { "reverbMix", 0.36f }, { "reverbDecay", 3.4f }
        }
    });

    // 147: DX7 Strings 1 Ensemble
    presets.push_back({
        "DX7 Strings 1 Ensemble", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.34f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.2f }, { "unisonSpread", 0.84f },
            { "osc2Mix", 0.68f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f }, { "osc3Mix", 0.36f },
            { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f }, { "osc3Fine", -5.0f }, { "osc_fm_mode", 0.0f },
            { "osc_fm_amount", 0.2f }, { "filter1Model", 7.0f }, { "filter1Cutoff", 3200.0f }, { "filter1Res", 0.16f },
            { "filter1EnvAmt", 0.28f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.8f }, { "env1A", 0.28f },
            { "env1D", 0.85f }, { "env1S", 0.86f }, { "env1R", 1.15f }, { "mod1Src", 4.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.05f }, { "mod2Src", 8.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.38f }, { "mod3Src", 11.0f }, { "mod3Dst", 18.0f }, { "mod3Amt", 0.4f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.54f },
            { "chorusRate", 0.65f }, { "reverbMix", 0.44f }, { "reverbDecay", 4.2f }
        }
    });

    // 148: DX7 Flute 1 Breath
    presets.push_back({
        "DX7 Flute 1 Breath", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.24f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.34f }, { "osc2Semi", 12.0f },
            { "osc2Fine", 3.0f }, { "osc_fm_mode", 0.0f }, { "osc_fm_amount", 0.18f }, { "noiseLevel", 0.22f },
            { "noiseColor", 0.72f }, { "monoMode", 1.0f }, { "portamentoTime", 0.09f }, { "filter1Model", 10.0f },
            { "filter1Cutoff", 2600.0f }, { "filter1Res", 0.2f }, { "filter1EnvAmt", 0.32f }, { "lfo1Wave", 0.0f },
            { "lfo1Rate", 5.2f }, { "env1A", 0.048f }, { "env1D", 0.32f }, { "env1S", 0.86f },
            { "env1R", 0.26f }, { "env2A", 0.002f }, { "env2D", 0.065f }, { "env2S", 0.0f },
            { "env2R", 0.05f }, { "mod1Src", 8.0f }, { "mod1Dst", 1.0f }, { "mod1Amt", 0.14f },
            { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.42f }, { "mod3Src", 4.0f },
            { "mod3Dst", 1.0f }, { "mod3Amt", 0.05f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.22f }, { "delayMix", 0.24f }, { "delayTime", 330.0f },
            { "reverbMix", 0.4f }, { "reverbDecay", 3.8f }
        }
    });

    // 149: DX7 Calliope Steam
    presets.push_back({
        "DX7 Calliope Steam", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.4f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.62f },
            { "osc2Mix", 0.48f }, { "osc2Semi", 12.0f }, { "osc2Fine", 7.0f }, { "osc_fm_mode", 0.0f },
            { "osc_fm_amount", 0.28f }, { "noiseLevel", 0.18f }, { "noiseColor", 0.68f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.07f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 4200.0f }, { "filter1Res", 0.26f },
            { "filter1EnvAmt", 0.34f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.8f }, { "env1A", 0.018f },
            { "env1D", 0.3f }, { "env1S", 0.88f }, { "env1R", 0.22f }, { "mod1Src", 4.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.07f }, { "mod2Src", 8.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.18f }, { "mod3Src", 11.0f }, { "mod3Dst", 9.0f }, { "mod3Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 94.0f }, { "chorusMix", 0.3f },
            { "delayMix", 0.28f }, { "delayTime", 310.0f }, { "reverbMix", 0.36f }
        }
    });

    // 150: DX7 Steel Drums Island
    presets.push_back({
        "DX7 Steel Drums Island", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 8.0f },
            { "wavePos", 0.52f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.68f },
            { "osc2Mix", 0.58f }, { "osc2Semi", 12.0f }, { "osc2Fine", 14.0f }, { "osc3Mix", 0.38f },
            { "osc3_mode", 5.0f }, { "osc3Semi", 19.0f }, { "osc3Fine", -9.0f }, { "osc_fm_mode", 1.0f },
            { "osc_fm_amount", 0.48f }, { "ringModMix", 0.2f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 3800.0f },
            { "filter1Res", 0.34f }, { "filter1EnvAmt", 0.48f }, { "env1A", 0.001f }, { "env1D", 0.48f },
            { "env1S", 0.0f }, { "env1R", 0.36f }, { "env2A", 0.001f }, { "env2D", 0.14f },
            { "env2S", 0.0f }, { "env2R", 0.11f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.54f }, { "mod2Src", 2.0f }, { "mod2Dst", 2.0f }, { "mod2Amt", 0.42f },
            { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.38f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.26f }, { "delayMix", 0.24f },
            { "delayTime", 260.0f }, { "reverbMix", 0.32f }
        }
    });

    // 151: DX7 Fretless Bass Mwah
    presets.push_back({
        "DX7 Fretless Bass Mwah", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.32f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.48f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 5.0f }, { "osc_fm_mode", 0.0f }, { "osc_fm_amount", 0.3f }, { "subMix", 0.48f },
            { "subShape", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.11f }, { "filter1Model", 7.0f },
            { "filter1Cutoff", 720.0f }, { "filter1Res", 0.46f }, { "filter1EnvAmt", 0.54f }, { "filter1Drive", 0.22f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.9f }, { "env1A", 0.014f }, { "env1D", 0.58f },
            { "env1S", 0.56f }, { "env1R", 0.18f }, { "env2A", 0.032f }, { "env2D", 0.34f },
            { "env2S", 0.18f }, { "env2R", 0.16f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.52f }, { "mod2Src", 8.0f }, { "mod2Dst", 1.0f }, { "mod2Amt", 0.12f },
            { "mod3Src", 11.0f }, { "mod3Dst", 10.0f }, { "mod3Amt", 0.3f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 42.0f }, { "softKnob3Func", 93.0f }, { "chorusMix", 0.34f }, { "chorusRate", 0.55f },
            { "reverbMix", 0.18f }
        }
    });

    // 152: DX7 Glockenspiel Sparkle
    presets.push_back({
        "DX7 Glockenspiel Sparkle", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.28f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.54f }, { "osc2Semi", 24.0f },
            { "osc2Fine", 4.0f }, { "osc3Mix", 0.3f }, { "osc3_mode", 5.0f }, { "osc3Semi", 19.0f },
            { "osc_fm_mode", 1.0f }, { "osc_fm_amount", 0.44f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 7800.0f },
            { "filter1Res", 0.18f }, { "filter1EnvAmt", 0.28f }, { "env1A", 0.001f }, { "env1D", 1.85f },
            { "env1S", 0.0f }, { "env1R", 1.6f }, { "env2A", 0.001f }, { "env2D", 0.18f },
            { "env2S", 0.0f }, { "env2R", 0.16f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.44f }, { "mod2Src", 11.0f }, { "mod2Dst", 21.0f }, { "mod2Amt", 0.36f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.24f },
            { "delayMix", 0.32f }, { "delayTime", 380.0f }, { "reverbType", 3.0f }, { "reverbMix", 0.5f },
            { "reverbDecay", 5.2f }
        }
    });

    // 153: DX7 Syn-Lead 1 Fusion
    presets.push_back({
        "DX7 Syn-Lead 1 Fusion", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.54f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.58f },
            { "osc2Mix", 0.64f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.0f }, { "osc3Mix", 0.34f },
            { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f }, { "osc_fm_mode", 1.0f }, { "osc_fm_amount", 0.46f },
            { "monoMode", 1.0f }, { "portamentoTime", 0.08f }, { "filter1Model", 9.0f }, { "filter1Cutoff", 3100.0f },
            { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.52f }, { "filter1Drive", 0.34f }, { "lfo1Wave", 0.0f },
            { "lfo1Rate", 5.8f }, { "env1A", 0.004f }, { "env1D", 0.34f }, { "env1S", 0.8f },
            { "env1R", 0.22f }, { "env2A", 0.004f }, { "env2D", 0.24f }, { "env2S", 0.22f },
            { "env2R", 0.18f }, { "mod1Src", 8.0f }, { "mod1Dst", 1.0f }, { "mod1Amt", 0.15f },
            { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.5f }, { "mod3Src", 11.0f },
            { "mod3Dst", 2.0f }, { "mod3Amt", 0.44f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 94.0f }, { "chorusMix", 0.28f }, { "delayMix", 0.3f }, { "delayTime", 325.0f },
            { "reverbMix", 0.28f }
        }
    });

    // 154: DX7 Sitar Drone Pluck
    presets.push_back({
        "DX7 Sitar Drone Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 14.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.64f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.72f },
            { "osc2Mix", 0.6f }, { "osc2Semi", 7.0f }, { "osc2Fine", 11.0f }, { "osc_fm_mode", 1.0f },
            { "osc_fm_amount", 0.52f }, { "ringModMix", 0.22f }, { "xmodEnv2Pitch", 0.2f }, { "filter1Model", 11.0f },
            { "filter1Cutoff", 2700.0f }, { "filter1Res", 0.52f }, { "filter1EnvAmt", 0.5f }, { "filter1Drive", 0.28f },
            { "env1A", 0.002f }, { "env1D", 1.15f }, { "env1S", 0.06f }, { "env1R", 0.85f },
            { "env2A", 0.001f }, { "env2D", 0.16f }, { "env2S", 0.0f }, { "env2R", 0.12f },
            { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.52f }, { "mod2Src", 11.0f },
            { "mod2Dst", 2.0f }, { "mod2Amt", 0.46f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "phaserMix", 0.22f }, { "phaserRate", 0.32f }, { "delayMix", 0.3f },
            { "delayTime", 355.0f }, { "reverbMix", 0.42f }, { "reverbDecay", 4.2f }
        }
    });


    // =========================================================================
    // PART B: 25 CLASSIC ROLAND JUPITER-8 ANALOG ICONS (15 Rebuilt + 10 New)
    // =========================================================================

    // 155: JP-8 Rio Arpeggiator
    presets.push_back({
        "JP-8 Rio Arpeggiator", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.34f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.64f },
            { "osc2Mix", 0.72f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.5f }, { "osc3Mix", 0.28f },
            { "osc3_mode", 2.0f }, { "osc3Semi", 12.0f }, { "vintageDrift", 0.44f }, { "voiceSpread", 0.62f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1380.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.66f },
            { "filter1Drive", 0.18f }, { "arpMode", 1.0f }, { "arpRate", 4.0f }, { "arpOctaves", 2.0f },
            { "arpNoteLength", 0.44f }, { "env1A", 0.001f }, { "env1D", 0.2f }, { "env1S", 0.1f },
            { "env1R", 0.115f }, { "env2A", 0.001f }, { "env2D", 0.17f }, { "env2S", 0.05f },
            { "env2R", 0.095f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.54f },
            { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.42f }, { "mod3Src", 8.0f },
            { "mod3Dst", 10.0f }, { "mod3Amt", 0.28f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 94.0f }, { "chorusMix", 0.36f }, { "delayMix", 0.32f }, { "delayTime", 288.0f },
            { "delayFeedback", 0.36f }, { "reverbMix", 0.26f }
        }
    });

    // 156: JP-8 Silk Brass Pad
    presets.push_back({
        "JP-8 Silk Brass Pad", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.3f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.21f }, { "unisonSpread", 0.78f },
            { "osc2Mix", 0.82f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.5f }, { "vintageDrift", 0.52f },
            { "voiceSpread", 0.74f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 1480.0f }, { "filter1Res", 0.26f },
            { "filter1EnvAmt", 0.56f }, { "filter1Drive", 0.24f }, { "env1A", 0.06f }, { "env1D", 0.66f },
            { "env1S", 0.8f }, { "env1R", 0.46f }, { "env2A", 0.08f }, { "env2D", 0.6f },
            { "env2S", 0.58f }, { "env2R", 0.38f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.5f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.4f },
            { "mod3Src", 9.0f }, { "mod3Dst", 9.0f }, { "mod3Amt", 0.32f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.46f }, { "delayMix", 0.18f },
            { "reverbMix", 0.36f }, { "reverbDecay", 3.4f }
        }
    });

    // 157: JP-8 Hollow PWM Strings
    presets.push_back({
        "JP-8 Hollow PWM Strings", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.46f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.78f }, { "osc2Semi", 0.0f }, { "osc2Fine", -8.5f }, { "vintageDrift", 0.48f },
            { "voiceSpread", 0.78f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 2300.0f }, { "filter1Res", 0.2f },
            { "filter1EnvAmt", 0.3f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.44f }, { "env1A", 0.38f },
            { "env1D", 1.15f }, { "env1S", 0.86f }, { "env1R", 1.35f }, { "mod1Src", 4.0f },
            { "mod1Dst", 2.0f }, { "mod1Amt", 0.6f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.46f }, { "mod3Src", 8.0f }, { "mod3Dst", 18.0f }, { "mod3Amt", 0.34f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.54f },
            { "chorusRate", 0.52f }, { "reverbMix", 0.44f }, { "reverbDecay", 4.2f }
        }
    });

    // 158: JP-8 Sync Lead Screamer
    presets.push_back({
        "JP-8 Sync Lead Screamer", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.5f }, { "oscSync", 1.0f }, { "osc2Mix", 0.66f }, { "osc2Semi", 12.0f },
            { "osc2Fine", 5.0f }, { "xmodEnv2Pitch", 0.56f }, { "monoMode", 1.0f }, { "portamentoTime", 0.11f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 4000.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.52f },
            { "filter1Drive", 0.4f }, { "env1A", 0.002f }, { "env1D", 0.32f }, { "env1S", 0.82f },
            { "env1R", 0.22f }, { "env2A", 0.002f }, { "env2D", 0.27f }, { "env2S", 0.14f },
            { "env2R", 0.18f }, { "mod1Src", 8.0f }, { "mod1Dst", 3.0f }, { "mod1Amt", 0.58f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.46f }, { "mod3Src", 9.0f },
            { "mod3Dst", 3.0f }, { "mod3Amt", 0.32f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 94.0f }, { "delayMix", 0.3f }, { "delayTime", 320.0f }, { "delayFeedback", 0.36f },
            { "reverbMix", 0.26f }
        }
    });

    // 159: JP-8 Cross-Mod Bell Pad
    presets.push_back({
        "JP-8 Cross-Mod Bell Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 2.0f },
            { "wavePos", 0.44f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.2f }, { "unisonSpread", 0.86f },
            { "osc2Mix", 0.68f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.0f }, { "xmodOsc3Pitch", 0.28f },
            { "vintageDrift", 0.46f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 2500.0f }, { "filter1Res", 0.28f },
            { "filter1EnvAmt", 0.38f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.22f }, { "env1A", 0.46f },
            { "env1D", 1.45f }, { "env1S", 0.8f }, { "env1R", 1.9f }, { "mod1Src", 4.0f },
            { "mod1Dst", 2.0f }, { "mod1Amt", 0.48f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.48f }, { "mod3Src", 8.0f }, { "mod3Dst", 9.0f }, { "mod3Amt", 0.36f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.46f },
            { "delayMix", 0.32f }, { "delayTime", 390.0f }, { "reverbMix", 0.48f }, { "reverbDecay", 5.2f }
        }
    });

    // 160: JP-8 Fat Unison Bass
    presets.push_back({
        "JP-8 Fat Unison Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.26f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.4f },
            { "osc2Mix", 0.76f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f }, { "subMix", 0.66f },
            { "subShape", 2.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.58f }, { "osc_phase_init", 1.0f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 390.0f }, { "filter1Res", 0.48f }, { "filter1EnvAmt", 0.72f },
            { "filter1Drive", 0.4f }, { "env1A", 0.001f }, { "env1D", 0.29f }, { "env1S", 0.34f },
            { "env1R", 0.095f }, { "env2A", 0.001f }, { "env2D", 0.21f }, { "env2S", 0.09f },
            { "env2R", 0.085f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.52f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.52f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.05f }, { "reverbMix", 0.05f }
        }
    });

    // 161: JP-8 Warm Analog Poly
    presets.push_back({
        "JP-8 Warm Analog Poly", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 2.0f },
            { "wavePos", 0.38f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.7f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.0f }, { "vintageDrift", 0.56f },
            { "voiceSpread", 0.68f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 1850.0f }, { "filter1Res", 0.22f },
            { "filter1EnvAmt", 0.46f }, { "env1A", 0.005f }, { "env1D", 0.8f }, { "env1S", 0.46f },
            { "env1R", 0.54f }, { "env2A", 0.006f }, { "env2D", 0.6f }, { "env2S", 0.3f },
            { "env2R", 0.44f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.48f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.4f }, { "delayMix", 0.24f },
            { "delayTime", 350.0f }, { "reverbMix", 0.34f }, { "reverbDecay", 3.2f }
        }
    });

    // 162: JP-8 Detuned Octaves
    presets.push_back({
        "JP-8 Detuned Octaves", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.32f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.8f },
            { "osc2Mix", 0.76f }, { "osc2Semi", 12.0f }, { "osc2Fine", 9.0f }, { "vintageDrift", 0.46f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 3600.0f }, { "filter1Res", 0.26f }, { "filter1EnvAmt", 0.44f },
            { "filter1Drive", 0.24f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.2f }, { "env1A", 0.004f },
            { "env1D", 0.36f }, { "env1S", 0.76f }, { "env1R", 0.24f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.48f }, { "mod2Src", 8.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.15f }, { "mod3Src", 7.0f }, { "mod3Dst", 9.0f }, { "mod3Amt", 0.36f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 94.0f }, { "chorusMix", 0.38f },
            { "delayMix", 0.28f }, { "delayTime", 315.0f }, { "reverbMix", 0.28f }
        }
    });

    // 163: JP-8 Triangle Sub Flute
    presets.push_back({
        "JP-8 Triangle Sub Flute", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 2.0f },
            { "wavePos", 0.22f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.4f }, { "osc2Semi", 12.0f },
            { "osc2Fine", 3.0f }, { "noiseLevel", 0.16f }, { "noiseColor", 0.48f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.1f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 1800.0f }, { "filter1Res", 0.24f },
            { "filter1EnvAmt", 0.28f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.0f }, { "env1A", 0.052f },
            { "env1D", 0.42f }, { "env1S", 0.86f }, { "env1R", 0.34f }, { "mod1Src", 4.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.06f }, { "mod2Src", 8.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.16f }, { "mod3Src", 7.0f }, { "mod3Dst", 9.0f }, { "mod3Amt", 0.34f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.28f },
            { "delayMix", 0.28f }, { "delayTime", 340.0f }, { "reverbMix", 0.4f }, { "reverbDecay", 3.8f }
        }
    });

    // 164: JP-8 Sweep Reso Pad
    presets.push_back({
        "JP-8 Sweep Reso Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.38f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.86f },
            { "osc2Mix", 0.76f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f }, { "vintageDrift", 0.46f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1050.0f }, { "filter1Res", 0.58f }, { "filter1EnvAmt", 0.36f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.15f }, { "env1A", 0.54f }, { "env1D", 1.55f },
            { "env1S", 0.84f }, { "env1R", 2.0f }, { "mod1Src", 4.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.58f }, { "mod2Src", 11.0f }, { "mod2Dst", 10.0f }, { "mod2Amt", 0.34f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.5f },
            { "delayMix", 0.26f }, { "reverbMix", 0.46f }, { "reverbDecay", 4.8f }
        }
    });

    // 165: JP-8 Arpeggio Pluck 1982
    presets.push_back({
        "JP-8 Arpeggio Pluck 1982", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 5.0f },
            { "wavePos", 0.32f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.7f },
            { "osc2Mix", 0.68f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.0f }, { "vintageDrift", 0.44f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1200.0f }, { "filter1Res", 0.34f }, { "filter1EnvAmt", 0.64f },
            { "env1A", 0.001f }, { "env1D", 0.32f }, { "env1S", 0.06f }, { "env1R", 0.3f },
            { "env2A", 0.001f }, { "env2D", 0.24f }, { "env2S", 0.02f }, { "env2R", 0.22f },
            { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.52f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.48f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.38f }, { "delayMix", 0.36f }, { "delayTime", 335.0f },
            { "delayFeedback", 0.38f }, { "reverbMix", 0.34f }
        }
    });

    // 166: JP-8 Dark Choir Ensemble
    presets.push_back({
        "JP-8 Dark Choir Ensemble", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 2.0f },
            { "wavePos", 0.36f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.21f }, { "unisonSpread", 0.84f },
            { "osc2Mix", 0.68f }, { "osc2Semi", 0.0f }, { "osc2Fine", -7.5f }, { "vintageDrift", 0.54f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 1300.0f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.28f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.3f }, { "env1A", 0.5f }, { "env1D", 1.35f },
            { "env1S", 0.86f }, { "env1R", 1.7f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f },
            { "mod1Amt", 0.4f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.56f },
            { "reverbMix", 0.48f }, { "reverbDecay", 5.0f }
        }
    });

    // 167: JP-8 Fifths Power Lead
    presets.push_back({
        "JP-8 Fifths Power Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 5.0f },
            { "wavePos", 0.28f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.66f },
            { "osc2Mix", 0.76f }, { "osc2Semi", 7.0f }, { "osc2Fine", 6.0f }, { "filter1Model", 0.0f },
            { "filter1Cutoff", 3300.0f }, { "filter1Res", 0.3f }, { "filter1EnvAmt", 0.48f }, { "filter1Drive", 0.32f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.4f }, { "env1A", 0.003f }, { "env1D", 0.32f },
            { "env1S", 0.8f }, { "env1R", 0.22f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.48f }, { "mod2Src", 8.0f }, { "mod2Dst", 1.0f }, { "mod2Amt", 0.14f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f }, { "chorusMix", 0.3f },
            { "delayMix", 0.28f }, { "delayTime", 310.0f }, { "reverbMix", 0.26f }
        }
    });

    // 168: JP-8 Sub Square Punch
    presets.push_back({
        "JP-8 Sub Square Punch", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 2.0f },
            { "wavePos", 0.22f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.7f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 3.5f }, { "subMix", 0.62f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "osc_punch", 0.62f }, { "osc_phase_init", 1.0f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 450.0f },
            { "filter1Res", 0.46f }, { "filter1EnvAmt", 0.7f }, { "filter1Drive", 0.36f }, { "env1A", 0.001f },
            { "env1D", 0.24f }, { "env1S", 0.26f }, { "env1R", 0.085f }, { "env2A", 0.001f },
            { "env2D", 0.18f }, { "env2S", 0.07f }, { "env2R", 0.075f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.52f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.5f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.0f }, { "reverbMix", 0.05f }
        }
    });

    // 169: JP-8 Velvet Sunset Keys
    presets.push_back({
        "JP-8 Velvet Sunset Keys", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 1.0f },
            { "wavePos", 0.36f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.15f }, { "unisonSpread", 0.74f },
            { "osc2Mix", 0.58f }, { "osc2Semi", 0.0f }, { "osc2Fine", -6.0f }, { "vintageDrift", 0.58f },
            { "voiceSpread", 0.7f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 1600.0f }, { "filter1Res", 0.2f },
            { "filter1EnvAmt", 0.42f }, { "env1A", 0.008f }, { "env1D", 0.9f }, { "env1S", 0.4f },
            { "env1R", 0.72f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.46f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.46f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.44f }, { "delayMix", 0.28f },
            { "delayTime", 370.0f }, { "reverbMix", 0.4f }, { "reverbDecay", 3.8f }
        }
    });

    // 170: JP-8 Thriller Brass Stab
    presets.push_back({
        "JP-8 Thriller Brass Stab", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 5.0f },
            { "wavePos", 0.28f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.2f }, { "unisonSpread", 0.74f },
            { "osc2Mix", 0.84f }, { "osc2Semi", 0.0f }, { "osc2Fine", 11.0f }, { "osc3Mix", 0.32f },
            { "osc3_mode", 2.0f }, { "osc3Semi", 12.0f }, { "vintageDrift", 0.48f }, { "osc_punch", 0.5f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1650.0f }, { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.68f },
            { "filter1Drive", 0.3f }, { "env1A", 0.012f }, { "env1D", 0.38f }, { "env1S", 0.62f },
            { "env1R", 0.24f }, { "env2A", 0.014f }, { "env2D", 0.29f }, { "env2S", 0.32f },
            { "env2R", 0.2f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.54f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.48f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.36f }, { "delayMix", 0.14f },
            { "reverbMix", 0.3f }, { "reverbDecay", 2.6f }
        }
    });

    // 171: JP-8 Blade Strings 1982
    presets.push_back({
        "JP-8 Blade Strings 1982", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 1.0f },
            { "wavePos", 0.34f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.26f }, { "unisonSpread", 0.9f },
            { "osc2Mix", 0.8f }, { "osc2Semi", 0.0f }, { "osc2Fine", -10.0f }, { "vintageDrift", 0.62f },
            { "voiceSpread", 0.84f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 1750.0f }, { "filter1Res", 0.24f },
            { "filter1EnvAmt", 0.38f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.4f }, { "env1A", 0.62f },
            { "env1D", 1.8f }, { "env1S", 0.84f }, { "env1R", 2.6f }, { "mod1Src", 8.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.52f }, { "mod2Src", 9.0f }, { "mod2Dst", 1.0f },
            { "mod2Amt", 0.14f }, { "mod3Src", 11.0f }, { "mod3Dst", 9.0f }, { "mod3Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 91.0f }, { "softKnob3Func", 93.0f }, { "chorusMix", 0.5f },
            { "reverbType", 3.0f }, { "reverbMix", 0.62f }, { "reverbDecay", 8.8f }, { "reverbSize", 2.0f }
        }
    });

    // 172: JP-8 Jump Arena Saw
    presets.push_back({
        "JP-8 Jump Arena Saw", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.24f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.26f }, { "unisonSpread", 0.82f },
            { "osc2Mix", 0.86f }, { "osc2Semi", 0.0f }, { "osc2Fine", 12.0f }, { "vintageDrift", 0.46f },
            { "voiceSpread", 0.78f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 4200.0f }, { "filter1Res", 0.16f },
            { "filter1EnvAmt", 0.36f }, { "filter1Drive", 0.28f }, { "env1A", 0.008f }, { "env1D", 0.52f },
            { "env1S", 0.82f }, { "env1R", 0.32f }, { "env2A", 0.01f }, { "env2D", 0.4f },
            { "env2S", 0.58f }, { "env2R", 0.28f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.42f }, { "mod2Src", 11.0f }, { "mod2Dst", 5.0f }, { "mod2Amt", 0.38f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.44f },
            { "reverbMix", 0.34f }, { "reverbDecay", 3.0f }
        }
    });

    // 173: JP-8 Funk Clavinet Saw
    presets.push_back({
        "JP-8 Funk Clavinet Saw", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 5.0f },
            { "wavePos", 0.56f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.64f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 5.0f }, { "osc_punch", 0.58f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 1150.0f },
            { "filter1Res", 0.44f }, { "filter1EnvAmt", 0.72f }, { "filter1Drive", 0.34f }, { "env1A", 0.001f },
            { "env1D", 0.24f }, { "env1S", 0.08f }, { "env1R", 0.095f }, { "env2A", 0.001f },
            { "env2D", 0.16f }, { "env2S", 0.04f }, { "env2R", 0.08f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.6f }, { "mod2Src", 11.0f }, { "mod2Dst", 20.0f },
            { "mod2Amt", 0.44f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "phaserMix", 0.28f }, { "phaserRate", 0.46f }, { "reverbMix", 0.14f }
        }
    });

    // 174: JP-8 Laser Harp Lead
    presets.push_back({
        "JP-8 Laser Harp Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.42f }, { "oscSync", 1.0f }, { "osc2Mix", 0.72f }, { "osc2Semi", 12.0f },
            { "osc2Fine", 7.0f }, { "xmodEnv2Pitch", 0.38f }, { "monoMode", 1.0f }, { "portamentoTime", 0.06f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 2600.0f }, { "filter1Res", 0.64f }, { "filter1EnvAmt", 0.64f },
            { "filter1Drive", 0.36f }, { "env1A", 0.002f }, { "env1D", 0.48f }, { "env1S", 0.64f },
            { "env1R", 0.38f }, { "env2A", 0.002f }, { "env2D", 0.22f }, { "env2S", 0.1f },
            { "env2R", 0.18f }, { "mod1Src", 8.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.54f },
            { "mod2Src", 11.0f }, { "mod2Dst", 10.0f }, { "mod2Amt", 0.34f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f }, { "phaserMix", 0.32f }, { "phaserRate", 0.38f },
            { "delayMix", 0.4f }, { "delayTime", 360.0f }, { "delayFeedback", 0.46f }, { "reverbType", 3.0f },
            { "reverbMix", 0.46f }, { "reverbDecay", 5.4f }
        }
    });

    // 175: JP-8 Acid X-Mod Bass
    presets.push_back({
        "JP-8 Acid X-Mod Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.4f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.68f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 6.0f }, { "xmodOsc3Pitch", 0.34f }, { "subMix", 0.54f }, { "subShape", 2.0f },
            { "monoMode", 1.0f }, { "osc_punch", 0.6f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 420.0f },
            { "filter1Res", 0.68f }, { "filter1EnvAmt", 0.76f }, { "filter1Drive", 0.48f }, { "env1A", 0.001f },
            { "env1D", 0.26f }, { "env1S", 0.22f }, { "env1R", 0.085f }, { "env2A", 0.001f },
            { "env2D", 0.175f }, { "env2S", 0.06f }, { "env2R", 0.075f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.56f }, { "mod2Src", 11.0f }, { "mod2Dst", 10.0f },
            { "mod2Amt", 0.38f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "delayMix", 0.16f }, { "delayTime", 270.0f }, { "reverbMix", 0.08f }
        }
    });

    // 176: JP-8 Dreamy Bell Keys
    presets.push_back({
        "JP-8 Dreamy Bell Keys", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.38f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.76f },
            { "osc2Mix", 0.56f }, { "osc2Semi", 12.0f }, { "osc2Fine", 5.0f }, { "xmodOsc3Pitch", 0.2f },
            { "vintageDrift", 0.5f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 2900.0f }, { "filter1Res", 0.22f },
            { "filter1EnvAmt", 0.44f }, { "env1A", 0.004f }, { "env1D", 1.25f }, { "env1S", 0.18f },
            { "env1R", 1.05f }, { "env2A", 0.003f }, { "env2D", 0.42f }, { "env2S", 0.08f },
            { "env2R", 0.38f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 21.0f }, { "mod2Amt", 0.36f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.44f }, { "delayMix", 0.3f },
            { "delayTime", 365.0f }, { "reverbMix", 0.44f }, { "reverbDecay", 4.4f }
        }
    });

    // 177: JP-8 Italo Disco Octave Arp
    presets.push_back({
        "JP-8 Italo Disco Octave Arp", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.26f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.15f }, { "unisonSpread", 0.58f },
            { "osc2Mix", 0.74f }, { "osc2Semi", -12.0f }, { "osc2Fine", 6.0f }, { "subMix", 0.52f },
            { "subShape", 1.0f }, { "vintageDrift", 0.4f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 980.0f },
            { "filter1Res", 0.38f }, { "filter1EnvAmt", 0.68f }, { "filter1Drive", 0.28f }, { "arpMode", 1.0f },
            { "arpRate", 4.0f }, { "arpOctaves", 2.0f }, { "arpNoteLength", 0.42f }, { "env1A", 0.001f },
            { "env1D", 0.195f }, { "env1S", 0.14f }, { "env1R", 0.105f }, { "env2A", 0.001f },
            { "env2D", 0.155f }, { "env2S", 0.05f }, { "env2R", 0.09f }, { "mod1Src", 11.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.56f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.42f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.32f }, { "delayMix", 0.28f }, { "delayTime", 265.0f }, { "reverbMix", 0.2f }
        }
    });

    // 178: JP-8 Soft Brass Swell
    presets.push_back({
        "JP-8 Soft Brass Swell", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.3f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.84f },
            { "osc2Mix", 0.78f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.0f }, { "vintageDrift", 0.54f },
            { "voiceSpread", 0.78f }, { "filter1Model", 1.0f }, { "filter1Cutoff", 920.0f }, { "filter1Res", 0.22f },
            { "filter1EnvAmt", 0.52f }, { "env1A", 0.48f }, { "env1D", 1.4f }, { "env1S", 0.82f },
            { "env1R", 1.6f }, { "env2A", 0.62f }, { "env2D", 1.2f }, { "env2S", 0.54f },
            { "env2R", 1.2f }, { "mod1Src", 8.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.46f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.48f }, { "reverbType", 3.0f },
            { "reverbMix", 0.5f }, { "reverbDecay", 5.4f }
        }
    });

    // 179: JP-8 Vintage Funk Lead
    presets.push_back({
        "JP-8 Vintage Funk Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 1.0f },
            { "wavePos", 0.36f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.68f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 6.5f }, { "monoMode", 1.0f }, { "portamentoTime", 0.09f }, { "vintageDrift", 0.46f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1850.0f }, { "filter1Res", 0.42f }, { "filter1EnvAmt", 0.62f },
            { "filter1Drive", 0.32f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.6f }, { "env1A", 0.003f },
            { "env1D", 0.34f }, { "env1S", 0.78f }, { "env1R", 0.18f }, { "env2A", 0.004f },
            { "env2D", 0.22f }, { "env2S", 0.24f }, { "env2R", 0.16f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.16f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.5f }, { "mod3Src", 11.0f }, { "mod3Dst", 9.0f }, { "mod3Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f }, { "chorusMix", 0.24f },
            { "delayMix", 0.24f }, { "delayTime", 295.0f }, { "reverbMix", 0.22f }
        }
    });


    // =========================================================================
    // PART C: 25 SEQUENTIAL PROPHET-VS VECTOR SYNTHESIS ICONS (15 Rebuilt + 10 New)
    // =========================================================================

    // 180: P-VS Vector Glass Pad
    presets.push_back({
        "P-VS Vector Glass Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 11.0f },
            { "wavePos", 0.34f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.21f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.0f }, { "osc3Mix", 0.4f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "filter1Model", 3.0f }, { "filter1Cutoff", 2350.0f },
            { "filter1Res", 0.26f }, { "filter1EnvAmt", 0.34f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.17f },
            { "lfo2Wave", 1.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.12f }, { "env1A", 0.58f },
            { "env1D", 1.55f }, { "env1S", 0.82f }, { "env1R", 2.2f }, { "mod1Src", 4.0f },
            { "mod1Dst", 2.0f }, { "mod1Amt", 0.64f }, { "mod2Src", 5.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.3f }, { "mod3Src", 11.0f }, { "mod3Dst", 2.0f }, { "mod3Amt", 0.48f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.48f },
            { "delayMix", 0.32f }, { "delayTime", 410.0f }, { "reverbMix", 0.5f }, { "reverbDecay", 5.6f }
        }
    });

    // 181: P-VS Digital Choir Vox
    presets.push_back({
        "P-VS Digital Choir Vox", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.46f }, { "wt_formant_shift", 0.15f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.19f },
            { "unisonSpread", 0.86f }, { "osc2Mix", 0.64f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
            { "filter1Model", 4.0f }, { "filter1Cutoff", 2050.0f }, { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.32f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.2f }, { "env1A", 0.46f }, { "env1D", 1.25f },
            { "env1S", 0.86f }, { "env1R", 1.8f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f },
            { "mod1Amt", 0.58f }, { "mod2Src", 8.0f }, { "mod2Dst", 2.0f }, { "mod2Amt", 0.46f },
            { "mod3Src", 11.0f }, { "mod3Dst", 9.0f }, { "mod3Amt", 0.48f }, { "softKnob1Func", 17.0f },
            { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.5f }, { "reverbType", 3.0f },
            { "reverbMix", 0.52f }, { "reverbDecay", 5.4f }
        }
    });

    // 182: P-VS Crystal Bell Pluck
    presets.push_back({
        "P-VS Crystal Bell Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.26f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.8f },
            { "osc2Mix", 0.58f }, { "osc2Semi", 12.0f }, { "osc2Fine", 5.0f }, { "filter1Model", 3.0f },
            { "filter1Cutoff", 3900.0f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.5f }, { "env1A", 0.001f },
            { "env1D", 1.2f }, { "env1S", 0.06f }, { "env1R", 1.25f }, { "env2A", 0.001f },
            { "env2D", 0.26f }, { "env2S", 0.0f }, { "env2R", 0.24f }, { "mod1Src", 2.0f },
            { "mod1Dst", 2.0f }, { "mod1Amt", 0.6f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.48f }, { "mod3Src", 11.0f }, { "mod3Dst", 19.0f }, { "mod3Amt", 0.38f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.36f },
            { "delayMix", 0.36f }, { "delayTime", 345.0f }, { "reverbMix", 0.46f }, { "reverbDecay", 4.6f }
        }
    });

    // 183: P-VS Vector Organ Morph
    presets.push_back({
        "P-VS Vector Organ Morph", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.38f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.12f }, { "unisonSpread", 0.72f },
            { "osc2Mix", 0.6f }, { "osc2Semi", 12.0f }, { "osc2Fine", 4.0f }, { "filter1Model", 4.0f },
            { "filter1Cutoff", 3500.0f }, { "filter1Res", 0.2f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.32f },
            { "env1A", 0.006f }, { "env1D", 0.4f }, { "env1S", 0.9f }, { "env1R", 0.25f },
            { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.48f }, { "mod2Src", 8.0f },
            { "mod2Dst", 2.0f }, { "mod2Amt", 0.52f }, { "mod3Src", 11.0f }, { "mod3Dst", 9.0f },
            { "mod3Amt", 0.46f }, { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.46f }, { "reverbMix", 0.34f }, { "reverbDecay", 3.0f }
        }
    });

    // 184: P-VS Curtis Warm Strings
    presets.push_back({
        "P-VS Curtis Warm Strings", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 11.0f },
            { "wavePos", 0.42f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.21f }, { "unisonSpread", 0.84f },
            { "osc2Mix", 0.74f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.0f }, { "vintageDrift", 0.48f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 2150.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.32f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.24f }, { "env1A", 0.34f }, { "env1D", 1.0f },
            { "env1S", 0.86f }, { "env1R", 1.25f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f },
            { "mod1Amt", 0.44f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.48f },
            { "reverbMix", 0.42f }, { "reverbDecay", 4.0f }
        }
    });

    // 185: P-VS Orbiting Wave Seq
    presets.push_back({
        "P-VS Orbiting Wave Seq", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.4f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.74f },
            { "osc2Mix", 0.64f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f }, { "filter1Model", 4.0f },
            { "filter1Cutoff", 1550.0f }, { "filter1Res", 0.38f }, { "filter1EnvAmt", 0.58f }, { "arpMode", 3.0f },
            { "arpRate", 4.0f }, { "arpOctaves", 2.0f }, { "arpNoteLength", 0.46f }, { "lfo1Wave", 3.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 2.0f }, { "env1A", 0.001f }, { "env1D", 0.215f },
            { "env1S", 0.14f }, { "env1R", 0.135f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f },
            { "mod1Amt", 0.7f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.52f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 94.0f }, { "chorusMix", 0.34f },
            { "delayMix", 0.38f }, { "delayTime", 330.0f }, { "delayFeedback", 0.4f }, { "reverbMix", 0.32f }
        }
    });

    // 186: P-VS Iceberg Shimmer
    presets.push_back({
        "P-VS Iceberg Shimmer", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.54f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.25f }, { "unisonSpread", 0.94f },
            { "osc2Mix", 0.64f }, { "osc2Semi", 12.0f }, { "osc2Fine", 8.0f }, { "osc3Mix", 0.4f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 19.0f }, { "filter1Model", 3.0f }, { "filter1Cutoff", 3500.0f },
            { "filter1Res", 0.24f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.14f }, { "env1A", 0.8f },
            { "env1D", 1.95f }, { "env1S", 0.82f }, { "env1R", 3.4f }, { "mod1Src", 4.0f },
            { "mod1Dst", 2.0f }, { "mod1Amt", 0.6f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.48f }, { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.5f }, { "delayMix", 0.4f }, { "delayTime", 465.0f }, { "reverbType", 3.0f },
            { "reverbMix", 0.62f }, { "reverbDecay", 8.8f }
        }
    });

    // 187: P-VS Metallic Harpsi
    presets.push_back({
        "P-VS Metallic Harpsi", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.48f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.58f }, { "osc2Semi", 12.0f },
            { "osc2Fine", 4.0f }, { "filter1Model", 3.0f }, { "filter1Cutoff", 3700.0f }, { "filter1Res", 0.28f },
            { "filter1EnvAmt", 0.48f }, { "env1A", 0.001f }, { "env1D", 0.72f }, { "env1S", 0.06f },
            { "env1R", 0.25f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 2.0f }, { "mod2Amt", 0.46f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.24f }, { "reverbMix", 0.32f },
            { "reverbDecay", 2.8f }
        }
    });

    // 188: P-VS Poly-Mod Vector Lead
    presets.push_back({
        "P-VS Poly-Mod Vector Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 11.0f },
            { "wavePos", 0.46f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.66f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f }, { "xmodOsc3Pitch", 0.24f },
            { "monoMode", 1.0f }, { "portamentoTime", 0.09f }, { "filter1Model", 3.0f }, { "filter1Cutoff", 2750.0f },
            { "filter1Res", 0.34f }, { "filter1EnvAmt", 0.48f }, { "filter1Drive", 0.24f }, { "lfo1Wave", 0.0f },
            { "lfo1Rate", 5.2f }, { "env1A", 0.003f }, { "env1D", 0.34f }, { "env1S", 0.8f },
            { "env1R", 0.24f }, { "mod1Src", 8.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.56f },
            { "mod2Src", 9.0f }, { "mod2Dst", 1.0f }, { "mod2Amt", 0.15f }, { "mod3Src", 11.0f },
            { "mod3Dst", 9.0f }, { "mod3Amt", 0.48f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 94.0f }, { "chorusMix", 0.28f }, { "delayMix", 0.28f }, { "delayTime", 320.0f },
            { "reverbMix", 0.28f }
        }
    });

    // 189: P-VS Dark Wave Bass
    presets.push_back({
        "P-VS Dark Wave Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.4f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.72f }, { "osc2Semi", -12.0f },
            { "osc2Fine", 5.0f }, { "subMix", 0.6f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "osc_punch", 0.54f }, { "filter1Model", 3.0f }, { "filter1Cutoff", 440.0f }, { "filter1Res", 0.44f },
            { "filter1EnvAmt", 0.7f }, { "filter1Drive", 0.4f }, { "env1A", 0.001f }, { "env1D", 0.25f },
            { "env1S", 0.26f }, { "env1R", 0.09f }, { "env2A", 0.001f }, { "env2D", 0.18f },
            { "env2S", 0.07f }, { "env2R", 0.08f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.54f }, { "mod2Src", 11.0f }, { "mod2Dst", 2.0f }, { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 12.0f }, { "chorusMix", 0.1f },
            { "reverbMix", 0.08f }
        }
    });

    // 190: P-VS Evolving Horizon
    presets.push_back({
        "P-VS Evolving Horizon", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 11.0f },
            { "wavePos", 0.3f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.23f }, { "unisonSpread", 0.9f },
            { "osc2Mix", 0.68f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f }, { "filter1Model", 4.0f },
            { "filter1Cutoff", 1850.0f }, { "filter1Res", 0.24f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.08f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.13f }, { "env1A", 0.95f },
            { "env1D", 2.3f }, { "env1S", 0.84f }, { "env1R", 2.9f }, { "mod1Src", 4.0f },
            { "mod1Dst", 2.0f }, { "mod1Amt", 0.68f }, { "mod2Src", 5.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.36f }, { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.48f }, { "delayMix", 0.34f }, { "delayTime", 440.0f }, { "reverbType", 3.0f },
            { "reverbMix", 0.58f }, { "reverbDecay", 7.8f }
        }
    });

    // 191: P-VS Vector Brass Stab
    presets.push_back({
        "P-VS Vector Brass Stab", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 3.0f },
            { "wavePos", 0.34f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.21f }, { "unisonSpread", 0.7f },
            { "osc2Mix", 0.8f }, { "osc2Semi", 0.0f }, { "osc2Fine", 11.0f }, { "filter1Model", 3.0f },
            { "filter1Cutoff", 2050.0f }, { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.58f }, { "filter1Drive", 0.24f },
            { "env1A", 0.015f }, { "env1D", 0.42f }, { "env1S", 0.72f }, { "env1R", 0.25f },
            { "env2A", 0.01f }, { "env2D", 0.23f }, { "env2S", 0.18f }, { "env2R", 0.19f },
            { "mod1Src", 2.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.52f }, { "mod2Src", 11.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.5f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.38f }, { "reverbMix", 0.3f }, { "reverbDecay", 2.8f }
        }
    });

    // 192: P-VS Ethereal Bells
    presets.push_back({
        "P-VS Ethereal Bells", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.44f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.86f },
            { "osc2Mix", 0.56f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.0f }, { "filter1Model", 4.0f },
            { "filter1Cutoff", 4300.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.4f }, { "lfo1Wave", 0.0f },
            { "lfo1Rate", 0.26f }, { "env1A", 0.002f }, { "env1D", 1.5f }, { "env1S", 0.05f },
            { "env1R", 1.75f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.48f },
            { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.46f }, { "softKnob1Func", 17.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.38f }, { "delayMix", 0.4f },
            { "delayTime", 385.0f }, { "delayFeedback", 0.42f }, { "reverbMix", 0.5f }, { "reverbDecay", 5.4f }
        }
    });

    // 193: P-VS Lo-Fi 12-Bit Keys
    presets.push_back({
        "P-VS Lo-Fi 12-Bit Keys", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.38f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.7f },
            { "osc2Mix", 0.54f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.0f }, { "sat_lofi_mode", 1.0f },
            { "sat_lofi_amount", 0.28f }, { "vintageDrift", 0.58f }, { "filter1Model", 3.0f }, { "filter1Cutoff", 2050.0f },
            { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.38f }, { "env1A", 0.003f }, { "env1D", 0.98f },
            { "env1S", 0.24f }, { "env1R", 0.74f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.46f }, { "mod2Src", 11.0f }, { "mod2Dst", 2.0f }, { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.4f },
            { "delayMix", 0.26f }, { "delayTime", 355.0f }, { "reverbMix", 0.36f }
        }
    });

    // 194: P-VS Vector Pulsar
    presets.push_back({
        "P-VS Vector Pulsar", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.36f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.76f },
            { "osc2Mix", 0.64f }, { "osc2Semi", 7.0f }, { "osc2Fine", 5.0f }, { "filter1Model", 3.0f },
            { "filter1Cutoff", 1400.0f }, { "filter1Res", 0.4f }, { "filter1EnvAmt", 0.6f }, { "arpMode", 5.0f },
            { "arpRate", 4.0f }, { "arpOctaves", 2.0f }, { "arpNoteLength", 0.42f }, { "lfo1Wave", 0.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 1.0f }, { "env1A", 0.001f }, { "env1D", 0.195f },
            { "env1S", 0.1f }, { "env1R", 0.115f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f },
            { "mod1Amt", 0.64f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.54f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 94.0f }, { "chorusMix", 0.32f },
            { "delayMix", 0.36f }, { "delayTime", 340.0f }, { "reverbMix", 0.3f }
        }
    });

    // 195: P-VS Twin Peaks Pad
    presets.push_back({
        "P-VS Twin Peaks Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.36f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.7f }, { "osc2Semi", 0.0f }, { "osc2Fine", -9.0f }, { "vintageDrift", 0.62f },
            { "voiceSpread", 0.82f }, { "filter1Model", 3.0f }, { "filter1Cutoff", 1180.0f }, { "filter1Res", 0.24f },
            { "filter1EnvAmt", 0.28f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.14f }, { "env1A", 0.72f },
            { "env1D", 1.9f }, { "env1S", 0.84f }, { "env1R", 2.8f }, { "mod1Src", 4.0f },
            { "mod1Dst", 2.0f }, { "mod1Amt", 0.52f }, { "mod2Src", 8.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.44f }, { "mod3Src", 11.0f }, { "mod3Dst", 9.0f }, { "mod3Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.52f },
            { "reverbType", 3.0f }, { "reverbMix", 0.6f }, { "reverbDecay", 8.4f }
        }
    });

    // 196: P-VS Ghostly Glass Choir
    presets.push_back({
        "P-VS Ghostly Glass Choir", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.54f }, { "wt_formant_shift", 0.18f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f },
            { "unisonSpread", 0.9f }, { "osc2Mix", 0.6f }, { "osc2Semi", 12.0f }, { "osc2Fine", 9.0f },
            { "noiseLevel", 0.14f }, { "noiseColor", 0.74f }, { "filter1Model", 4.0f }, { "filter1Cutoff", 2600.0f },
            { "filter1Res", 0.3f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.18f }, { "env1A", 0.68f },
            { "env1D", 1.7f }, { "env1S", 0.82f }, { "env1R", 2.6f }, { "mod1Src", 4.0f },
            { "mod1Dst", 2.0f }, { "mod1Amt", 0.6f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.48f }, { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.48f }, { "delayMix", 0.32f }, { "delayTime", 430.0f }, { "reverbType", 3.0f },
            { "reverbMix", 0.62f }, { "reverbDecay", 7.8f }
        }
    });

    // 197: P-VS Digital Marimba Mallet
    presets.push_back({
        "P-VS Digital Marimba Mallet", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.34f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.52f }, { "osc2Semi", 12.0f },
            { "osc2Fine", 4.0f }, { "sat_lofi_mode", 1.0f }, { "sat_lofi_amount", 0.22f }, { "osc_punch", 0.48f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 2450.0f }, { "filter1Res", 0.3f }, { "filter1EnvAmt", 0.54f },
            { "env1A", 0.001f }, { "env1D", 0.38f }, { "env1S", 0.0f }, { "env1R", 0.3f },
            { "env2A", 0.001f }, { "env2D", 0.09f }, { "env2S", 0.0f }, { "env2R", 0.08f },
            { "mod1Src", 2.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.5f }, { "mod2Src", 7.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.54f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 94.0f }, { "delayMix", 0.3f }, { "delayTime", 285.0f }, { "reverbMix", 0.32f }
        }
    });

    // 198: P-VS Industrial Metal Bass
    presets.push_back({
        "P-VS Industrial Metal Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 15.0f },
            { "wavePos", 0.6f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.2f }, { "unisonSpread", 0.44f },
            { "osc2Mix", 0.74f }, { "osc2Semi", -12.0f }, { "osc2Fine", 8.0f }, { "ringModMix", 0.26f },
            { "subMix", 0.58f }, { "subShape", 2.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.66f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 520.0f }, { "filter1Res", 0.5f }, { "filter1EnvAmt", 0.72f },
            { "filter1Drive", 0.56f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.38f }, { "env1A", 0.001f },
            { "env1D", 0.27f }, { "env1S", 0.3f }, { "env1R", 0.095f }, { "env2A", 0.001f },
            { "env2D", 0.165f }, { "env2S", 0.06f }, { "env2R", 0.08f }, { "mod1Src", 7.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.56f }, { "mod2Src", 11.0f }, { "mod2Dst", 11.0f },
            { "mod2Amt", 0.46f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 17.0f },
            { "chorusMix", 0.12f }, { "reverbMix", 0.12f }
        }
    });

    // 199: P-VS Starlight Vector Arp
    presets.push_back({
        "P-VS Starlight Vector Arp", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 11.0f },
            { "wavePos", 0.32f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.8f },
            { "osc2Mix", 0.58f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.0f }, { "filter1Model", 4.0f },
            { "filter1Cutoff", 2800.0f }, { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.48f }, { "arpMode", 1.0f },
            { "arpRate", 4.0f }, { "arpOctaves", 2.0f }, { "arpNoteLength", 0.46f }, { "lfo1Wave", 0.0f },
            { "lfo1Rate", 0.38f }, { "env1A", 0.001f }, { "env1D", 0.28f }, { "env1S", 0.08f },
            { "env1R", 0.26f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.58f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.48f }, { "softKnob1Func", 17.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.36f }, { "delayMix", 0.4f },
            { "delayTime", 350.0f }, { "delayFeedback", 0.42f }, { "reverbType", 3.0f }, { "reverbMix", 0.46f },
            { "reverbDecay", 5.0f }
        }
    });

    // 200: P-VS Hollow Reed Solo
    presets.push_back({
        "P-VS Hollow Reed Solo", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.48f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.48f }, { "osc2Semi", 0.0f },
            { "osc2Fine", 5.0f }, { "noiseLevel", 0.12f }, { "noiseColor", 0.58f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.1f }, { "filter1Model", 4.0f }, { "filter1Cutoff", 2200.0f }, { "filter1Res", 0.3f },
            { "filter1EnvAmt", 0.36f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.1f }, { "env1A", 0.036f },
            { "env1D", 0.38f }, { "env1S", 0.84f }, { "env1R", 0.28f }, { "mod1Src", 8.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.15f }, { "mod2Src", 7.0f }, { "mod2Dst", 2.0f },
            { "mod2Amt", 0.4f }, { "mod3Src", 11.0f }, { "mod3Dst", 9.0f }, { "mod3Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.28f },
            { "delayMix", 0.28f }, { "delayTime", 335.0f }, { "reverbMix", 0.38f }, { "reverbDecay", 3.8f }
        }
    });

    // 201: P-VS Cyber Brass Fanfare
    presets.push_back({
        "P-VS Cyber Brass Fanfare", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 7.0f },
            { "wavePos", 0.44f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.78f },
            { "osc2Mix", 0.78f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.0f }, { "osc3Mix", 0.36f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 12.0f }, { "filter1Model", 3.0f }, { "filter1Cutoff", 2400.0f },
            { "filter1Res", 0.26f }, { "filter1EnvAmt", 0.56f }, { "filter1Drive", 0.26f }, { "env1A", 0.032f },
            { "env1D", 0.48f }, { "env1S", 0.76f }, { "env1R", 0.34f }, { "env2A", 0.038f },
            { "env2D", 0.38f }, { "env2S", 0.48f }, { "env2R", 0.28f }, { "mod1Src", 2.0f },
            { "mod1Dst", 2.0f }, { "mod1Amt", 0.44f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.48f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.44f }, { "delayMix", 0.2f }, { "reverbMix", 0.36f }, { "reverbDecay", 3.4f }
        }
    });

    // 202: P-VS Broken Music Box
    presets.push_back({
        "P-VS Broken Music Box", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.28f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.74f },
            { "osc2Mix", 0.46f }, { "osc2Semi", 24.0f }, { "osc2Fine", -9.0f }, { "sat_lofi_mode", 1.0f },
            { "sat_lofi_amount", 0.34f }, { "vintageDrift", 0.66f }, { "filter1Model", 3.0f }, { "filter1Cutoff", 3400.0f },
            { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.34f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.85f },
            { "env1A", 0.002f }, { "env1D", 1.35f }, { "env1S", 0.04f }, { "env1R", 1.25f },
            { "mod1Src", 4.0f }, { "mod1Dst", 1.0f }, { "mod1Amt", 0.06f }, { "mod2Src", 7.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.44f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.32f }, { "delayMix", 0.34f }, { "delayTime", 395.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.52f }, { "reverbDecay", 5.8f }
        }
    });

    // 203: P-VS Velvet Vector Strings
    presets.push_back({
        "P-VS Velvet Vector Strings", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.38f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.7f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f }, { "osc3Mix", 0.34f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 12.0f }, { "vintageDrift", 0.5f }, { "filter1Model", 4.0f },
            { "filter1Cutoff", 2000.0f }, { "filter1Res", 0.2f }, { "filter1EnvAmt", 0.3f }, { "lfo1Wave", 0.0f },
            { "lfo1Rate", 0.16f }, { "env1A", 0.54f }, { "env1D", 1.4f }, { "env1S", 0.86f },
            { "env1R", 1.85f }, { "mod1Src", 4.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.54f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.46f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.52f }, { "reverbType", 3.0f },
            { "reverbMix", 0.52f }, { "reverbDecay", 5.6f }
        }
    });

    // 204: P-VS Acid Vector Lead
    presets.push_back({
        "P-VS Acid Vector Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.52f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.62f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f }, { "monoMode", 1.0f },
            { "portamentoTime", 0.08f }, { "filter1Model", 3.0f }, { "filter1Cutoff", 1250.0f }, { "filter1Res", 0.62f },
            { "filter1EnvAmt", 0.68f }, { "filter1Drive", 0.42f }, { "env1A", 0.002f }, { "env1D", 0.32f },
            { "env1S", 0.74f }, { "env1R", 0.2f }, { "env2A", 0.002f }, { "env2D", 0.21f },
            { "env2S", 0.16f }, { "env2R", 0.16f }, { "mod1Src", 2.0f }, { "mod1Dst", 2.0f },
            { "mod1Amt", 0.56f }, { "mod2Src", 8.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.48f },
            { "mod3Src", 11.0f }, { "mod3Dst", 10.0f }, { "mod3Amt", 0.34f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 42.0f }, { "softKnob3Func", 17.0f }, { "delayMix", 0.3f }, { "delayTime", 305.0f },
            { "delayFeedback", 0.38f }, { "reverbMix", 0.26f }
        }
    });


    // =========================================================================
    // PART D: 25 CINEMATIC SFX, RISERS, BRAAMS & TRAILER IMPACTS (15 Rebuilt + 10 New)
    // =========================================================================

    // 205: Cine Trailer Tension Riser
    presets.push_back({
        "Cine Trailer Tension Riser", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.22f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.2f }, { "unisonSpread", 0.94f },
            { "osc2Mix", 0.8f }, { "osc2Semi", 0.0f }, { "osc2Fine", 12.0f }, { "noiseLevel", 0.44f },
            { "noiseColor", 0.8f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 360.0f }, { "filter1Res", 0.54f },
            { "filter1EnvAmt", 0.8f }, { "filter1Drive", 0.5f }, { "env1A", 1.85f }, { "env1D", 3.6f },
            { "env1S", 0.92f }, { "env1R", 2.5f }, { "env2A", 3.3f }, { "env2D", 2.6f },
            { "env2S", 0.96f }, { "env2R", 1.85f }, { "mod1Src", 2.0f }, { "mod1Dst", 1.0f },
            { "mod1Amt", 0.9f }, { "mod2Src", 2.0f }, { "mod2Dst", 3.0f }, { "mod2Amt", 0.94f },
            { "mod3Src", 2.0f }, { "mod3Dst", 5.0f }, { "mod3Amt", 0.68f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.38f }, { "delayMix", 0.36f },
            { "reverbType", 3.0f }, { "reverbMix", 0.6f }, { "reverbDecay", 8.4f }
        }
    });

    // 206: Cine Sub Drop Impact
    presets.push_back({
        "Cine Sub Drop Impact", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.18f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.56f }, { "osc2Semi", -12.0f },
            { "subMix", 0.88f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.88f },
            { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 400.0f }, { "filter1Res", 0.26f },
            { "filter1EnvAmt", 0.52f }, { "filter1Drive", 0.62f }, { "characterMode", 2.0f }, { "analogBoost", 0.74f },
            { "distortionType", 2.0f }, { "distortionIntensity", 0.46f }, { "eqLowGain", 5.0f }, { "env1A", 0.001f },
            { "env1D", 2.9f }, { "env1S", 0.0f }, { "env1R", 1.7f }, { "env2A", 0.001f },
            { "env2D", 1.5f }, { "env2S", 0.0f }, { "env2R", 0.85f }, { "xmodEnv2Pitch", 0.9f },
            { "mod1Src", 2.0f }, { "mod1Dst", 1.0f }, { "mod1Amt", 0.92f }, { "mod2Src", 11.0f },
            { "mod2Dst", 11.0f }, { "mod2Amt", 0.52f }, { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f },
            { "softKnob3Func", 91.0f }, { "reverbType", 3.0f }, { "reverbMix", 0.44f }, { "reverbDecay", 6.0f }
        }
    });

    // 207: Cine Dystopian Braam
    presets.push_back({
        "Cine Dystopian Braam", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.38f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.34f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.86f }, { "osc2Semi", -12.0f }, { "osc2Fine", 14.0f }, { "osc3Mix", 0.46f },
            { "osc3_mode", 2.0f }, { "osc3Semi", 0.0f }, { "osc3Fine", -11.0f }, { "subMix", 0.72f },
            { "subShape", 2.0f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 940.0f }, { "filter1Res", 0.38f },
            { "filter1EnvAmt", 0.64f }, { "filter1Drive", 0.7f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.54f },
            { "eqLowGain", 4.5f }, { "env1A", 0.08f }, { "env1D", 1.85f }, { "env1S", 0.7f },
            { "env1R", 1.65f }, { "env2A", 0.105f }, { "env2D", 1.45f }, { "env2S", 0.46f },
            { "env2R", 1.25f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.6f },
            { "mod2Src", 12.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.48f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.36f }, { "reverbType", 3.0f },
            { "reverbMix", 0.56f }, { "reverbDecay", 7.8f }
        }
    });

    // 208: Cine Sonar Ping Abyss
    presets.push_back({
        "Cine Sonar Ping Abyss", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.1f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.34f }, { "osc2Semi", 12.0f },
            { "filter1Model", 11.0f }, { "filter1Cutoff", 1300.0f }, { "filter1Res", 0.88f }, { "filter1EnvAmt", 0.2f },
            { "env1A", 0.002f }, { "env1D", 0.46f }, { "env1S", 0.0f }, { "env1R", 0.98f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.46f }, { "mod2Src", 12.0f },
            { "mod2Dst", 19.0f }, { "mod2Amt", 0.42f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f },
            { "softKnob3Func", 91.0f }, { "delayMix", 0.56f }, { "delayTime", 565.0f }, { "delayFeedback", 0.66f },
            { "reverbType", 3.0f }, { "reverbMix", 0.68f }, { "reverbDecay", 10.8f }, { "reverbSize", 2.0f }
        }
    });

    // 209: Cine Cyber Scanner Sweep
    presets.push_back({
        "Cine Cyber Scanner Sweep", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 3.0f },
            { "wavePos", 0.6f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.86f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 7.0f }, { "ringModMix", 0.46f }, { "noiseLevel", 0.34f },
            { "noiseColor", 0.84f }, { "filter1Model", 8.0f }, { "filterRouting", 0.0f }, { "filter1Cutoff", 1380.0f },
            { "filter1Res", 0.84f }, { "filter2Mode", 10.0f }, { "filter2Cutoff", 1820.0f }, { "filter2Res", 0.74f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.42f }, { "lfo2Wave", 1.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.28f }, { "env1A", 0.35f }, { "env1D", 1.8f }, { "env1S", 0.78f },
            { "env1R", 1.9f }, { "mod1Src", 4.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.72f },
            { "mod2Src", 5.0f }, { "mod2Dst", 13.0f }, { "mod2Amt", 0.68f }, { "mod3Src", 11.0f },
            { "mod3Dst", 2.0f }, { "mod3Amt", 0.52f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f },
            { "softKnob3Func", 91.0f }, { "phaserMix", 0.34f }, { "phaserRate", 0.44f }, { "delayMix", 0.42f },
            { "delayTime", 380.0f }, { "delayFeedback", 0.48f }, { "reverbType", 3.0f }, { "reverbMix", 0.56f },
            { "reverbDecay", 6.8f }
        }
    });

    // 210: Cine War Horn Colossus
    presets.push_back({
        "Cine War Horn Colossus", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.42f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.32f }, { "unisonSpread", 0.86f },
            { "osc2Mix", 0.84f }, { "osc2Semi", -12.0f }, { "osc2Fine", 12.0f }, { "osc3Mix", 0.42f },
            { "osc3_mode", 2.0f }, { "osc3Semi", 0.0f }, { "osc3Fine", -9.0f }, { "subMix", 0.68f },
            { "subShape", 2.0f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 860.0f }, { "filter1Res", 0.34f },
            { "filter1EnvAmt", 0.62f }, { "filter1Drive", 0.66f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.48f },
            { "eqLowGain", 4.5f }, { "env1A", 0.14f }, { "env1D", 2.1f }, { "env1S", 0.76f },
            { "env1R", 1.85f }, { "env2A", 0.18f }, { "env2D", 1.6f }, { "env2S", 0.48f },
            { "env2R", 1.4f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.58f },
            { "mod2Src", 12.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.44f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.34f }, { "reverbType", 3.0f },
            { "reverbMix", 0.58f }, { "reverbDecay", 8.2f }
        }
    });

    // 211: Cine Reverse Whoosh Swell
    presets.push_back({
        "Cine Reverse Whoosh Swell", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.36f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.28f }, { "unisonSpread", 0.92f },
            { "osc2Mix", 0.74f }, { "osc2Semi", 0.0f }, { "osc2Fine", 11.0f }, { "noiseLevel", 0.44f },
            { "noiseColor", 0.78f }, { "filter1Model", 6.0f }, { "filter1Cutoff", 420.0f }, { "filter1Res", 0.62f },
            { "filter1EnvAmt", 0.8f }, { "filter1Drive", 0.44f }, { "env1A", 1.65f }, { "env1D", 1.2f },
            { "env1S", 0.0f }, { "env1R", 0.95f }, { "env2A", 1.75f }, { "env2D", 0.8f },
            { "env2S", 0.0f }, { "env2R", 0.6f }, { "mod1Src", 2.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.84f }, { "mod2Src", 2.0f }, { "mod2Dst", 5.0f }, { "mod2Amt", 0.56f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.36f },
            { "delayMix", 0.38f }, { "delayTime", 410.0f }, { "reverbType", 3.0f }, { "reverbMix", 0.62f },
            { "reverbDecay", 7.6f }
        }
    });

    // 212: Cine Titan Door Slam
    presets.push_back({
        "Cine Titan Door Slam", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.24f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.78f },
            { "osc2Mix", 0.72f }, { "osc2Semi", -12.0f }, { "ringModMix", 0.34f }, { "noiseLevel", 0.4f },
            { "noiseColor", 0.52f }, { "subMix", 0.86f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "osc_punch", 0.88f }, { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 520.0f },
            { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.74f }, { "filter1Drive", 0.68f }, { "distortionType", 2.0f },
            { "distortionIntensity", 0.52f }, { "eqLowGain", 5.0f }, { "env1A", 0.001f }, { "env1D", 2.4f },
            { "env1S", 0.0f }, { "env1R", 1.6f }, { "env2A", 0.001f }, { "env2D", 0.95f },
            { "env2S", 0.0f }, { "env2R", 0.65f }, { "xmodEnv2Pitch", 0.86f }, { "mod1Src", 2.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.88f }, { "mod2Src", 11.0f }, { "mod2Dst", 11.0f },
            { "mod2Amt", 0.5f }, { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.54f }, { "reverbDecay", 7.4f }
        }
    });

    // 213: Cine Dark Space Drone
    presets.push_back({
        "Cine Dark Space Drone", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 10.0f },
            { "wavePos", 0.44f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.28f }, { "unisonSpread", 0.94f },
            { "osc2Mix", 0.72f }, { "osc2Semi", -12.0f }, { "osc2Fine", -9.0f }, { "subMix", 0.64f },
            { "subShape", 0.0f }, { "noiseLevel", 0.22f }, { "noiseColor", 0.48f }, { "filter1Model", 4.0f },
            { "filter1Cutoff", 760.0f }, { "filter1Res", 0.36f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.09f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.13f }, { "env1A", 1.45f },
            { "env1D", 2.8f }, { "env1S", 0.9f }, { "env1R", 3.2f }, { "mod1Src", 4.0f },
            { "mod1Dst", 2.0f }, { "mod1Amt", 0.64f }, { "mod2Src", 5.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.42f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.46f }, { "delayMix", 0.36f }, { "delayTime", 480.0f }, { "reverbType", 3.0f },
            { "reverbMix", 0.66f }, { "reverbDecay", 10.2f }, { "reverbSize", 2.0f }
        }
    });

    // 214: Cine Glitch Reactor Alarm
    presets.push_back({
        "Cine Glitch Reactor Alarm", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 14.0f },
            { "wavePos", 0.62f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.82f },
            { "osc2Mix", 0.68f }, { "osc2Semi", 7.0f }, { "osc2Fine", 11.0f }, { "osc_fm_mode", 1.0f },
            { "osc_fm_amount", 0.56f }, { "ringModMix", 0.42f }, { "sat_lofi_mode", 1.0f }, { "sat_lofi_amount", 0.32f },
            { "filter1Model", 9.0f }, { "filter1Cutoff", 2100.0f }, { "filter1Res", 0.66f }, { "filter1Drive", 0.54f },
            { "lfo1Wave", 3.0f }, { "lfo1Sync", 1.0f }, { "lfo1Div", 2.0f }, { "env1A", 0.02f },
            { "env1D", 1.4f }, { "env1S", 0.72f }, { "env1R", 1.2f }, { "mod1Src", 4.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.48f }, { "mod2Src", 4.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.62f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 94.0f },
            { "delayMix", 0.44f }, { "delayTime", 340.0f }, { "delayFeedback", 0.54f }, { "reverbType", 3.0f },
            { "reverbMix", 0.52f }, { "reverbDecay", 6.4f }
        }
    });

    // 215: Cine Seismic Pulse Bass
    presets.push_back({
        "Cine Seismic Pulse Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 2.0f },
            { "wavePos", 0.28f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.54f },
            { "osc2Mix", 0.78f }, { "osc2Semi", -12.0f }, { "osc2Fine", 8.0f }, { "subMix", 0.82f },
            { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.76f }, { "osc_phase_init", 1.0f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 380.0f }, { "filter1Res", 0.42f }, { "filter1EnvAmt", 0.72f },
            { "filter1Drive", 0.58f }, { "eqLowGain", 4.5f }, { "arpMode", 1.0f }, { "arpRate", 4.0f },
            { "arpOctaves", 2.0f }, { "arpNoteLength", 0.44f }, { "env1A", 0.001f }, { "env1D", 0.24f },
            { "env1S", 0.22f }, { "env1R", 0.11f }, { "env2A", 0.001f }, { "env2D", 0.18f },
            { "env2S", 0.06f }, { "env2R", 0.09f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.58f }, { "mod2Src", 7.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 42.0f }, { "delayMix", 0.22f },
            { "delayTime", 280.0f }, { "reverbMix", 0.2f }
        }
    });

    // 216: Cine Glass Shatter Chime
    presets.push_back({
        "Cine Glass Shatter Chime", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.58f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.92f },
            { "osc2Mix", 0.64f }, { "osc2Semi", 24.0f }, { "osc2Fine", 13.0f }, { "osc3Mix", 0.44f },
            { "osc3_mode", 5.0f }, { "osc3Semi", 19.0f }, { "osc_fm_mode", 1.0f }, { "osc_fm_amount", 0.54f },
            { "ringModMix", 0.36f }, { "filter1Model", 10.0f }, { "filter1Cutoff", 6800.0f }, { "filter1Res", 0.34f },
            { "filter1EnvAmt", 0.44f }, { "env1A", 0.001f }, { "env1D", 2.4f }, { "env1S", 0.0f },
            { "env1R", 2.6f }, { "env2A", 0.001f }, { "env2D", 0.35f }, { "env2S", 0.0f },
            { "env2R", 0.3f }, { "mod1Src", 2.0f }, { "mod1Dst", 2.0f }, { "mod1Amt", 0.52f },
            { "mod2Src", 11.0f }, { "mod2Dst", 21.0f }, { "mod2Amt", 0.44f }, { "softKnob1Func", 17.0f },
            { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f }, { "delayMix", 0.48f }, { "delayTime", 440.0f },
            { "delayFeedback", 0.56f }, { "reverbType", 3.0f }, { "reverbMix", 0.64f }, { "reverbDecay", 9.4f }
        }
    });

    // 217: Cine Hyperdrive Charge Up
    presets.push_back({
        "Cine Hyperdrive Charge Up", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.38f }, { "oscSync", 1.0f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f },
            { "unisonSpread", 0.88f }, { "osc2Mix", 0.78f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.0f },
            { "noiseLevel", 0.32f }, { "noiseColor", 0.82f }, { "filter1Model", 0.0f }, { "filter1Cutoff", 520.0f },
            { "filter1Res", 0.6f }, { "filter1EnvAmt", 0.78f }, { "filter1Drive", 0.46f }, { "env1A", 1.5f },
            { "env1D", 3.0f }, { "env1S", 0.88f }, { "env1R", 1.8f }, { "env2A", 2.8f },
            { "env2D", 2.2f }, { "env2S", 0.92f }, { "env2R", 1.4f }, { "mod1Src", 2.0f },
            { "mod1Dst", 3.0f }, { "mod1Amt", 0.88f }, { "mod2Src", 2.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.82f }, { "mod3Src", 11.0f }, { "mod3Dst", 5.0f }, { "mod3Amt", 0.56f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f }, { "phaserMix", 0.36f },
            { "delayMix", 0.38f }, { "delayTime", 360.0f }, { "reverbType", 3.0f }, { "reverbMix", 0.58f },
            { "reverbDecay", 7.8f }
        }
    });

    // 218: Cine Abyssal Whale Call
    presets.push_back({
        "Cine Abyssal Whale Call", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.46f }, { "wt_formant_shift", 0.16f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.2f },
            { "unisonSpread", 0.9f }, { "osc2Mix", 0.62f }, { "osc2Semi", -12.0f }, { "osc2Fine", -6.0f },
            { "monoMode", 1.0f }, { "portamentoTime", 0.11f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 1120.0f },
            { "filter1Res", 0.72f }, { "filter1EnvAmt", 0.42f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.16f },
            { "env1A", 0.85f }, { "env1D", 2.2f }, { "env1S", 0.76f }, { "env1R", 2.8f },
            { "mod1Src", 4.0f }, { "mod1Dst", 1.0f }, { "mod1Amt", 0.24f }, { "mod2Src", 4.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.48f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f },
            { "softKnob3Func", 91.0f }, { "chorusMix", 0.44f }, { "delayMix", 0.46f }, { "delayTime", 520.0f },
            { "delayFeedback", 0.58f }, { "reverbType", 3.0f }, { "reverbMix", 0.68f }, { "reverbDecay", 10.6f },
            { "reverbSize", 2.0f }
        }
    });

    // 219: Cine Orbital Laser Strike
    presets.push_back({
        "Cine Orbital Laser Strike", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.56f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.76f },
            { "osc2Mix", 0.74f }, { "osc2Semi", 12.0f }, { "osc_fm_mode", 1.0f }, { "osc_fm_amount", 0.56f },
            { "subMix", 0.72f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.84f },
            { "filter1Model", 9.0f }, { "filter1Cutoff", 1600.0f }, { "filter1Res", 0.58f }, { "filter1EnvAmt", 0.78f },
            { "filter1Drive", 0.64f }, { "distortionType", 4.0f }, { "distortionIntensity", 0.48f }, { "env1A", 0.001f },
            { "env1D", 1.9f }, { "env1S", 0.0f }, { "env1R", 1.4f }, { "env2A", 0.001f },
            { "env2D", 0.75f }, { "env2S", 0.0f }, { "env2R", 0.45f }, { "xmodEnv2Pitch", 0.88f },
            { "mod1Src", 2.0f }, { "mod1Dst", 1.0f }, { "mod1Amt", 0.9f }, { "mod2Src", 2.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.74f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f },
            { "softKnob3Func", 91.0f }, { "delayMix", 0.36f }, { "delayTime", 360.0f }, { "reverbType", 3.0f },
            { "reverbMix", 0.54f }, { "reverbDecay", 6.8f }
        }
    });

    // 220: Cine Frozen Wasteland Wind
    presets.push_back({
        "Cine Frozen Wasteland Wind", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 11.0f },
            { "wavePos", 0.48f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.3f }, { "unisonSpread", 0.94f },
            { "osc2Mix", 0.48f }, { "osc2Semi", 12.0f }, { "osc2Fine", 9.0f }, { "noiseLevel", 0.44f },
            { "noiseColor", 0.74f }, { "filter1Model", 11.0f }, { "filter1Cutoff", 1450.0f }, { "filter1Res", 0.68f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.11f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f },
            { "lfo2Rate", 0.13f }, { "env1A", 1.55f }, { "env1D", 2.6f }, { "env1S", 0.84f },
            { "env1R", 3.2f }, { "mod1Src", 4.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.66f },
            { "mod2Src", 5.0f }, { "mod2Dst", 2.0f }, { "mod2Amt", 0.54f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 42.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.48f }, { "delayMix", 0.4f },
            { "delayTime", 475.0f }, { "reverbType", 3.0f }, { "reverbMix", 0.66f }, { "reverbDecay", 9.8f }
        }
    });

    // 221: Cine Clockwork Tension Tick
    presets.push_back({
        "Cine Clockwork Tension Tick", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f },
            { "wavePos", 0.54f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.54f }, { "osc2Semi", 19.0f },
            { "osc2Fine", 6.0f }, { "osc_fm_mode", 1.0f }, { "osc_fm_amount", 0.46f }, { "osc_punch", 0.74f },
            { "filter1Model", 11.0f }, { "filter1Cutoff", 2400.0f }, { "filter1Res", 0.52f }, { "filter1EnvAmt", 0.62f },
            { "arpMode", 1.0f }, { "arpRate", 4.0f }, { "arpOctaves", 2.0f }, { "arpNoteLength", 0.42f },
            { "env1A", 0.001f }, { "env1D", 0.14f }, { "env1S", 0.0f }, { "env1R", 0.11f },
            { "env2A", 0.001f }, { "env2D", 0.06f }, { "env2S", 0.0f }, { "env2R", 0.05f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.58f }, { "mod2Src", 7.0f },
            { "mod2Dst", 9.0f }, { "mod2Amt", 0.48f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f },
            { "softKnob3Func", 91.0f }, { "delayMix", 0.42f }, { "delayTime", 320.0f }, { "delayFeedback", 0.46f },
            { "reverbType", 3.0f }, { "reverbMix", 0.42f }, { "reverbDecay", 4.8f }
        }
    });

    // 222: Cine Iron Foundry Anvil
    presets.push_back({
        "Cine Iron Foundry Anvil", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.64f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.8f },
            { "osc2Mix", 0.72f }, { "osc2Semi", 19.0f }, { "osc2Fine", 14.0f }, { "osc_fm_mode", 1.0f },
            { "osc_fm_amount", 0.56f }, { "ringModMix", 0.46f }, { "osc_punch", 0.84f }, { "filter1Model", 10.0f },
            { "filter1Cutoff", 3800.0f }, { "filter1Res", 0.46f }, { "filter1EnvAmt", 0.62f }, { "filter1Drive", 0.58f },
            { "distortionType", 4.0f }, { "distortionIntensity", 0.44f }, { "env1A", 0.001f }, { "env1D", 1.85f },
            { "env1S", 0.0f }, { "env1R", 1.9f }, { "env2A", 0.001f }, { "env2D", 0.24f },
            { "env2S", 0.0f }, { "env2R", 0.2f }, { "mod1Src", 7.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.54f }, { "mod2Src", 11.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f }, { "delayMix", 0.34f },
            { "delayTime", 395.0f }, { "reverbType", 3.0f }, { "reverbMix", 0.6f }, { "reverbDecay", 8.2f }
        }
    });

    // 223: Cine Mothership Hover
    presets.push_back({
        "Cine Mothership Hover", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 0.0f },
            { "wavePos", 0.34f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.32f }, { "unisonSpread", 0.92f },
            { "osc2Mix", 0.82f }, { "osc2Semi", -12.0f }, { "osc2Fine", -10.0f }, { "subMix", 0.84f },
            { "subShape", 2.0f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 560.0f }, { "filter1Res", 0.48f },
            { "filter1Drive", 0.56f }, { "eqLowGain", 5.0f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.14f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.12f }, { "env1A", 1.35f },
            { "env1D", 2.4f }, { "env1S", 0.92f }, { "env1R", 2.8f }, { "mod1Src", 4.0f },
            { "mod1Dst", 9.0f }, { "mod1Amt", 0.56f }, { "mod2Src", 5.0f }, { "mod2Dst", 5.0f },
            { "mod2Amt", 0.42f }, { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f },
            { "phaserMix", 0.32f }, { "phaserRate", 0.32f }, { "reverbType", 3.0f }, { "reverbMix", 0.58f },
            { "reverbDecay", 8.8f }
        }
    });

    // 224: Cine Dark Matter Riser
    presets.push_back({
        "Cine Dark Matter Riser", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.26f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.26f }, { "unisonSpread", 0.94f },
            { "osc2Mix", 0.78f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.0f }, { "noiseLevel", 0.38f },
            { "noiseColor", 0.68f }, { "filter1Model", 3.0f }, { "filter1Cutoff", 380.0f }, { "filter1Res", 0.64f },
            { "filter1EnvAmt", 0.8f }, { "filter1Drive", 0.52f }, { "env1A", 1.85f }, { "env1D", 3.4f },
            { "env1S", 0.92f }, { "env1R", 2.4f }, { "env2A", 3.2f }, { "env2D", 2.4f },
            { "env2S", 0.94f }, { "env2R", 1.8f }, { "mod1Src", 2.0f }, { "mod1Dst", 2.0f },
            { "mod1Amt", 0.82f }, { "mod2Src", 2.0f }, { "mod2Dst", 1.0f }, { "mod2Amt", 0.86f },
            { "mod3Src", 2.0f }, { "mod3Dst", 9.0f }, { "mod3Amt", 0.84f }, { "softKnob1Func", 40.0f },
            { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.44f }, { "delayMix", 0.38f },
            { "delayTime", 420.0f }, { "reverbType", 3.0f }, { "reverbMix", 0.62f }, { "reverbDecay", 8.6f }
        }
    });

    // 225: Cine Gravity Collapse
    presets.push_back({
        "Cine Gravity Collapse", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.32f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.3f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.82f }, { "osc2Semi", -12.0f }, { "subMix", 0.88f }, { "subShape", 0.0f },
            { "monoMode", 1.0f }, { "osc_punch", 0.86f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 640.0f },
            { "filter1Res", 0.44f }, { "filter1EnvAmt", 0.68f }, { "filter1Drive", 0.68f }, { "distortionType", 2.0f },
            { "distortionIntensity", 0.54f }, { "eqLowGain", 5.0f }, { "env1A", 0.004f }, { "env1D", 3.2f },
            { "env1S", 0.0f }, { "env1R", 2.1f }, { "env2A", 0.002f }, { "env2D", 2.2f },
            { "env2S", 0.0f }, { "env2R", 1.2f }, { "xmodEnv2Pitch", 0.9f }, { "mod1Src", 2.0f },
            { "mod1Dst", 1.0f }, { "mod1Amt", 0.92f }, { "mod2Src", 2.0f }, { "mod2Dst", 3.0f },
            { "mod2Amt", 0.86f }, { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.56f }, { "reverbDecay", 8.0f }
        }
    });

    // 226: Cine Celestial Portal Pad
    presets.push_back({
        "Cine Celestial Portal Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 13.0f },
            { "wavePos", 0.42f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.94f },
            { "osc2Mix", 0.68f }, { "osc2Semi", 12.0f }, { "osc2Fine", 8.0f }, { "osc3Mix", 0.4f },
            { "osc3_mode", 1.0f }, { "osc3Semi", 19.0f }, { "filter1Model", 4.0f }, { "filter1Cutoff", 2800.0f },
            { "filter1Res", 0.24f }, { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.12f }, { "env1A", 1.25f },
            { "env1D", 2.4f }, { "env1S", 0.86f }, { "env1R", 3.4f }, { "mod1Src", 4.0f },
            { "mod1Dst", 2.0f }, { "mod1Amt", 0.62f }, { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },
            { "mod2Amt", 0.52f }, { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.52f }, { "delayMix", 0.44f }, { "delayTime", 485.0f }, { "delayFeedback", 0.5f },
            { "reverbType", 3.0f }, { "reverbMix", 0.66f }, { "reverbDecay", 10.4f }, { "reverbSize", 2.0f }
        }
    });

    // 227: Cine Cybernetic Heartbeat
    presets.push_back({
        "Cine Cybernetic Heartbeat", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 2.0f },
            { "wavePos", 0.22f }, { "unisonVoices", 0.0f }, { "osc2Mix", 0.62f }, { "osc2Semi", -12.0f },
            { "subMix", 0.86f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.82f },
            { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 360.0f }, { "filter1Res", 0.36f },
            { "filter1EnvAmt", 0.64f }, { "filter1Drive", 0.54f }, { "eqLowGain", 5.0f }, { "lfo1Wave", 3.0f },
            { "lfo1Sync", 1.0f }, { "lfo1Div", 1.0f }, { "env1A", 0.002f }, { "env1D", 0.42f },
            { "env1S", 0.16f }, { "env1R", 0.35f }, { "mod1Src", 4.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.58f }, { "mod2Src", 11.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f }, { "delayMix", 0.32f },
            { "delayTime", 360.0f }, { "reverbType", 3.0f }, { "reverbMix", 0.46f }, { "reverbDecay", 5.8f }
        }
    });

    // 228: Cine Apocalypse Choir Braam
    presets.push_back({
        "Cine Apocalypse Choir Braam", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.46f }, { "wt_formant_shift", 0.15f }, { "unisonVoices", 3.0f }, { "unisonDetune", 0.32f },
            { "unisonSpread", 0.9f }, { "osc2Mix", 0.84f }, { "osc2Semi", -12.0f }, { "osc2Fine", 13.0f },
            { "subMix", 0.74f }, { "subShape", 2.0f }, { "filter1Model", 15.0f }, { "filter1Cutoff", 1180.0f },
            { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.62f }, { "filter1Drive", 0.66f }, { "distortionType", 4.0f },
            { "distortionIntensity", 0.5f }, { "eqLowGain", 4.5f }, { "env1A", 0.12f }, { "env1D", 2.0f },
            { "env1S", 0.78f }, { "env1R", 2.1f }, { "env2A", 0.16f }, { "env2D", 1.5f },
            { "env2S", 0.5f }, { "env2R", 1.4f }, { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },
            { "mod1Amt", 0.62f }, { "mod2Src", 12.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f }, { "chorusMix", 0.42f },
            { "reverbType", 3.0f }, { "reverbMix", 0.62f }, { "reverbDecay", 9.0f }
        }
    });

    // 229: Cine Finale Boom Impact
    presets.push_back({
        "Cine Finale Boom Impact", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 12.0f },
            { "wavePos", 0.24f }, { "unisonVoices", 2.0f }, { "unisonDetune", 0.28f }, { "unisonSpread", 0.86f },
            { "osc2Mix", 0.76f }, { "osc2Semi", -12.0f }, { "noiseLevel", 0.42f }, { "noiseColor", 0.56f },
            { "subMix", 0.88f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.88f },
            { "osc_phase_init", 1.0f }, { "filter1Model", 13.0f }, { "filter1Cutoff", 480.0f }, { "filter1Res", 0.34f },
            { "filter1EnvAmt", 0.74f }, { "filter1Drive", 0.7f }, { "characterMode", 2.0f }, { "analogBoost", 0.74f },
            { "distortionType", 2.0f }, { "distortionIntensity", 0.54f }, { "eqLowGain", 5.0f }, { "env1A", 0.001f },
            { "env1D", 3.4f }, { "env1S", 0.0f }, { "env1R", 2.4f }, { "env2A", 0.001f },
            { "env2D", 1.6f }, { "env2S", 0.0f }, { "env2R", 1.0f }, { "xmodEnv2Pitch", 0.9f },
            { "mod1Src", 2.0f }, { "mod1Dst", 1.0f }, { "mod1Amt", 0.92f }, { "mod2Src", 11.0f },
            { "mod2Dst", 11.0f }, { "mod2Amt", 0.54f }, { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f },
            { "softKnob3Func", 91.0f }, { "reverbType", 3.0f }, { "reverbMix", 0.58f }, { "reverbDecay", 8.6f }
        }
    });
}

} // namespace Redtails::Synth
