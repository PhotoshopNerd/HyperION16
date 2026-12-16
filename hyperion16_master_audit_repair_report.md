# HyperION16 — Consolidated Code Audit & Repair Report (Batches 1–3)

This report consolidates all findings, priority rankings, and **exact C++ repair patches** from the three-batch audit of the **HyperION16** synthesizer codebase. It is organized by **Thread Batch (1–4)** so you can attach this file alongside each batch's source files in a fresh thread for automated, zero-ambiguity repairs.

---

## 1. Master Repair Matrix

| ID | Priority | Batch | File(s) | Issue Summary | Impact |
|---|---|---|---|---|---|
| **R01** | **P0** | 2 | `PluginProcessor.cpp`, `PluginProcessor.h` | Audio-thread heap allocations in `processBlock()` (`IIR::Coefficients::make...`, local `MidiBuffer`, `std::vector`) | Audio glitches / dropouts |
| **R02** | **P0** | 2 | `FilterDelayEngine.h` | `FilterDelayParams::mix01` defaults to `0.3f` on all 16 parts | Phantom 30% ping-pong delay on every patch + wasted CPU |
| **R03** | **P0** | 2 | `PluginProcessor.cpp`, `MultiTimbralEngine.h` | Non-atomic `part.routing.enabled` read + missing `syncAllRoutingToAudio()` on load/restore | Thread race + stale routing on DAW/multi recall |
| **R04** | **P0** | 1 | `PatchTranslator.cpp` | Virus TI2 Page B byte-offset collision (LFO 3 vs Mod Matrix Assign 1–2) | Corrupted Virus `.syx` / `.mid` imports |
| **R05** | **P1** | 3 | `ReverbEngines.h`, `PluginProcessor.cpp` | `FDN8Engine` expects `damping` in Hz & `size` as multiplier; unused `preDelay` | Damp knob pinned at 250 Hz if passed 0..1 |
| **R06** | **P1** | 2 | `PluginProcessor.cpp` | `if (arpMode > 0)` blocks turning Arp Off via APVTS | Arpeggiator stuck ON across presets/automation |
| **R07** | **P1** | 2 | `PluginProcessor.cpp` | Osc 2 & Osc 3 compute pitch from block-start `baseNote` instead of `activeBaseNote` | Stepped/detuned Osc 2 & 3 during portamento glide |
| **R08** | **P1** | 1+2 | `PolyModMatrix.h`, `PluginProcessor.h/.cpp`, `PluginEditor.cpp`, `PatchTranslator.cpp` | `env4Mod` stepped per-sample and discarded (`(void) e4`) | Wasted CPU + dead Env 4 controls |
| **R09** | **P1** | 3 | `PhaserEngine.h` | `wetGain = 1.5f` breaks 50/50 dry/wet phase cancellation | Shallow notches (`-14 dB` max) + `+3.5 dB` wet jump |
| **R10** | **P1** | 3 | `MasterDynamicsStage.h`, `PluginProcessor.cpp` | Unreported 1.5 ms lookahead latency + stale buffer on un-bypass | DAW timing lag + click on bypass toggle |
| **R11** | **P1** | 3 | `ZDFFilter.h` | `processMode24Stereo()` runs both SVF stages at full `Q` | Extreme clipping on `BP24Peak` / `HP24Sculpt` |
| **R12** | **P1** | 3 | `WavetableOscillator.h` | `0.35f` formant window floor + naive/skipped `hsSubMix` | Cycle-boundary buzz; aliasing; dead sub at 1 voice |
| **R13** | **P2** | 2 | `PluginProcessor.cpp`, `SynthPart.h` | `globalReverbSendBuffer` and `characterMode` unwired | Non-functional Reverb Send & Character selector |
| **R14** | **P2** | 1 | `PluginEditor.cpp` | Column 01 Row D header uses 7-slot width vs 9-slot control layout | Misaligned Sub / Noise / HyperSaw labels |
| **R15** | **P2** | 2 | `PluginProcessor.cpp`, `PresetManager.cpp` | `loadPresetForPart()` mutates and restores live `apvts` | UI knob flicker / DAW automation spikes |
| **R16** | **P2** | 3 | `SubNoiseRingMod.h` | Naive square sub + 44.1 kHz hardcoded noise filter `alpha` | High-note aliasing; sample-rate-dependent noise tone |
| **R17** | **P3** | 1 | `ArpeggiatorEngine.h` | Incoming MIDI drained at sample 0 instead of exact `samplePosition` | Minor block-boundary MIDI timing jitter |
| **R18** | **P3** | 2 | `PluginProcessor.h/.cpp`, `ChorusEngine.h`, `DelayEngine.h` | Hardcoded 44.1k `DCBlocker` pole (`0.995f`); +3.5–4 dB wet boosts | Thin rectifier at 96k+; level jumps on mix sweeps |
| **R19** | **P3** | 3 | `ZDFFilter.h` | Missing `driveScale` / `maxResK` in `setParameters()` cache check | Potential stale drive/res on model switch |

