#pragma once
#include <JuceHeader.h>
#include <vector>
#include <map>

namespace Redtails::Synth {

// =============================================================================
// HyperION16 Third Factory Preset Expansion (+60 Presets -> 250 Total w/ Exp 1 & 2)
//   Part A (190-209): 20 Modern Bass (FM, Reese, Acid, Sub & Aggressive Sequences)
//   Part B (210-229): 20 Synthwave (Arps, Detuned Hooks, Punchy Bass & Analog-Hybrid Pads)
//   Part C (230-249): 20 Ambient & Cinematic (Vector/Choir Pads, Risers, Braams & Sci-Fi SFX)
//
// Mod Sources: 0=Off, 1=Env1, 2=Env2, 3=Env3, 4=LFO1, 5=LFO2, 6=LFO3,
//              7=Vel, 8=ModWheel, 9=AT, 10=KeyTrack, 11=Anim1, 12=Anim2
// Mod Dests:   0=Off, 1=Osc1Pitch, 2=Osc1WavePos, 3=Osc2Pitch, 4=Osc3Pitch,
//              5=UnisonDetune, 6=Osc2Mix, 7=Osc3Mix, 8=SubMix, 9=F1Cutoff,
//              10=F1Res, 11=F1Drive, 12=SEMMorph, 13=F2Cutoff, 14=F2Res,
//              15=VoiceSpread, 16=LFO1Rate, 17=LFO2Rate, 18=ChorusMix,
//              19=DelayMix, 20=PhaserMix, 21=ReverbMix, 22=MasterGain
// =============================================================================

inline void appendExpandedFactoryPresets3(std::vector<FactoryPreset>& presets)
{
    presets.reserve(presets.size() + 60);

    // =========================================================================
    // PART A: 20 MODERN BASS (FM, REESE, ACID, SUB & AGGRESSIVE SEQUENCES)
    // =========================================================================

    // 190: Neuro Reese Razor
    presets.push_back({
        "Neuro Reese Razor", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 5.0f }, { "wavePos", 0.42f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.34f }, { "unisonSpread", 0.72f },
            { "osc2Mix", 0.78f }, { "osc2Semi", 0.0f }, { "osc2Fine", -11.0f },
            { "osc3Mix", 0.46f }, { "osc3_mode", 2.0f }, { "osc3Semi", -12.0f }, { "osc3Fine", 9.0f },
            { "subMix", 0.54f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.06f },
            { "filter1Model", 6.0f }, { "filterRouting", 0.0f },
            { "filter1Cutoff", 680.0f }, { "filter1Res", 0.56f }, { "filter1EnvAmt", 0.64f }, { "filter1Drive", 0.68f },
            { "filter2Mode", 5.0f }, { "filter2Cutoff", 1950.0f }, { "filter2Res", 0.62f },
            { "distortionType", 4.0f }, { "distortionIntensity", 0.54f }, { "eqLowGain", 4.0f },
            { "lfo1Wave", 1.0f }, { "lfo1Sync", 1.0f }, { "lfo1Rate", 4.0f },
            { "env1A", 0.002f }, { "env1D", 0.320f }, { "env1S", 0.78f }, { "env1R", 0.140f },
            { "mod1Src", 4.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.62f },
            { "mod2Src", 11.0f }, { "mod2Dst", 13.0f }, { "mod2Amt", 0.56f },
            { "mod3Src", 12.0f }, { "mod3Dst", 5.0f },  { "mod3Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.16f }, { "reverbMix", 0.08f }
        }
    });

