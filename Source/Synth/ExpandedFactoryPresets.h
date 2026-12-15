#pragma once
#include <JuceHeader.h>
#include <vector>
#include <map>

namespace Redtails::Synth {

// =============================================================================
// HyperION16 Expanded Factory Preset Bank (+60 Presets -> 130 Total)
//   Part A (70-93)  : 24 Famous Song Patches (Leads, Bass, Pads, Brass, Arps)
//   Part B (94-117) : 24 Reference-Synth Studio Staples (5 Built-In Banks)
//   Part C (118-129): 12 Sample-Free Synthesized Drums & Percussion
//
// Mod Sources: 0=Off, 1=Env1, 2=Env2, 3=Env3, 4=LFO1, 5=LFO2, 6=LFO3,
//              7=Vel, 8=ModWheel, 9=AT, 10=KeyTrack, 11=Anim1, 12=Anim2
// Mod Dests:   0=Off, 1=Osc1Pitch, 2=Osc1WavePos, 3=Osc2Pitch, 4=Osc3Pitch,
//              5=UnisonDetune, 6=Osc2Mix, 7=Osc3Mix, 8=SubMix, 9=F1Cutoff,
//              10=F1Res, 11=F1Drive, 12=SEMMorph, 13=F2Cutoff, 14=F2Res,
//              15=VoiceSpread, 16=LFO1Rate, 17=LFO2Rate, 18=ChorusMix,
//              19=DelayMix, 20=PhaserMix, 21=ReverbMix, 22=MasterGain
// =============================================================================

inline void appendExpandedFactoryPresets(std::vector<FactoryPreset>& presets)
{
    presets.reserve(presets.size() + 60);

    // =========================================================================
    // PART A: 24 FAMOUS SONG PATCHES
    // =========================================================================

    // 70: OB-Xa Jump Brass ("Jump" - Van Halen)
    presets.push_back({
        "OB-Xa Jump Brass", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.20f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.58f },
            { "osc2Mix", 0.85f }, { "osc2Semi", 0.0f }, { "osc2Fine", 14.0f }, { "osc3Mix", 0.0f }, { "osc3_mode", 0.0f },
            { "filter1Model", 4.0f }, { "filterRouting", 0.0f },
            { "filter1Cutoff", 3800.0f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.42f }, { "filter1Drive", 0.26f },
            { "vintageDrift", 0.42f }, { "voiceSpread", 0.60f },
            { "env1A", 0.012f }, { "env1D", 0.380f }, { "env1S", 0.74f }, { "env1R", 0.190f },
            { "env2A", 0.015f }, { "env2D", 0.340f }, { "env2S", 0.64f }, { "env2R", 0.200f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.48f },
            { "mod2Src", 8.0f },  { "mod2Dst", 1.0f }, { "mod2Amt", 0.14f },
            { "mod3Src", 7.0f },  { "mod3Dst", 9.0f }, { "mod3Amt", 0.32f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 93.0f },
            { "chorusMix", 0.30f }, { "delayMix", 0.08f }, { "reverbMix", 0.18f }, { "reverbDecay", 1.4f }
        }
    });

    // 71: A-Ha Bright Lead ("Take On Me" - a-ha)
    presets.push_back({
        "A-Ha Bright Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 5.0f }, { "wavePos", 0.30f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.50f },
            { "osc2Mix", 0.55f }, { "osc2Semi", 12.0f }, { "osc2Fine", 7.0f },
            { "osc3Mix", 0.30f }, { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f }, { "osc3Fine", -6.0f },
            { "subMix", 0.32f }, { "subShape", 2.0f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 9200.0f }, { "filter1Res", 0.18f }, { "filter1EnvAmt", 0.35f },
            { "env1A", 0.002f }, { "env1D", 0.240f }, { "env1S", 0.42f }, { "env1R", 0.160f },
            { "env2A", 0.002f }, { "env2D", 0.200f }, { "env2S", 0.30f }, { "env2R", 0.150f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.38f },
            { "mod2Src", 8.0f },  { "mod2Dst", 1.0f }, { "mod2Amt", 0.18f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.36f }, { "delayMix", 0.18f }, { "delayTime", 280.0f }, { "reverbMix", 0.24f }
        }
    });

    // 72: OB-X Sync Riff ("Sweet Dreams" - Eurythmics)
    presets.push_back({
        "OB-X Sync Riff", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.38f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.65f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.0f },
            { "osc3Mix", 0.25f }, { "osc3_mode", 2.0f }, { "osc3Semi", 0.0f }, { "xmodOsc3Pitch", 0.22f },
            { "filter1Model", 2.0f }, { "semMorph", 0.22f }, { "filter1Cutoff", 1650.0f }, { "filter1Res", 0.48f }, { "filter1EnvAmt", 0.56f },
            { "characterMode", 2.0f }, { "analogBoost", 0.30f },
            { "env1A", 0.002f }, { "env1D", 0.290f }, { "env1S", 0.22f }, { "env1R", 0.120f },
            { "env2A", 0.002f }, { "env2D", 0.260f }, { "env2S", 0.15f }, { "env2R", 0.110f },
            { "mod1Src", 11.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.45f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.40f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 17.0f },
            { "chorusMix", 0.18f }, { "delayMix", 0.16f }, { "reverbMix", 0.18f }
        }
    });

    // 73: Virus HyperSaw Anthem ("Sandstorm" - Darude)
    presets.push_back({
        "Virus HyperSaw Anthem", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.40f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.42f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.80f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.0f },
            { "osc3Mix", 0.30f }, { "osc3_mode", 2.0f }, { "osc3Semi", 12.0f },
            { "filter1Model", 6.0f }, { "filterRouting", 0.0f },
            { "filter1Cutoff", 6400.0f }, { "filter1Res", 0.25f }, { "filter1EnvAmt", 0.38f }, { "filter1Drive", 0.28f },
            { "filter2Mode", 2.0f }, { "filter2Cutoff", 190.0f }, { "filter2Res", 0.15f },
            { "characterMode", 3.0f }, { "eqHighGain", 3.0f },
            { "env1A", 0.001f }, { "env1D", 0.150f }, { "env1S", 0.18f }, { "env1R", 0.095f },
            { "env2A", 0.001f }, { "env2D", 0.140f }, { "env2S", 0.12f }, { "env2R", 0.090f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.50f },
            { "mod2Src", 12.0f }, { "mod2Dst", 5.0f }, { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.24f }, { "delayMix", 0.34f }, { "delayTime", 330.0f }, { "delayFeedback", 0.40f }, { "reverbMix", 0.22f }
        }
    });

    // 74: Midnight Synthwave Hook ("Blinding Lights" - The Weeknd)
    presets.push_back({
        "Midnight Synthwave Hook", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 7.0f }, { "wavePos", 0.24f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.20f }, { "unisonSpread", 0.65f },
            { "osc2Mix", 0.65f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.0f },
            { "osc3Mix", 0.28f }, { "osc3_mode", 2.0f }, { "osc3Semi", 12.0f },
            { "filter1Model", 4.0f }, { "filter1Cutoff", 4600.0f }, { "filter1Res", 0.30f }, { "filter1EnvAmt", 0.44f },
            { "vintageDrift", 0.40f },
            { "env1A", 0.004f }, { "env1D", 0.280f }, { "env1S", 0.56f }, { "env1R", 0.170f },
            { "env2A", 0.004f }, { "env2D", 0.260f }, { "env2S", 0.44f }, { "env2R", 0.160f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.45f },
            { "mod2Src", 8.0f },  { "mod2Dst", 1.0f }, { "mod2Amt", 0.16f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.42f }, { "delayMix", 0.28f }, { "delayTime", 350.0f }, { "reverbMix", 0.26f }
        }
    });

    // 75: M83 Formant Hook ("Midnight City" - M83)
    presets.push_back({
        "M83 Formant Hook", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 6.0f }, { "wavePos", 0.58f },
            { "wt_formant_shift", 0.25f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.28f }, { "unisonSpread", 0.78f },
            { "osc2Mix", 0.72f }, { "osc2Semi", 0.0f }, { "osc2Fine", 11.0f },
            { "osc3Mix", 0.22f }, { "osc3_mode", 1.0f }, { "osc3Semi", 12.0f },
            { "filter1Model", 9.0f }, { "filterRouting", 1.0f },
            { "filter1Cutoff", 3200.0f }, { "filter1Res", 0.34f }, { "filter1EnvAmt", 0.48f }, { "filter1Drive", 0.38f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 1450.0f }, { "filter2Res", 0.58f }, { "f2EnvAmt", 0.45f },
            { "distortionType", 2.0f }, { "distortionIntensity", 0.32f },
            { "env1A", 0.015f }, { "env1D", 0.340f }, { "env1S", 0.48f }, { "env1R", 0.220f },
            { "env2A", 0.012f }, { "env2D", 0.300f }, { "env2S", 0.35f }, { "env2R", 0.200f },
            { "mod1Src", 2.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.42f },
            { "mod2Src", 11.0f }, { "mod2Dst", 13.0f }, { "mod2Amt", 0.55f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.32f }, { "delayMix", 0.26f }, { "reverbMix", 0.36f }, { "reverbDecay", 3.6f }
        }
    });

    // 76: 303 Acid Lead ("Da Funk" - Daft Punk)
    presets.push_back({
        "303 Acid Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.22f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.0f }, { "osc3Mix", 0.0f },
            { "subMix", 0.30f }, { "subShape", 2.0f },
            { "monoMode", 1.0f }, { "portamentoTime", 0.24f },
            { "filter1Model", 6.0f }, { "filter1Cutoff", 540.0f }, { "filter1Res", 0.82f }, { "filter1EnvAmt", 0.78f }, { "filter1Drive", 0.62f },
            { "distortionType", 4.0f }, { "distortionIntensity", 0.52f },
            { "env1A", 0.001f }, { "env1D", 0.260f }, { "env1S", 0.34f }, { "env1R", 0.080f },
            { "env2A", 0.001f }, { "env2D", 0.190f }, { "env2S", 0.0f },  { "env2R", 0.080f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.55f },
            { "mod2Src", 11.0f }, { "mod2Dst", 10.0f }, { "mod2Amt", 0.35f },
            { "mod3Src", 12.0f }, { "mod3Dst", 11.0f }, { "mod3Amt", 0.45f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.16f }, { "reverbMix", 0.10f }
        }
    });

    // 77: Oxygene Wind Lead ("Oxygene Pt. 4" - Jean-Michel Jarre)
    presets.push_back({
        "Oxygene Wind Lead", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 5.0f }, { "wavePos", 0.35f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.30f }, { "osc2Semi", 12.0f }, { "osc2Fine", 4.0f },
            { "noiseLevel", 0.22f }, { "noiseColor", 0.32f },
            { "filter1Model", 13.0f }, { "filterRouting", 2.0f },
            { "filter1Cutoff", 2200.0f }, { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.25f },
            { "filter2Mode", 1.0f }, { "filter2Cutoff", 1100.0f }, { "filter2Res", 0.62f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 5.2f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.18f },
            { "env1A", 0.025f }, { "env1D", 0.400f }, { "env1S", 0.82f }, { "env1R", 0.450f },
            { "mod1Src", 4.0f }, { "mod1Dst", 1.0f },  { "mod1Amt", 0.08f },
            { "mod2Src", 5.0f }, { "mod2Dst", 13.0f }, { "mod2Amt", 0.58f },
            { "mod3Src", 8.0f }, { "mod3Dst", 1.0f },  { "mod3Amt", 0.20f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "phaserMix", 0.42f }, { "phaserRate", 0.28f }, { "delayMix", 0.34f }, { "delayTime", 420.0f }, { "reverbMix", 0.36f }
        }
    });

    // 78: Thriller Rubber Bass ("Thriller" - Michael Jackson)
    presets.push_back({
        "Thriller Rubber Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 14.0f }, { "wavePos", 0.18f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.72f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.0f },
            { "osc3Mix", 0.0f }, { "subMix", 0.58f }, { "subShape", 2.0f },
            { "monoMode", 1.0f }, { "osc_punch", 0.48f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 310.0f }, { "filter1Res", 0.56f }, { "filter1EnvAmt", 0.68f }, { "filter1Drive", 0.34f },
            { "characterMode", 1.0f }, { "analogBoost", 0.52f }, { "eqLowGain", 3.5f },
            { "env1A", 0.002f }, { "env1D", 0.280f }, { "env1S", 0.36f }, { "env1R", 0.095f },
            { "env2A", 0.003f }, { "env2D", 0.210f }, { "env2S", 0.10f }, { "env2R", 0.085f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.52f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.06f }
        }
    });

    // 79: Monday Octave Bass ("Blue Monday" - New Order)
    presets.push_back({
        "Monday Octave Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.25f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.78f }, { "osc2Semi", -12.0f }, { "osc2Fine", 4.0f },
            { "subMix", 0.55f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 420.0f }, { "filter1Res", 0.42f }, { "filter1EnvAmt", 0.64f }, { "filter1Drive", 0.32f },
            { "arpMode", 1.0f }, { "arpRate", 4.0f }, { "arpOctaves", 2.0f }, { "arpNoteLength", 0.45f },
            { "env1A", 0.001f }, { "env1D", 0.175f }, { "env1S", 0.08f }, { "env1R", 0.070f },
            { "env2A", 0.001f }, { "env2D", 0.160f }, { "env2S", 0.04f }, { "env2R", 0.065f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.55f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f }, { "mod2Amt", 0.38f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.08f }, { "delayMix", 0.12f }, { "reverbMix", 0.08f }
        }
    });

    // 80: Homework Funk Bass ("Around the World" - Daft Punk)
    presets.push_back({
        "Homework Funk Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.32f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.45f }, { "osc2Semi", 0.0f }, { "osc2Fine", -5.0f },
            { "subMix", 0.65f }, { "subShape", 2.0f }, { "monoMode", 1.0f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 380.0f }, { "filter1Res", 0.62f }, { "filter1EnvAmt", 0.65f }, { "filter1Drive", 0.38f },
            { "distortionType", 2.0f }, { "distortionIntensity", 0.28f },
            { "env1A", 0.002f }, { "env1D", 0.195f }, { "env1S", 0.18f }, { "env1R", 0.075f },
            { "env2A", 0.002f }, { "env2D", 0.175f }, { "env2S", 0.05f }, { "env2R", 0.070f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f }, { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.50f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.05f }
        }
    });

    // 81: Industrial Sub Growl ("Closer" - Nine Inch Nails)
    presets.push_back({
        "Industrial Sub Growl", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 3.0f }, { "wavePos", 0.45f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.50f }, { "osc2Semi", -12.0f }, { "osc2Fine", 7.0f },
            { "subMix", 0.80f }, { "subShape", 2.0f }, { "ringModMix", 0.18f }, { "monoMode", 1.0f },
            { "filter1Model", 15.0f }, { "filter1Cutoff", 290.0f }, { "filter1Res", 0.45f }, { "filter1EnvAmt", 0.52f }, { "filter1Drive", 0.68f },
            { "distortionType", 6.0f }, { "distortionIntensity", 0.56f },
            { "env1A", 0.002f }, { "env1D", 0.280f }, { "env1S", 0.50f }, { "env1R", 0.110f },
            { "env2A", 0.002f }, { "env2D", 0.220f }, { "env2S", 0.15f }, { "env2R", 0.090f },
            { "mod1Src", 11.0f }, { "mod1Dst", 11.0f }, { "mod1Amt", 0.52f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 42.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.06f }
        }
    });

    // 82: Moroder Disco Pulse ("I Feel Love" - Donna Summer)
    presets.push_back({
        "Moroder Disco Pulse", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.20f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.55f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.0f },
            { "subMix", 0.60f }, { "subShape", 2.0f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 520.0f }, { "filter1Res", 0.52f }, { "filter1EnvAmt", 0.62f }, { "filter1Drive", 0.34f },
            { "arpMode", 1.0f }, { "arpRate", 4.0f }, { "arpOctaves", 2.0f }, { "arpNoteLength", 0.42f },
            { "env1A", 0.001f }, { "env1D", 0.145f }, { "env1S", 0.05f }, { "env1R", 0.060f },
            { "env2A", 0.001f }, { "env2D", 0.135f }, { "env2S", 0.0f },  { "env2R", 0.055f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.58f },
            { "mod2Src", 12.0f }, { "mod2Dst", 19.0f }, { "mod2Amt", 0.35f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "delayMix", 0.22f }, { "delayTime", 375.0f }, { "delayFeedback", 0.34f }, { "reverbMix", 0.10f }
        }
    });

    // 83: Modular 16th Arp Bass ("Giorgio by Moroder" - Daft Punk)
    presets.push_back({
        "Modular 16th Arp Bass", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.28f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.48f }, { "osc2Semi", 0.0f }, { "osc2Fine", -6.0f },
            { "subMix", 0.52f }, { "subShape", 1.0f }, { "vintageDrift", 0.48f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 480.0f }, { "filter1Res", 0.48f }, { "filter1EnvAmt", 0.58f }, { "filter1Drive", 0.36f },
            { "arpMode", 4.0f }, { "arpRate", 4.0f }, { "arpOctaves", 1.0f }, { "arpNoteLength", 0.48f },
            { "env1A", 0.001f }, { "env1D", 0.165f }, { "env1S", 0.12f }, { "env1R", 0.080f },
            { "env2A", 0.001f }, { "env2D", 0.150f }, { "env2S", 0.08f }, { "env2R", 0.070f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f }, { "mod1Amt", 0.55f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "delayMix", 0.16f }, { "delayTime", 250.0f }, { "reverbMix", 0.12f }
        }
    });

    // 84: CS-80 Brass Swell ("Blade Runner Main Titles" - Vangelis)
    presets.push_back({
        "CS-80 Brass Swell", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.25f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.24f }, { "unisonSpread", 0.80f },
            { "osc2Mix", 0.80f }, { "osc2Semi", 0.0f }, { "osc2Fine", -10.0f },
            { "subMix", 0.35f }, { "subShape", 0.0f }, { "vintageDrift", 0.58f }, { "voiceSpread", 0.78f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1400.0f }, { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.48f }, { "filter1Drive", 0.24f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 4.8f },
            { "env1A", 0.420f }, { "env1D", 1.800f }, { "env1S", 0.78f }, { "env1R", 2.400f },
            { "env2A", 0.480f }, { "env2D", 1.600f }, { "env2S", 0.65f }, { "env2R", 2.100f },
            { "mod1Src", 8.0f },  { "mod1Dst", 9.0f }, { "mod1Amt", 0.52f },
            { "mod2Src", 9.0f },  { "mod2Dst", 1.0f }, { "mod2Amt", 0.16f },
            { "mod3Src", 11.0f }, { "mod3Dst", 9.0f }, { "mod3Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 91.0f }, { "softKnob3Func", 68.0f },
            { "chorusMix", 0.38f }, { "delayMix", 0.18f }, { "reverbType", 3.0f }, { "reverbMix", 0.52f }, { "reverbDecay", 6.8f }, { "reverbSize", 1.8f }
        }
    });

    // 85: Prophet Dark Pad ("In the Air Tonight" - Phil Collins)
    presets.push_back({
        "Prophet Dark Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.42f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.72f },
            { "osc2Mix", 0.75f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 950.0f }, { "filter1Res", 0.20f }, { "filter1EnvAmt", 0.28f },
            { "characterMode", 2.0f }, { "vintageDrift", 0.52f }, { "voiceSpread", 0.70f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.22f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.37f },
            { "env1A", 0.650f }, { "env1D", 1.200f }, { "env1S", 0.85f }, { "env1R", 1.800f },
            { "env2A", 0.750f }, { "env2D", 1.400f }, { "env2S", 0.60f }, { "env2R", 1.600f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f }, { "mod1Amt", 0.36f },
            { "mod2Src", 5.0f },  { "mod2Dst", 9.0f }, { "mod2Amt", 0.20f },
            { "mod3Src", 11.0f }, { "mod3Dst", 9.0f }, { "mod3Amt", 0.45f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.44f }, { "reverbMix", 0.42f }, { "reverbDecay", 4.2f }
        }
    });

    // 86: Purple OB Brass ("1999" - Prince)
    presets.push_back({
        "Purple OB Brass", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 3.0f }, { "wavePos", 0.30f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.28f }, { "unisonSpread", 0.70f },
            { "osc2Mix", 0.82f }, { "osc2Semi", 0.0f }, { "osc2Fine", 15.0f },
            { "filter1Model", 4.0f }, { "filter1Cutoff", 2100.0f }, { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.46f },
            { "vintageDrift", 0.48f },
            { "env1A", 0.035f }, { "env1D", 0.450f }, { "env1S", 0.68f }, { "env1R", 0.280f },
            { "env2A", 0.038f }, { "env2D", 0.420f }, { "env2S", 0.52f }, { "env2R", 0.260f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.46f },
            { "mod2Src", 12.0f }, { "mod2Dst", 20.0f }, { "mod2Amt", 0.38f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 68.0f },
            { "phaserMix", 0.24f }, { "phaserRate", 0.32f }, { "chorusMix", 0.40f }, { "reverbMix", 0.26f }
        }
    });

    // 87: Subdivisions Unison Growl ("Subdivisions" - Rush)
    presets.push_back({
        "Subdivisions Unison Growl", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 7.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 14.0f }, { "wavePos", 0.22f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.34f }, { "unisonSpread", 0.74f },
            { "osc2Mix", 0.85f }, { "osc2Semi", 0.0f }, { "osc2Fine", -12.0f },
            { "filter1Model", 4.0f }, { "filter1Cutoff", 2900.0f }, { "filter1Res", 0.34f }, { "filter1EnvAmt", 0.48f }, { "filter1Drive", 0.36f },
            { "distortionType", 2.0f }, { "distortionIntensity", 0.22f },
            { "env1A", 0.045f }, { "env1D", 0.620f }, { "env1S", 0.70f }, { "env1R", 0.340f },
            { "env2A", 0.048f }, { "env2D", 0.580f }, { "env2S", 0.56f }, { "env2R", 0.300f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.45f },
            { "mod2Src", 8.0f },  { "mod2Dst", 5.0f }, { "mod2Amt", 0.28f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.34f }, { "reverbMix", 0.28f }, { "reverbDecay", 2.6f }
        }
    });

    // 88: Fairlight Breath Cello ("Running Up That Hill" - Kate Bush)
    presets.push_back({
        "Fairlight Breath Cello", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 3.0f }, { "wavePos", 0.48f },
            { "wt_formant_shift", 0.20f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.65f },
            { "osc2Mix", 0.42f }, { "osc2Semi", 0.0f }, { "osc2Fine", 7.0f },
            { "noiseLevel", 0.10f }, { "noiseColor", 0.65f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 1800.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.32f },
            { "env1A", 0.140f }, { "env1D", 0.600f }, { "env1S", 0.78f }, { "env1R", 0.550f },
            { "env2A", 0.160f }, { "env2D", 0.550f }, { "env2S", 0.62f }, { "env2R", 0.500f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f }, { "mod1Amt", 0.24f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.32f }, { "reverbMix", 0.38f }, { "reverbDecay", 3.4f }
        }
    });

    // 89: Cinematic Poly Strings ("Flashing Lights" - Kanye West)
    presets.push_back({
        "Cinematic Poly Strings", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 14.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.28f }, { "unisonSpread", 0.90f },
            { "osc2Mix", 0.65f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.0f },
            { "osc3Mix", 0.24f }, { "osc3_mode", 1.0f }, { "osc3Semi", 12.0f },
            { "filter1Model", 6.0f }, { "filter1Cutoff", 2600.0f }, { "filter1Res", 0.18f }, { "filter1EnvAmt", 0.34f },
            { "env1A", 0.160f }, { "env1D", 0.520f }, { "env1S", 0.80f }, { "env1R", 0.720f },
            { "env2A", 0.180f }, { "env2D", 0.600f }, { "env2S", 0.65f }, { "env2R", 0.650f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.44f },
            { "mod2Src", 12.0f }, { "mod2Dst", 21.0f }, { "mod2Amt", 0.36f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 68.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.46f }, { "reverbType", 3.0f }, { "reverbMix", 0.44f }, { "reverbDecay", 4.6f }
        }
    });

    // 90: Hawkins 16th Arp ("Stranger Things" - Dixon & Stein)
    presets.push_back({
        "Hawkins 16th Arp", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.22f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.16f }, { "unisonSpread", 0.52f },
            { "osc2Mix", 0.50f }, { "osc2Semi", 0.0f }, { "osc2Fine", -7.0f },
            { "subMix", 0.46f }, { "subShape", 1.0f }, { "vintageDrift", 0.62f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 680.0f }, { "filter1Res", 0.38f }, { "filter1EnvAmt", 0.55f },
            { "arpMode", 3.0f }, { "arpRate", 4.0f }, { "arpOctaves", 2.0f }, { "arpNoteLength", 0.52f },
            { "lfo1Wave", 0.0f }, { "lfo1Sync", 1.0f }, { "lfo1Div", 0.0f },
            { "env1A", 0.002f }, { "env1D", 0.280f }, { "env1S", 0.24f }, { "env1R", 0.160f },
            { "env2A", 0.002f }, { "env2D", 0.260f }, { "env2S", 0.18f }, { "env2R", 0.140f },
            { "mod1Src", 4.0f },  { "mod1Dst", 9.0f }, { "mod1Amt", 0.28f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.50f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.26f }, { "delayMix", 0.34f }, { "delayTime", 360.0f }, { "delayFeedback", 0.44f }, { "reverbMix", 0.28f }
        }
    });

    // 91: Dream Trance Pluck ("Children" - Robert Miles)
    presets.push_back({
        "Dream Trance Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 1.0f }, { "wavePos", 0.34f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.72f },
            { "osc2Mix", 0.60f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.0f },
            { "subMix", 0.30f }, { "subShape", 0.0f },
            { "filter1Model", 9.0f }, { "filter1Cutoff", 1450.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.56f },
            { "env1A", 0.003f }, { "env1D", 0.520f }, { "env1S", 0.08f }, { "env1R", 0.650f },
            { "env2A", 0.002f }, { "env2D", 0.380f }, { "env2S", 0.05f }, { "env2R", 0.420f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f }, { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.38f }, { "delayMix", 0.32f }, { "delayTime", 335.0f }, { "reverbMix", 0.40f }, { "reverbDecay", 3.8f }
        }
    });

    // 92: Synthi 8-Step Sequence ("On the Run" - Pink Floyd)
    presets.push_back({
        "Synthi 8-Step Sequence", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 2.0f }, { "wavePos", 0.40f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.35f }, { "osc2Semi", 0.0f }, { "osc2Fine", 12.0f },
            { "noiseLevel", 0.24f }, { "noiseColor", 0.72f },
            { "filter1Model", 15.0f }, { "filter1Cutoff", 740.0f }, { "filter1Res", 0.72f }, { "filter1EnvAmt", 0.54f }, { "filter1Drive", 0.42f },
            { "arpMode", 4.0f }, { "arpRate", 4.0f }, { "arpOctaves", 1.0f }, { "arpNoteLength", 0.40f },
            { "lfo1Wave", 1.0f }, { "lfo1Rate", 0.28f },
            { "env1A", 0.001f }, { "env1D", 0.160f }, { "env1S", 0.10f }, { "env1R", 0.090f },
            { "env2A", 0.001f }, { "env2D", 0.150f }, { "env2S", 0.08f }, { "env2R", 0.080f },
            { "mod1Src", 4.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.56f },
            { "mod2Src", 11.0f }, { "mod2Dst", 10.0f }, { "mod2Amt", 0.34f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "delayMix", 0.42f }, { "delayTime", 320.0f }, { "delayFeedback", 0.50f }, { "reverbMix", 0.26f }
        }
    });

    // 93: Lowrey Marimba Pulse ("Baba O'Riley" - The Who)
    presets.push_back({
        "Lowrey Marimba Pulse", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 6.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.28f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.55f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.0f },
            { "osc3Mix", 0.35f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "filter1Model", 14.0f }, { "filterRouting", 1.0f },
            { "filter1Cutoff", 2400.0f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.32f },
            { "filter2Mode", 1.0f }, { "filter2Cutoff", 1150.0f }, { "filter2Res", 0.42f },
            { "arpMode", 1.0f }, { "arpRate", 4.0f }, { "arpOctaves", 1.0f }, { "arpNoteLength", 0.58f },
            { "env1A", 0.002f }, { "env1D", 0.220f }, { "env1S", 0.20f }, { "env1R", 0.140f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.40f },
            { "mod2Src", 12.0f }, { "mod2Dst", 20.0f }, { "mod2Amt", 0.36f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "phaserMix", 0.24f }, { "phaserRate", 0.40f }, { "delayMix", 0.26f }, { "reverbMix", 0.22f }
        }
    });

    // =========================================================================
    // PART B: 24 REFERENCE-SYNTH STUDIO STAPLES (5 BANKS COVERAGE)
    // =========================================================================

    // 94: Virus Reese Neuro
    presets.push_back({
        "Virus Reese Neuro", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.46f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.38f }, { "unisonSpread", 0.64f },
            { "osc2Mix", 0.80f }, { "osc2Semi", 0.0f }, { "osc2Fine", 22.0f }, { "subMix", 0.65f }, { "subShape", 0.0f },
            { "monoMode", 1.0f }, { "portamentoTime", 0.30f },
            { "filter1Model", 6.0f }, { "filterRouting", 0.0f },
            { "filter1Cutoff", 620.0f }, { "filter1Res", 0.46f }, { "filter1Drive", 0.64f },
            { "filter2Mode", 3.0f }, { "filter2Cutoff", 1100.0f }, { "filter2Res", 0.68f },
            { "lfo1Wave", 0.0f }, { "lfo1Sync", 1.0f }, { "lfo1Div", 4.0f },
            { "distortionType", 3.0f }, { "distortionIntensity", 0.48f },
            { "env1A", 0.015f }, { "env1D", 0.400f }, { "env1S", 0.85f }, { "env1R", 0.220f },
            { "mod1Src", 4.0f },  { "mod1Dst", 13.0f }, { "mod1Amt", 0.68f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.56f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 68.0f },
            { "chorusMix", 0.22f }, { "reverbMix", 0.12f }
        }
    });

    // 95: Peak FM Slap Bass
    presets.push_back({
        "Peak FM Slap Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.42f },
            { "osc2Mix", 0.65f }, { "osc2Semi", -12.0f }, { "osc3Mix", 0.35f }, { "osc3_mode", 5.0f }, { "osc3Semi", 12.0f },
            { "xmodOsc3Pitch", 0.32f }, { "subMix", 0.55f }, { "subShape", 0.0f }, { "monoMode", 1.0f },
            { "filter1Model", 9.0f }, { "filter1Cutoff", 520.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.72f }, { "filter1Drive", 0.38f },
            { "env1A", 0.001f }, { "env1D", 0.240f }, { "env1S", 0.22f }, { "env1R", 0.090f },
            { "env2A", 0.001f }, { "env2D", 0.160f }, { "env2S", 0.05f }, { "env2R", 0.080f },
            { "mod1Src", 2.0f },  { "mod1Dst", 2.0f }, { "mod1Amt", 0.45f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f }, { "mod2Amt", 0.50f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.10f }, { "reverbMix", 0.08f }
        }
    });

    // 96: JP-8 Reso Bass
    presets.push_back({
        "JP-8 Reso Bass", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 14.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.20f },
            { "osc2Mix", 0.62f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.0f }, { "subMix", 0.50f }, { "subShape", 2.0f },
            { "monoMode", 1.0f }, { "vintageDrift", 0.38f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 360.0f }, { "filter1Res", 0.64f }, { "filter1EnvAmt", 0.66f },
            { "env1A", 0.002f }, { "env1D", 0.260f }, { "env1S", 0.28f }, { "env1R", 0.090f },
            { "env2A", 0.002f }, { "env2D", 0.200f }, { "env2S", 0.08f }, { "env2R", 0.085f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f }, { "mod1Amt", 0.46f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.0f }, { "reverbMix", 0.06f }
        }
    });

    // 97: Diva Moogish Sub
    presets.push_back({
        "Diva Moogish Sub", "Bass", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.16f },
            { "osc2Mix", 0.70f }, { "osc2Semi", -12.0f }, { "osc2Fine", 4.0f },
            { "osc3Mix", 0.45f }, { "osc3_mode", 2.0f }, { "osc3Semi", 0.0f }, { "osc3Fine", -5.0f },
            { "subMix", 0.62f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "portamentoTime", 0.12f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 280.0f }, { "filter1Res", 0.34f }, { "filter1EnvAmt", 0.58f }, { "filter1Drive", 0.44f },
            { "characterMode", 1.0f }, { "analogBoost", 0.58f },
            { "env1A", 0.002f }, { "env1D", 0.340f }, { "env1S", 0.55f }, { "env1R", 0.120f },
            { "env2A", 0.002f }, { "env2D", 0.240f }, { "env2S", 0.14f }, { "env2R", 0.100f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.52f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f }, { "mod2Amt", 0.40f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.0f }, { "reverbMix", 0.04f }
        }
    });

    // 98: JP-8 Cross-Mod Sync
    presets.push_back({
        "JP-8 Cross-Mod Sync", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 9.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.46f },
            { "oscSync", 1.0f }, { "osc2Mix", 0.58f }, { "osc2Semi", 7.0f }, { "osc2Fine", 4.0f },
            { "xmodEnv2Pitch", 0.42f }, { "monoMode", 1.0f }, { "portamentoTime", 0.14f },
            { "filter1Model", 0.0f }, { "filter1Cutoff", 3400.0f }, { "filter1Res", 0.36f }, { "filter1EnvAmt", 0.45f }, { "filter1Drive", 0.32f },
            { "env1A", 0.004f }, { "env1D", 0.340f }, { "env1S", 0.78f }, { "env1R", 0.240f },
            { "env2A", 0.004f }, { "env2D", 0.260f }, { "env2S", 0.12f }, { "env2R", 0.180f },
            { "mod1Src", 8.0f },  { "mod1Dst", 3.0f }, { "mod1Amt", 0.48f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 94.0f },
            { "delayMix", 0.28f }, { "reverbMix", 0.24f }
        }
    });

    // 99: Diva MS-20 Screamer
    presets.push_back({
        "Diva MS-20 Screamer", "Lead", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 14.0f }, { "wavePos", 0.54f },
            { "osc2Mix", 0.65f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.0f }, { "ringModMix", 0.24f },
            { "monoMode", 1.0f }, { "portamentoTime", 0.16f },
            { "filter1Model", 15.0f }, { "filterRouting", 0.0f },
            { "filter1Cutoff", 1900.0f }, { "filter1Res", 0.74f }, { "filter1EnvAmt", 0.54f }, { "filter1Drive", 0.68f },
            { "filter2Mode", 6.0f }, { "filter2Cutoff", 240.0f }, { "filter2Res", 0.52f },
            { "distortionType", 4.0f }, { "distortionIntensity", 0.46f },
            { "env1A", 0.003f }, { "env1D", 0.300f }, { "env1S", 0.80f }, { "env1R", 0.220f },
            { "mod1Src", 8.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.56f },
            { "mod2Src", 11.0f }, { "mod2Dst", 10.0f }, { "mod2Amt", 0.30f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "delayMix", 0.26f }, { "reverbMix", 0.20f }
        }
    });

    // 100: TI2 Polar Drift Pad
    presets.push_back({
        "TI2 Polar Drift Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 6.0f }, { "wavePos", 0.45f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.26f }, { "unisonSpread", 0.92f },
            { "osc2Mix", 0.62f }, { "osc2Semi", 12.0f }, { "osc2Fine", 7.0f },
            { "osc3Mix", 0.38f }, { "osc3_mode", 1.0f }, { "osc3Semi", 7.0f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 1900.0f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.30f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.19f }, { "lfo2Wave", 6.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.14f },
            { "env1A", 0.850f }, { "env1D", 1.600f }, { "env1S", 0.82f }, { "env1R", 2.800f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f }, { "mod1Amt", 0.48f },
            { "mod2Src", 5.0f },  { "mod2Dst", 9.0f }, { "mod2Amt", 0.30f },
            { "mod3Src", 11.0f }, { "mod3Dst", 9.0f }, { "mod3Amt", 0.50f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.50f }, { "delayMix", 0.30f }, { "reverbType", 3.0f }, { "reverbMix", 0.54f }, { "reverbDecay", 7.2f }
        }
    });

    // 101: Oxford Wavetable Glass
    presets.push_back({
        "Oxford Wavetable Glass", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 3.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 10.0f }, { "wavePos", 0.38f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.20f }, { "unisonSpread", 0.88f },
            { "osc2Mix", 0.58f }, { "osc2Semi", 12.0f }, { "osc2Fine", -6.0f },
            { "osc3Mix", 0.32f }, { "osc3_mode", 1.0f }, { "osc3Semi", 0.0f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 2800.0f }, { "filter1Res", 0.26f }, { "filter1EnvAmt", 0.32f },
            { "lfo1Wave", 1.0f }, { "lfo1Rate", 0.24f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.17f },
            { "env1A", 0.620f }, { "env1D", 1.400f }, { "env1S", 0.78f }, { "env1R", 2.200f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f }, { "mod1Amt", 0.55f },
            { "mod2Src", 5.0f },  { "mod2Dst", 9.0f }, { "mod2Amt", 0.26f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.44f }, { "delayMix", 0.34f }, { "reverbMix", 0.48f }, { "reverbDecay", 5.8f }
        }
    });

    // 102: Juno-60 Warm Chorus
    presets.push_back({
        "Juno-60 Warm Chorus", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 7.0f }, { "osc3Wave", 7.0f }, { "wavePos", 0.36f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.48f }, { "osc2Semi", 0.0f }, { "osc2Fine", 4.0f },
            { "subMix", 0.34f }, { "subShape", 2.0f }, { "vintageDrift", 0.32f },
            { "filter1Model", 14.0f }, { "filter1Cutoff", 1650.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.28f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.42f },
            { "env1A", 0.280f }, { "env1D", 0.900f }, { "env1S", 0.84f }, { "env1R", 1.100f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f }, { "mod1Amt", 0.40f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.72f }, { "chorusRate", 0.55f }, { "chorusDepth", 0.74f }, { "reverbMix", 0.32f }
        }
    });

    // 103: Oberheim SEM Notch Pad
    presets.push_back({
        "Oberheim SEM Notch Pad", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 1.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 7.0f }, { "wavePos", 0.42f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.22f }, { "unisonSpread", 0.82f },
            { "osc2Mix", 0.74f }, { "osc2Semi", 0.0f }, { "osc2Fine", 10.0f },
            { "filter1Model", 2.0f }, { "semMorph", 0.48f }, { "filter1Cutoff", 1800.0f }, { "filter1Res", 0.44f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.22f }, { "lfo2Wave", 0.0f }, { "lfo2Sync", 0.0f }, { "lfo2Rate", 0.16f },
            { "env1A", 0.540f }, { "env1D", 1.200f }, { "env1S", 0.82f }, { "env1R", 1.900f },
            { "mod1Src", 4.0f },  { "mod1Dst", 12.0f }, { "mod1Amt", 0.42f },
            { "mod2Src", 5.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.32f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 91.0f },
            { "phaserMix", 0.28f }, { "chorusMix", 0.42f }, { "reverbMix", 0.42f }
        }
    });

    // 104: Vocal Formant Choir
    presets.push_back({
        "Vocal Formant Choir", "Pad", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 6.0f }, { "wavePos", 0.52f },
            { "wt_formant_shift", 0.15f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.20f }, { "unisonSpread", 0.85f },
            { "osc2Mix", 0.65f }, { "osc2Semi", 0.0f }, { "osc2Fine", 8.0f },
            { "filter1Model", 7.0f }, { "filterRouting", 1.0f },
            { "filter1Cutoff", 2400.0f }, { "filter1Res", 0.24f },
            { "filter2Mode", 8.0f }, { "filter2Cutoff", 1200.0f }, { "filter2Res", 0.62f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.26f },
            { "env1A", 0.460f }, { "env1D", 1.000f }, { "env1S", 0.84f }, { "env1R", 1.600f },
            { "mod1Src", 4.0f },  { "mod1Dst", 13.0f }, { "mod1Amt", 0.44f },
            { "mod2Src", 11.0f }, { "mod2Dst", 2.0f },  { "mod2Amt", 0.48f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.46f }, { "reverbType", 3.0f }, { "reverbMix", 0.50f }, { "reverbDecay", 5.4f }
        }
    });

    // 105: Ambient Shimmer 8x8
    presets.push_back({
        "Ambient Shimmer 8x8", "FX / Atmos", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 10.0f }, { "wavePos", 0.50f },
            { "unisonVoices", 3.0f }, { "unisonDetune", 0.26f }, { "unisonSpread", 0.96f },
            { "osc2Mix", 0.60f }, { "osc2Semi", 12.0f }, { "osc2Fine", 9.0f },
            { "osc3Mix", 0.42f }, { "osc3_mode", 1.0f }, { "osc3Semi", 19.0f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 3600.0f }, { "filter1Res", 0.22f },
            { "lfo1Wave", 6.0f }, { "lfo1Rate", 0.12f },
            { "env1A", 1.200f }, { "env1D", 2.400f }, { "env1S", 0.78f }, { "env1R", 4.500f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f },  { "mod1Amt", 0.60f },
            { "mod2Src", 11.0f }, { "mod2Dst", 21.0f }, { "mod2Amt", 0.35f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 91.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.48f }, { "delayMix", 0.42f }, { "delayTime", 520.0f }, { "delayFeedback", 0.54f },
            { "reverbType", 3.0f }, { "reverbMix", 0.68f }, { "reverbDecay", 12.0f }, { "reverbSize", 2.2f }
        }
    });

    // 106: JP-8 Strings 1 (1981)
    presets.push_back({
        "JP-8 Strings 1 (1981)", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.32f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.18f }, { "unisonSpread", 0.78f },
            { "osc2Mix", 0.68f }, { "osc2Semi", 0.0f }, { "osc2Fine", 9.0f }, { "vintageDrift", 0.44f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 2900.0f }, { "filter1Res", 0.16f }, { "filter1EnvAmt", 0.24f },
            { "lfo1Wave", 0.0f }, { "lfo1Rate", 0.55f },
            { "env1A", 0.240f }, { "env1D", 0.750f }, { "env1S", 0.85f }, { "env1R", 0.900f },
            { "mod1Src", 4.0f },  { "mod1Dst", 2.0f }, { "mod1Amt", 0.32f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.52f }, { "reverbMix", 0.36f }, { "reverbDecay", 3.4f }
        }
    });

    // 107: Prophet-5 Poly Brass
    presets.push_back({
        "Prophet-5 Poly Brass", "Brass", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.18f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.82f }, { "osc2Semi", 0.0f }, { "osc2Fine", 11.0f },
            { "vintageDrift", 0.48f }, { "voiceSpread", 0.62f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 1600.0f }, { "filter1Res", 0.26f }, { "filter1EnvAmt", 0.54f }, { "filter1Drive", 0.28f },
            { "env1A", 0.032f }, { "env1D", 0.480f }, { "env1S", 0.76f }, { "env1R", 0.320f },
            { "env2A", 0.042f }, { "env2D", 0.440f }, { "env2S", 0.56f }, { "env2R", 0.280f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.48f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f }, { "mod2Amt", 0.36f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.26f }, { "reverbMix", 0.26f }
        }
    });

    // 108: Peak Comb Kalimba
    presets.push_back({
        "Peak Comb Kalimba", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.36f },
            { "osc2Mix", 0.42f }, { "osc2Semi", 12.0f }, { "osc2Fine", 5.0f }, { "noiseLevel", 0.08f }, { "noiseColor", 0.75f },
            { "filter1Model", 11.0f }, { "filterRouting", 1.0f },
            { "filter1Cutoff", 1800.0f }, { "filter1Res", 0.46f }, { "filter1EnvAmt", 0.52f },
            { "filter2Mode", 10.0f }, { "filter2Cutoff", 960.0f }, { "filter2Res", 0.58f },
            { "env1A", 0.001f }, { "env1D", 0.420f }, { "env1S", 0.0f }, { "env1R", 0.480f },
            { "env2A", 0.001f }, { "env2D", 0.180f }, { "env2S", 0.0f }, { "env2R", 0.200f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f }, { "mod1Amt", 0.50f },
            { "mod2Src", 11.0f }, { "mod2Dst", 2.0f }, { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 94.0f },
            { "delayMix", 0.32f }, { "delayTime", 290.0f }, { "reverbMix", 0.34f }
        }
    });

    // 109: FM DX7 Electric Piano
    presets.push_back({
        "FM DX7 Electric Piano", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 15.0f }, { "osc3Wave", 8.0f }, { "wavePos", 0.26f },
            { "osc2Mix", 0.44f }, { "osc2Semi", 12.0f }, { "osc2Fine", 4.0f },
            { "osc3Mix", 0.28f }, { "osc3_mode", 5.0f }, { "osc3Semi", 0.0f }, { "xmodOsc3Pitch", 0.18f },
            { "filter1Model", 7.0f }, { "filter1Cutoff", 3800.0f }, { "filter1Res", 0.12f }, { "filter1EnvAmt", 0.42f },
            { "env1A", 0.002f }, { "env1D", 1.450f }, { "env1S", 0.16f }, { "env1R", 0.850f },
            { "env2A", 0.001f }, { "env2D", 0.380f }, { "env2S", 0.10f }, { "env2R", 0.400f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f },  { "mod1Amt", 0.54f },
            { "mod2Src", 11.0f }, { "mod2Dst", 18.0f }, { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.46f }, { "delayMix", 0.18f }, { "reverbMix", 0.30f }
        }
    });

    // 110: Vintage Tape Keys
    presets.push_back({
        "Vintage Tape Keys", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 15.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 3.0f }, { "wavePos", 0.42f },
            { "osc2Mix", 0.52f }, { "osc2Semi", 0.0f }, { "osc2Fine", -6.0f },
            { "vintageDrift", 0.72f }, { "voiceSpread", 0.62f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 1550.0f }, { "filter1Res", 0.18f }, { "filter1EnvAmt", 0.36f }, { "filter1Drive", 0.34f },
            { "lfo1Wave", 6.0f }, { "lfo1Rate", 1.4f },
            { "env1A", 0.008f }, { "env1D", 0.920f }, { "env1S", 0.28f }, { "env1R", 0.720f },
            { "mod1Src", 4.0f },  { "mod1Dst", 1.0f }, { "mod1Amt", 0.04f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 93.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.36f }, { "delayMix", 0.24f }, { "reverbMix", 0.34f }
        }
    });

    // 111: Virus Dark Trance Pluck
    presets.push_back({
        "Virus Dark Trance Pluck", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 0.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 14.0f }, { "wavePos", 0.28f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.30f }, { "unisonSpread", 0.84f },
            { "osc2Mix", 0.68f }, { "osc2Semi", 0.0f }, { "osc2Fine", 11.0f },
            { "filter1Model", 6.0f }, { "filter1Cutoff", 460.0f }, { "filter1Res", 0.38f }, { "filter1EnvAmt", 0.74f }, { "filter1Drive", 0.30f },
            { "env1A", 0.001f }, { "env1D", 0.240f }, { "env1S", 0.06f }, { "env1R", 0.280f },
            { "env2A", 0.001f }, { "env2D", 0.190f }, { "env2S", 0.02f }, { "env2R", 0.200f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.58f },
            { "mod2Src", 12.0f }, { "mod2Dst", 19.0f }, { "mod2Amt", 0.36f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "chorusMix", 0.28f }, { "delayMix", 0.38f }, { "delayTime", 340.0f }, { "delayFeedback", 0.46f }, { "reverbMix", 0.34f }
        }
    });

    // 112: Diva Bitey FM Clav
    presets.push_back({
        "Diva Bitey FM Clav", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.68f },
            { "osc2Mix", 0.54f }, { "osc2Semi", 0.0f }, { "osc2Fine", 5.0f },
            { "osc3Mix", 0.24f }, { "osc3_mode", 3.0f }, { "osc3Semi", 12.0f }, { "xmodOsc3Pitch", 0.20f },
            { "filter1Model", 15.0f }, { "filter1Cutoff", 1100.0f }, { "filter1Res", 0.46f }, { "filter1EnvAmt", 0.62f }, { "filter1Drive", 0.42f },
            { "env1A", 0.001f }, { "env1D", 0.310f }, { "env1S", 0.12f }, { "env1R", 0.140f },
            { "env2A", 0.001f }, { "env2D", 0.210f }, { "env2S", 0.05f }, { "env2R", 0.120f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f }, { "mod1Amt", 0.54f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 94.0f },
            { "phaserMix", 0.22f }, { "reverbMix", 0.16f }
        }
    });

    // 113: Crystal Bell Wavetable
    presets.push_back({
        "Crystal Bell Wavetable", "Pluck", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 10.0f }, { "wavePos", 0.46f },
            { "unisonVoices", 1.0f }, { "unisonDetune", 0.14f }, { "unisonSpread", 0.78f },
            { "osc2Mix", 0.48f }, { "osc2Semi", 12.0f }, { "osc2Fine", 5.0f },
            { "filter1Model", 10.0f }, { "filter1Cutoff", 4800.0f }, { "filter1Res", 0.22f }, { "filter1EnvAmt", 0.38f },
            { "env1A", 0.002f }, { "env1D", 1.350f }, { "env1S", 0.05f }, { "env1R", 1.600f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f }, { "mod1Amt", 0.44f },
            { "mod2Src", 11.0f }, { "mod2Dst", 2.0f }, { "mod2Amt", 0.48f },
            { "softKnob1Func", 17.0f }, { "softKnob2Func", 94.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.32f }, { "delayMix", 0.36f }, { "reverbMix", 0.46f }, { "reverbDecay", 4.8f }
        }
    });

    // 114: Hollow PWM Harpsichord
    presets.push_back({
        "Hollow PWM Harpsichord", "Keys", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 6.0f }, { "osc2Wave", 1.0f }, { "osc3Wave", 5.0f }, { "wavePos", 0.72f },
            { "osc2Mix", 0.50f }, { "osc2Semi", 12.0f }, { "osc2Fine", 4.0f },
            { "filter1Model", 1.0f }, { "filter1Cutoff", 4200.0f }, { "filter1Res", 0.24f }, { "filter1EnvAmt", 0.42f },
            { "env1A", 0.001f }, { "env1D", 0.680f }, { "env1S", 0.04f }, { "env1R", 0.220f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.44f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f }, { "mod2Amt", 0.36f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.22f }, { "reverbMix", 0.28f }
        }
    });

    // 115: Cyberpunk Gate Runner
    presets.push_back({
        "Cyberpunk Gate Runner", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 10.0f }, { "osc2Wave", 0.0f }, { "osc3Wave", 9.0f }, { "wavePos", 0.56f },
            { "unisonVoices", 2.0f }, { "unisonDetune", 0.32f }, { "unisonSpread", 0.80f },
            { "osc2Mix", 0.64f }, { "osc2Semi", -12.0f }, { "osc2Fine", 10.0f },
            { "filter1Model", 6.0f }, { "filter1Cutoff", 920.0f }, { "filter1Res", 0.44f }, { "filter1EnvAmt", 0.66f }, { "filter1Drive", 0.48f },
            { "arpMode", 1.0f }, { "arpRate", 4.0f }, { "arpOctaves", 2.0f }, { "arpNoteLength", 0.38f },
            { "env1A", 0.001f }, { "env1D", 0.160f }, { "env1S", 0.10f }, { "env1R", 0.090f },
            { "env2A", 0.001f }, { "env2D", 0.140f }, { "env2S", 0.04f }, { "env2R", 0.080f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.56f },
            { "mod2Src", 12.0f }, { "mod2Dst", 2.0f }, { "mod2Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 17.0f }, { "softKnob3Func", 94.0f },
            { "delayMix", 0.34f }, { "delayTime", 280.0f }, { "reverbMix", 0.24f }
        }
    });

    // 116: Oxford Acid Sequence
    presets.push_back({
        "Oxford Acid Sequence", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 0.0f }, { "wavePos", 0.44f },
            { "osc2Mix", 0.48f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.0f }, { "subMix", 0.42f }, { "subShape", 2.0f },
            { "filter1Model", 9.0f }, { "filter1Cutoff", 560.0f }, { "filter1Res", 0.72f }, { "filter1EnvAmt", 0.68f }, { "filter1Drive", 0.52f },
            { "arpMode", 3.0f }, { "arpRate", 4.0f }, { "arpOctaves", 1.0f }, { "arpNoteLength", 0.42f },
            { "env1A", 0.001f }, { "env1D", 0.180f }, { "env1S", 0.08f }, { "env1R", 0.080f },
            { "env2A", 0.001f }, { "env2D", 0.160f }, { "env2S", 0.0f },  { "env2R", 0.070f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f },  { "mod1Amt", 0.56f },
            { "mod2Src", 12.0f }, { "mod2Dst", 10.0f }, { "mod2Amt", 0.34f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "delayMix", 0.28f }, { "reverbMix", 0.18f }
        }
    });

    // 117: Poly-Mod Euclidean Arp
    presets.push_back({
        "Poly-Mod Euclidean Arp", "Arp / Seq", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 9.0f }, { "osc2Wave", 10.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.38f },
            { "osc2Mix", 0.52f }, { "osc2Semi", 7.0f }, { "osc3Mix", 0.22f }, { "osc3_mode", 4.0f }, { "xmodOsc3Filt", 0.28f },
            { "filter1Model", 2.0f }, { "semMorph", 0.24f }, { "filter1Cutoff", 1150.0f }, { "filter1Res", 0.46f }, { "filter1EnvAmt", 0.58f },
            { "arpMode", 5.0f }, { "arpRate", 4.0f }, { "arpOctaves", 2.0f }, { "arpSwing", 0.22f }, { "arpNoteLength", 0.46f },
            { "env1A", 0.001f }, { "env1D", 0.220f }, { "env1S", 0.10f }, { "env1R", 0.140f },
            { "mod1Src", 11.0f }, { "mod1Dst", 12.0f }, { "mod1Amt", 0.48f },
            { "mod2Src", 12.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.52f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 94.0f },
            { "delayMix", 0.34f }, { "delayTime", 360.0f }, { "reverbMix", 0.28f }
        }
    });

    // =========================================================================
    // PART C: 12 SAMPLE-FREE DRUM & PERCUSSION PATCHES ("Drums / Perc")
    // =========================================================================

    // 118: 808 Sub Boom Kick (Map to C1 / MIDI 36 in Multi Kit)
    presets.push_back({
        "808 Sub Boom Kick", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.0f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.0f }, { "osc3Mix", 0.0f },
            { "subMix", 0.65f }, { "subShape", 0.0f }, { "monoMode", 1.0f }, { "osc_punch", 0.72f }, { "osc_phase_init", 1.0f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 240.0f }, { "filter1Res", 0.20f }, { "filter1EnvAmt", 0.35f }, { "filter1Drive", 0.32f },
            { "characterMode", 1.0f }, { "analogBoost", 0.62f }, { "eqLowGain", 4.5f },
            { "env1A", 0.0005f }, { "env1D", 0.680f }, { "env1S", 0.0f }, { "env1R", 0.180f },
            { "env2A", 0.0005f }, { "env2D", 0.028f }, { "env2S", 0.0f }, { "env2R", 0.020f },
            { "xmodEnv2Pitch", 0.78f },
            { "mod1Src", 2.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.85f },
            { "mod2Src", 11.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.45f },
            { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 42.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.0f }
        }
    });

    // 119: 909 Punch Techno Kick (Map to B0 / MIDI 35 in Multi Kit)
    presets.push_back({
        "909 Punch Techno Kick", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.25f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.35f }, { "osc2Semi", 0.0f }, { "osc3Mix", 0.0f },
            { "noiseLevel", 0.22f }, { "noiseColor", 0.78f }, { "monoMode", 1.0f }, { "osc_punch", 0.88f }, { "osc_phase_init", 1.0f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 380.0f }, { "filter1Res", 0.28f }, { "filter1EnvAmt", 0.62f }, { "filter1Drive", 0.56f },
            { "distortionType", 4.0f }, { "distortionIntensity", 0.42f }, { "eqLowGain", 4.0f },
            { "env1A", 0.0005f }, { "env1D", 0.310f }, { "env1S", 0.0f }, { "env1R", 0.090f },
            { "env2A", 0.0005f }, { "env2D", 0.018f }, { "env2S", 0.0f }, { "env2R", 0.015f },
            { "xmodEnv2Pitch", 0.82f },
            { "mod1Src", 2.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.72f },
            { "mod2Src", 11.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.50f },
            { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 42.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.0f }
        }
    });

    // 120: 808 Crispy Snare (Map to D1 / MIDI 38 in Multi Kit)
    presets.push_back({
        "808 Crispy Snare", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 2.0f }, { "osc2Wave", 2.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.10f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.62f }, { "osc2Semi", 9.0f }, { "osc3Mix", 0.0f },
            { "noiseLevel", 0.82f }, { "noiseColor", 0.85f }, { "osc_punch", 0.60f }, { "osc_phase_init", 1.0f },
            { "filter1Model", 0.0f }, { "filterRouting", 2.0f },
            { "filter1Cutoff", 680.0f }, { "filter1Res", 0.34f }, { "filter1EnvAmt", 0.40f },
            { "filter2Mode", 2.0f }, { "filter2Cutoff", 1250.0f }, { "filter2Res", 0.26f },
            { "env1A", 0.0005f }, { "env1D", 0.195f }, { "env1S", 0.0f }, { "env1R", 0.085f },
            { "env2A", 0.0005f }, { "env2D", 0.024f }, { "env2S", 0.0f }, { "env2R", 0.020f },
            { "xmodEnv2Pitch", 0.42f },
            { "mod1Src", 11.0f }, { "mod1Dst", 13.0f }, { "mod1Amt", 0.45f },
            { "mod2Src", 7.0f },  { "mod2Dst", 9.0f },  { "mod2Amt", 0.40f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.08f }, { "reverbDecay", 0.8f }
        }
    });

    // 121: 909 Crack Snare (Map to E1 / MIDI 40 in Multi Kit)
    presets.push_back({
        "909 Crack Snare", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.15f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.68f }, { "osc2Semi", 7.0f }, { "osc2Fine", 14.0f },
            { "ringModMix", 0.22f }, { "noiseLevel", 0.88f }, { "noiseColor", 0.88f }, { "osc_punch", 0.72f },
            { "filter1Model", 3.0f }, { "filterRouting", 1.0f },
            { "filter1Cutoff", 920.0f }, { "filter1Res", 0.30f }, { "filter1Drive", 0.42f },
            { "filter2Mode", 6.0f }, { "filter2Cutoff", 1600.0f }, { "filter2Res", 0.22f },
            { "distortionType", 2.0f }, { "distortionIntensity", 0.35f },
            { "env1A", 0.0005f }, { "env1D", 0.230f }, { "env1S", 0.0f }, { "env1R", 0.095f },
            { "env2A", 0.0005f }, { "env2D", 0.016f }, { "env2S", 0.0f }, { "env2R", 0.015f },
            { "xmodEnv2Pitch", 0.50f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.48f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.12f }, { "reverbDecay", 1.0f }
        }
    });

    // 122: 808 Hand Clap (Map to D#1 / MIDI 39 in Multi Kit)
    presets.push_back({
        "808 Hand Clap", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 11.0f }, { "osc3Wave", 11.0f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.0f }, { "osc3Mix", 0.0f },
            { "noiseLevel", 1.0f }, { "noiseColor", 0.68f },
            { "filter1Model", 11.0f }, { "filterRouting", 0.0f },
            { "filter1Cutoff", 1150.0f }, { "filter1Res", 0.62f }, { "filter1Drive", 0.36f },
            { "filter2Mode", 2.0f }, { "filter2Cutoff", 820.0f }, { "filter2Res", 0.25f },
            { "lfo1Wave", 3.0f }, { "lfo1Rate", 75.0f }, { "lfo1Retrig", 1.0f },
            { "env1A", 0.0005f }, { "env1D", 0.220f }, { "env1S", 0.0f }, { "env1R", 0.110f },
            { "mod1Src", 4.0f },  { "mod1Dst", 22.0f }, { "mod1Amt", 0.42f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f },  { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbType", 1.0f }, { "reverbMix", 0.22f }, { "reverbDecay", 1.1f }
        }
    });

    // 123: 909 Closed Hi-Hat (Map to F#1 / MIDI 42 in Multi Kit)
    presets.push_back({
        "909 Closed Hi-Hat", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.65f },
            { "unisonVoices", 0.0f }, { "osc1Semi", 19.0f }, { "osc2Mix", 0.78f }, { "osc2Semi", 31.0f }, { "osc2Fine", 27.0f },
            { "osc3Mix", 0.62f }, { "osc3_mode", 3.0f }, { "osc3Semi", 25.0f }, { "xmodOsc3Pitch", 0.68f },
            { "ringModMix", 0.85f }, { "noiseLevel", 0.78f }, { "noiseColor", 1.0f },
            { "filter1Model", 12.0f }, { "filterRouting", 0.0f },
            { "filter1Cutoff", 6800.0f }, { "filter1Res", 0.35f },
            { "filter2Mode", 6.0f }, { "filter2Cutoff", 7200.0f }, { "filter2Res", 0.28f },
            { "env1A", 0.0005f }, { "env1D", 0.048f }, { "env1S", 0.0f }, { "env1R", 0.025f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f }, { "mod1Amt", 0.35f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.45f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.04f }
        }
    });

    // 124: 909 Open Hi-Hat (Map to A#1 / MIDI 46 in Multi Kit)
    presets.push_back({
        "909 Open Hi-Hat", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 12.0f }, { "osc2Wave", 3.0f }, { "osc3Wave", 12.0f }, { "wavePos", 0.72f },
            { "unisonVoices", 0.0f }, { "osc1Semi", 19.0f }, { "osc2Mix", 0.82f }, { "osc2Semi", 31.0f }, { "osc2Fine", 33.0f },
            { "osc3Mix", 0.68f }, { "osc3_mode", 3.0f }, { "osc3Semi", 26.0f }, { "xmodOsc3Pitch", 0.74f },
            { "ringModMix", 0.88f }, { "noiseLevel", 0.82f }, { "noiseColor", 1.0f },
            { "filter1Model", 12.0f }, { "filterRouting", 0.0f },
            { "filter1Cutoff", 6200.0f }, { "filter1Res", 0.38f },
            { "filter2Mode", 6.0f }, { "filter2Cutoff", 6800.0f }, { "filter2Res", 0.32f },
            { "env1A", 0.0005f }, { "env1D", 0.390f }, { "env1S", 0.0f }, { "env1R", 0.140f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f }, { "mod1Amt", 0.32f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.08f }
        }
    });

    // 125: 808 Cowbell (Map to G#1 / MIDI 44 or G#2 / MIDI 56 in Multi Kit)
    presets.push_back({
        "808 Cowbell", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 1.0f }, { "osc1Wave", 5.0f }, { "osc2Wave", 5.0f }, { "osc3Wave", 5.0f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.85f }, { "osc2Semi", 7.0f }, { "osc2Fine", -20.0f },
            { "osc3Mix", 0.0f }, { "noiseLevel", 0.0f }, { "osc_phase_init", 1.0f },
            { "filter1Model", 11.0f }, { "filter1Cutoff", 860.0f }, { "filter1Res", 0.58f }, { "filter1Drive", 0.24f },
            { "env1A", 0.0005f }, { "env1D", 0.240f }, { "env1S", 0.0f }, { "env1R", 0.080f },
            { "mod1Src", 11.0f }, { "mod1Dst", 9.0f }, { "mod1Amt", 0.42f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.06f }
        }
    });

    // 126: Simmons Syndrum Tom (Map to F1-A1 / MIDI 41-45 in Multi Kit)
    presets.push_back({
        "Simmons Syndrum Tom", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 2.0f }, { "osc1Wave", 4.0f }, { "osc2Wave", 4.0f }, { "osc3Wave", 4.0f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.45f }, { "osc2Semi", 0.0f }, { "osc2Fine", 6.0f },
            { "noiseLevel", 0.14f }, { "noiseColor", 0.62f }, { "osc_punch", 0.52f },
            { "filter1Model", 3.0f }, { "filter1Cutoff", 620.0f }, { "filter1Res", 0.32f }, { "filter1EnvAmt", 0.56f }, { "filter1Drive", 0.34f },
            { "env1A", 0.0005f }, { "env1D", 0.320f }, { "env1S", 0.0f }, { "env1R", 0.120f },
            { "env2A", 0.0005f }, { "env2D", 0.165f }, { "env2S", 0.0f }, { "env2R", 0.080f },
            { "xmodEnv2Pitch", 0.68f },
            { "mod1Src", 2.0f },  { "mod1Dst", 1.0f }, { "mod1Amt", 0.62f },
            { "mod2Src", 11.0f }, { "mod2Dst", 9.0f }, { "mod2Amt", 0.44f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 91.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.16f }, { "reverbDecay", 1.4f }
        }
    });

    // 127: FM Metallic Rimshot (Map to C#1 / MIDI 37 in Multi Kit)
    presets.push_back({
        "FM Metallic Rimshot", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 3.0f }, { "osc1Wave", 8.0f }, { "osc2Wave", 8.0f }, { "osc3Wave", 4.0f }, { "wavePos", 0.62f },
            { "osc2Mix", 0.70f }, { "osc2Semi", 14.0f }, { "osc3Mix", 0.55f }, { "osc3_mode", 5.0f }, { "osc3Semi", 19.0f },
            { "xmodOsc3Pitch", 0.72f }, { "ringModMix", 0.60f }, { "noiseLevel", 0.25f }, { "noiseColor", 0.85f },
            { "filter1Model", 11.0f }, { "filter1Cutoff", 1650.0f }, { "filter1Res", 0.70f }, { "filter1Drive", 0.42f },
            { "env1A", 0.0005f }, { "env1D", 0.038f }, { "env1S", 0.0f }, { "env1R", 0.020f },
            { "mod1Src", 7.0f },  { "mod1Dst", 9.0f }, { "mod1Amt", 0.46f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 42.0f }, { "softKnob3Func", 12.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.08f }
        }
    });

    // 128: Industrial Comb Zap (FX Percussion)
    presets.push_back({
        "Industrial Comb Zap", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 0.0f }, { "osc1Wave", 11.0f }, { "osc2Wave", 12.0f }, { "osc3Wave", 3.0f }, { "wavePos", 0.74f },
            { "osc2Mix", 0.75f }, { "osc2Semi", 12.0f }, { "ringModMix", 0.52f }, { "noiseLevel", 0.45f }, { "noiseColor", 0.90f },
            { "filter1Model", 8.0f }, { "filterRouting", 0.0f },
            { "filter1Cutoff", 460.0f }, { "filter1Res", 0.88f }, { "filter1EnvAmt", 0.82f }, { "filter1Drive", 0.72f },
            { "filter2Mode", 10.0f }, { "filter2Cutoff", 1200.0f }, { "filter2Res", 0.76f },
            { "distortionType", 6.0f }, { "distortionIntensity", 0.65f },
            { "env1A", 0.0005f }, { "env1D", 0.180f }, { "env1S", 0.0f }, { "env1R", 0.090f },
            { "env2A", 0.0005f }, { "env2D", 0.120f }, { "env2S", 0.0f }, { "env2R", 0.060f },
            { "xmodEnv2Pitch", 0.72f },
            { "mod1Src", 2.0f },  { "mod1Dst", 13.0f }, { "mod1Amt", 0.75f },
            { "mod2Src", 11.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.55f },
            { "softKnob1Func", 40.0f }, { "softKnob2Func", 12.0f }, { "softKnob3Func", 94.0f },
            { "delayMix", 0.22f }, { "reverbMix", 0.14f }
        }
    });

    // 129: Trap 808 Glide Drop (Playable Melodic 808)
    presets.push_back({
        "Trap 808 Glide Drop", "Drums / Perc", "Redtails Audio Lab",
        {
            { "osc1Bank", 4.0f }, { "osc1Wave", 13.0f }, { "osc2Wave", 13.0f }, { "osc3Wave", 13.0f }, { "wavePos", 0.12f },
            { "unisonVoices", 0.0f }, { "osc2Mix", 0.30f }, { "osc2Semi", 0.0f },
            { "subMix", 0.75f }, { "subShape", 0.0f },
            { "monoMode", 1.0f }, { "portamentoTime", 0.38f }, { "osc_punch", 0.66f }, { "osc_phase_init", 1.0f },
            { "filter1Model", 13.0f }, { "filter1Cutoff", 340.0f }, { "filter1Res", 0.16f }, { "filter1Drive", 0.48f },
            { "characterMode", 2.0f }, { "analogBoost", 0.68f }, { "distortionType", 2.0f }, { "distortionIntensity", 0.38f }, { "eqLowGain", 4.0f },
            { "env1A", 0.0005f }, { "env1D", 1.800f }, { "env1S", 0.18f }, { "env1R", 0.260f },
            { "env2A", 0.0005f }, { "env2D", 0.024f }, { "env2S", 0.0f },  { "env2R", 0.020f },
            { "xmodEnv2Pitch", 0.62f },
            { "mod1Src", 2.0f },  { "mod1Dst", 1.0f },  { "mod1Amt", 0.55f },
            { "mod2Src", 11.0f }, { "mod2Dst", 11.0f }, { "mod2Amt", 0.52f },
            { "softKnob1Func", 12.0f }, { "softKnob2Func", 40.0f }, { "softKnob3Func", 42.0f },
            { "chorusMix", 0.0f }, { "delayMix", 0.0f }, { "reverbMix", 0.0f }
        }
    });
}

} // namespace Redtails::Synth
