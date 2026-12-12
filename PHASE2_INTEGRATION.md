# HyperION16 — Phase 2 Integration Guide

## Included Files
Extract `Source/` into the root of your `HyperION16` repository:
- `Source/Synth/ArpeggiatorEngine.h` — Sample-accurate 32-step programmable arpeggiator with swing, tie, gate length, velocity, latch, and Mod Matrix output (`getModMatrixOutput()`).
- `Source/Synth/PortamentoGlide.h` — Constant-Time, Constant-Rate, and Fingered Legato pitch glide engine.
- `Source/Synth/VoicePoolManager.h` — Dynamic 64–128 voice allocator with priority voice-stealing and per-part voice caps (ready for Phase 4).
- `Source/Synth/SoftKnobBank.h` — 3 per-patch Virus TI2-style Soft Knobs with custom UI labels and `ValueTree` serialization.

## 1. Wiring `ArpeggiatorEngine` in `PluginProcessor.cpp`
1. Add `Redtails::Synth::ArpeggiatorEngine arpEngine;` to `HyperION16AudioProcessor`.
2. Call `arpEngine.prepare(sampleRate);` in `prepareToPlay(...)`.
3. At the top of `processBlock(...)`, before passing `midiMessages` to your synth voices:
   ```cpp
   double bpm = 120.0;
   bool isPlaying = false;
   if (auto* ph = getPlayHead()) {
       if (auto pos = ph->getPosition()) {
           if (pos->getBpm().hasValue()) bpm = *pos->getBpm();
           isPlaying = pos->getIsPlaying();
       }
   }
   arpEngine.processBlock(midiMessages, buffer.getNumSamples(), currentArpConfig, bpm, isPlaying);
   ```
4. Expose `arpEngine.getModMatrixOutput()` as a selectable source (`Arp Step`) in your Mod Matrix evaluation.

## 2. Wiring `PortamentoGlide` & `VoicePoolManager`
- Add `Redtails::Synth::PortamentoGlide glide;` to `HyperION16Voice`.
- Call `glide.triggerNote(midiNoteNumber, portaMode, glideTimeMs, numHeldNotes > 1)` in `startNote(...)`.
- Read `glide.getNextMidiNote()` per sample (or per control sub-block) to compute oscillator frequency.
- Scale your `juce::Synthesiser` voice count from 16 up to 64 (or 128) and track active/releasing voice telemetry in `VoicePoolManager<128>`.

## 3. Wiring `SoftKnobBank`
- Register `softKnob1`, `softKnob2`, `softKnob3` (Float, 0..1) in `createParameterLayout()`.
- Save/load `softKnobBank.toValueTree()` / `fromValueTree(...)` inside `PatchTranslator` so each preset stores its own knob labels and target mappings.