    // 191: Metallic FM Growl Sub
    presets.push_back({
        "Metallic FM Growl Sub", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 8.0f }, { "wavePos", 0.58f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.34f },
            { "osc2Mix", 0.72f }, { "osc2Semi", 12.0f }, { "osc2Fine", 7.0f },
            { "osc3Mix", 0.54f }, { "osc3_mode", 5.0f }, { "osc3Semi", 0.0f },
            { "osc_fm_mode", 1.0f }, { "osc_fm_amount", 0.64f }, { "xmodOsc3Pitch", 0.48f },
            { "subMix", 0.74f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.72f }, { "osc_phase_init", 1.0f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 540.0f }, { "filter1Res", 0.48f }, { "filter1EnvAmt", 0.72f }, { "filter1Drive", 0.54f },
            { "distortionType", 3.0f }, { "distortionIntensity", 0.46f },
            { "env1A", 0.001f }, { "env1D", 0.280f }, { "env1S", 0.44f }, { "env1R", 0.110f },
            { "env2A", 0.001f }, { "env2D", 0.180f }, { "env2S", 0.12f }, { "env2R", 0.090f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.58f },
            { "mod2Src", 7.0f },  { "mod2Dst", 2.0f },  { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 12.0f },
            { "reverbMix", 0.06f }
        }
    });

    // 192: Acid 303 Squelch Bite
    presets.push_back({
        "Acid 303 Squelch Bite", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 5.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.44f }, { "osc2Semi", 0.0f }, { "osc2Fine", -4.0f },
            { "subMix", 0.46f }, { "subShape", 1.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.08f }, { "osc_phase_init", 1.0f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 410.0f }, { "filter1Res", 0.78f }, { "filter1EnvAmt", 0.84f }, { "filter1Drive", 0.62f },
            { "distortionType", 2.0f }, { "distortionIntensity", 0.42f },
            { "env1A", 0.001f }, { "env1D", 0.220f }, { "env1S", 0.18f }, { "env1R", 0.090f },
            { "env2A", 0.001f }, { "env2D", 0.160f }, { "env2S", 0.04f }, { "env2R", 0.080f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.56f },
            { "mod2Src", 11.0f }, { "mod2Dst", 10.0f }, { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "delayMix", 0.18f }, { "delayTime", 265.0f }, { "reverbMix", 0.10f }
        }
    });

    // 193: Sub Sine Anchor
    presets.push_back({
        "Sub Sine Anchor", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.05f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.26f }, { "osc2Semi", 0.0f }, { "osc2Fine", 2.0f },
            { "subMix", 0.88f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.68f }, { "osc_phase_init", 1.0f },
            { "characterMode", 2.0f }, { "analogBoost", 0.66f }, { "eqLowGain", 5.5f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 260.0f }, { "filter1Res", 0.16f }, { "filter1EnvAmt", 0.34f }, { "filter1Drive", 0.36f },
            { "env1A", 0.001f }, { "env1D", 0.380f }, { "env1S", 0.76f }, { "env1R", 0.140f },
            { "env2A", 0.001f }, { "env2D", 0.095f }, { "env2S", 0.0f },  { "env2R", 0.060f },
            { "xmodEnv2Pitch", 0.42f },
            { "mod1Src", 11.0f }, { "mod1Dst", 11.0f }, { "mod1Amt", 0.38f },
            { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 42.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.0f }
        }
    });

    // 194: Wavefold Dubstep Growl
    presets.push_back({
        "Wavefold Dubstep Growl", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 1.0f }, { "wavePos", 0.64f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.44f },
            { "osc2Mix", 0.74f }, { "osc2Semi", -12.0f }, { "osc2Fine", 6.0f },
            { "subMix", 0.68f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.74f },
            { "filter1Model", 9.0f }, { "filter1Cutoff", 520.0f }, { "filter1Res", 0.62f }, { "filter1EnvAmt", 0.76f }, { "filter1Drive", 0.72f },
            { "distortionType", 4.0f }, { "distortionIntensity", 0.58f },
            { "lfo1Wave", 2.0f }, { "lfo1Sync", 1.0f }, { "lfo1Rate", 6.0f },
            { "env1A", 0.001f }, { "env1D", 0.300f }, { "env1S", 0.62f }, { "env1R", 0.110f },
            { "mod1Src", 4.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.66f },
            { "mod2Src", 11.0f }, { "mod2Dst", 2.0f },  { "mod2Amt", 0.54f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 12.0f },
            { "reverbMix", 0.06f }
        }
    });

    // 195: Foghorn Brass Bass
    presets.push_back({
        "Foghorn Brass Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.44f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.56f },
            { "osc2Mix", 0.80f }, { "osc2Semi", -12.0f }, { "osc2Fine", 8.0f },
            { "subMix", 0.66f }, { "subShape", 2.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.70f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 460.0f }, { "filter1Res", 0.52f }, { "filter1EnvAmt", 0.70f }, { "filter1Drive", 0.66f },
            { "distortionType", 3.0f }, { "distortionIntensity", 0.50f }, { "eqLowGain", 4.5f },
            { "env1A", 0.012f }, { "env1D", 0.360f }, { "env1S", 0.66f }, { "env1R", 0.140f },
            { "env2A", 0.008f }, { "env2D", 0.260f }, { "env2S", 0.24f }, { "env2R", 0.120f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.60f },
            { "mod2Src", 12.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 42.0f },
            { "reverbMix", 0.08f }
        }
    });

    // 196: 16th Clocked Bass Arp
    presets.push_back({
        "16th Clocked Bass Arp", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 5.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.40f },
            { "osc2Mix", 0.62f }, { "osc2Semi", -12.0f }, { "osc2Fine", 5.0f },
            { "subMix", 0.60f }, { "subShape", 0.0f }, { "osc_punch", 0.66f },
            { "filter1Model", 6.0f }, { "filter1Cutoff", 560.0f }, { "filter1Res", 0.46f }, { "filter1EnvAmt", 0.68f }, { "filter1Drive", 0.48f },
            { "arpMode", 1.0f }, { "arpRate", 4.0f }, { "arpOctaves", 1.0f }, { "arpNoteLength", 0.44f },
            { "env1A", 0.001f }, { "env1D", 0.180f }, { "env1S", 0.22f }, { "env1R", 0.085f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.56f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "delayMix", 0.16f }, { "delayTime", 270.0f }, { "reverbMix", 0.10f }
        }
    });

    // 197: Halftime Wobble Sub
    presets.push_back({
        "Halftime Wobble Sub", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.52f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.12f }, { "unisonSpread", 0.32f },
            { "osc2Mix", 0.66f }, { "osc2Semi", -12.0f },
            { "subMix", 0.78f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.72f },
            { "filter1Model", 9.0f }, { "filter1Cutoff", 340.0f }, { "filter1Res", 0.54f }, { "filter1EnvAmt", 0.42f }, { "filter1Drive", 0.58f },
            { "lfo1Wave", 0.0f }, { "lfo1Sync", 1.0f }, { "lfo1Rate", 2.0f },
            { "env1A", 0.002f }, { "env1D", 0.420f }, { "env1S", 0.80f }, { "env1R", 0.140f },
            { "mod1Src", 4.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.68f },
            { "mod2Src", 11.0f }, { "mod2Dst", 2.0f },  { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 12.0f },
            { "reverbMix", 0.06f }
        }
    });

    // 198: Bit-Crushed Grime Bass
    presets.push_back({
        "Bit-Crushed Grime Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 14.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 8.0f }, { "wavePos", 0.62f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.46f },
            { "osc2Mix", 0.68f }, { "osc2Semi", -12.0f }, { "osc2Fine", 7.0f },
            { "subMix", 0.64f }, { "subShape", 2.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.70f },
            { "sat_lofi_mode", 1.0f }, { "sat_lofi_amount", 0.44f },
            { "filter1Model", 15.0f }, { "filter1Cutoff", 620.0f }, { "filter1Res", 0.48f }, { "filter1EnvAmt", 0.66f }, { "filter1Drive", 0.62f },
            { "distortionType", 3.0f }, { "distortionIntensity", 0.52f },
            { "env1A", 0.001f }, { "env1D", 0.250f }, { "env1S", 0.48f }, { "env1R", 0.100f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.58f },
            { "mod2Src", 7.0f },  { "mod2Dst", 2.0f },  { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 42.0f },
            { "reverbMix", 0.08f }
        }
    });

    // 199: Cross-Mod Pluck Bass
    presets.push_back({
        "Cross-Mod Pluck Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 3.0f }, { "wavePos", 0.44f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.64f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.0f },
            { "xmodOsc3Pitch", 0.44f }, { "subMix", 0.60f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.68f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 580.0f }, { "filter1Res", 0.42f }, { "filter1EnvAmt", 0.74f }, { "filter1Drive", 0.46f },
            { "env1A", 0.001f }, { "env1D", 0.210f }, { "env1S", 0.14f }, { "env1R", 0.090f },
            { "env2A", 0.001f }, { "env2D", 0.150f }, { "env2S", 0.02f }, { "env2R", 0.075f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.54f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "reverbMix", 0.08f }
        }
    });

    // 200: Liquid DnB Reese
    presets.push_back({
        "Liquid DnB Reese", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 2.0f }, { "wavePos", 0.34f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.64f },
            { "osc2Mix", 0.72f }, { "osc2Semi", 0.0f }, { "osc2Fine", -9.0f },
            { "subMix", 0.66f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.07f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 760.0f }, { "filter1Res", 0.38f }, { "filter1EnvAmt", 0.48f }, { "filter1Drive", 0.42f },
            { "lfo1Wave", 0.0f }, { "lfo1Sync", 1.0f }, { "lfo1Rate", 4.0f },
            { "env1A", 0.003f }, { "env1D", 0.340f }, { "env1S", 0.80f }, { "env1R", 0.150f },
            { "mod1Src", 4.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.52f },
            { "mod2Src", 11.0f }, { "mod2Dst", 5.0f },  { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.24f }, { "reverbMix", 0.14f }
        }
    });

    // 201: Formant Bass Talker
    presets.push_back({
        "Formant Bass Talker", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.48f },
            { "wt_formant_shift", 0.18f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.48f },
            { "osc2Mix", 0.66f }, { "osc2Semi", -12.0f }, { "osc2Fine", 7.0f },
            { "subMix", 0.62f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "filter1Model", 8.0f }, { "filterRouting", 0.0f },
            { "filter1Cutoff", 640.0f }, { "filter1Res", 0.64f }, { "filter1Drive", 0.54f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 1420.0f }, { "filter2Res", 0.68f },
            { "lfo1Wave", 0.0f }, { "lfo1Sync", 1.0f }, { "lfo1Rate", 4.0f },
            { "env1A", 0.002f }, { "env1D", 0.300f }, { "env1S", 0.72f }, { "env1R", 0.120f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.64f },
            { "mod2Src", 11.0f }, { "mod2Dst", 13.0f }, { "mod2Amt", 0.56f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 12.0f },
            { "reverbMix", 0.08f }
        }
    });

    // 202: Trap 808 Punch Slide
    presets.push_back({
        "Trap 808 Punch Slide", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.12f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.32f }, { "osc2Semi", 0.0f },
            { "subMix", 0.86f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.16f }, { "osc_punch", 0.78f }, { "osc_phase_init", 1.0f },
            { "characterMode", 2.0f }, { "analogBoost", 0.68f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.38f }, { "eqLowGain", 5.5f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 340.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.42f }, { "filter1Drive", 0.44f },
            { "env1A", 0.001f }, { "env1D", 0.780f }, { "env1S", 0.68f }, { "env1R", 0.180f },
            { "env2A", 0.001f }, { "env2D", 0.140f }, { "env2S", 0.0f },  { "env2R", 0.070f },
            { "xmodEnv2Pitch", 0.58f },
            { "mod1Src", 11.0f }, { "mod1Dst", 11.0f }, { "mod1Amt", 0.44f },
            { "softKnob1Func", 12.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 40.0f },
            { "reverbMix", 0.0f }
        }
    });

    // 203: Industrial EBM Seq Bass
    presets.push_back({
        "Industrial EBM Seq Bass", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.50f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.48f },
            { "osc2Mix", 0.70f }, { "osc2Semi", -12.0f }, { "osc2Fine", 6.0f },
            { "subMix", 0.62f }, { "subShape", 2.0f }, { "osc_punch", 0.72f },
            { "filter1Model", 15.0f }, { "filter1Cutoff", 680.0f }, { "filter1Res", 0.54f }, { "filter1EnvAmt", 0.72f }, { "filter1Drive", 0.66f },
            { "distortionType", 4.0f }, { "distortionIntensity", 0.54f },
            { "arpMode", 1.0f }, { "arpRate", 4.0f }, { "arpOctaves", 1.0f }, { "arpNoteLength", 0.40f },
            { "env1A", 0.001f }, { "env1D", 0.170f }, { "env1S", 0.18f }, { "env1R", 0.080f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.58f },
            { "mod2Src", 12.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 42.0f },
            { "delayMix", 0.18f }, { "delayTime", 250.0f }, { "reverbMix", 0.12f }
        }
    });

    // 204: Synced Bass Stepper
    presets.push_back({
        "Synced Bass Stepper", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 14.0f }, { "wavePos", 0.38f },
            { "oscSync", 1.0f }, { "osc2Mix", 0.64f }, { "osc2Semi", -12.0f }, { "osc2Fine", 5.0f },
            { "subMix", 0.58f }, { "subShape", 0.0f }, { "osc_punch", 0.66f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 540.0f }, { "filter1Res", 0.48f }, { "filter1EnvAmt", 0.66f }, { "filter1Drive", 0.50f },
            { "arpMode", 2.0f }, { "arpRate", 4.0f }, { "arpOctaves", 1.0f }, { "arpNoteLength", 0.45f },
            { "env1A", 0.001f }, { "env1D", 0.190f }, { "env1S", 0.20f }, { "env1R", 0.085f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.56f },
            { "mod2Src", 7.0f },  { "mod2Dst", 3.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "delayMix", 0.20f }, { "delayTime", 280.0f }, { "reverbMix", 0.10f }
        }
    });

    // 205: Deep Garage Organ Bass
    presets.push_back({
        "Deep Garage Organ Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 7.0f }, { "wavePos", 0.34f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.12f }, { "unisonSpread", 0.38f },
            { "osc2Mix", 0.62f }, { "osc2Semi", 12.0f }, { "osc2Fine", 4.0f },
            { "osc3Mix", 0.42f }, { "osc3_mode", 5.0f }, { "osc3Semi", 19.0f },
            { "subMix", 0.66f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.64f },
            { "filter1Model", 9.0f }, { "filter1Cutoff", 720.0f }, { "filter1Res", 0.34f }, { "filter1EnvAmt", 0.56f }, { "filter1Drive", 0.38f },
            { "env1A", 0.001f }, { "env1D", 0.240f }, { "env1S", 0.36f }, { "env1R", 0.100f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 2.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.18f }, { "reverbMix", 0.12f }
        }
    });

    // 206: HyperSub Growl Pulse
    presets.push_back({
        "HyperSub Growl Pulse", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 15.0f }, { "wavePos", 0.54f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.46f },
            { "osc2Mix", 0.72f }, { "osc2Semi", -12.0f }, { "osc2Fine", 7.0f },
            { "subMix", 0.76f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.74f },
            { "filter1Model", 6.0f }, { "filter1Cutoff", 490.0f }, { "filter1Res", 0.58f }, { "filter1EnvAmt", 0.72f }, { "filter1Drive", 0.64f },
            { "distortionType", 4.0f }, { "distortionIntensity", 0.52f },
            { "env1A", 0.001f }, { "env1D", 0.270f }, { "env1S", 0.56f }, { "env1R", 0.105f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.60f },
            { "mod2Src", 12.0f }, { "mod2Dst", 2.0f },  { "mod2Amt", 0.50f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 42.0f },
            { "reverbMix", 0.06f }
        }
    });

    // 207: Ring-Mod Bass Stomper
    presets.push_back({
        "Ring-Mod Bass Stomper", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 3.0f }, { "wavePos", 0.48f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.42f },
            { "osc2Mix", 0.68f }, { "osc2Semi", -12.0f }, { "osc2Fine", 8.0f },
            { "ringModMix", 0.38f }, { "subMix", 0.66f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.72f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 560.0f }, { "filter1Res", 0.48f }, { "filter1EnvAmt", 0.68f }, { "filter1Drive", 0.58f },
            { "distortionType", 3.0f }, { "distortionIntensity", 0.48f },
            { "env1A", 0.001f }, { "env1D", 0.240f }, { "env1S", 0.42f }, { "env1R", 0.100f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.56f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "reverbMix", 0.08f }
        }
    });

    // 208: Velvet Sub Glide
    presets.push_back({
        "Velvet Sub Glide", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.16f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.36f }, { "osc2Semi", -12.0f }, { "osc2Fine", 3.0f },
            { "subMix", 0.82f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.14f }, { "osc_punch", 0.60f },
            { "characterMode", 2.0f }, { "analogBoost", 0.58f }, { "eqLowGain", 4.5f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 340.0f }, { "filter1Res", 0.20f }, { "filter1EnvAmt", 0.38f }, { "filter1Drive", 0.32f },
            { "env1A", 0.002f }, { "env1D", 0.420f }, { "env1S", 0.78f }, { "env1R", 0.160f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.44f },
            { "softKnob1Func", 12.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 40.0f },
            { "chorusMix", 0.08f }, { "reverbMix", 0.04f }
        }
    });

    // 209: Bassline Pulse Runner
    presets.push_back({
        "Bassline Pulse Runner", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.32f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.44f },
            { "osc2Mix", 0.64f }, { "osc2Semi", -12.0f }, { "osc2Fine", 5.0f },
            { "subMix", 0.62f }, { "subShape", 0.0f }, { "osc_punch", 0.68f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 520.0f }, { "filter1Res", 0.48f }, { "filter1EnvAmt", 0.68f }, { "filter1Drive", 0.52f },
            { "arpMode", 1.0f }, { "arpRate", 4.0f }, { "arpOctaves", 1.0f }, { "arpNoteLength", 0.44f },
            { "env1A", 0.001f }, { "env1D", 0.180f }, { "env1S", 0.20f }, { "env1R", 0.085f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.56f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "delayMix", 0.18f }, { "delayTime", 275.0f }, { "reverbMix", 0.10f }
        }
    });

    // =========================================================================
    // PART B: 20 SYNTHWAVE (ARPS, DETUNED HOOKS, PUNCHY BASS & ANALOG-HYBRID PADS)
    // =========================================================================

    // 210: Outrun Neon Arp
    presets.push_back({
        "Outrun Neon Arp", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.34f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.72f },
            { "osc2Mix", 0.70f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.0f },
            { "vintageDrift", 0.46f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1650.0f }, { "filter1Res", 0.34f }, { "filter1EnvAmt", 0.58f },
            { "arpMode", 1.0f }, { "arpRate", 4.0f }, { "arpOctaves", 2.0f }, { "arpNoteLength", 0.48f },
            { "env1A", 0.001f }, { "env1D", 0.210f }, { "env1S", 0.14f }, { "env1R", 0.130f },
            { "env2A", 0.001f }, { "env2D", 0.180f }, { "env2S", 0.06f }, { "env2R", 0.110f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.54f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.38f }, { "delayMix", 0.34f }, { "delayTime", 320.0f }, { "reverbMix", 0.28f }
        }
    });

    // 211: Sunset Highway Pad
    presets.push_back({
        "Sunset Highway Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 7.0f }, { "wavePos", 0.38f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.86f },
            { "osc2Mix", 0.74f }, { "osc2Semi", 0.0f }, { "osc2Fine", -9.0f },
            { "vintageDrift", 0.52f }, { "voiceSpread", 0.78f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 2100.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.34f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.36f },
            { "env1A", 0.460f }, { "env1D", 1.300f }, { "env1S", 0.84f }, { "env1R", 1.600f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.52f }, { "delayMix", 0.26f }, { "reverbMix", 0.44f }, { "reverbDecay", 4.4f }
        }
    });

    // 212: Chrome Velocity Lead
    presets.push_back({
        "Chrome Velocity Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.76f },
            { "osc2Mix", 0.68f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
            { "osc3Mix", 0.32f }, { "osc3_mode", 2.0f }, { "osc3Semi", -12.0f },
            { "monoMode", 1.0f }, { "portamentoTime", 0.10f },
            { "filter1Model", 6.0f }, { "filter1Cutoff", 2800.0f }, { "filter1Res", 0.30f }, { "filter1EnvAmt", 0.48f }, { "filter1Drive", 0.28f },
            { "env1A", 0.004f }, { "env1D", 0.340f }, { "env1S", 0.80f }, { "env1R", 0.260f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.52f },
            { "mod2Src", 8.0f },  { "mod2Dst", 1.0f },  { "mod2Amt", 0.14f },
            { "mod3Src", 11.0f }, { "mod3Dst", 9.0f },  { "mod3Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.34f }, { "delayMix", 0.30f }, { "delayTime", 340.0f }, { "reverbMix", 0.30f }
        }
    });

    // 213: Darkwave Octave Pulse
    presets.push_back({
        "Darkwave Octave Pulse", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 5.0f }, { "wavePos", 0.28f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.44f },
            { "osc2Mix", 0.70f }, { "osc2Semi", -12.0f }, { "osc2Fine", 6.0f },
            { "subMix", 0.64f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.68f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 520.0f }, { "filter1Res", 0.42f }, { "filter1EnvAmt", 0.64f }, { "filter1Drive", 0.42f },
            { "env1A", 0.001f }, { "env1D", 0.220f }, { "env1S", 0.28f }, { "env1R", 0.095f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.50f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.14f }, { "reverbMix", 0.10f }
        }
    });

    // 214: VHS Tape Brass Poly
    presets.push_back({
        "VHS Tape Brass Poly", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 7.0f }, { "wavePos", 0.30f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.20f }, { "unisonSpread", 0.74f },
            { "osc2Mix", 0.78f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.0f },
            { "sat_lofi_mode", 1.0f }, { "sat_lofi_amount", 0.20f }, { "vintageDrift", 0.58f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1500.0f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.50f }, { "filter1Drive", 0.26f },
            { "env1A", 0.055f }, { "env1D", 0.640f }, { "env1S", 0.76f }, { "env1R", 0.420f },
            { "env2A", 0.075f }, { "env2D", 0.580f }, { "env2S", 0.58f }, { "env2R", 0.360f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.48f },
            { "mod2Src", 8.0f },  { "mod2Dst", 2.0f },  { "mod2Amt", 0.36f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.46f }, { "delayMix", 0.20f }, { "reverbMix", 0.34f }
        }
    });

    // 215: Midnight Pluck Sequencer
    presets.push_back({
        "Midnight Pluck Sequencer", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 1.0f }, { "wavePos", 0.32f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.68f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 1380.0f }, { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.58f },
            { "arpMode", 3.0f }, { "arpRate", 4.0f }, { "arpOctaves", 2.0f }, { "arpNoteLength", 0.46f },
            { "env1A", 0.002f }, { "env1D", 0.260f }, { "env1S", 0.08f }, { "env1R", 0.200f },
            { "env2A", 0.002f }, { "env2D", 0.200f }, { "env2S", 0.04f }, { "env2R", 0.160f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.50f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.34f }, { "delayMix", 0.34f }, { "delayTime", 335.0f }, { "reverbMix", 0.30f }
        }
    });

    // 216: Cyber Grid Chords
    presets.push_back({
        "Cyber Grid Chords", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.72f },
            { "osc2Mix", 0.64f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f },
            { "vintageDrift", 0.48f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 1850.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.44f },
            { "env1A", 0.006f }, { "env1D", 0.680f }, { "env1S", 0.36f }, { "env1R", 0.480f },
            { "env2A", 0.006f }, { "env2D", 0.520f }, { "env2S", 0.24f }, { "env2R", 0.420f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.46f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.42f }, { "delayMix", 0.26f }, { "reverbMix", 0.34f }
        }
    });

    // 217: Starlight Glass Hook
    presets.push_back({
        "Starlight Glass Hook", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.42f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.78f },
            { "osc2Mix", 0.56f }, { "osc2Semi", 12.0f }, { "osc2Fine", 5.0f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 3400.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.46f },
            { "env1A", 0.002f }, { "env1D", 0.640f }, { "env1S", 0.08f }, { "env1R", 0.520f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 2.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.36f }, { "delayMix", 0.34f }, { "delayTime", 350.0f }, { "reverbMix", 0.40f }
        }
    });

    // 218: Retrowave Sub Bass
    presets.push_back({
        "Retrowave Sub Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 2.0f }, { "wavePos", 0.22f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.62f }, { "osc2Semi", -12.0f }, { "osc2Fine", 4.0f },
            { "subMix", 0.66f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.66f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 460.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.62f }, { "filter1Drive", 0.36f },
            { "env1A", 0.001f }, { "env1D", 0.240f }, { "env1S", 0.32f }, { "env1R", 0.095f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.08f }, { "reverbMix", 0.08f }
        }
    });

    // 219: Mirage Chorus Strings
    presets.push_back({
        "Mirage Chorus Strings", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.34f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.20f }, { "unisonSpread", 0.84f },
            { "osc2Mix", 0.72f }, { "osc2Semi", 0.0f }, { "osc2Fine", -8.0f },
            { "vintageDrift", 0.50f },
            { "filter1Model", 14.0f }, { "filter1Cutoff", 2200.0f }, { "filter1Res", 0.20f }, { "filter1EnvAmt", 0.28f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.42f },
            { "env1A", 0.380f }, { "env1D", 1.100f }, { "env1S", 0.84f }, { "env1R", 1.400f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.46f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.54f }, { "reverbMix", 0.42f }, { "reverbDecay", 4.2f }
        }
    });

    // 220: Neon Blade Lead
    presets.push_back({
        "Neon Blade Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.70f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f },
            { "monoMode", 1.0f }, { "portamentoTime", 0.11f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 2900.0f }, { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.46f }, { "filter1Drive", 0.28f },
            { "env1A", 0.004f }, { "env1D", 0.340f }, { "env1S", 0.80f }, { "env1R", 0.240f },
            { "mod1Src", 8.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.16f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.32f }, { "delayMix", 0.28f }, { "delayTime", 330.0f }, { "reverbMix", 0.28f }
        }
    });

    // 221: Laser Grid Gate Arp
    presets.push_back({
        "Laser Grid Gate Arp", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.40f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.72f },
            { "osc2Mix", 0.62f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.0f },
            { "filter1Model", 6.0f }, { "filter1Cutoff", 1750.0f }, { "filter1Res", 0.38f }, { "filter1EnvAmt", 0.58f },
            { "arpMode", 1.0f }, { "arpRate", 4.0f }, { "arpOctaves", 2.0f }, { "arpNoteLength", 0.42f },
            { "env1A", 0.001f }, { "env1D", 0.190f }, { "env1S", 0.10f }, { "env1R", 0.120f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.56f },
            { "mod2Src", 12.0f }, { "mod2Dst", 19.0f }, { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.30f }, { "delayMix", 0.36f }, { "delayTime", 320.0f }, { "reverbMix", 0.28f }
        }
    });

    // 222: Dusk FM Rhodes
    presets.push_back({
        "Dusk FM Rhodes", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 8.0f }, { "wavePos", 0.32f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.40f }, { "osc2Semi", 12.0f }, { "osc2Fine", 3.0f },
            { "osc3Mix", 0.32f }, { "osc3_mode", 5.0f }, { "osc3Semi", 0.0f },
            { "osc_fm_mode", 0.0f }, { "osc_fm_amount", 0.22f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 4200.0f }, { "filter1Res", 0.14f }, { "filter1EnvAmt", 0.36f },
            { "env1A", 0.001f }, { "env1D", 1.650f }, { "env1S", 0.16f }, { "env1R", 0.900f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.54f },
            { "mod2Src", 11.0f }, { "mod2Dst", 18.0f }, { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.48f }, { "delayMix", 0.18f }, { "reverbMix", 0.34f }
        }
    });

    // 223: Midnight Drift Pad
    presets.push_back({
        "Midnight Drift Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 10.0f }, { "wavePos", 0.34f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.86f },
            { "osc2Mix", 0.68f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
            { "vintageDrift", 0.50f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 1750.0f }, { "filter1Res", 0.22f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.22f },
            { "env1A", 0.520f }, { "env1D", 1.400f }, { "env1S", 0.82f }, { "env1R", 1.800f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.52f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.46f }, { "delayMix", 0.28f }, { "reverbMix", 0.46f }, { "reverbDecay", 4.8f }
        }
    });

    // 224: Synthwave Brass Stab
    presets.push_back({
        "Synthwave Brass Stab", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.30f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.20f }, { "unisonSpread", 0.72f },
            { "osc2Mix", 0.78f }, { "osc2Semi", 0.0f }, { "osc2Fine", 11.0f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1700.0f }, { "filter1Res", 0.26f }, { "filter1EnvAmt", 0.56f }, { "filter1Drive", 0.26f },
            { "env1A", 0.025f }, { "env1D", 0.520f }, { "env1S", 0.68f }, { "env1R", 0.340f },
            { "env2A", 0.035f }, { "env2D", 0.460f }, { "env2S", 0.52f }, { "env2R", 0.280f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.50f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.42f }, { "delayMix", 0.18f }, { "reverbMix", 0.32f }
        }
    });

    // 225: Horizon Sequence Lead
    presets.push_back({
        "Horizon Sequence Lead", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 7.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.70f },
            { "osc2Mix", 0.64f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1600.0f }, { "filter1Res", 0.30f }, { "filter1EnvAmt", 0.54f },
            { "arpMode", 3.0f }, { "arpRate", 4.0f }, { "arpOctaves", 2.0f }, { "arpNoteLength", 0.48f },
            { "env1A", 0.002f }, { "env1D", 0.240f }, { "env1S", 0.16f }, { "env1R", 0.160f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.52f },
            { "mod2Src", 8.0f },  { "mod2Dst", 2.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.36f }, { "delayMix", 0.32f }, { "delayTime", 340.0f }, { "reverbMix", 0.32f }
        }
    });

    // 226: Electric Palm Pluck
    presets.push_back({
        "Electric Palm Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 2.0f }, { "wavePos", 0.32f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.66f },
            { "osc2Mix", 0.60f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.0f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 1450.0f }, { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.56f },
            { "env1A", 0.002f }, { "env1D", 0.320f }, { "env1S", 0.06f }, { "env1R", 0.240f },
            { "env2A", 0.002f }, { "env2D", 0.220f }, { "env2S", 0.02f }, { "env2R", 0.180f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.34f }, { "delayMix", 0.30f }, { "delayTime", 320.0f }, { "reverbMix", 0.30f }
        }
    });

    // 227: SubZero Synth Bass
    presets.push_back({
        "SubZero Synth Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 5.0f }, { "wavePos", 0.34f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.64f }, { "osc2Semi", -12.0f }, { "osc2Fine", 4.0f },
            { "subMix", 0.68f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.68f },
            { "filter1Model", 6.0f }, { "filter1Cutoff", 480.0f }, { "filter1Res", 0.40f }, { "filter1EnvAmt", 0.64f }, { "filter1Drive", 0.40f },
            { "env1A", 0.001f }, { "env1D", 0.240f }, { "env1S", 0.30f }, { "env1R", 0.095f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.50f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.10f }, { "reverbMix", 0.08f }
        }
    });

    // 228: Aurora Analog Sweep
    presets.push_back({
        "Aurora Analog Sweep", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.38f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.86f },
            { "osc2Mix", 0.72f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
            { "vintageDrift", 0.48f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1150.0f }, { "filter1Res", 0.46f }, { "filter1EnvAmt", 0.36f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.18f },
            { "env1A", 0.480f }, { "env1D", 1.400f }, { "env1S", 0.82f }, { "env1R", 1.700f },
            { "mod1Src", 4.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.52f },
            { "mod2Src", 11.0f }, { "mod2Dst", 2.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.46f }, { "delayMix", 0.26f }, { "reverbMix", 0.44f }, { "reverbDecay", 4.6f }
        }
    });

    // 229: Turbo 80s Lead Hook
    presets.push_back({
        "Turbo 80s Lead Hook", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.42f },
            { "oscSync", 1.0f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.66f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.0f },
            { "monoMode", 1.0f }, { "portamentoTime", 0.10f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 3600.0f }, { "filter1Res", 0.30f }, { "filter1EnvAmt", 0.46f }, { "filter1Drive", 0.28f },
            { "env1A", 0.003f }, { "env1D", 0.320f }, { "env1S", 0.80f }, { "env1R", 0.220f },
            { "mod1Src", 8.0f },  { "mod1Dst", 3.0f },  { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.30f }, { "delayMix", 0.28f }, { "delayTime", 325.0f }, { "reverbMix", 0.26f }
        }
    });

    // =========================================================================
    // PART C: 20 AMBIENT & CINEMATIC (VECTOR/CHOIR PADS, RISERS, BRAAMS & SCI-FI SFX)
    // =========================================================================

    // 230: Vector Cathedral Choir
    presets.push_back({
        "Vector Cathedral Choir", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 10.0f }, { "wavePos", 0.42f },
            { "wt_formant_shift", 0.16f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.90f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
            { "osc3Mix", 0.36f }, { "osc3_mode", 4.0f }, { "osc3Semi", 12.0f }, { "characterMode", 3.0f },
            { "filter1Model", 4.0f }, { "filter1Cutoff", 2200.0f }, { "filter1Res", 0.24f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.16f }, { "lfo2Wave", 1.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.11f },
            { "env1A", 0.720f }, { "env1D", 1.800f }, { "env1S", 0.84f }, { "env1R", 2.600f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.58f },
            { "mod2Src", 5.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.32f },
            { "mod3Src", 11.0f }, { "mod3Dst", 2.0f },  { "mod3Amt", 0.44f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.50f }, { "reverbType", 3.0f }, { "reverbMix", 0.58f }, { "reverbDecay", 7.8f }
        }
    });

    // 231: Apocalyptic Pitch Riser
    presets.push_back({
        "Apocalyptic Pitch Riser", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.24f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.94f },
            { "osc2Mix", 0.80f }, { "osc2Semi", 0.0f }, { "osc2Fine", 12.0f },
            { "noiseLevel", 0.46f }, { "noiseColor", 0.80f },
            { "filter1Model", 6.0f }, { "filter1Cutoff", 420.0f }, { "filter1Res", 0.54f }, { "filter1EnvAmt", 0.78f }, { "filter1Drive", 0.50f },
            { "env1A", 2.000f }, { "env1D", 3.600f }, { "env1S", 0.92f }, { "env1R", 2.400f },
            { "env2A", 3.400f }, { "env2D", 2.600f }, { "env2S", 0.96f }, { "env2R", 1.800f },
            { "mod1Src", 2.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.90f },
            { "mod2Src", 2.0f },  { "mod2Dst", 3.0f },  { "mod2Amt", 0.92f },
            { "mod3Src", 2.0f },  { "mod3Dst", 9.0f },  { "mod3Amt", 0.74f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f },
            { "phaserMix", 0.38f }, { "delayMix", 0.36f }, { "reverbType", 3.0f }, { "reverbMix", 0.60f }, { "reverbDecay", 8.6f }
        }
    });

    // 232: Titan Horn Braam
    presets.push_back({
        "Titan Horn Braam", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.34f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.32f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.84f }, { "osc2Semi", -12.0f }, { "osc2Fine", 13.0f },
            { "osc3Mix", 0.44f }, { "osc3_mode", 2.0f }, { "osc3Semi", 0.0f }, { "osc3Fine", -10.0f },
            { "subMix", 0.72f }, { "subShape", 2.0f },
            { "filter1Model", 15.0f }, { "filter1Cutoff", 940.0f }, { "filter1Res", 0.38f }, { "filter1EnvAmt", 0.64f }, { "filter1Drive", 0.70f },
            { "distortionType", 4.0f }, { "distortionIntensity", 0.54f }, { "eqLowGain", 5.0f },
            { "env1A", 0.090f }, { "env1D", 1.900f }, { "env1S", 0.70f }, { "env1R", 1.700f },
            { "env2A", 0.120f }, { "env2D", 1.500f }, { "env2S", 0.46f }, { "env2R", 1.300f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.60f },
            { "mod2Src", 12.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.36f }, { "reverbType", 3.0f }, { "reverbMix", 0.58f }, { "reverbDecay", 8.2f }
        }
    });

    // 233: Spectral Grain Cloud
    presets.push_back({
        "Spectral Grain Cloud", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 15.0f }, { "wavePos", 0.48f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.32f }, { "unisonSpread", 0.94f },
            { "osc2Mix", 0.64f }, { "osc2Semi", 12.0f }, { "osc2Fine", 11.0f },
            { "osc3Mix", 0.44f }, { "osc3_mode", 5.0f }, { "osc3Semi", 19.0f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 2800.0f }, { "filter1Res", 0.26f },
            { "lfo1Wave", 6.0f }, { "lfo1Rate", 0.26f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.12f },
            { "env1A", 1.100f }, { "env1D", 2.400f }, { "env1S", 0.82f }, { "env1R", 3.400f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.64f },
            { "mod2Src", 5.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.38f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.50f }, { "delayMix", 0.40f }, { "delayTime", 450.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.64f }, { "reverbDecay", 9.8f }, { "reverbSize", 2.1f }
        }
    });

    // 234: Void Pulse Drone
    presets.push_back({
        "Void Pulse Drone", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 15.0f }, { "wavePos", 0.38f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.68f }, { "osc2Semi", -12.0f }, { "osc2Fine", 7.0f },
            { "subMix", 0.56f }, { "subShape", 0.0f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 1250.0f }, { "filter1Res", 0.34f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.14f }, { "lfo2Wave", 1.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.19f },
            { "env1A", 0.900f }, { "env1D", 2.000f }, { "env1S", 0.86f }, { "env1R", 2.800f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.58f },
            { "mod2Src", 5.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.44f }, { "delayMix", 0.32f }, { "reverbType", 3.0f }, { "reverbMix", 0.58f }, { "reverbDecay", 8.4f }
        }
    });

    // 235: Solaris Shimmer Pad
    presets.push_back({
        "Solaris Shimmer Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 10.0f }, { "wavePos", 0.46f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.90f },
            { "osc2Mix", 0.64f }, { "osc2Semi", 12.0f }, { "osc2Fine", 8.0f },
            { "osc3Mix", 0.40f }, { "osc3_mode", 4.0f }, { "osc3Semi", 19.0f }, { "characterMode", 3.0f },
            { "filter1Model", 9.0f }, { "filter1Cutoff", 3200.0f }, { "filter1Res", 0.20f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.17f },
            { "env1A", 0.820f }, { "env1D", 1.900f }, { "env1S", 0.82f }, { "env1R", 3.000f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.56f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.46f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.48f }, { "delayMix", 0.36f }, { "delayTime", 440.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.62f }, { "reverbDecay", 9.2f }, { "reverbSize", 2.0f }
        }
    });

    // 236: Sci-Fi Telemetry Ping
    presets.push_back({
        "Sci-Fi Telemetry Ping", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 10.0f }, { "wavePos", 0.38f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.82f },
            { "osc2Mix", 0.52f }, { "osc2Semi", 24.0f }, { "osc2Fine", 9.0f },
            { "filter1Model", 4.0f }, { "filter1Cutoff", 3600.0f }, { "filter1Res", 0.48f }, { "filter1EnvAmt", 0.42f },
            { "env1A", 0.001f }, { "env1D", 0.520f }, { "env1S", 0.0f }, { "env1R", 0.850f },
            { "mod1Src", 11.0f }, { "mod1Dst", 2.0f },  { "mod1Amt", 0.50f },
            { "mod2Src", 12.0f }, { "mod2Dst", 19.0f }, { "mod2Amt", 0.44f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "delayMix", 0.52f }, { "delayTime", 490.0f }, { "delayFeedback", 0.62f },
            { "reverbType", 3.0f }, { "reverbMix", 0.62f }, { "reverbDecay", 8.8f }
        }
    });

    // 237: Subterranean Boom Hit
    presets.push_back({
        "Subterranean Boom Hit", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.16f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.54f }, { "osc2Semi", -12.0f },
            { "subMix", 0.86f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.86f }, { "osc_phase_init", 1.0f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 390.0f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.46f }, { "filter1Drive", 0.60f },
            { "characterMode", 2.0f }, { "analogBoost", 0.72f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.44f }, { "eqLowGain", 5.5f },
            { "env1A", 0.001f }, { "env1D", 2.700f }, { "env1S", 0.0f }, { "env1R", 1.500f },
            { "env2A", 0.001f }, { "env2D", 1.400f }, { "env2S", 0.0f }, { "env2R", 0.750f },
            { "xmodEnv2Pitch", 0.86f },
            { "mod1Src", 2.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.88f },
            { "mod2Src", 11.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.50f },
            { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.44f }, { "reverbDecay", 6.2f }
        }
    });

    // 238: Echoing Vocal Formant
    presets.push_back({
        "Echoing Vocal Formant", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.44f },
            { "wt_formant_shift", 0.14f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.20f }, { "unisonSpread", 0.86f },
            { "osc2Mix", 0.64f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f },
            { "filter1Model", 8.0f }, { "filterRouting", 0.0f },
            { "filter1Cutoff", 1450.0f }, { "filter1Res", 0.48f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 2100.0f }, { "filter2Res", 0.52f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.20f },
            { "env1A", 0.580f }, { "env1D", 1.500f }, { "env1S", 0.84f }, { "env1R", 2.200f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.54f },
            { "mod2Src", 11.0f }, { "mod2Dst", 13.0f }, { "mod2Amt", 0.46f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.46f }, { "delayMix", 0.38f }, { "delayTime", 430.0f }, { "reverbType", 3.0f }, { "reverbMix", 0.56f }, { "reverbDecay", 7.2f }
        }
    });

    // 239: Cryo Phase Drift
    presets.push_back({
        "Cryo Phase Drift", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.90f },
            { "osc2Mix", 0.62f }, { "osc2Semi", 12.0f }, { "osc2Fine", 9.0f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 2600.0f }, { "filter1Res", 0.28f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.13f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.19f },
            { "env1A", 0.860f }, { "env1D", 2.000f }, { "env1S", 0.82f }, { "env1R", 2.900f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.62f },
            { "mod2Src", 5.0f },  { "mod2Dst", 20.0f }, { "mod2Amt", 0.48f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "phaserMix", 0.44f }, { "delayMix", 0.36f }, { "reverbType", 3.0f }, { "reverbMix", 0.60f }, { "reverbDecay", 8.6f }
        }
    });

    // 240: Dark Matter Swell
    presets.push_back({
        "Dark Matter Swell", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 1.0f }, { "wavePos", 0.46f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.28f }, { "unisonSpread", 0.92f },
            { "osc2Mix", 0.72f }, { "osc2Semi", -12.0f }, { "osc2Fine", 9.0f },
            { "noiseLevel", 0.34f }, { "noiseColor", 0.74f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 440.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.76f },
            { "env1A", 1.500f }, { "env1D", 0.140f }, { "env1S", 0.92f }, { "env1R", 0.200f },
            { "env2A", 1.650f }, { "env2D", 0.120f }, { "env2S", 0.95f }, { "env2R", 0.180f },
            { "mod1Src", 2.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.80f },
            { "mod2Src", 2.0f },  { "mod2Dst", 2.0f },  { "mod2Amt", 0.56f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.44f }, { "delayMix", 0.32f }, { "reverbType", 3.0f }, { "reverbMix", 0.58f }, { "reverbDecay", 7.4f }
        }
    });

    // 241: Event Horizon Drone
    presets.push_back({
        "Event Horizon Drone", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.52f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.26f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.74f }, { "osc2Semi", -12.0f }, { "osc2Fine", 12.0f },
            { "subMix", 0.62f }, { "subShape", 0.0f },
            { "filter1Model", 15.0f }, { "filter1Cutoff", 820.0f }, { "filter1Res", 0.44f }, { "filter1Drive", 0.52f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.15f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.21f },
            { "env1A", 0.950f }, { "env1D", 2.100f }, { "env1S", 0.86f }, { "env1R", 2.800f },
            { "mod1Src", 4.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.54f },
            { "mod2Src", 5.0f },  { "mod2Dst", 2.0f },  { "mod2Amt", 0.50f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.40f }, { "reverbType", 3.0f }, { "reverbMix", 0.60f }, { "reverbDecay", 8.8f }
        }
    });

    // 242: Warp Vortex SFX
    presets.push_back({
        "Warp Vortex SFX", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 15.0f }, { "wavePos", 0.44f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.26f }, { "unisonSpread", 0.92f },
            { "osc2Mix", 0.72f }, { "osc2Semi", 12.0f }, { "osc2Fine", 14.0f },
            { "ringModMix", 0.48f },
            { "filter1Model", 6.0f }, { "filter1Cutoff", 1600.0f }, { "filter1Res", 0.68f }, { "filter1Drive", 0.50f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 1.6f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.25f },
            { "env1A", 0.400f }, { "env1D", 1.800f }, { "env1S", 0.88f }, { "env1R", 2.200f },
            { "mod1Src", 4.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.34f },
            { "mod2Src", 5.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.68f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f },
            { "phaserMix", 0.48f }, { "delayMix", 0.42f }, { "reverbType", 3.0f }, { "reverbMix", 0.60f }, { "reverbDecay", 8.2f }
        }
    });

    // 243: Harmonic Glass Bells
    presets.push_back({
        "Harmonic Glass Bells", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.58f }, { "osc2Semi", 12.0f }, { "osc2Fine", 6.0f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 3800.0f }, { "filter1Res", 0.22f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.19f },
            { "env1A", 0.480f }, { "env1D", 1.600f }, { "env1S", 0.80f }, { "env1R", 2.400f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.54f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.44f }, { "delayMix", 0.38f }, { "delayTime", 420.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.58f }, { "reverbDecay", 7.8f }
        }
    });

    // 244: Abyssal Sonar Pulse
    presets.push_back({
        "Abyssal Sonar Pulse", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.12f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.34f }, { "osc2Semi", 12.0f },
            { "filter1Model", 11.0f }, { "filter1Cutoff", 1240.0f }, { "filter1Res", 0.86f }, { "filter1EnvAmt", 0.20f },
            { "env1A", 0.003f }, { "env1D", 0.520f }, { "env1S", 0.0f }, { "env1R", 1.000f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.46f },
            { "mod2Src", 12.0f }, { "mod2Dst", 19.0f }, { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "delayMix", 0.54f }, { "delayTime", 540.0f }, { "delayFeedback", 0.64f },
            { "reverbType", 3.0f }, { "reverbMix", 0.66f }, { "reverbDecay", 10.2f }, { "reverbSize", 2.0f }
        }
    });

    // 245: Nebula Choir Pad
    presets.push_back({
        "Nebula Choir Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.46f },
            { "wt_formant_shift", 0.12f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 2400.0f }, { "filter1Res", 0.22f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.22f },
            { "env1A", 0.640f }, { "env1D", 1.600f }, { "env1S", 0.84f }, { "env1R", 2.400f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.52f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.46f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.48f }, { "reverbType", 3.0f }, { "reverbMix", 0.56f }, { "reverbDecay", 7.6f }
        }
    });

    // 246: Gravity Drop Downer
    presets.push_back({
        "Gravity Drop Downer", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.46f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.82f },
            { "osc2Mix", 0.68f }, { "osc2Semi", 12.0f },
            { "filter1Model", 15.0f }, { "filter1Cutoff", 4600.0f }, { "filter1Res", 0.82f }, { "filter1EnvAmt", 0.72f }, { "filter1Drive", 0.52f },
            { "env1A", 0.005f }, { "env1D", 2.100f }, { "env1S", 0.0f }, { "env1R", 1.300f },
            { "env2A", 0.005f }, { "env2D", 1.800f }, { "env2S", 0.0f }, { "env2R", 1.100f },
            { "xmodEnv2Pitch", 0.88f },
            { "mod1Src", 2.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.90f },
            { "mod2Src", 2.0f },  { "mod2Dst", 3.0f },  { "mod2Amt", 0.86f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "delayMix", 0.40f }, { "delayTime", 350.0f }, { "delayFeedback", 0.52f }, { "reverbMix", 0.50f }, { "reverbDecay", 6.2f }
        }
    });

    // 247: Sub-Zero Wind Storm
    presets.push_back({
        "Sub-Zero Wind Storm", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.34f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.92f },
            { "osc2Mix", 0.34f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
            { "noiseLevel", 0.84f }, { "noiseColor", 0.54f },
            { "filter1Model", 2.0f }, { "semMorph", 0.48f }, { "filterRouting", 2.0f },
            { "filter1Cutoff", 920.0f }, { "filter1Res", 0.64f },
            { "filter2Mode", 1.0f }, { "filter2Cutoff", 1500.0f }, { "filter2Res", 0.70f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.15f }, { "lfo2Wave", 6.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.22f },
            { "env1A", 0.900f }, { "env1D", 1.800f }, { "env1S", 0.86f }, { "env1R", 2.500f },
            { "mod1Src", 4.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.58f },
            { "mod2Src", 5.0f },  { "mod2Dst", 13.0f }, { "mod2Amt", 0.62f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 91.0f },
            { "phaserMix", 0.36f }, { "delayMix", 0.36f }, { "reverbType", 3.0f }, { "reverbMix", 0.60f }, { "reverbDecay", 8.4f }
        }
    });

    // 248: Tectonic Brass Impact
    presets.push_back({
        "Tectonic Brass Impact", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.30f }, { "unisonSpread", 0.86f },
            { "osc2Mix", 0.82f }, { "osc2Semi", -12.0f }, { "osc2Fine", 12.0f },
            { "subMix", 0.70f }, { "subShape", 0.0f },
            { "filter1Model", 15.0f }, { "filter1Cutoff", 980.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.64f }, { "filter1Drive", 0.66f },
            { "distortionType", 4.0f }, { "distortionIntensity", 0.50f }, { "eqLowGain", 5.0f },
            { "env1A", 0.015f }, { "env1D", 1.750f }, { "env1S", 0.68f }, { "env1R", 1.500f },
            { "env2A", 0.010f }, { "env2D", 1.350f }, { "env2S", 0.42f }, { "env2R", 1.150f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.58f },
            { "mod2Src", 12.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.32f }, { "reverbType", 3.0f }, { "reverbMix", 0.54f }, { "reverbDecay", 7.4f }
        }
    });

    // 249: Astral Vector Horizon
    presets.push_back({
        "Astral Vector Horizon", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 11.0f }, { "wavePos", 0.30f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
            { "filter1Model", 4.0f }, { "filter1Cutoff", 1950.0f }, { "filter1Res", 0.22f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.11f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.15f },
            { "env1A", 0.880f }, { "env1D", 2.100f }, { "env1S", 0.82f }, { "env1R", 2.800f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.64f },
            { "mod2Src", 5.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.34f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.46f }, { "delayMix", 0.34f }, { "reverbType", 3.0f }, { "reverbMix", 0.58f }, { "reverbDecay", 7.8f }
        }
    });
}

} // namespace Redtails::Synth