---

## 2. Exact C++ Patches — Thread 1 Files

### `FilterDelayEngine.h` (R02)
Zero out the default wet mix so per-part delay is bypassed unless enabled:

```cpp
// In struct FilterDelayParams:
-    float mix01 = 0.3f;            // 0..1 dry/wet
+    float mix01 = 0.0f;            // 0..1 dry/wet (bypassed by default)
```

### `PolyModMatrix.h` (R08)
Append `Env4Mod` at index `13` (preserving backward compatibility for indices `0..12`):

```cpp
enum class ModSource : int {
    None = 0,
    Env1Amp = 1,
    Env2Filter = 2,
    Env3Mod = 3,
    LFO1 = 4,
    LFO2 = 5,
    LFO3 = 6,
    Velocity = 7,
    ModWheel = 8,
    Aftertouch = 9,
    KeyTrack = 10,
    Animate1 = 11,
    Animate2 = 12,
    Env4Mod = 13,
    NumSources = 14
};
```

### `SynthPart.h` (R13)
Default `reverbSend` to `0.0f` so parts only feed the global reverb send bus when dialed up:

```cpp
// In struct PartRoutingConfig:
-    float reverbSend = 0.2f;       // 0.0..1.0 global reverb send
+    float reverbSend = 0.0f;       // 0.0..1.0 global reverb send

// In struct AtomicRoutingSnapshot:
-    std::atomic<float> reverbSend { 0.2f };
+    std::atomic<float> reverbSend { 0.0f };
```

### `PhaserEngine.h` (R09)
Remove the `1.5f` wet boost so 50% mix achieves full notch cancellation:

```cpp
// In PhaserEngine::process():
-            constexpr float wetGain = 1.5f;
             const float wetL = apL.processCached(fastTanh(dryL + fbL * fb), stages);
             const float wetR = apR.processCached(fastTanh(dryR + fbR * fb), stages);
             fbL = wetL;
             fbR = wetR;

-            const float boostedWetL = wetL * wetGain;
-            const float boostedWetR = wetR * wetGain;
-            chL[i] = dryL + (boostedWetL - dryL) * mix;
-            chR[i] = dryR + (boostedWetR - dryR) * mix;
+            chL[i] = dryL + (wetL - dryL) * mix;
+            chR[i] = dryR + (wetR - dryR) * mix;
```

### `MasterDynamicsStage.h` (R10)
Expose `getLatencySamples()` and flush `lookaheadDelay` when toggling `bypassed`:

```cpp
    int getLatencySamples() const noexcept
    {
        return params.bypassed ? 0 : lookaheadSamples;
    }

    void setParameters(const Parameters& newParams) noexcept
    {
        const bool bypassChanged = (newParams.bypassed != params.bypassed);
        params.glueThresholdDb  = std::clamp(newParams.glueThresholdDb, -30.0f, 0.0f);
        params.glueRatio        = std::clamp(newParams.glueRatio, 1.5f, 10.0f);
        params.glueMakeupDb     = std::clamp(newParams.glueMakeupDb, 0.0f, 12.0f);
        params.limiterCeilingDb = std::clamp(newParams.limiterCeilingDb, -6.0f, -0.1f);
        params.bypassed         = newParams.bypassed;

        if (bypassChanged)
            reset();
    }
```

### `SubNoiseRingMod.h` (R16)
Add PolyBLEP to `SubWaveform::Square` and scale `processNoise()` one-pole `alpha` by sample rate:

