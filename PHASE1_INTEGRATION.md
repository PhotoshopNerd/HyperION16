# HyperION16 — Phase 1 Integration Guide

## Included Files
Drop the `Source/` folder directly into the root of your `HyperION16` repository:
- `Source/Synth/VoiceSaturation.h` — Per-voice Virus TI2-style saturation/distortion curves & routing enum
- `Source/Synth/SubNoiseRingMod.h` — Dedicated sub-oscillator, color-filtered noise, and pre-filter Osc1 x Osc2 ring mod
- `Source/Synth/DualFilterRouter.h` — Serial/Parallel/Split routing enum, CombFilter, and 3-formant VowelFilter

## 1. Formant / Graintable Mode (`Source/Synth/WavetableOscillator.h`)
Add `double formantPhase = 0.0;` to `WavetableOscillator`'s private members, then add the following helper method:

```cpp
inline float renderFormantGrainSample(const WavetableFrame& frame,
                                      double fundamentalPhase,
                                      double fundamentalInc,
                                      float formantSemitones) noexcept
{
    if (fundamentalPhase < fundamentalInc)
        formantPhase = 0.0;

    const double ratio = std::pow(2.0, static_cast<double>(formantSemitones) / 12.0);
    formantPhase += fundamentalInc * ratio;
    if (formantPhase >= 1.0)
        formantPhase -= std::floor(formantPhase);

    const float window = 0.5f * (1.0f - std::cos(6.2831853f * static_cast<float>(fundamentalPhase)));
    return readWavetableCubic(frame, formantPhase) * window;
}
```

## 2. Voice & APVTS Wiring (`Source/PluginProcessor.h` & `Source/PluginProcessor.cpp`)
1. Include the new headers in `PluginProcessor.h`:
   ```cpp
   #include "Synth/VoiceSaturation.h"
   #include "Synth/SubNoiseRingMod.h"
   #include "Synth/DualFilterRouter.h"
   ```
2. Add per-voice members inside `HyperION16Voice`:
   ```cpp
   Redtails::Synth::SubNoiseRingMod subNoiseRing;
   Redtails::Synth::VoiceSaturation saturation;
   Redtails::Synth::CombFilter combFilter;
   Redtails::Synth::VowelFilter vowelFilter;
   ```
3. Call `.prepare(sampleRate)` in voice setup and `.reset()` in `startNote(...)`.
4. Register these APVTS parameters in `createParameterLayout()`:
   - `satCurve` (Choice, 0–9), `satDrive` (Float, 0–1), `satRouting` (Choice, 0–2)
   - `subLevel` (Float, 0–1), `subOctave` (Choice: `-1 Oct`, `-2 Oct`), `subWave` (Choice: `Square`, `Triangle`)
   - `noiseColor` (Float, -1 to +1), `ringModMix` (Float, 0–1)
   - `osc1FormantMode` / `osc2FormantMode` (Bool), `osc1FormantShift` / `osc2FormantShift` (Float, -24 to +24 st)
   - `filterRouting` (Choice: `Serial`, `Parallel`, `Split`) and append `Comb` and `Vowel` to your filter mode choice list.
