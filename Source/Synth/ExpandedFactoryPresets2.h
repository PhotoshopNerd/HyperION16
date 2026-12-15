#pragma once
#include <JuceHeader.h>
#include <vector>
#include <map>

namespace Redtails::Synth {

// =============================================================================
// HyperION16 Second Factory Preset Expansion (+60 Presets -> 190 Total w/ Exp 1)
//   Part A (130-144): 15 Classic Yamaha DX7 FM Icons
//   Part B (145-159): 15 Classic Roland Jupiter-8 Analog Icons
//   Part C (160-174): 15 Sequential Prophet-VS Vector Synthesis Icons
//   Part D (175-189): 15 Cinematic SFX, Risers, Braams & Trailer Impacts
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
    presets.reserve(presets.size() + 60);

    // =========================================================================
    // PART A: 15 CLASSIC YAMAHA DX7 FM ICONS
    // =========================================================================

    // 130: DX7 E.Piano 1 Full Tines
    presets.push_back({
        "DX7 E.Piano 1 Full Tines", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 8.0f }, { "wavePos", 0.34f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.42f }, { "osc2Semi", 12.0f }, { "osc2Fine", 4.0f },
            { "osc3Mix", 0.36f }, { "osc3_mode", 5.0f }, { "osc3Semi", 0.0f }, { "osc3Fine", -3.0f },
            { "osc_fm_mode", 0.0f }, { "osc_fm_amount", 0.24f }, { "xmodOsc3Pitch", 0.16f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 4600.0f }, { "filter1Res", 0.14f }, { "filter1EnvAmt", 0.38f },
            { "env1A", 0.001f }, { "env1D", 1.850f }, { "env1S", 0.14f }, { "env1R", 0.950f },
            { "env2A", 0.001f }, { "env2D", 0.320f }, { "env2S", 0.06f }, { "env2R", 0.350f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.58f },
            { "mod2Src", 7.0f },  { "mod2Dst", 2.0f },  { "mod2Amt", 0.36f },
            { "mod3Src", 11.0f }, { "mod3Dst", 18.0f }, { "mod3Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.48f }, { "chorusRate", 0.62f }, { "delayMix", 0.16f }, { "reverbMix", 0.32f }, { "reverbDecay", 2.8f }
        }
    });

    // 131: DX7 Lately Bass
    presets.push_back({
        "DX7 Lately Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.46f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.68f }, { "osc2Semi", -12.0f }, { "osc2Fine", 3.0f },
            { "osc3Mix", 0.44f }, { "osc3_mode", 5.0f }, { "osc3Semi", 0.0f },
            { "osc_fm_mode", 1.0f }, { "osc_fm_amount", 0.46f }, { "xmodOsc3Pitch", 0.38f },
            { "subMix", 0.58f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.62f }, { "osc_phase_init", 1.0f },
            { "filter1Model", 9.0f }, { "filter1Cutoff", 580.0f }, { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.72f }, { "filter1Drive", 0.34f },
            { "env1A", 0.001f }, { "env1D", 0.290f }, { "env1S", 0.32f }, { "env1R", 0.095f },
            { "env2A", 0.001f }, { "env2D", 0.145f }, { "env2S", 0.04f }, { "env2R", 0.080f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.54f },
            { "mod2Src", 2.0f },  { "mod2Dst", 2.0f },  { "mod2Amt", 0.42f },
            { "mod3Src", 11.0f }, { "mod3Dst", 9.0f },  { "mod3Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.08f }, { "delayMix", 0.0f }, { "reverbMix", 0.06f }
        }
    });

    // 132: DX7 Solid Sub Bass
    presets.push_back({
        "DX7 Solid Sub Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.38f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.52f }, { "osc2Semi", 0.0f }, { "osc2Fine", -4.0f },
            { "osc3Mix", 0.40f }, { "osc3_mode", 5.0f }, { "osc3Semi", -12.0f },
            { "osc_fm_mode", 0.0f }, { "osc_fm_amount", 0.38f }, { "xmodEnv2Pitch", 0.34f },
            { "subMix", 0.64f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.55f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 460.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.66f }, { "filter1Drive", 0.30f },
            { "env1A", 0.001f }, { "env1D", 0.340f }, { "env1S", 0.42f }, { "env1R", 0.110f },
            { "env2A", 0.001f }, { "env2D", 0.120f }, { "env2S", 0.02f }, { "env2R", 0.075f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.50f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 42.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.04f }
        }
    });

    // 133: DX7 Tubular Bells
    presets.push_back({
        "DX7 Tubular Bells", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 8.0f }, { "wavePos", 0.52f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.12f }, { "unisonSpread", 0.76f },
            { "osc2Mix", 0.62f }, { "osc2Semi", 19.0f }, { "osc2Fine", 11.0f },
            { "osc3Mix", 0.45f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "osc_fm_mode", 1.0f }, { "osc_fm_amount", 0.52f }, { "ringModMix", 0.24f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 6200.0f }, { "filter1Res", 0.20f }, { "filter1EnvAmt", 0.34f },
            { "env1A", 0.002f }, { "env1D", 2.600f }, { "env1S", 0.04f }, { "env1R", 2.400f },
            { "env2A", 0.001f }, { "env2D", 0.450f }, { "env2S", 0.0f },  { "env2R", 0.400f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.46f },
            { "mod2Src", 11.0f }, { "mod2Dst", 2.0f },  { "mod2Amt", 0.48f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 91.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.34f }, { "delayMix", 0.32f }, { "delayTime", 410.0f }, { "reverbType", 3.0f }, { "reverbMix", 0.54f }, { "reverbDecay", 6.2f }
        }
    });

    // 134: DX7 Marimba Wood
    presets.push_back({
        "DX7 Marimba Wood", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.26f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.48f }, { "osc2Semi", 24.0f }, { "osc2Fine", 3.0f },
            { "osc3Mix", 0.30f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "osc_fm_mode", 0.0f }, { "osc_fm_amount", 0.34f },
            { "filter1Model", 11.0f }, { "filter1Cutoff", 2400.0f }, { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.52f },
            { "env1A", 0.001f }, { "env1D", 0.340f }, { "env1S", 0.0f }, { "env1R", 0.280f },
            { "env2A", 0.001f }, { "env2D", 0.055f }, { "env2S", 0.0f }, { "env2R", 0.050f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.56f },
            { "mod2Src", 11.0f }, { "mod2Dst", 19.0f }, { "mod2Amt", 0.38f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.16f }, { "delayMix", 0.26f }, { "delayTime", 275.0f }, { "reverbMix", 0.28f }
        }
    });

    // 135: DX7 Brass 1 Fanfare
    presets.push_back({
        "DX7 Brass 1 Fanfare", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 3.0f }, { "wavePos", 0.42f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.64f },
            { "osc2Mix", 0.72f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.0f },
            { "osc3Mix", 0.38f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "osc_fm_mode", 1.0f }, { "osc_fm_amount", 0.36f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 2600.0f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.54f },
            { "env1A", 0.028f }, { "env1D", 0.460f }, { "env1S", 0.72f }, { "env1R", 0.260f },
            { "env2A", 0.042f }, { "env2D", 0.380f }, { "env2S", 0.54f }, { "env2R", 0.220f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.36f }, { "delayMix", 0.14f }, { "reverbMix", 0.28f }
        }
    });

    // 136: DX7 Jazz Organ Drawbars
    presets.push_back({
        "DX7 Jazz Organ Drawbars", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 8.0f }, { "wavePos", 0.38f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.58f }, { "osc2Semi", 12.0f }, { "osc2Fine", 5.0f },
            { "osc3Mix", 0.34f }, { "osc3_mode", 5.0f }, { "osc3Semi", 19.0f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 5200.0f }, { "filter1Res", 0.16f }, { "filter1Drive", 0.28f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.8f },
            { "env1A", 0.002f }, { "env1D", 0.120f }, { "env1S", 0.92f }, { "env1R", 0.090f },
            { "env2A", 0.001f }, { "env2D", 0.045f }, { "env2S", 0.0f },  { "env2R", 0.030f },
            { "mod1Src", 8.0f },  { "mod1Dst", 16.0f }, { "mod1Amt", 0.56f },
            { "mod2Src", 4.0f },  { "mod2Dst", 1.0f },  { "mod2Amt", 0.07f },
            { "mod3Src", 11.0f }, { "mod3Dst", 18.0f }, { "mod3Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.56f }, { "chorusRate", 1.4f }, { "reverbMix", 0.26f }
        }
    });

    // 137: DX7 Clavinet Funk
    presets.push_back({
        "DX7 Clavinet Funk", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 8.0f }, { "wavePos", 0.64f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.54f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.0f },
            { "osc3Mix", 0.32f }, { "osc3_mode", 3.0f }, { "osc3Semi", 12.0f },
            { "osc_fm_mode", 1.0f }, { "osc_fm_amount", 0.42f },
            { "filter1Model", 9.0f }, { "filter1Cutoff", 1450.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.64f }, { "filter1Drive", 0.34f },
            { "env1A", 0.001f }, { "env1D", 0.280f }, { "env1S", 0.10f }, { "env1R", 0.110f },
            { "env2A", 0.001f }, { "env2D", 0.180f }, { "env2S", 0.04f }, { "env2R", 0.090f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.58f },
            { "mod2Src", 11.0f }, { "mod2Dst", 20.0f }, { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 12.0f },
            { "phaserMix", 0.26f }, { "phaserRate", 0.48f }, { "reverbMix", 0.14f }
        }
    });

    // 138: DX7 Harp Glissando
    presets.push_back({
        "DX7 Harp Glissando", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 8.0f }, { "wavePos", 0.28f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.12f }, { "unisonSpread", 0.78f },
            { "osc2Mix", 0.48f }, { "osc2Semi", 12.0f }, { "osc2Fine", 4.0f },
            { "osc_fm_mode", 0.0f }, { "osc_fm_amount", 0.22f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 4800.0f }, { "filter1Res", 0.16f }, { "filter1EnvAmt", 0.42f },
            { "env1A", 0.002f }, { "env1D", 1.550f }, { "env1S", 0.04f }, { "env1R", 1.350f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 19.0f }, { "mod2Amt", 0.36f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.30f }, { "delayMix", 0.34f }, { "delayTime", 340.0f }, { "reverbMix", 0.44f }, { "reverbDecay", 4.2f }
        }
    });

    // 139: DX7 Voice Ooh Choir
    presets.push_back({
        "DX7 Voice Ooh Choir", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.44f },
            { "wt_formant_shift", 0.12f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.84f },
            { "osc2Mix", 0.62f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f },
            { "noiseLevel", 0.08f }, { "noiseColor", 0.60f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 2300.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.28f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.6f },
            { "env1A", 0.340f }, { "env1D", 0.950f }, { "env1S", 0.84f }, { "env1R", 1.400f },
            { "mod1Src", 4.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.05f },
            { "mod2Src", 8.0f },  { "mod2Dst", 2.0f },  { "mod2Amt", 0.42f },
            { "mod3Src", 11.0f }, { "mod3Dst", 9.0f },  { "mod3Amt", 0.44f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.46f }, { "reverbType", 3.0f }, { "reverbMix", 0.48f }, { "reverbDecay", 4.8f }
        }
    });

    // 140: DX7 Harmonica Reed
    presets.push_back({
        "DX7 Harmonica Reed", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.48f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.46f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.0f },
            { "osc_fm_mode", 0.0f }, { "osc_fm_amount", 0.26f }, { "noiseLevel", 0.12f }, { "noiseColor", 0.54f },
            { "monoMode", 1.0f }, { "portamentoTime", 0.09f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 3400.0f }, { "filter1Res", 0.26f }, { "filter1EnvAmt", 0.36f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.4f },
            { "env1A", 0.032f }, { "env1D", 0.350f }, { "env1S", 0.82f }, { "env1R", 0.220f },
            { "mod1Src", 8.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.16f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.24f }, { "delayMix", 0.20f }, { "reverbMix", 0.30f }
        }
    });

    // 141: DX7 Koto Pluck
    presets.push_back({
        "DX7 Koto Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.56f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.52f }, { "osc2Semi", 12.0f }, { "osc2Fine", 7.0f },
            { "osc_fm_mode", 1.0f }, { "osc_fm_amount", 0.44f }, { "xmodEnv2Pitch", 0.24f },
            { "filter1Model", 11.0f }, { "filter1Cutoff", 3200.0f }, { "filter1Res", 0.38f }, { "filter1EnvAmt", 0.54f },
            { "env1A", 0.001f }, { "env1D", 0.560f }, { "env1S", 0.0f }, { "env1R", 0.420f },
            { "env2A", 0.001f }, { "env2D", 0.065f }, { "env2S", 0.0f }, { "env2R", 0.050f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.52f },
            { "mod2Src", 11.0f }, { "mod2Dst", 2.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f },
            { "delayMix", 0.28f }, { "delayTime", 310.0f }, { "reverbMix", 0.34f }
        }
    });

    // 142: DX7 Analog Brass 80s
    presets.push_back({
        "DX7 Analog Brass 80s", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 8.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.74f },
            { "osc2Mix", 0.68f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.0f },
            { "osc3Mix", 0.30f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 2200.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.48f },
            { "env1A", 0.045f }, { "env1D", 0.520f }, { "env1S", 0.76f }, { "env1R", 0.360f },
            { "env2A", 0.055f }, { "env2D", 0.480f }, { "env2S", 0.58f }, { "env2R", 0.320f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.48f },
            { "mod2Src", 8.0f },  { "mod2Dst", 2.0f },  { "mod2Amt", 0.34f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.48f }, { "delayMix", 0.18f }, { "reverbMix", 0.34f }
        }
    });

    // 143: DX7 Synth Bass 2
    presets.push_back({
        "DX7 Synth Bass 2", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.44f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.64f }, { "osc2Semi", -12.0f }, { "osc2Fine", 5.0f },
            { "osc_fm_mode", 1.0f }, { "osc_fm_amount", 0.36f }, { "subMix", 0.50f }, { "subShape", 2.0f },
            { "monoMode", 1.0f },
            { "filter1Model", 6.0f }, { "filter1Cutoff", 640.0f }, { "filter1Res", 0.38f }, { "filter1EnvAmt", 0.66f }, { "filter1Drive", 0.36f },
            { "env1A", 0.001f }, { "env1D", 0.260f }, { "env1S", 0.24f }, { "env1R", 0.090f },
            { "env2A", 0.001f }, { "env2D", 0.180f }, { "env2S", 0.06f }, { "env2R", 0.080f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.52f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.12f }, { "reverbMix", 0.08f }
        }
    });

    // 144: DX7 Celeste Music Box
    presets.push_back({
        "DX7 Celeste Music Box", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 8.0f }, { "wavePos", 0.22f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.10f }, { "unisonSpread", 0.72f },
            { "osc2Mix", 0.44f }, { "osc2Semi", 24.0f }, { "osc2Fine", 4.0f },
            { "osc_fm_mode", 0.0f }, { "osc_fm_amount", 0.18f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 5600.0f }, { "filter1Res", 0.14f }, { "filter1EnvAmt", 0.32f },
            { "env1A", 0.002f }, { "env1D", 1.400f }, { "env1S", 0.04f }, { "env1R", 1.250f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.42f },
            { "mod2Src", 11.0f }, { "mod2Dst", 21.0f }, { "mod2Amt", 0.34f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.28f }, { "delayMix", 0.30f }, { "delayTime", 360.0f }, { "reverbMix", 0.48f }, { "reverbDecay", 4.6f }
        }
    });

    // =========================================================================
    // PART B: 15 CLASSIC ROLAND JUPITER-8 ANALOG ICONS
    // =========================================================================

    // 145: JP-8 Rio Arpeggiator
    presets.push_back({
        "JP-8 Rio Arpeggiator", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.32f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.62f },
            { "osc2Mix", 0.68f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
            { "osc3Mix", 0.26f }, { "osc3_mode", 2.0f }, { "osc3Semi", 12.0f },
            { "vintageDrift", 0.42f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1450.0f }, { "filter1Res", 0.34f }, { "filter1EnvAmt", 0.62f },
            { "arpMode", 1.0f }, { "arpRate", 4.0f }, { "arpOctaves", 2.0f }, { "arpNoteLength", 0.46f },
            { "env1A", 0.001f }, { "env1D", 0.210f }, { "env1S", 0.12f }, { "env1R", 0.120f },
            { "env2A", 0.001f }, { "env2D", 0.180f }, { "env2S", 0.06f }, { "env2R", 0.100f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.52f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.40f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.34f }, { "delayMix", 0.30f }, { "delayTime", 290.0f }, { "reverbMix", 0.24f }
        }
    });

    // 146: JP-8 Silk Brass Pad
    presets.push_back({
        "JP-8 Silk Brass Pad", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 7.0f }, { "wavePos", 0.28f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.20f }, { "unisonSpread", 0.76f },
            { "osc2Mix", 0.80f }, { "osc2Semi", 0.0f }, { "osc2Fine", 11.0f },
            { "vintageDrift", 0.50f }, { "voiceSpread", 0.72f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1550.0f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.52f }, { "filter1Drive", 0.22f },
            { "env1A", 0.065f }, { "env1D", 0.680f }, { "env1S", 0.78f }, { "env1R", 0.440f },
            { "env2A", 0.085f }, { "env2D", 0.620f }, { "env2S", 0.60f }, { "env2R", 0.380f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.48f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.36f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.44f }, { "delayMix", 0.16f }, { "reverbMix", 0.34f }, { "reverbDecay", 3.2f }
        }
    });

    // 147: JP-8 Hollow PWM Strings
    presets.push_back({
        "JP-8 Hollow PWM Strings", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.44f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.86f },
            { "osc2Mix", 0.76f }, { "osc2Semi", 0.0f }, { "osc2Fine", -9.0f },
            { "vintageDrift", 0.46f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 2400.0f }, { "filter1Res", 0.18f }, { "filter1EnvAmt", 0.28f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.48f },
            { "env1A", 0.360f }, { "env1D", 1.100f }, { "env1S", 0.84f }, { "env1R", 1.250f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.56f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.52f }, { "reverbMix", 0.42f }, { "reverbDecay", 4.0f }
        }
    });

    // 148: JP-8 Sync Lead Screamer
    presets.push_back({
        "JP-8 Sync Lead Screamer", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.48f },
            { "oscSync", 1.0f }, { "osc2Mix", 0.62f }, { "osc2Semi", 12.0f }, { "osc2Fine", 5.0f },
            { "xmodEnv2Pitch", 0.52f }, { "monoMode", 1.0f }, { "portamentoTime", 0.12f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 4200.0f }, { "filter1Res", 0.34f }, { "filter1EnvAmt", 0.48f }, { "filter1Drive", 0.36f },
            { "env1A", 0.003f }, { "env1D", 0.320f }, { "env1S", 0.80f }, { "env1R", 0.220f },
            { "env2A", 0.003f }, { "env2D", 0.280f }, { "env2S", 0.14f }, { "env2R", 0.180f },
            { "mod1Src", 8.0f },  { "mod1Dst", 3.0f },  { "mod1Amt", 0.54f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 94.0f },
            { "delayMix", 0.28f }, { "delayTime", 320.0f }, { "reverbMix", 0.24f }
        }
    });

    // 149: JP-8 Cross-Mod Bell Pad
    presets.push_back({
        "JP-8 Cross-Mod Bell Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 2.0f }, { "wavePos", 0.42f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.20f }, { "unisonSpread", 0.84f },
            { "osc2Mix", 0.64f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.0f },
            { "xmodOsc3Pitch", 0.24f }, { "vintageDrift", 0.44f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 2600.0f }, { "filter1Res", 0.26f }, { "filter1EnvAmt", 0.36f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.24f },
            { "env1A", 0.440f }, { "env1D", 1.400f }, { "env1S", 0.78f }, { "env1R", 1.800f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.44f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.46f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.44f }, { "delayMix", 0.30f }, { "reverbMix", 0.46f }, { "reverbDecay", 5.0f }
        }
    });

    // 150: JP-8 Fat Unison Bass
    presets.push_back({
        "JP-8 Fat Unison Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 14.0f }, { "wavePos", 0.24f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.42f },
            { "osc2Mix", 0.72f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f },
            { "subMix", 0.62f }, { "subShape", 2.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.52f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 420.0f }, { "filter1Res", 0.46f }, { "filter1EnvAmt", 0.68f }, { "filter1Drive", 0.36f },
            { "env1A", 0.002f }, { "env1D", 0.300f }, { "env1S", 0.34f }, { "env1R", 0.100f },
            { "env2A", 0.002f }, { "env2D", 0.220f }, { "env2S", 0.10f }, { "env2R", 0.090f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.50f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.06f }, { "reverbMix", 0.06f }
        }
    });

    // 151: JP-8 Warm Analog Poly
    presets.push_back({
        "JP-8 Warm Analog Poly", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 2.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.68f },
            { "osc2Mix", 0.62f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.0f },
            { "vintageDrift", 0.54f }, { "voiceSpread", 0.66f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 1900.0f }, { "filter1Res", 0.20f }, { "filter1EnvAmt", 0.42f },
            { "env1A", 0.006f }, { "env1D", 0.780f }, { "env1S", 0.44f }, { "env1R", 0.520f },
            { "env2A", 0.008f }, { "env2D", 0.620f }, { "env2S", 0.32f }, { "env2R", 0.460f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.44f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.38f }, { "delayMix", 0.22f }, { "reverbMix", 0.32f }
        }
    });

    // 152: JP-8 Detuned Octaves
    presets.push_back({
        "JP-8 Detuned Octaves", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.30f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.78f },
            { "osc2Mix", 0.74f }, { "osc2Semi", 12.0f }, { "osc2Fine", 9.0f },
            { "vintageDrift", 0.44f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 3800.0f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.40f },
            { "env1A", 0.005f }, { "env1D", 0.360f }, { "env1S", 0.74f }, { "env1R", 0.240f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.46f },
            { "mod2Src", 8.0f },  { "mod2Dst", 1.0f },  { "mod2Amt", 0.14f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.36f }, { "delayMix", 0.26f }, { "reverbMix", 0.28f }
        }
    });

    // 153: JP-8 Triangle Sub Flute
    presets.push_back({
        "JP-8 Triangle Sub Flute", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 2.0f }, { "wavePos", 0.20f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.38f }, { "osc2Semi", 12.0f }, { "osc2Fine", 3.0f },
            { "noiseLevel", 0.14f }, { "noiseColor", 0.46f }, { "monoMode", 1.0f }, { "portamentoTime", 0.11f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 1850.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.26f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.9f },
            { "env1A", 0.055f }, { "env1D", 0.420f }, { "env1S", 0.84f }, { "env1R", 0.340f },
            { "mod1Src", 4.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.07f },
            { "mod2Src", 8.0f },  { "mod2Dst", 1.0f },  { "mod2Amt", 0.15f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.28f }, { "delayMix", 0.28f }, { "reverbMix", 0.38f }, { "reverbDecay", 3.6f }
        }
    });

    // 154: JP-8 Sweep Reso Pad
    presets.push_back({
        "JP-8 Sweep Reso Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.84f },
            { "osc2Mix", 0.74f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1100.0f }, { "filter1Res", 0.56f }, { "filter1EnvAmt", 0.34f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.16f },
            { "env1A", 0.520f }, { "env1D", 1.500f }, { "env1S", 0.82f }, { "env1R", 1.900f },
            { "mod1Src", 4.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.54f },
            { "mod2Src", 11.0f }, { "mod2Dst", 10.0f }, { "mod2Amt", 0.32f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.48f }, { "delayMix", 0.24f }, { "reverbMix", 0.44f }, { "reverbDecay", 4.6f }
        }
    });

    // 155: JP-8 Arpeggio Pluck 1982
    presets.push_back({
        "JP-8 Arpeggio Pluck 1982", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 5.0f }, { "wavePos", 0.30f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.68f },
            { "osc2Mix", 0.64f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.0f },
            { "vintageDrift", 0.42f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1250.0f }, { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.60f },
            { "env1A", 0.002f }, { "env1D", 0.340f }, { "env1S", 0.06f }, { "env1R", 0.320f },
            { "env2A", 0.002f }, { "env2D", 0.260f }, { "env2S", 0.02f }, { "env2R", 0.240f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.36f }, { "delayMix", 0.34f }, { "delayTime", 335.0f }, { "reverbMix", 0.34f }
        }
    });

    // 156: JP-8 Dark Choir Ensemble
    presets.push_back({
        "JP-8 Dark Choir Ensemble", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 2.0f }, { "wavePos", 0.34f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.20f }, { "unisonSpread", 0.82f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 0.0f }, { "osc2Fine", -7.0f },
            { "vintageDrift", 0.52f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 1350.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.26f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.32f },
            { "env1A", 0.480f }, { "env1D", 1.300f }, { "env1S", 0.84f }, { "env1R", 1.600f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.38f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.54f }, { "reverbMix", 0.46f }, { "reverbDecay", 4.8f }
        }
    });

    // 157: JP-8 Fifths Power Lead
    presets.push_back({
        "JP-8 Fifths Power Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 5.0f }, { "wavePos", 0.26f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.64f },
            { "osc2Mix", 0.74f }, { "osc2Semi", 7.0f }, { "osc2Fine", 6.0f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 3400.0f }, { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.44f }, { "filter1Drive", 0.28f },
            { "env1A", 0.004f }, { "env1D", 0.320f }, { "env1S", 0.78f }, { "env1R", 0.220f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.46f },
            { "mod2Src", 8.0f },  { "mod2Dst", 1.0f },  { "mod2Amt", 0.14f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.28f }, { "delayMix", 0.26f }, { "reverbMix", 0.24f }
        }
    });

    // 158: JP-8 Sub Square Punch
    presets.push_back({
        "JP-8 Sub Square Punch", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 2.0f }, { "wavePos", 0.20f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.66f }, { "osc2Semi", -12.0f }, { "osc2Fine", 4.0f },
            { "subMix", 0.58f }, { "subShape", 2.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.56f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 480.0f }, { "filter1Res", 0.44f }, { "filter1EnvAmt", 0.66f }, { "filter1Drive", 0.32f },
            { "env1A", 0.001f }, { "env1D", 0.250f }, { "env1S", 0.26f }, { "env1R", 0.090f },
            { "env2A", 0.001f }, { "env2D", 0.190f }, { "env2S", 0.08f }, { "env2R", 0.080f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.0f }, { "reverbMix", 0.06f }
        }
    });

    // 159: JP-8 Velvet Sunset Keys
    presets.push_back({
        "JP-8 Velvet Sunset Keys", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 1.0f }, { "wavePos", 0.34f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.15f }, { "unisonSpread", 0.72f },
            { "osc2Mix", 0.54f }, { "osc2Semi", 0.0f }, { "osc2Fine", -6.0f },
            { "vintageDrift", 0.56f }, { "voiceSpread", 0.68f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 1650.0f }, { "filter1Res", 0.18f }, { "filter1EnvAmt", 0.38f },
            { "env1A", 0.010f }, { "env1D", 0.880f }, { "env1S", 0.38f }, { "env1R", 0.680f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.42f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.42f }, { "delayMix", 0.26f }, { "delayTime", 370.0f }, { "reverbMix", 0.38f }, { "reverbDecay", 3.6f }
        }
    });

    // =========================================================================
    // PART C: 15 SEQUENTIAL PROPHET-VS VECTOR SYNTHESIS ICONS
    // =========================================================================

    // 160: P-VS Vector Glass Pad
    presets.push_back({
        "P-VS Vector Glass Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 11.0f }, { "wavePos", 0.32f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.20f }, { "unisonSpread", 0.86f },
            { "osc2Mix", 0.64f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.0f },
            { "osc3Mix", 0.38f }, { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 2400.0f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.32f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.18f }, { "lfo2Wave", 1.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.13f },
            { "env1A", 0.560f }, { "env1D", 1.500f }, { "env1S", 0.80f }, { "env1R", 2.100f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.62f },
            { "mod2Src", 5.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.28f },
            { "mod3Src", 11.0f }, { "mod3Dst", 2.0f },  { "mod3Amt", 0.45f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.46f }, { "delayMix", 0.30f }, { "reverbMix", 0.48f }, { "reverbDecay", 5.4f }
        }
    });

    // 161: P-VS Digital Choir Vox
    presets.push_back({
        "P-VS Digital Choir Vox", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.44f },
            { "wt_formant_shift", 0.14f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.84f },
            { "osc2Mix", 0.62f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
            { "filter1Model", 4.0f }, { "filter1Cutoff", 2100.0f }, { "filter1Res", 0.26f }, { "filter1EnvAmt", 0.30f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.22f },
            { "env1A", 0.440f }, { "env1D", 1.200f }, { "env1S", 0.84f }, { "env1R", 1.700f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.56f },
            { "mod2Src", 8.0f },  { "mod2Dst", 2.0f },  { "mod2Amt", 0.44f },
            { "mod3Src", 11.0f }, { "mod3Dst", 9.0f },  { "mod3Amt", 0.46f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.48f }, { "reverbType", 3.0f }, { "reverbMix", 0.50f }, { "reverbDecay", 5.2f }
        }
    });

    // 162: P-VS Crystal Bell Pluck
    presets.push_back({
        "P-VS Crystal Bell Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 10.0f }, { "wavePos", 0.24f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.78f },
            { "osc2Mix", 0.56f }, { "osc2Semi", 12.0f }, { "osc2Fine", 5.0f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 3800.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.48f },
            { "env1A", 0.001f }, { "env1D", 1.150f }, { "env1S", 0.06f }, { "env1R", 1.200f },
            { "env2A", 0.001f }, { "env2D", 0.280f }, { "env2S", 0.0f },  { "env2R", 0.250f },
            { "mod1Src", 2.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.58f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.46f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.34f }, { "delayMix", 0.34f }, { "delayTime", 340.0f }, { "reverbMix", 0.44f }, { "reverbDecay", 4.4f }
        }
    });

    // 163: P-VS Vector Organ Morph
    presets.push_back({
        "P-VS Vector Organ Morph", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 10.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.12f }, { "unisonSpread", 0.70f },
            { "osc2Mix", 0.58f }, { "osc2Semi", 12.0f }, { "osc2Fine", 4.0f },
            { "filter1Model", 4.0f }, { "filter1Cutoff", 3400.0f }, { "filter1Res", 0.18f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.34f },
            { "env1A", 0.008f }, { "env1D", 0.400f }, { "env1S", 0.88f }, { "env1R", 0.260f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.46f },
            { "mod2Src", 8.0f },  { "mod2Dst", 2.0f },  { "mod2Amt", 0.50f },
            { "mod3Src", 11.0f }, { "mod3Dst", 9.0f },  { "mod3Amt", 0.44f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.44f }, { "reverbMix", 0.32f }
        }
    });

    // 164: P-VS Curtis Warm Strings
    presets.push_back({
        "P-VS Curtis Warm Strings", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 11.0f }, { "wavePos", 0.40f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.20f }, { "unisonSpread", 0.82f },
            { "osc2Mix", 0.72f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.0f },
            { "vintageDrift", 0.46f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 2200.0f }, { "filter1Res", 0.20f }, { "filter1EnvAmt", 0.30f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.26f },
            { "env1A", 0.320f }, { "env1D", 0.980f }, { "env1S", 0.84f }, { "env1R", 1.150f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.42f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.46f }, { "reverbMix", 0.40f }, { "reverbDecay", 3.8f }
        }
    });

    // 165: P-VS Orbiting Wave Seq
    presets.push_back({
        "P-VS Orbiting Wave Seq", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.38f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.72f },
            { "osc2Mix", 0.60f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f },
            { "filter1Model", 4.0f }, { "filter1Cutoff", 1600.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.56f },
            { "arpMode", 3.0f }, { "arpRate", 4.0f }, { "arpOctaves", 2.0f }, { "arpNoteLength", 0.48f },
            { "lfo1Wave", 3.0f }, { "lfo1Sync", 1.0f }, { "lfo1Div", 2.0f },
            { "env1A", 0.001f }, { "env1D", 0.220f }, { "env1S", 0.14f }, { "env1R", 0.140f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.68f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.50f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.32f }, { "delayMix", 0.36f }, { "delayTime", 330.0f }, { "reverbMix", 0.30f }
        }
    });

    // 166: P-VS Iceberg Shimmer
    presets.push_back({
        "P-VS Iceberg Shimmer", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.52f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.92f },
            { "osc2Mix", 0.62f }, { "osc2Semi", 12.0f }, { "osc2Fine", 8.0f },
            { "osc3Mix", 0.38f }, { "osc3_mode", 1.0f }, { "osc3Semi", 19.0f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 3400.0f }, { "filter1Res", 0.22f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.15f },
            { "env1A", 0.780f }, { "env1D", 1.900f }, { "env1S", 0.80f }, { "env1R", 3.200f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.58f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.46f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.48f }, { "delayMix", 0.38f }, { "delayTime", 460.0f }, { "reverbType", 3.0f }, { "reverbMix", 0.60f }, { "reverbDecay", 8.5f }
        }
    });

    // 167: P-VS Metallic Harpsi
    presets.push_back({
        "P-VS Metallic Harpsi", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.46f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.54f }, { "osc2Semi", 12.0f }, { "osc2Fine", 4.0f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 3600.0f }, { "filter1Res", 0.26f }, { "filter1EnvAmt", 0.46f },
            { "env1A", 0.001f }, { "env1D", 0.740f }, { "env1S", 0.06f }, { "env1R", 0.260f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.46f },
            { "mod2Src", 11.0f }, { "mod2Dst", 2.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.24f }, { "reverbMix", 0.30f }
        }
    });

    // 168: P-VS Poly-Mod Vector Lead
    presets.push_back({
        "P-VS Poly-Mod Vector Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 11.0f }, { "wavePos", 0.44f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.64f },
            { "osc2Mix", 0.64f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f },
            { "xmodOsc3Pitch", 0.22f }, { "monoMode", 1.0f }, { "portamentoTime", 0.10f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 2800.0f }, { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.46f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.0f },
            { "env1A", 0.004f }, { "env1D", 0.340f }, { "env1S", 0.78f }, { "env1R", 0.240f },
            { "mod1Src", 8.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.52f },
            { "mod2Src", 9.0f },  { "mod2Dst", 1.0f },  { "mod2Amt", 0.14f },
            { "mod3Src", 11.0f }, { "mod3Dst", 9.0f },  { "mod3Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.28f }, { "delayMix", 0.26f }, { "reverbMix", 0.26f }
        }
    });

    // 169: P-VS Dark Wave Bass
    presets.push_back({
        "P-VS Dark Wave Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.38f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.68f }, { "osc2Semi", -12.0f }, { "osc2Fine", 5.0f },
            { "subMix", 0.56f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 460.0f }, { "filter1Res", 0.42f }, { "filter1EnvAmt", 0.66f }, { "filter1Drive", 0.36f },
            { "env1A", 0.001f }, { "env1D", 0.260f }, { "env1S", 0.26f }, { "env1R", 0.095f },
            { "env2A", 0.001f }, { "env2D", 0.190f }, { "env2S", 0.08f }, { "env2R", 0.085f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.50f },
            { "mod2Src", 11.0f }, { "mod2Dst", 2.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.10f }, { "reverbMix", 0.08f }
        }
    });

    // 170: P-VS Evolving Horizon
    presets.push_back({
        "P-VS Evolving Horizon", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 11.0f }, { "wavePos", 0.28f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
            { "filter1Model", 4.0f }, { "filter1Cutoff", 1900.0f }, { "filter1Res", 0.22f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.09f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.14f },
            { "env1A", 0.920f }, { "env1D", 2.200f }, { "env1S", 0.82f }, { "env1R", 2.800f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.66f },
            { "mod2Src", 5.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.34f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.46f }, { "delayMix", 0.32f }, { "reverbType", 3.0f }, { "reverbMix", 0.56f }, { "reverbDecay", 7.4f }
        }
    });

    // 171: P-VS Vector Brass Stab
    presets.push_back({
        "P-VS Vector Brass Stab", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 3.0f }, { "wavePos", 0.32f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.20f }, { "unisonSpread", 0.68f },
            { "osc2Mix", 0.78f }, { "osc2Semi", 0.0f }, { "osc2Fine", 11.0f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 2100.0f }, { "filter1Res", 0.26f }, { "filter1EnvAmt", 0.54f },
            { "env1A", 0.018f }, { "env1D", 0.440f }, { "env1S", 0.70f }, { "env1R", 0.260f },
            { "env2A", 0.012f }, { "env2D", 0.240f }, { "env2S", 0.20f }, { "env2R", 0.200f },
            { "mod1Src", 2.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.36f }, { "reverbMix", 0.28f }
        }
    });

    // 172: P-VS Ethereal Bells
    presets.push_back({
        "P-VS Ethereal Bells", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.42f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.84f },
            { "osc2Mix", 0.52f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.0f },
            { "filter1Model", 4.0f }, { "filter1Cutoff", 4200.0f }, { "filter1Res", 0.20f }, { "filter1EnvAmt", 0.38f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.28f },
            { "env1A", 0.002f }, { "env1D", 1.450f }, { "env1S", 0.05f }, { "env1R", 1.650f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.46f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.36f }, { "delayMix", 0.38f }, { "delayTime", 380.0f }, { "reverbMix", 0.48f }, { "reverbDecay", 5.2f }
        }
    });

    // 173: P-VS Lo-Fi 12-Bit Keys
    presets.push_back({
        "P-VS Lo-Fi 12-Bit Keys", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.68f },
            { "osc2Mix", 0.50f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.0f },
            { "sat_lofi_mode", 1.0f }, { "sat_lofi_amount", 0.24f }, { "vintageDrift", 0.56f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 2100.0f }, { "filter1Res", 0.20f }, { "filter1EnvAmt", 0.36f },
            { "env1A", 0.004f }, { "env1D", 0.960f }, { "env1S", 0.24f }, { "env1R", 0.720f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.44f },
            { "mod2Src", 11.0f }, { "mod2Dst", 2.0f },  { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.38f }, { "delayMix", 0.24f }, { "reverbMix", 0.34f }
        }
    });

    // 174: P-VS Vector Pulsar
    presets.push_back({
        "P-VS Vector Pulsar", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.34f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.74f },
            { "osc2Mix", 0.62f }, { "osc2Semi", 7.0f }, { "osc2Fine", 5.0f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 1450.0f }, { "filter1Res", 0.38f }, { "filter1EnvAmt", 0.58f },
            { "arpMode", 5.0f }, { "arpRate", 4.0f }, { "arpOctaves", 2.0f }, { "arpNoteLength", 0.44f },
            { "lfo1Wave", 0.0f }, { "lfo1Sync", 1.0f }, { "lfo1Div", 1.0f },
            { "env1A", 0.001f }, { "env1D", 0.200f }, { "env1S", 0.10f }, { "env1R", 0.120f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.62f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.52f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.30f }, { "delayMix", 0.34f }, { "delayTime", 340.0f }, { "reverbMix", 0.28f }
        }
    });

    // =========================================================================
    // PART D: 15 CINEMATIC SFX, RISERS, BRAAMS & TRAILER IMPACTS
    // =========================================================================

    // 175: Cine Trailer Tension Riser
    presets.push_back({
        "Cine Trailer Tension Riser", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.20f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.92f },
            { "osc2Mix", 0.78f }, { "osc2Semi", 0.0f }, { "osc2Fine", 12.0f },
            { "noiseLevel", 0.42f }, { "noiseColor", 0.78f },
            { "filter1Model", 6.0f }, { "filter1Cutoff", 380.0f }, { "filter1Res", 0.52f }, { "filter1EnvAmt", 0.78f }, { "filter1Drive", 0.48f },
            { "env1A", 1.800f }, { "env1D", 3.500f }, { "env1S", 0.90f }, { "env1R", 2.400f },
            { "env2A", 3.200f }, { "env2D", 2.500f }, { "env2S", 0.95f }, { "env2R", 1.800f },
            { "mod1Src", 2.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.88f },
            { "mod2Src", 2.0f },  { "mod2Dst", 3.0f },  { "mod2Amt", 0.92f },
            { "mod3Src", 2.0f },  { "mod3Dst", 5.0f },  { "mod3Amt", 0.65f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f },
            { "phaserMix", 0.36f }, { "delayMix", 0.34f }, { "reverbType", 3.0f }, { "reverbMix", 0.58f }, { "reverbDecay", 8.0f }
        }
    });

    // 176: Cine Sub Drop Impact
    presets.push_back({
        "Cine Sub Drop Impact", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.18f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.52f }, { "osc2Semi", -12.0f },
            { "subMix", 0.85f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.85f }, { "osc_phase_init", 1.0f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 420.0f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.48f }, { "filter1Drive", 0.58f },
            { "characterMode", 2.0f }, { "analogBoost", 0.72f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.44f }, { "eqLowGain", 5.0f },
            { "env1A", 0.001f }, { "env1D", 2.800f }, { "env1S", 0.0f }, { "env1R", 1.600f },
            { "env2A", 0.001f }, { "env2D", 1.450f }, { "env2S", 0.0f }, { "env2R", 0.800f },
            { "xmodEnv2Pitch", 0.88f },
            { "mod1Src", 2.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.90f },
            { "mod2Src", 11.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.50f },
            { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.42f }, { "reverbDecay", 5.8f }
        }
    });

    // 177: Cine Dystopian Braam
    presets.push_back({
        "Cine Dystopian Braam", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.34f }, { "unisonSpread", 0.86f },
            { "osc2Mix", 0.84f }, { "osc2Semi", -12.0f }, { "osc2Fine", 14.0f },
            { "osc3Mix", 0.42f }, { "osc3_mode", 2.0f }, { "osc3Semi", 0.0f }, { "osc3Fine", -11.0f },
            { "subMix", 0.68f }, { "subShape", 2.0f },
            { "filter1Model", 15.0f }, { "filter1Cutoff", 980.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.62f }, { "filter1Drive", 0.68f },
            { "distortionType", 4.0f }, { "distortionIntensity", 0.52f }, { "eqLowGain", 4.0f },
            { "env1A", 0.085f }, { "env1D", 1.800f }, { "env1S", 0.68f }, { "env1R", 1.600f },
            { "env2A", 0.110f }, { "env2D", 1.400f }, { "env2S", 0.45f }, { "env2R", 1.200f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.58f },
            { "mod2Src", 12.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.34f }, { "reverbType", 3.0f }, { "reverbMix", 0.54f }, { "reverbDecay", 7.6f }
        }
    });

    // 178: Cine Sonar Ping Abyss
    presets.push_back({
        "Cine Sonar Ping Abyss", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.10f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.32f }, { "osc2Semi", 12.0f },
            { "filter1Model", 11.0f }, { "filter1Cutoff", 1320.0f }, { "filter1Res", 0.86f }, { "filter1EnvAmt", 0.18f },
            { "env1A", 0.003f }, { "env1D", 0.480f }, { "env1S", 0.0f }, { "env1R", 0.950f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.44f },
            { "mod2Src", 12.0f }, { "mod2Dst", 19.0f }, { "mod2Amt", 0.40f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "delayMix", 0.54f }, { "delayTime", 560.0f }, { "delayFeedback", 0.64f },
            { "reverbType", 3.0f }, { "reverbMix", 0.66f }, { "reverbDecay", 10.5f }, { "reverbSize", 2.0f }
        }
    });

    // 179: Cine Cyber Scanner Sweep
    presets.push_back({
        "Cine Cyber Scanner Sweep", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 3.0f }, { "wavePos", 0.58f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.84f },
            { "osc2Mix", 0.64f }, { "osc2Semi", 7.0f }, { "ringModMix", 0.44f }, { "noiseLevel", 0.32f }, { "noiseColor", 0.82f },
            { "filter1Model", 8.0f }, { "filterRouting", 0.0f },
            { "filter1Cutoff", 1400.0f }, { "filter1Res", 0.84f },
            { "filter2Mode", 10.0f }, { "filter2Cutoff", 1800.0f }, { "filter2Res", 0.72f },
            { "lfo1Wave", 3.0f }, { "lfo1Sync", 1.0f }, { "lfo1Div", 3.0f },
            { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.24f },
            { "env1A", 0.120f }, { "env1D", 1.200f }, { "env1S", 0.85f }, { "env1R", 1.400f },
            { "mod1Src", 4.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.76f },
            { "mod2Src", 5.0f },  { "mod2Dst", 13.0f }, { "mod2Amt", 0.64f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "delayMix", 0.44f }, { "delayTime", 280.0f }, { "delayFeedback", 0.56f }, { "reverbMix", 0.48f }, { "reverbDecay", 5.6f }
        }
    });

    // 180: Cine Granular Glass Swarm
    presets.push_back({
        "Cine Granular Glass Swarm", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 1.0f }, { "wavePos", 0.54f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.36f }, { "unisonSpread", 0.96f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 12.0f }, { "osc2Fine", 14.0f },
            { "osc3Mix", 0.48f }, { "osc3_mode", 1.0f }, { "osc3Semi", 19.0f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 4400.0f }, { "filter1Res", 0.28f },
            { "lfo1Wave", 6.0f }, { "lfo1Rate", 0.38f },
            { "env1A", 1.100f }, { "env1D", 2.400f }, { "env1S", 0.80f }, { "env1R", 3.800f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.64f },
            { "mod2Src", 11.0f }, { "mod2Dst", 5.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.52f }, { "delayMix", 0.44f }, { "delayTime", 470.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.68f }, { "reverbDecay", 11.0f }, { "reverbSize", 2.1f }
        }
    });

    // 181: Cine Dark Pulse Underscore
    presets.push_back({
        "Cine Dark Pulse Underscore", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.26f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.56f },
            { "osc2Mix", 0.56f }, { "osc2Semi", -12.0f }, { "osc2Fine", 6.0f },
            { "subMix", 0.58f }, { "subShape", 1.0f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 520.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.54f }, { "filter1Drive", 0.38f },
            { "arpMode", 1.0f }, { "arpRate", 4.0f }, { "arpOctaves", 1.0f }, { "arpNoteLength", 0.42f },
            { "env1A", 0.001f }, { "env1D", 0.190f }, { "env1S", 0.12f }, { "env1R", 0.110f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.58f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "delayMix", 0.32f }, { "delayTime", 340.0f }, { "reverbMix", 0.32f }, { "reverbDecay", 3.6f }
        }
    });

    // 182: Cine Quantum Reverse Swell
    presets.push_back({
        "Cine Quantum Reverse Swell", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 1.0f }, { "wavePos", 0.46f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.28f }, { "unisonSpread", 0.90f },
            { "osc2Mix", 0.72f }, { "osc2Semi", 12.0f }, { "osc2Fine", 9.0f },
            { "noiseLevel", 0.36f }, { "noiseColor", 0.76f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 460.0f }, { "filter1Res", 0.34f }, { "filter1EnvAmt", 0.76f },
            { "env1A", 1.600f }, { "env1D", 0.120f }, { "env1S", 0.92f }, { "env1R", 0.180f },
            { "env2A", 1.750f }, { "env2D", 0.100f }, { "env2S", 0.95f }, { "env2R", 0.160f },
            { "mod1Src", 2.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.80f },
            { "mod2Src", 2.0f },  { "mod2Dst", 2.0f },  { "mod2Amt", 0.54f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.44f }, { "delayMix", 0.30f }, { "reverbType", 3.0f }, { "reverbMix", 0.56f }, { "reverbDecay", 6.8f }
        }
    });

    // 183: Cine Alien Hive Drone
    presets.push_back({
        "Cine Alien Hive Drone", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.58f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.30f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.74f }, { "osc2Semi", -12.0f }, { "osc2Fine", 17.0f },
            { "ringModMix", 0.56f }, { "xmodOsc3Filt", 0.34f },
            { "filter1Model", 15.0f }, { "filterRouting", 1.0f },
            { "filter1Cutoff", 880.0f }, { "filter1Res", 0.58f }, { "filter1Drive", 0.56f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 1150.0f }, { "filter2Res", 0.68f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.21f }, { "lfo2Wave", 6.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.31f },
            { "env1A", 0.850f }, { "env1D", 1.800f }, { "env1S", 0.88f }, { "env1R", 2.400f },
            { "mod1Src", 4.0f },  { "mod1Dst", 13.0f }, { "mod1Amt", 0.62f },
            { "mod2Src", 5.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.38f }, { "reverbType", 3.0f }, { "reverbMix", 0.58f }, { "reverbDecay", 8.2f }
        }
    });

    // 184: Cine Orbital Laser Downer
    presets.push_back({
        "Cine Orbital Laser Downer", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.48f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.80f },
            { "osc2Mix", 0.68f }, { "osc2Semi", 12.0f },
            { "filter1Model", 15.0f }, { "filter1Cutoff", 4800.0f }, { "filter1Res", 0.84f }, { "filter1EnvAmt", 0.72f }, { "filter1Drive", 0.54f },
            { "env1A", 0.005f }, { "env1D", 2.200f }, { "env1S", 0.0f }, { "env1R", 1.400f },
            { "env2A", 0.005f }, { "env2D", 1.900f }, { "env2S", 0.0f }, { "env2R", 1.200f },
            { "xmodEnv2Pitch", 0.90f },
            { "mod1Src", 2.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.92f },
            { "mod2Src", 2.0f },  { "mod2Dst", 3.0f },  { "mod2Amt", 0.88f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "delayMix", 0.42f }, { "delayTime", 360.0f }, { "delayFeedback", 0.54f }, { "reverbMix", 0.52f }, { "reverbDecay", 6.4f }
        }
    });

    // 185: Cine Cosmic Wind Tunnel
    presets.push_back({
        "Cine Cosmic Wind Tunnel", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.26f }, { "unisonSpread", 0.92f },
            { "osc2Mix", 0.36f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.0f },
            { "noiseLevel", 0.82f }, { "noiseColor", 0.56f },
            { "filter1Model", 2.0f }, { "semMorph", 0.46f }, { "filterRouting", 2.0f },
            { "filter1Cutoff", 960.0f }, { "filter1Res", 0.66f },
            { "filter2Mode", 1.0f }, { "filter2Cutoff", 1550.0f }, { "filter2Res", 0.72f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.14f }, { "lfo2Wave", 6.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.22f },
            { "env1A", 0.950f }, { "env1D", 1.800f }, { "env1S", 0.86f }, { "env1R", 2.600f },
            { "mod1Src", 4.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.58f },
            { "mod2Src", 5.0f },  { "mod2Dst", 13.0f }, { "mod2Amt", 0.62f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 91.0f },
            { "phaserMix", 0.36f }, { "delayMix", 0.36f }, { "reverbType", 3.0f }, { "reverbMix", 0.62f }, { "reverbDecay", 8.8f }
        }
    });

    // 186: Cine Industrial Anvil Hit
    presets.push_back({
        "Cine Industrial Anvil Hit", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 8.0f }, { "wavePos", 0.68f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.26f }, { "unisonSpread", 0.82f },
            { "osc2Mix", 0.82f }, { "osc2Semi", 19.0f }, { "osc2Fine", 22.0f },
            { "osc3Mix", 0.62f }, { "osc3_mode", 5.0f }, { "osc3Semi", 26.0f },
            { "ringModMix", 0.72f }, { "noiseLevel", 0.42f }, { "noiseColor", 0.88f }, { "osc_punch", 0.82f },
            { "filter1Model", 11.0f }, { "filterRouting", 0.0f },
            { "filter1Cutoff", 2200.0f }, { "filter1Res", 0.74f }, { "filter1Drive", 0.66f },
            { "filter2Mode", 10.0f }, { "filter2Cutoff", 1450.0f }, { "filter2Res", 0.68f },
            { "distortionType", 4.0f }, { "distortionIntensity", 0.52f },
            { "env1A", 0.0005f }, { "env1D", 1.350f }, { "env1S", 0.0f }, { "env1R", 1.100f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.50f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.58f }, { "reverbDecay", 7.8f }
        }
    });

    // 187: Cine Blade Noir Rain Pad
    presets.push_back({
        "Cine Blade Noir Rain Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 2.0f }, { "wavePos", 0.30f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.26f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.78f }, { "osc2Semi", 0.0f }, { "osc2Fine", -11.0f },
            { "vintageDrift", 0.64f }, { "voiceSpread", 0.82f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1250.0f }, { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.42f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.6f },
            { "env1A", 0.560f }, { "env1D", 1.800f }, { "env1S", 0.78f }, { "env1R", 2.600f },
            { "mod1Src", 8.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.50f },
            { "mod2Src", 9.0f },  { "mod2Dst", 1.0f },  { "mod2Amt", 0.14f },
            { "mod3Src", 11.0f }, { "mod3Dst", 9.0f },  { "mod3Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 91.0f }, { "softKnob3Func", 68.0f },
            { "chorusMix", 0.44f }, { "delayMix", 0.24f }, { "reverbType", 3.0f }, { "reverbMix", 0.64f }, { "reverbDecay", 9.6f }, { "reverbSize", 2.0f }
        }
    });

    // 188: Cine Reactor Core Rumble
    presets.push_back({
        "Cine Reactor Core Rumble", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.34f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.76f },
            { "osc2Mix", 0.72f }, { "osc2Semi", -12.0f }, { "osc2Fine", 8.0f },
            { "subMix", 0.84f }, { "subShape", 0.0f }, { "noiseLevel", 0.28f }, { "noiseColor", 0.24f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 240.0f }, { "filter1Res", 0.32f }, { "filter1Drive", 0.64f },
            { "characterMode", 2.0f }, { "analogBoost", 0.70f }, { "distortionType", 3.0f }, { "distortionIntensity", 0.46f }, { "eqLowGain", 5.0f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.28f },
            { "env1A", 0.720f }, { "env1D", 1.600f }, { "env1S", 0.88f }, { "env1R", 2.200f },
            { "mod1Src", 4.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.38f },
            { "mod2Src", 11.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.52f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.48f }, { "reverbDecay", 6.5f }
        }
    });

    // 189: Cine Hyperdrive Warp Riser
    presets.push_back({
        "Cine Hyperdrive Warp Riser", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 15.0f }, { "wavePos", 0.30f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.26f }, { "unisonSpread", 0.94f },
            { "osc2Mix", 0.76f }, { "osc2Semi", 0.0f }, { "osc2Fine", 14.0f },
            { "filter1Model", 6.0f }, { "filter1Cutoff", 520.0f }, { "filter1Res", 0.56f }, { "filter1EnvAmt", 0.74f }, { "filter1Drive", 0.46f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 1.2f },
            { "env1A", 1.400f }, { "env1D", 3.000f }, { "env1S", 0.90f }, { "env1R", 2.000f },
            { "env2A", 2.800f }, { "env2D", 2.400f }, { "env2S", 0.95f }, { "env2R", 1.600f },
            { "mod1Src", 4.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.28f },
            { "mod2Src", 2.0f },  { "mod2Dst", 16.0f }, { "mod2Amt", 0.86f },
            { "mod3Src", 2.0f },  { "mod3Dst", 3.0f },  { "mod3Amt", 0.84f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f },
            { "phaserMix", 0.46f }, { "delayMix", 0.38f }, { "reverbType", 3.0f }, { "reverbMix", 0.56f }, { "reverbDecay", 7.8f }
        }
    });
}

} // namespace Redtails::Synth