```cpp
    // Add PolyBLEP helper to private:
    static inline float polyBlep(double t, double dt) noexcept {
        if (t < dt) {
            const double x = t / dt;
            return static_cast<float>(x + x - x * x - 1.0);
        }
        if (t > 1.0 - dt) {
            const double x = (t - 1.0) / dt;
            return static_cast<float>(x * x + x + x + 1.0);
        }
        return 0.0f;
    }

    // In processSub():
    inline float processSub(float freqHz, int octaveDown, SubWaveform wave) noexcept {
        const double div = (octaveDown >= 2) ? 0.25 : 0.5;
        const double dt  = std::clamp(static_cast<double>(freqHz) * div * invSampleRate, 0.0, 0.48);
        subPhase += dt;
        if (subPhase >= 1.0) subPhase -= 1.0;

        if (wave == SubWaveform::Square) {
            float sq = (subPhase < 0.5) ? 1.0f : -1.0f;
            sq += polyBlep(subPhase, dt);
            double shifted = subPhase + 0.5;
            if (shifted >= 1.0) shifted -= 1.0;
            sq -= polyBlep(shifted, dt);
            return sq;
        }
        if (wave == SubWaveform::Sine)
            return std::sin(static_cast<float>(subPhase * 6.28318530717958647692));

        return 1.0f - 4.0f * static_cast<float>(std::abs(subPhase - 0.5));
    }

    // In processNoise():
        const float srScale = static_cast<float>(44100.0 * invSampleRate);
        const float c = std::clamp(colorNeg1ToPos1, -1.0f, 1.0f);
        if (c < 0.0f) {
            const float amt = -c;
            const float alpha = std::min(0.99f, (0.02f + (1.0f - amt) * 0.45f) * srScale);
            noiseLp += alpha * (white - noiseLp);
            return white * (1.0f - amt) + noiseLp * amt * 1.8f;
        }
        if (c > 0.0f) {
            const float alpha = std::min(0.99f, (0.05f + c * 0.55f) * srScale);
            noiseHp += alpha * (white - noiseHp);
            const float hp = white - noiseHp;
            return white * (1.0f - c) + hp * c * 1.4f;
        }
        return white;
```

---

## 3. Exact C++ Patches — Thread 2 Files

### `ZDFFilter.h` (R11, R19)
1. In `ZDFStateVariableFilter`: add `lastDriveScale` to `prepare()` and `setParameters()` cache check; compute gentler Stage-2 damping (`kd2`, `a1_s2`, `a2_s2`, `a3_s2`, `k_s2`) for `processMode24Stereo()`:

```cpp
// In ZDFStateVariableFilter::prepare():
        lastDriveScale = -1.0f;

// In ZDFStateVariableFilter::setParameters():
        if (std::abs(cutoffHz - lastCutoff) < 0.05f
            && std::abs(resonance - lastRes) < 1.0e-5f
            && std::abs(driveAmount - lastDrive) < 1.0e-5f
            && std::abs(resCurveExponent - lastResCurve) < 1.0e-5f
            && std::abs(minDamping - lastMinDamp) < 1.0e-5f
            && std::abs(driveScale - lastDriveScale) < 1.0e-5f)
        {
            return;
        }
        // ...
        lastDriveScale = driveScale;

        // Stage 2 damping floor prevents Q^2 blowup in 24 dB SVF cascades
        const double kd2  = std::max(0.45, std::sqrt(kd * 2.0));
        const double a1d2 = 1.0 / (1.0 + gd * (gd + kd2));
        const double a2d2 = gd * a1d2;
        const double a3d2 = gd * a2d2;
        k_s2  = static_cast<float>(kd2);
        a1_s2 = static_cast<float>(a1d2);
        a2_s2 = static_cast<float>(a2d2);
        a3_s2 = static_cast<float>(a3d2);
```

Use `a1_s2`, `a2_s2`, `a3_s2`, `k_s2` in Stage 2 of `processMode24Stereo()`, and declare `float lastDriveScale = -1.0f; float k_s2 = 1.0f, a1_s2 = 0.5f, a2_s2 = 0.1f, a3_s2 = 0.01f;` in `private:`.

2. In `ZDFCascadeLadderFilter`: add `lastMaxResK4`, `lastMaxResK2`, and `lastDriveScale` to `prepare()` and `setParameters()` cache guard.

