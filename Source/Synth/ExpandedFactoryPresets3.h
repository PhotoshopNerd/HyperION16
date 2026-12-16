#pragma once
#include <JuceHeader.h>
#include <vector>
#include <map>

namespace Redtails::Synth {

// =============================================================================
// HyperION16 Third Factory Preset Expansion (+90 Presets -> 280 Total w/ Exp 1 & 2)
//   Part A (190-219): 30 Modern Bass (FM, Reese, Acid, Sub & Aggressive Sequences)
//   Part B (220-249): 30 Synthwave (Arps, Detuned Hooks, Punchy Bass & Analog-Hybrid Pads)
//   Part C (250-279): 30 Evolving Ambient & Cinematic (Vector/Choir Pads, Drones, Risers & SFX)
//
// Mod Sources: 0=Off, 1=Env1, 2=Env2, 3=Env3, 4=LFO1, 5=LFO2, 6=LFO3,
//              7=Vel, 8=ModWheel, 9=AT, 10=KeyTrack, 11=Anim1, 12=Anim2
// Mod Dests:   0=Off, 1=Osc1Pitch, 2=Osc1WavePos, 3=Osc2Pitch, 4=Osc3Pitch,
//              5=UnisonDetune, 6=Osc2Mix, 7=Osc3Mix, 8=SubMix, 9=F1Cutoff,
//              10=F1Res, 11=F1Drive, 12=SEMMorph, 13=F2Cutoff, 14=F2Res,
//              15=VoiceSpread, 16=LFO1Rate, 17=LFO2Rate, 18=ChorusMix,
//              19=DelayMix, 20=PhaserMix, 21=ReverbMix, 22=MasterGain
// LFO Divs:    0=4/1, 1=2/1, 2=1/1, 3=1/2D, 4=1/2, 5=1/2T, 6=1/4D, 7=1/4,
//              8=1/4T, 9=1/8D, 10=1/8, 11=1/8T, 12=1/16, 13=1/32
// =============================================================================

inline void appendExpandedFactoryPresets3(std::vector<FactoryPreset>& presets)
{
    presets.reserve(presets.size() + 90);

    // =========================================================================
    // PART A: 30 MODERN BASS (FM, REESE, ACID, SUB & AGGRESSIVE SEQUENCES)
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
            { "lfo1Wave", 1.0f }, { "lfo1Sync", 1.0f }, { "lfo1Div", 10.0f }, { "lfo1Rate", 4.0f },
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
            { "osc_fm_mode", 1.0f }, { "osc_fm_amount", 0.68f }, { "xmodOsc3Pitch", 0.52f },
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
            { "xmodEnv2Pitch", 0.50f },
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
            { "lfo1Wave", 2.0f }, { "lfo1Sync", 1.0f }, { "lfo1Div", 11.0f }, { "lfo1Rate", 6.0f },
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
            { "lfo1Wave", 0.0f }, { "lfo1Sync", 1.0f }, { "lfo1Div", 4.0f }, { "lfo1Rate", 2.0f },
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
            { "osc3_mode", 6.0f }, { "xmodOsc3Pitch", 0.50f },
            { "subMix", 0.60f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.68f },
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
            { "lfo1Wave", 0.0f }, { "lfo1Sync", 1.0f }, { "lfo1Div", 7.0f }, { "lfo1Rate", 4.0f },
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
            { "lfo1Wave", 0.0f }, { "lfo1Sync", 1.0f }, { "lfo1Div", 10.0f }, { "lfo1Rate", 4.0f },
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
            { "xmodEnv2Pitch", 0.64f },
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

    // --- 10 NEW MODERN BASS PRESETS (210-219) ---

    // 210: Riddim Comb Snarl
    presets.push_back({
        "Riddim Comb Snarl", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 5.0f }, { "wavePos", 0.72f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.40f },
            { "osc2Mix", 0.76f }, { "osc2Semi", 0.0f }, { "osc2Fine", 12.0f },
            { "osc3Mix", 0.44f }, { "osc3_mode", 3.0f }, { "osc3Semi", -12.0f },
            { "subMix", 0.72f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.76f },
            { "filter1Model", 11.0f }, { "filterRouting", 0.0f },
            { "filter1Cutoff", 740.0f }, { "filter1Res", 0.72f }, { "filter1EnvAmt", 0.68f }, { "filter1Drive", 0.74f },
            { "filter2Mode", 7.0f }, { "filter2Cutoff", 1650.0f }, { "filter2Res", 0.64f },
            { "distortionType", 6.0f }, { "distortionIntensity", 0.56f }, { "eqLowGain", 4.5f },
            { "lfo1Wave", 2.0f }, { "lfo1Sync", 1.0f }, { "lfo1Div", 10.0f },
            { "env1A", 0.001f }, { "env1D", 0.260f }, { "env1S", 0.58f }, { "env1R", 0.095f },
            { "mod1Src", 4.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.64f },
            { "mod2Src", 11.0f }, { "mod2Dst", 13.0f }, { "mod2Amt", 0.58f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 12.0f },
            { "phaserMix", 0.34f }, { "phaserRate", 0.85f }, { "reverbMix", 0.06f }
        }
    });

    // 211: UKG Rubber Donk
    presets.push_back({
        "UKG Rubber Donk", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 8.0f }, { "wavePos", 0.28f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.68f }, { "osc2Semi", 19.0f }, { "osc2Fine", 4.0f },
            { "osc3Mix", 0.42f }, { "osc3_mode", 5.0f }, { "osc3Semi", 0.0f },
            { "osc_fm_mode", 0.0f }, { "osc_fm_amount", 0.58f }, { "osc_phase_init", 1.0f },
            { "subMix", 0.70f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.78f },
            { "filter1Model", 9.0f }, { "filter1Cutoff", 520.0f }, { "filter1Res", 0.44f }, { "filter1EnvAmt", 0.76f }, { "filter1Drive", 0.48f },
            { "env1A", 0.001f }, { "env1D", 0.210f }, { "env1S", 0.16f }, { "env1R", 0.085f },
            { "env2A", 0.001f }, { "env2D", 0.130f }, { "env2S", 0.04f }, { "env2R", 0.070f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.52f },
            { "mod2Src", 11.0f }, { "mod2Dst", 2.0f },  { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.14f }, { "reverbMix", 0.08f }
        }
    });

    // 212: Cyberpunk Rectifier Sub
    presets.push_back({
        "Cyberpunk Rectifier Sub", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 11.0f }, { "wavePos", 0.46f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.54f },
            { "osc2Mix", 0.74f }, { "osc2Semi", -12.0f }, { "osc2Fine", -8.0f },
            { "subMix", 0.78f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.72f },
            { "sat_lofi_mode", 3.0f }, { "sat_lofi_amount", 0.36f },
            { "filter1Model", 6.0f }, { "filter1Cutoff", 560.0f }, { "filter1Res", 0.48f }, { "filter1EnvAmt", 0.66f }, { "filter1Drive", 0.64f },
            { "distortionType", 7.0f }, { "distortionIntensity", 0.32f }, { "eqLowGain", 5.0f },
            { "env1A", 0.001f }, { "env1D", 0.340f }, { "env1S", 0.74f }, { "env1R", 0.130f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.58f },
            { "mod2Src", 12.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 42.0f },
            { "reverbMix", 0.08f }
        }
    });

    // 213: Tech House Pluck Sub
    presets.push_back({
        "Tech House Pluck Sub", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 2.0f }, { "wavePos", 0.24f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.56f }, { "osc2Semi", -12.0f }, { "osc2Fine", 4.0f },
            { "subMix", 0.80f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.76f }, { "osc_phase_init", 1.0f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 380.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.72f }, { "filter1Drive", 0.44f },
            { "characterMode", 2.0f }, { "analogBoost", 0.54f }, { "eqLowGain", 4.5f },
            { "env1A", 0.001f }, { "env1D", 0.220f }, { "env1S", 0.24f }, { "env1R", 0.090f },
            { "env2A", 0.001f }, { "env2D", 0.145f }, { "env2S", 0.02f }, { "env2R", 0.070f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.52f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "reverbMix", 0.04f }
        }
    });

    // 214: Neuro Split Notch Bass
    presets.push_back({
        "Neuro Split Notch Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 2.0f }, { "wavePos", 0.56f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.30f }, { "unisonSpread", 0.78f },
            { "osc2Mix", 0.78f }, { "osc2Semi", 0.0f }, { "osc2Fine", 13.0f },
            { "osc3Mix", 0.52f }, { "osc3_mode", 2.0f }, { "osc3Semi", -12.0f },
            { "subMix", 0.66f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.08f },
            { "filter1Model", 8.0f }, { "filterRouting", 2.0f },
            { "filter1Cutoff", 920.0f }, { "filter1Res", 0.66f }, { "filter1Drive", 0.64f },
            { "filter2Mode", 4.0f }, { "filter2Cutoff", 280.0f }, { "filter2Res", 0.24f },
            { "distortionType", 4.0f }, { "distortionIntensity", 0.52f },
            { "lfo1Wave", 0.0f }, { "lfo1Sync", 1.0f }, { "lfo1Div", 7.0f },
            { "env1A", 0.002f }, { "env1D", 0.380f }, { "env1S", 0.82f }, { "env1R", 0.150f },
            { "mod1Src", 4.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.68f },
            { "mod2Src", 11.0f }, { "mod2Dst", 2.0f },  { "mod2Amt", 0.54f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.20f }, { "reverbMix", 0.08f }
        }
    });

    // 215: Phonk Cowbell Sub
    presets.push_back({
        "Phonk Cowbell Sub", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 14.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 3.0f }, { "wavePos", 0.44f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.66f }, { "osc2Semi", 7.0f }, { "osc2Fine", 9.0f },
            { "ringModMix", 0.44f }, { "subMix", 0.84f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.80f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 640.0f }, { "filter1Res", 0.46f }, { "filter1EnvAmt", 0.72f }, { "filter1Drive", 0.62f },
            { "distortionType", 4.0f }, { "distortionIntensity", 0.56f }, { "eqLowGain", 5.5f },
            { "env1A", 0.001f }, { "env1D", 0.360f }, { "env1S", 0.46f }, { "env1R", 0.120f },
            { "env2A", 0.001f }, { "env2D", 0.160f }, { "env2S", 0.08f }, { "env2R", 0.080f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.56f },
            { "mod2Src", 7.0f },  { "mod2Dst", 11.0f }, { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 42.0f },
            { "reverbMix", 0.06f }
        }
    });

    // 216: Dark Techno Rumble Bass
    presets.push_back({
        "Dark Techno Rumble Bass", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.22f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.36f },
            { "osc2Mix", 0.64f }, { "osc2Semi", -12.0f }, { "osc2Fine", -5.0f },
            { "subMix", 0.84f }, { "subShape", 0.0f }, { "osc_punch", 0.74f },
            { "filter1Model", 15.0f }, { "filter1Cutoff", 310.0f }, { "filter1Res", 0.42f }, { "filter1EnvAmt", 0.58f }, { "filter1Drive", 0.68f },
            { "distortionType", 3.0f }, { "distortionIntensity", 0.48f }, { "eqLowGain", 5.0f },
            { "arpMode", 1.0f }, { "arpRate", 4.0f }, { "arpOctaves", 1.0f }, { "arpNoteLength", 0.38f },
            { "env1A", 0.001f }, { "env1D", 0.210f }, { "env1S", 0.26f }, { "env1R", 0.110f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.54f },
            { "mod2Src", 12.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f },
            { "delayMix", 0.22f }, { "delayTime", 240.0f }, { "reverbMix", 0.16f }, { "reverbDecay", 2.2f }
        }
    });

    // 217: HyperSaw Sub Wall
    presets.push_back({
        "HyperSaw Sub Wall", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 2.0f }, { "wavePos", 0.28f },
            { "hypersaw_enable", 1.0f }, { "hypersaw_density", 7.0f }, { "hypersaw_detune", 0.32f }, { "hypersaw_sub_mix", 0.55f },
            { "unisonSpread", 0.80f }, { "osc2Mix", 0.68f }, { "osc2Semi", -12.0f }, { "osc2Fine", 9.0f },
            { "subMix", 0.68f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.06f },
            { "filter1Model", 6.0f }, { "filter1Cutoff", 720.0f }, { "filter1Res", 0.34f }, { "filter1EnvAmt", 0.62f }, { "filter1Drive", 0.56f },
            { "characterMode", 2.0f }, { "analogBoost", 0.52f }, { "eqLowGain", 4.0f },
            { "env1A", 0.002f }, { "env1D", 0.360f }, { "env1S", 0.78f }, { "env1R", 0.140f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.60f },
            { "mod2Src", 12.0f }, { "mod2Dst", 5.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 93.0f },
            { "chorusMix", 0.18f }, { "reverbMix", 0.10f }
        }
    });

    // 218: Midtempo Cyber Saw
    presets.push_back({
        "Midtempo Cyber Saw", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 2.0f }, { "wavePos", 0.52f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.62f },
            { "osc2Mix", 0.76f }, { "osc2Semi", -12.0f }, { "osc2Fine", -9.0f },
            { "osc3Mix", 0.46f }, { "osc3_mode", 2.0f }, { "osc3Semi", 0.0f }, { "osc3Fine", 11.0f },
            { "subMix", 0.70f }, { "subShape", 2.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.76f },
            { "filter1Model", 15.0f }, { "filter1Cutoff", 620.0f }, { "filter1Res", 0.52f }, { "filter1EnvAmt", 0.70f }, { "filter1Drive", 0.72f },
            { "distortionType", 4.0f }, { "distortionIntensity", 0.58f }, { "eqLowGain", 4.5f },
            { "env1A", 0.002f }, { "env1D", 0.300f }, { "env1S", 0.64f }, { "env1R", 0.120f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.62f },
            { "mod2Src", 7.0f },  { "mod2Dst", 11.0f }, { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 42.0f },
            { "reverbMix", 0.08f }
        }
    });

    // 219: Dub Sub Filter Bounce
    presets.push_back({
        "Dub Sub Filter Bounce", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.18f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.48f }, { "osc2Semi", -12.0f }, { "osc2Fine", 3.0f },
            { "subMix", 0.86f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.10f }, { "osc_punch", 0.66f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 290.0f }, { "filter1Res", 0.48f }, { "filter1EnvAmt", 0.54f }, { "filter1Drive", 0.42f },
            { "lfo1Wave", 0.0f }, { "lfo1Sync", 1.0f }, { "lfo1Div", 6.0f },
            { "env1A", 0.002f }, { "env1D", 0.460f }, { "env1S", 0.76f }, { "env1R", 0.160f },
            { "mod1Src", 4.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.56f },
            { "mod2Src", 11.0f }, { "mod2Dst", 10.0f }, { "mod2Amt", 0.38f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "delayMix", 0.20f }, { "delayTime", 360.0f }, { "reverbMix", 0.08f }
        }
    });

    // =========================================================================
    // PART B: 30 SYNTHWAVE (ARPS, DETUNED HOOKS, PUNCHY BASS & ANALOG-HYBRID PADS)
    // =========================================================================

    // 220: Outrun Neon Arp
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

    // 221: Sunset Highway Pad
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

    // 222: Chrome Velocity Lead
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

    // 223: Darkwave Octave Pulse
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

    // 224: VHS Tape Brass Poly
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

    // 225: Midnight Pluck Sequencer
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

    // 226: Cyber Grid Chords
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

    // 227: Starlight Glass Hook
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

    // 228: Retrowave Sub Bass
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

    // 229: Mirage Chorus Strings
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

    // 230: Neon Blade Lead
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

    // 231: Laser Grid Gate Arp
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

    // 232: Dusk FM Rhodes
    presets.push_back({
        "Dusk FM Rhodes", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 8.0f }, { "wavePos", 0.32f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.40f }, { "osc2Semi", 12.0f }, { "osc2Fine", 3.0f },
            { "osc3Mix", 0.32f }, { "osc3_mode", 5.0f }, { "osc3Semi", 0.0f },
            { "osc_fm_mode", 0.0f }, { "osc_fm_amount", 0.32f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 4200.0f }, { "filter1Res", 0.14f }, { "filter1EnvAmt", 0.36f },
            { "env1A", 0.001f }, { "env1D", 1.650f }, { "env1S", 0.16f }, { "env1R", 0.900f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.54f },
            { "mod2Src", 11.0f }, { "mod2Dst", 18.0f }, { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.48f }, { "delayMix", 0.18f }, { "reverbMix", 0.34f }
        }
    });

    // 233: Midnight Drift Pad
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

    // 234: Synthwave Brass Stab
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

    // 235: Horizon Sequence Lead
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

    // 236: Electric Palm Pluck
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

    // 237: SubZero Synth Bass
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

    // 238: Aurora Analog Sweep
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

    // 239: Turbo 80s Lead Hook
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

    // --- 10 NEW SYNTHWAVE PRESETS (240-249) ---

    // 240: Miami Nights Juno Pad
    presets.push_back({
        "Miami Nights Juno Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.26f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.84f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 0.0f }, { "osc2Fine", -7.0f },
            { "subMix", 0.32f }, { "subShape", 2.0f }, { "vintageDrift", 0.56f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 1950.0f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.32f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.30f },
            { "env1A", 0.420f }, { "env1D", 1.250f }, { "env1S", 0.84f }, { "env1R", 1.500f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.42f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.62f }, { "chorusRate", 0.48f }, { "chorusDepth", 0.68f },
            { "delayMix", 0.22f }, { "reverbMix", 0.42f }, { "reverbDecay", 4.2f }
        }
    });

    // 241: Nightcall Rolling Bass
    presets.push_back({
        "Nightcall Rolling Bass", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 5.0f }, { "wavePos", 0.30f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.42f },
            { "osc2Mix", 0.72f }, { "osc2Semi", -12.0f }, { "osc2Fine", 6.0f },
            { "subMix", 0.66f }, { "subShape", 0.0f }, { "osc_punch", 0.68f }, { "vintageDrift", 0.38f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 540.0f }, { "filter1Res", 0.38f }, { "filter1EnvAmt", 0.66f }, { "filter1Drive", 0.44f },
            { "arpMode", 1.0f }, { "arpRate", 3.0f }, { "arpOctaves", 1.0f }, { "arpNoteLength", 0.52f },
            { "env1A", 0.001f }, { "env1D", 0.230f }, { "env1S", 0.26f }, { "env1R", 0.100f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.54f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.16f }, { "delayMix", 0.18f }, { "delayTime", 290.0f }, { "reverbMix", 0.12f }
        }
    });

    // 242: Arcade FM Bell Pluck
    presets.push_back({
        "Arcade FM Bell Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 8.0f }, { "wavePos", 0.38f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.12f }, { "unisonSpread", 0.76f },
            { "osc2Mix", 0.58f }, { "osc2Semi", 12.0f }, { "osc2Fine", 4.0f },
            { "osc3Mix", 0.34f }, { "osc3_mode", 5.0f }, { "osc3Semi", 19.0f },
            { "osc_fm_mode", 0.0f }, { "osc_fm_amount", 0.42f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 3800.0f }, { "filter1Res", 0.18f }, { "filter1EnvAmt", 0.48f },
            { "env1A", 0.001f }, { "env1D", 0.520f }, { "env1S", 0.06f }, { "env1R", 0.460f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.50f },
            { "mod2Src", 11.0f }, { "mod2Dst", 2.0f },  { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.38f }, { "delayMix", 0.36f }, { "delayTime", 345.0f }, { "reverbMix", 0.38f }
        }
    });

    // 243: Laser Sax Synth Lead
    presets.push_back({
        "Laser Sax Synth Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.44f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.64f },
            { "osc2Mix", 0.68f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f },
            { "monoMode", 1.0f }, { "portamentoTime", 0.13f }, { "vintageDrift", 0.44f },
            { "filter1Model", 2.0f }, { "semMorph", 0.18f }, { "filter1Cutoff", 2400.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.50f }, { "filter1Drive", 0.34f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.4f },
            { "env1A", 0.018f }, { "env1D", 0.420f }, { "env1S", 0.82f }, { "env1R", 0.280f },
            { "mod1Src", 8.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.18f },
            { "mod2Src", 9.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.44f },
            { "mod3Src", 11.0f }, { "mod3Dst", 9.0f },  { "mod3Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.32f }, { "delayMix", 0.32f }, { "delayTime", 360.0f }, { "reverbMix", 0.36f }
        }
    });

    // 244: VHS Cassette Keys
    presets.push_back({
        "VHS Cassette Keys", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 8.0f }, { "wavePos", 0.30f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.72f },
            { "osc2Mix", 0.58f }, { "osc2Semi", 0.0f }, { "osc2Fine", -9.0f },
            { "sat_lofi_mode", 5.0f }, { "sat_lofi_amount", 0.26f }, { "vintageDrift", 0.68f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 1750.0f }, { "filter1Res", 0.20f }, { "filter1EnvAmt", 0.42f },
            { "lfo1Wave", 6.0f }, { "lfo1Rate", 0.85f },
            { "env1A", 0.008f }, { "env1D", 0.850f }, { "env1S", 0.34f }, { "env1R", 0.560f },
            { "mod1Src", 4.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.04f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.48f }, { "delayMix", 0.24f }, { "delayTime", 355.0f }, { "reverbMix", 0.38f }
        }
    });

    // 245: Neon Skyline Brass
    presets.push_back({
        "Neon Skyline Brass", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.34f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.82f },
            { "osc2Mix", 0.78f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.0f },
            { "osc3Mix", 0.36f }, { "osc3_mode", 2.0f }, { "osc3Semi", -12.0f },
            { "vintageDrift", 0.52f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 1620.0f }, { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.56f }, { "filter1Drive", 0.32f },
            { "env1A", 0.045f }, { "env1D", 0.620f }, { "env1S", 0.76f }, { "env1R", 0.440f },
            { "env2A", 0.060f }, { "env2D", 0.540f }, { "env2S", 0.52f }, { "env2R", 0.360f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.52f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.44f }, { "delayMix", 0.22f }, { "reverbMix", 0.38f }, { "reverbDecay", 4.0f }
        }
    });

    // 246: Autobahn 16th Arp
    presets.push_back({
        "Autobahn 16th Arp", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 5.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.74f },
            { "osc2Mix", 0.68f }, { "osc2Semi", -12.0f }, { "osc2Fine", 7.0f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1520.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.60f },
            { "arpMode", 3.0f }, { "arpRate", 4.0f }, { "arpOctaves", 2.0f }, { "arpNoteLength", 0.44f },
            { "env1A", 0.001f }, { "env1D", 0.195f }, { "env1S", 0.12f }, { "env1R", 0.130f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.56f },
            { "mod2Src", 12.0f }, { "mod2Dst", 19.0f }, { "mod2Amt", 0.38f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.34f }, { "delayMix", 0.36f }, { "delayTime", 310.0f }, { "reverbMix", 0.28f }
        }
    });

    // 247: Chrome Horizon Poly
    presets.push_back({
        "Chrome Horizon Poly", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 7.0f }, { "wavePos", 0.38f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.20f }, { "unisonSpread", 0.80f },
            { "osc2Mix", 0.66f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
            { "vintageDrift", 0.46f },
            { "filter1Model", 6.0f }, { "filter1Cutoff", 2150.0f }, { "filter1Res", 0.26f }, { "filter1EnvAmt", 0.48f },
            { "env1A", 0.008f }, { "env1D", 0.720f }, { "env1S", 0.48f }, { "env1R", 0.540f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.50f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.44f }, { "delayMix", 0.26f }, { "reverbMix", 0.36f }
        }
    });

    // 248: Retro Sync Scream Lead
    presets.push_back({
        "Retro Sync Scream Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.44f },
            { "oscSync", 1.0f }, { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.68f },
            { "osc2Mix", 0.72f }, { "osc2Semi", 7.0f }, { "osc2Fine", 8.0f },
            { "monoMode", 1.0f }, { "portamentoTime", 0.09f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 3100.0f }, { "filter1Res", 0.34f }, { "filter1EnvAmt", 0.52f }, { "filter1Drive", 0.38f },
            { "env1A", 0.002f }, { "env1D", 0.340f }, { "env1S", 0.82f }, { "env1R", 0.240f },
            { "env2A", 0.004f }, { "env2D", 0.420f }, { "env2S", 0.18f }, { "env2R", 0.220f },
            { "mod1Src", 2.0f },  { "mod1Dst", 3.0f },  { "mod1Amt", 0.44f },
            { "mod2Src", 8.0f },  { "mod2Dst", 3.0f },  { "mod2Amt", 0.52f },
            { "mod3Src", 11.0f }, { "mod3Dst", 9.0f },  { "mod3Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.30f }, { "delayMix", 0.30f }, { "delayTime", 330.0f }, { "reverbMix", 0.30f }
        }
    });

    // 249: Dreamwave Lush Strings
    presets.push_back({
        "Dreamwave Lush Strings", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 7.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.90f },
            { "osc2Mix", 0.72f }, { "osc2Semi", 12.0f }, { "osc2Fine", -8.0f },
            { "vintageDrift", 0.54f }, { "voiceSpread", 0.82f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 2350.0f }, { "filter1Res", 0.20f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.28f },
            { "env1A", 0.560f }, { "env1D", 1.500f }, { "env1S", 0.84f }, { "env1R", 1.900f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.46f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.58f }, { "delayMix", 0.28f }, { "delayTime", 390.0f },
            { "reverbMix", 0.48f }, { "reverbDecay", 5.2f }
        }
    });

    // =========================================================================
    // PART C: 30 EVOLVING AMBIENT & CINEMATIC (VECTOR/CHOIR PADS, DRONES, RISERS & SFX)
    // =========================================================================

    // 250: Vector Cathedral Choir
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

    // 251: Apocalyptic Pitch Riser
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

    // 252: Titan Horn Braam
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

    // 253: Spectral Grain Cloud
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

    // 254: Void Pulse Drone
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

    // 255: Solaris Shimmer Pad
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

    // 256: Sci-Fi Telemetry Ping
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

    // 257: Subterranean Boom Hit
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
            { "xmodEnv2Pitch", 0.88f },
            { "mod1Src", 2.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.88f },
            { "mod2Src", 11.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.50f },
            { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.44f }, { "reverbDecay", 6.2f }
        }
    });

    // 258: Echoing Vocal Formant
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

    // 259: Cryo Phase Drift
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

    // 260: Dark Matter Swell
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

    // 261: Event Horizon Drone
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

    // 262: Warp Vortex SFX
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

    // 263: Harmonic Glass Bells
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

    // 264: Abyssal Sonar Pulse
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

    // 265: Nebula Choir Pad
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

    // 266: Gravity Drop Downer
    presets.push_back({
        "Gravity Drop Downer", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.46f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.82f },
            { "osc2Mix", 0.68f }, { "osc2Semi", 12.0f },
            { "filter1Model", 15.0f }, { "filter1Cutoff", 4600.0f }, { "filter1Res", 0.82f }, { "filter1EnvAmt", 0.72f }, { "filter1Drive", 0.52f },
            { "env1A", 0.005f }, { "env1D", 2.100f }, { "env1S", 0.0f }, { "env1R", 1.300f },
            { "env2A", 0.005f }, { "env2D", 1.800f }, { "env2S", 0.0f }, { "env2R", 1.100f },
            { "xmodEnv2Pitch", 0.90f },
            { "mod1Src", 2.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.90f },
            { "mod2Src", 2.0f },  { "mod2Dst", 3.0f },  { "mod2Amt", 0.86f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "delayMix", 0.40f }, { "delayTime", 350.0f }, { "delayFeedback", 0.52f }, { "reverbMix", 0.50f }, { "reverbDecay", 6.2f }
        }
    });

    // 267: Sub-Zero Wind Storm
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

    // 268: Tectonic Brass Impact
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

    // 269: Astral Vector Horizon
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

    // --- 10 NEW EVOLVING AMBIENT PRESETS (270-279) ---

    // 270: Glacial Shimmer Mist
    presets.push_back({
        "Glacial Shimmer Mist", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 15.0f }, { "wavePos", 0.40f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.26f }, { "unisonSpread", 0.94f },
            { "osc2Mix", 0.64f }, { "osc2Semi", 12.0f }, { "osc2Fine", 9.0f },
            { "osc3Mix", 0.38f }, { "osc3_mode", 5.0f }, { "osc3Semi", 24.0f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 2900.0f }, { "filter1Res", 0.24f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.12f }, { "lfo2Wave", 6.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.09f },
            { "env1A", 1.250f }, { "env1D", 2.400f }, { "env1S", 0.84f }, { "env1R", 3.600f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.60f },
            { "mod2Src", 5.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.36f },
            { "mod3Src", 11.0f }, { "mod3Dst", 21.0f }, { "mod3Amt", 0.32f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.52f }, { "delayMix", 0.42f }, { "delayTime", 520.0f }, { "delayFeedback", 0.54f },
            { "reverbType", 3.0f }, { "reverbMix", 0.66f }, { "reverbDecay", 10.4f }, { "reverbSize", 2.2f }
        }
    });

    // 271: Bioluminescent Reef
    presets.push_back({
        "Bioluminescent Reef", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.46f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.20f }, { "unisonSpread", 0.90f },
            { "osc2Mix", 0.62f }, { "osc2Semi", 7.0f }, { "osc2Fine", -7.0f },
            { "osc3Mix", 0.34f }, { "osc3_mode", 4.0f }, { "osc3Semi", 12.0f },
            { "filter1Model", 2.0f }, { "semMorph", 0.24f }, { "filter1Cutoff", 1850.0f }, { "filter1Res", 0.34f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.14f }, { "lfo2Wave", 1.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.18f },
            { "env1A", 1.050f }, { "env1D", 2.200f }, { "env1S", 0.82f }, { "env1R", 3.200f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.58f },
            { "mod2Src", 5.0f },  { "mod2Dst", 12.0f }, { "mod2Amt", 0.44f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "phaserMix", 0.32f }, { "phaserRate", 0.18f }, { "delayMix", 0.38f }, { "delayTime", 470.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.62f }, { "reverbDecay", 9.2f }
        }
    });

    // 272: Deep Space Tape Loop
    presets.push_back({
        "Deep Space Tape Loop", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.34f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.68f }, { "osc2Semi", -12.0f }, { "osc2Fine", 11.0f },
            { "vintageDrift", 0.72f }, { "sat_lofi_mode", 5.0f }, { "sat_lofi_amount", 0.28f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 1450.0f }, { "filter1Res", 0.28f },
            { "lfo1Wave", 6.0f }, { "lfo1Rate", 0.35f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.10f },
            { "env1A", 1.150f }, { "env1D", 2.300f }, { "env1S", 0.84f }, { "env1R", 3.400f },
            { "mod1Src", 4.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.05f },
            { "mod2Src", 5.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "delay_tape_mode", 1.0f }, { "delayMix", 0.46f }, { "delayTime", 560.0f }, { "delayFeedback", 0.62f },
            { "reverbType", 3.0f }, { "reverbMix", 0.60f }, { "reverbDecay", 8.8f }
        }
    });

    // 273: Harmonic Solstice Drone
    presets.push_back({
        "Harmonic Solstice Drone", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.44f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.92f },
            { "osc2Mix", 0.68f }, { "osc2Semi", 7.0f }, { "osc2Fine", 6.0f },
            { "osc3Mix", 0.42f }, { "osc3_mode", 5.0f }, { "osc3Semi", -12.0f },
            { "subMix", 0.44f }, { "subShape", 0.0f },
            { "filter1Model", 4.0f }, { "filter1Cutoff", 1680.0f }, { "filter1Res", 0.26f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.09f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.14f },
            { "env1A", 1.400f }, { "env1D", 2.600f }, { "env1S", 0.88f }, { "env1R", 3.800f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.62f },
            { "mod2Src", 5.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.40f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.48f }, { "delayMix", 0.34f }, { "reverbType", 3.0f }, { "reverbMix", 0.64f }, { "reverbDecay", 10.0f }
        }
    });

    // 274: Monsoon Glass Swell
    presets.push_back({
        "Monsoon Glass Swell", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 11.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.90f },
            { "osc2Mix", 0.60f }, { "osc2Semi", 12.0f }, { "osc2Fine", -9.0f },
            { "noiseLevel", 0.24f }, { "noiseColor", 0.68f },
            { "filter1Model", 9.0f }, { "filter1Cutoff", 2400.0f }, { "filter1Res", 0.30f },
            { "lfo1Wave", 1.0f }, { "lfo1Rate", 0.15f }, { "lfo2Wave", 6.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.20f },
            { "env1A", 1.100f }, { "env1D", 2.200f }, { "env1S", 0.82f }, { "env1R", 3.200f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.56f },
            { "mod2Src", 5.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.42f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.46f }, { "delayMix", 0.40f }, { "delayTime", 480.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.64f }, { "reverbDecay", 9.6f }, { "reverbSize", 2.1f }
        }
    });

    // 275: Sub-Orbital Choir Drift
    presets.push_back({
        "Sub-Orbital Choir Drift", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 1.0f }, { "wavePos", 0.50f },
            { "wt_formant_shift", 0.22f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.92f },
            { "osc2Mix", 0.68f }, { "osc2Semi", 0.0f }, { "osc2Fine", -8.0f },
            { "osc3Mix", 0.38f }, { "osc3_mode", 4.0f }, { "osc3Semi", 12.0f }, { "characterMode", 3.0f },
            { "filter1Model", 8.0f }, { "filterRouting", 1.0f },
            { "filter1Cutoff", 1550.0f }, { "filter1Res", 0.40f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 2300.0f }, { "filter2Res", 0.46f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.13f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.17f },
            { "env1A", 0.950f }, { "env1D", 2.000f }, { "env1S", 0.86f }, { "env1R", 3.000f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.58f },
            { "mod2Src", 5.0f },  { "mod2Dst", 13.0f }, { "mod2Amt", 0.46f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.50f }, { "reverbType", 3.0f }, { "reverbMix", 0.62f }, { "reverbDecay", 9.0f }
        }
    });

    // 276: Obsidian Pulse Atmos
    presets.push_back({
        "Obsidian Pulse Atmos", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 2.0f }, { "wavePos", 0.42f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.26f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.72f }, { "osc2Semi", -12.0f }, { "osc2Fine", 10.0f },
            { "subMix", 0.58f }, { "subShape", 0.0f },
            { "filter1Model", 14.0f }, { "filter1Cutoff", 960.0f }, { "filter1Res", 0.42f }, { "filter1Drive", 0.44f },
            { "lfo1Wave", 0.0f }, { "lfo1Sync", 1.0f }, { "lfo1Div", 2.0f },
            { "lfo2Wave", 6.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.16f },
            { "env1A", 1.000f }, { "env1D", 2.200f }, { "env1S", 0.84f }, { "env1R", 3.000f },
            { "mod1Src", 4.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.52f },
            { "mod2Src", 5.0f },  { "mod2Dst", 2.0f },  { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f },
            { "phaserMix", 0.36f }, { "delayMix", 0.36f }, { "delayTime", 500.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.62f }, { "reverbDecay", 9.4f }
        }
    });

    // 277: Prism Crystal Harp Pad
    presets.push_back({
        "Prism Crystal Harp Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.44f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.90f },
            { "osc2Mix", 0.60f }, { "osc2Semi", 12.0f }, { "osc2Fine", 7.0f },
            { "osc3Mix", 0.36f }, { "osc3_mode", 5.0f }, { "osc3Semi", 19.0f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 3400.0f }, { "filter1Res", 0.22f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.18f }, { "lfo2Wave", 1.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.11f },
            { "env1A", 0.680f }, { "env1D", 1.900f }, { "env1S", 0.80f }, { "env1R", 2.900f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.54f },
            { "mod2Src", 5.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.36f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.48f }, { "delayMix", 0.42f }, { "delayTime", 440.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.64f }, { "reverbDecay", 9.2f }, { "reverbSize", 2.0f }
        }
    });

    // 278: Aether Wind Chimes
    presets.push_back({
        "Aether Wind Chimes", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 10.0f }, { "wavePos", 0.42f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.90f },
            { "osc2Mix", 0.56f }, { "osc2Semi", 19.0f }, { "osc2Fine", 9.0f },
            { "ringModMix", 0.22f }, { "noiseLevel", 0.18f }, { "noiseColor", 0.82f },
            { "filter1Model", 4.0f }, { "filter1Cutoff", 3800.0f }, { "filter1Res", 0.36f },
            { "arpMode", 4.0f }, { "arpRate", 2.0f }, { "arpOctaves", 2.0f }, { "arpNoteLength", 0.68f },
            { "env1A", 0.012f }, { "env1D", 1.200f }, { "env1S", 0.12f }, { "env1R", 2.200f },
            { "mod1Src", 11.0f }, { "mod1Dst", 2.0f },  { "mod1Amt", 0.50f },
            { "mod2Src", 12.0f }, { "mod2Dst", 19.0f }, { "mod2Amt", 0.42f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "delayMix", 0.50f }, { "delayTime", 510.0f }, { "delayFeedback", 0.60f },
            { "reverbType", 3.0f }, { "reverbMix", 0.68f }, { "reverbDecay", 10.6f }, { "reverbSize", 2.2f }
        }
    });

    // 279: Infinite Horizon Drift
    presets.push_back({
        "Infinite Horizon Drift", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.38f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.26f }, { "unisonSpread", 0.94f },
            { "osc2Mix", 0.70f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.0f },
            { "osc3Mix", 0.40f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "vintageDrift", 0.54f }, { "voiceSpread", 0.86f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 2100.0f }, { "filter1Res", 0.24f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.08f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.13f },
            { "env1A", 1.500f }, { "env1D", 2.800f }, { "env1S", 0.86f }, { "env1R", 4.200f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.64f },
            { "mod2Src", 5.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.42f },
            { "mod3Src", 11.0f }, { "mod3Dst", 21.0f }, { "mod3Amt", 0.36f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.52f }, { "delayMix", 0.38f }, { "delayTime", 540.0f },
            { "reverbType", 3.0f }, { "reverbMix", 0.66f }, { "reverbDecay", 11.2f }, { "reverbSize", 2.3f }
        }
    });
}

} // namespace Redtails::Synth