### `WavetableOscillator.h` (R12)
1. Remove the `0.35f` step-discontinuity floor in `readWithFormant()`:

```cpp
        auto readWithFormant = [&](double ph, double pInc) noexcept -> float {
            if (!applyFormant)
                return readBandLimitedSample(fA, fB, frameFrac, morphFrames, pInc, ph);
            const double scaled = ph * formantMult;
            const double warped = scaled - std::floor(scaled);
            const float p = static_cast<float>(ph);
            // Zero at ph = 0 and ph = 1 eliminates cycle-boundary phase-wrap clicks
            const float win = 4.0f * p * (1.0f - p);
            const float raw = readBandLimitedSample(fA, fB, frameFrac, morphFrames, std::min(0.48, pInc * formantMult), warped);
            return raw * win * 1.35f;
        };
```

2. Add PolyBLEP helper and run `addHyperSawSub()` for both 1-voice (`if (unisonVoices <= 1)`) and unison modes:

```cpp
    static inline float polyBlep(double t, double dt) noexcept {
        if (t < dt) {
            const double x = t / dt;
            return static_cast<float>(x + x - x * x - 1.0);
        }
        if (t > 1.0 - dt) {
            const double x = (t - 1.0) / dt;
            return static_cast<float>(x * x + x + x + 1.0);
        }
        return 0.0f;
    }

    inline void addHyperSawSub(double basePhaseInc, float punchGain, float& outL, float& outR) noexcept {
        if (hsSubMix <= 0.001f)
            return;
        const double dt = std::min(0.48, basePhaseInc * 0.5);
        subPhase += dt;
        if (subPhase >= 1.0) subPhase -= 1.0;

        float sq = (subPhase < 0.5) ? 1.0f : -1.0f;
        sq += polyBlep(subPhase, dt);
        double shifted = subPhase + 0.5;
        if (shifted >= 1.0) shifted -= 1.0;
        sq -= polyBlep(shifted, dt);

        const float subAmt = hsSubMix * 0.47f * punchGain;
        outL += sq * subAmt;
        outR += sq * subAmt;
    }
```

### `ChorusEngine.h` & `DelayEngine.h` (R18)
Normalize wet-path boost to prevent level jumps when sweeping Mix:

```cpp
// In ChorusEngine.h (process()):
-            constexpr float wetGain = 1.5f;
+            constexpr float wetGain = 1.10f;

// In DelayEngine.h (process()):
-        constexpr float wetBoost = 1.6f;
+        constexpr float wetBoost = 1.15f;
```

### `ArpeggiatorEngine.h` (R17)
Declare `juce::MidiBuffer inputMidiScratch;` in `private:`, call `inputMidiScratch.ensureSize(2048);` in `prepare()`, and ingest MIDI at exact `samplePosition` inside `processBlock()`:

```cpp
    inputMidiScratch.swapWith(midiMessages);
    midiMessages.clear();

    auto midiIt  = inputMidiScratch.cbegin();
    auto midiEnd = inputMidiScratch.cend();

    for (int s = 0; s < numSamples; ++s) {
        while (midiIt != midiEnd && (*midiIt).samplePosition <= s) {
            const auto msg = (*midiIt).getMessage();
            if (msg.isNoteOn()) {
                handleNoteOn(msg.getNoteNumber(), msg.getVelocity(), config);
            } else if (msg.isNoteOff()) {
                handleNoteOff(msg.getNoteNumber(), config);
            } else {
                midiMessages.addEvent(msg, s);
            }
            ++midiIt;
        }
        // Existing sample-accurate step & gate-off logic at sample `s`
    }

    while (midiIt != midiEnd) {
        const auto msg = (*midiIt).getMessage();
        if (!msg.isNoteOn() && !msg.isNoteOff())
            midiMessages.addEvent(msg, std::max(0, numSamples - 1));
        ++midiIt;
    }
```

---

## 4. Exact C++ Patches — Thread 3 Files

### `PluginProcessor.h` (R01, R08, R18)

**A. Sample-rate-aware `DCBlocker` (R18):**

```cpp
    struct DCBlocker {
        float x1 = 0.0f;
        float y1 = 0.0f;
        float r  = 0.9971f;

        void prepare(double sampleRate) noexcept {
            const double sr = std::max(8000.0, sampleRate);
            r = static_cast<float>(std::clamp(1.0 - (6.28318530718 * 20.0 / sr), 0.90, 0.9995));
            reset();
        }

        void reset() noexcept { x1 = y1 = 0.0f; }

        inline float process(float x) noexcept {
            const float y = x - x1 + r * y1;
            x1 = x;
            y1 = y;
            return y;
        }
    };
```

**B. Add `env4` to `publishVoiceModTelemetry` and `lastVoiceEnv4` atomic (R08):**

```cpp
    void publishVoiceModTelemetry(int partIdx, float env1, float env2, float env3, float env4,
                                  float lfo1, float lfo2, float lfo3) const noexcept
    {
        if (partIdx == multiEngine.getActiveEditPart()) {
            lastVoiceEnv1.store(env1, std::memory_order_relaxed);
            lastVoiceEnv2.store(env2, std::memory_order_relaxed);
            lastVoiceEnv3.store(env3, std::memory_order_relaxed);
            lastVoiceEnv4.store(env4, std::memory_order_relaxed);
            lastVoiceLfo1.store(lfo1, std::memory_order_relaxed);
            lastVoiceLfo2.store(lfo2, std::memory_order_relaxed);
            lastVoiceLfo3.store(lfo3, std::memory_order_relaxed);
        }
    }
```

**C. Replace heap-allocating IIR filters & `std::vector` mono stacks in `private:` (R01, R06):**

```cpp
    struct FixedNoteStack {
        std::array<int, 128> notes {};
        int count = 0;

        void clear() noexcept { count = 0; }

        void erase(int note) noexcept {
            int write = 0;
            for (int i = 0; i < count; ++i) {
                if (notes[static_cast<size_t>(i)] != note)
                    notes[static_cast<size_t>(write++)] = notes[static_cast<size_t>(i)];
            }
            count = write;
        }

        void push(int note) noexcept {
            erase(note);
            if (count < 128)
                notes[static_cast<size_t>(count++)] = note;
        }

        bool empty() const noexcept { return count == 0; }
        int back() const noexcept { return (count > 0) ? notes[static_cast<size_t>(count - 1)] : 0; }
    };

    Redtails::FX::PartEQCharacter masterEqCharacter;
    double currentSampleRate = 44100.0;
    float distHoldL = 0.0f, distHoldR = 0.0f;
    int   distHoldCounter = 0;
    DCBlocker distDcL, distDcR;

    std::array<FixedNoteStack, Redtails::Synth::MultiTimbralEngine::kNumParts> monoNoteStacks;
    std::array<int, Redtails::Synth::MultiTimbralEngine::kNumParts> monoActiveNote {};
    juce::MidiBuffer monoMidiScratch;

    std::array<int, Redtails::Synth::MultiTimbralEngine::kNumParts> lastAppliedApvtsArpMode = [] {
        std::array<int, Redtails::Synth::MultiTimbralEngine::kNumParts> a {};
        a.fill(-1);
        return a;
    }();

    mutable std::atomic<float> lastVoiceEnv4 { 0.0f };
```

### `PluginProcessor.cpp` (R01, R03, R05, R06, R07, R08, R10, R13, R15, R18)

**A. `HyperION16Voice::startNote()` (R18):**
Call `satDcL.prepare(sr); satDcR.prepare(sr);` inside `if (std::abs(sr - preparedSampleRate) > 1.0e-3)`.

**B. `HyperION16Voice::renderNextBlock()` (R07, R08):**
- Track `lastE4 = e4;`, call `modSources.set(Redtails::Synth::ModSource::Env4Mod, e4);`, and pass `lastE4` to `processor.publishVoiceModTelemetry(...)`.
- Change `freq2` and `freq3` calculations from `baseNote` to `activeBaseNote`:

```cpp
const double freq2 = 440.0 * std::pow(2.0, (activeBaseNote + static_cast<double>(osc2SemiBase + osc2FineBase * 0.01f) + osc2ModSemis - 69.0) / 12.0);
// ...
const double freq3 = (effectiveOsc3Mode == 1)
    ? freq1
    : 440.0 * std::pow(2.0, (activeBaseNote + static_cast<double>(osc3SemiBase + osc3FineBase * 0.01f) + osc3ModSemis - 69.0) / 12.0);
```

**C. Constructor (R03):**
Add `multiEngine.getPart(0).syncRoutingToAudio();` immediately after setting `multiEngine.getPart(0).routing.midiChannel = 0;`.

**D. `createParameterLayout()` (R08):**
Append `"Env 4 (Mod)"` at index `13` of `modSrcNames`.

**E. `syncPartParamValuesFromTree()` & `syncActivePartParamValuesFromLiveAPVTS()` (R06):**
Remove `if (pArpMode > 0)` in `syncPartParamValuesFromTree()` and store `lastAppliedApvtsArpMode[clamped] = pArpMode;`. In `syncActivePartParamValuesFromLiveAPVTS()`, update `arpConfig` when `aMode > 0 || (aMode == 0 && lastMode > 0)`, then set `lastMode = aMode;`.

**F. `prepareToPlay()` (R01, R10, R18):**

```cpp
    masterDynamics.prepare(sampleRate, samplesPerBlock);
    setLatencySamples(masterDynamics.getLatencySamples());
    currentSampleRate = (sampleRate > 1000.0) ? sampleRate : 44100.0;
    masterEqCharacter.prepare(currentSampleRate);
    monoMidiScratch.ensureSize(2048);
    for (auto& stack : monoNoteStacks)
        stack.clear();
    monoActiveNote.fill(0);
    distHoldL = distHoldR = 0.0f;
    distHoldCounter = 0;
    distDcL.prepare(currentSampleRate);
    distDcR.prepare(currentSampleRate);
```

**G. `processBlock()` Step 2 (R01, R03):**
- Replace `if (!part.routing.enabled)` with `if (!part.getAudioRouting().enabled.load(std::memory_order_acquire))`.
- Use `monoMidiScratch.clear()` and `FixedNoteStack` (`stack.push(nn)`, `stack.erase(nn)`, `stack.clear()`) instead of local `juce::MidiBuffer` / `std::vector`.

**H. `processBlock()` Step 4 (R01, R05, R08, R13):**
- Add `env4Val` (`case 13: srcVal = env4Val; break;`) to the Master FX Mod Matrix switch.
- Replace heap-allocating `juce::dsp::IIR::Coefficients::make...` EQ & Analog Boost with `masterEqCharacter.processBlock(mainBus, eqParams);` (mapping `characterMode` and `analogBoost`).
- Map normalized `reverbDecay`, `reverbSize`, and `reverbDamp` to `FDN8Engine` physical units (seconds / multiplier / Hz) and sum `multiEngine.getGlobalReverbSendBuffer()` into `reverbEngine` input.

**I. `loadMultiPerformanceFile()` & `setStateInformation()` (R01, R03):**
- Clear `monoNoteStacks` and `monoActiveNote` in `loadMultiPerformanceFile()`.
- Call `multiEngine.syncAllRoutingToAudio()` after `deserializeMultiOrMigrateLegacy(...)` in both methods.
- In `setStateInformation()`, call `sanitizeLoadedPresetState()` and `syncActivePartParamValuesFromLiveAPVTS(multiEngine.getActiveEditPart())` after `apvts.replaceState(tree)`.

**J. `loadPresetForPart()` (R15):**
If `PresetManager` provides a tree-only loader (`loadPresetByIdToTree`), load background parts into a cloned `juce::ValueTree` and run `sanitizePatchTree(stagedTree)` without mutating live `apvts`.

---

## 5. Exact C++ Patches — Thread 4 Files

### `PluginEditor.cpp` (R08, R14)

**A. Expose `"Env 4 (Mod)"` at index `13` in `modSrcNames` (R08):**

```cpp
    const juce::StringArray modSrcNames {
        "Off", "Env 1 (Amp)", "Env 2 (Filter)", "Env 3 (Mod)",
        "LFO 1", "LFO 2", "LFO 3",
        "Velocity", "Mod Wheel", "Aftertouch", "Key Track",
        "Animate 1", "Animate 2", "Env 4 (Mod)"
    };
```

**B. Align Column 01 Row D section headers to 9 slots (R14):**

```cpp
-    const float w7Tag = (rowDRect.getWidth() - 6.0f) / 7.0f;
-    const auto subTagRect   = juce::Rectangle<float>(rowDRect.getX(),                rowDRect.getY() + 2.0f, w7Tag * 2.0f, 12.0f);
-    const auto noiseTagRect = juce::Rectangle<float>(rowDRect.getX() + w7Tag * 2.0f, rowDRect.getY() + 2.0f, w7Tag * 2.0f, 12.0f);
-    const auto hsTagRect    = juce::Rectangle<float>(rowDRect.getX() + w7Tag * 4.0f, rowDRect.getY() + 2.0f, w7Tag * 3.0f, 12.0f);
+    const float w9Tag = rowDRect.getWidth() / 9.0f;
+    const auto subTagRect   = juce::Rectangle<float>(rowDRect.getX(),                rowDRect.getY() + 2.0f, w9Tag * 2.0f, 12.0f);
+    const auto noiseTagRect = juce::Rectangle<float>(rowDRect.getX() + w9Tag * 2.0f, rowDRect.getY() + 2.0f, w9Tag * 2.0f, 12.0f);
+    const auto hsTagRect    = juce::Rectangle<float>(rowDRect.getX() + w9Tag * 4.0f, rowDRect.getY() + 2.0f, w9Tag * 5.0f, 12.0f);
```

### `PatchTranslator.cpp` (R04, R08)

**A. Separate Virus TI2 Page B LFO 3 (`pageB[7..13]`, `pageB[21]`) from Mod Matrix Assign 1–3 (`pageB[64..78]`) (R04):**

```cpp
// LFO 3 (Virus Page B offsets 7..13, 21):
const int lfo3RateRaw = pageB[7]  & 0x7F;
const int lfo3WaveRaw = pageB[8]  & 0x7F;
const int lfo3ModeRaw = pageB[9]  & 0x7F;
const int lfo3DestRaw = pageB[11] & 0x7F;
const int lfo3AmtRaw  = pageB[12] & 0x7F;
const int lfo3ClkRaw  = pageB[21] & 0x7F;

// Mod Matrix Assign 1–3 (Virus Page B offsets 64..78):
const int assign1Src  = pageB[64] & 0x7F;
const int assign1Dst  = pageB[65] & 0x7F;
const int assign1Amt  = pageB[66] & 0x7F;

const int assign2Src  = pageB[67] & 0x7F;
const int assign2Dst1 = pageB[68] & 0x7F;
const int assign2Amt1 = pageB[69] & 0x7F;
const int assign2Dst2 = pageB[70] & 0x7F;
const int assign2Amt2 = pageB[71] & 0x7F;

const int assign3Src  = pageB[72] & 0x7F;
const int assign3Dst1 = pageB[73] & 0x7F;
const int assign3Amt1 = pageB[74] & 0x7F;
const int assign3Dst2 = pageB[75] & 0x7F;
const int assign3Amt2 = pageB[76] & 0x7F;
const int assign3Dst3 = pageB[77] & 0x7F;
const int assign3Amt3 = pageB[78] & 0x7F;
```

**B. Map Virus TI2 Env 4 Mod Source to `13` (`ModSource::Env4Mod`) instead of `3` (`Env3Mod`) (R08).**

---

## 6. Post-Patch Verification Checklist

* [ ] **Real-time safety:** Run with an audio-thread allocation detector while sweeping EQ, Analog Boost, and playing fast mono legato lines.
* [ ] **Init patch cleanliness:** Verify zero delay tail and zero reverb tail when Master Delay Mix, Master Reverb Mix, and Part Sends are at `0%`.
* [ ] **Multi-timbral recall:** Save and reload a 4-part `.h16m` Multi and DAW session; confirm channel routing, key splits, and solo/mute states restore immediately without re-running `prepareToPlay()`.
* [ ] **Modulation & Glide:** Route `Env 4 (Mod)` to Filter 1 Cutoff; test portamento glide with Osc 1 + Osc 2 + Osc 3 active and confirm all three oscillators track together.
* [ ] **Virus TI2 Import:** Import a Virus `.syx` bank and verify LFO 3 and Mod Matrix Assign 1–3 map independently.
* [ ] **High Sample Rate (96 kHz):** Verify Sub Square, HyperSaw Sub, Noise Color, and Rectifier DC Blocker remain alias-free and tonally consistent.