# HyperION16 — Phase 3 Integration Guide

## Included Files
Extract `Source/` into the root of your `HyperION16` repository:
- `Source/DSP/FX/PartEQCharacter.h` — 3-band EQ (Low Shelf, Sweepable Mid Bell, High Shelf) + Virus TI2 "Character" (Analog Boost, Vintage Warm, Modern Crisp).
- `Source/DSP/FX/FreqShifterEngine.h` — 8th-order all-pass Hilbert transform SSB Frequency Shifter, Stereo Spread, and Ring Modulator.
- `Source/DSP/FX/FilterDelayEngine.h` — Modulated Tape/Filter Delay with resonant SVF LP/HP feedback filter, LFO flutter, tape saturation, and Stereo / Ping-Pong / Dual-Tap topologies.
- `Source/DSP/FX/VocoderEngine.h` — 32-band SVF analysis/synthesis spectral vocoder with formant shift, attack/release, and spectral spread.
- `Source/DSP/FX/AtomizerEngine.h` — Real-time host-synced MIDI beat slicer, reverse stutter, and tape-brake engine.

## 1. Enable Sidechain Bus in `HyperION16AudioProcessor`
Update your `BusesProperties` constructor in `PluginProcessor.cpp` to expose a stereo sidechain input bus for the Vocoder and Atomizer:
```cpp
HyperION16AudioProcessor::HyperION16AudioProcessor()
    : AudioProcessor(BusesProperties()
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)
        .withInput("Sidechain", juce::AudioChannelSet::stereo(), false))
```
And in `isBusesLayoutSupported(...)`, allow the optional stereo sidechain input bus.

## 2. Signal Chain Placement in `processBlock(...)`
1. Extract the main output bus and sidechain input bus:
   ```cpp
   auto mainOut   = getBusBuffer(buffer, false, 0);
   auto sidechain = getBusBuffer(buffer, true,  0);
   ```
2. Recommended Virus TI2 FX order on `mainOut`:
   `Synth Voices -> VocoderEngine (carrier=mainOut, mod=sidechain) -> PartEQCharacter -> Phaser -> Chorus -> FreqShifterEngine -> FilterDelayEngine -> Reverb -> MasterDynamicsStage`
3. If `AtomizerEngine` is enabled, process `sidechain` (or `mainOut`) through `atomizerEngine.processBlock(...)` using `midiMessages` and host BPM, then sum into `mainOut`.

## 3. APVTS Parameters to Register
- **EQ & Character:** `eqLowFreq`, `eqLowGain`, `eqMidFreq`, `eqMidGain`, `eqMidQ`, `eqHighFreq`, `eqHighGain`, `charMode`, `charAmount`
- **Freq Shifter:** `freqShiftMode`, `freqShiftHz`, `freqShiftStereoOffset`, `freqShiftMix`
- **Filter Delay:** `delayTopology`, `delayTimeL`, `delayTimeR`, `delayFeedback`, `delayLpCutoff`, `delayHpCutoff`, `delayRes`, `delayFlutterRate`, `delayFlutterDepth`, `delaySat`, `delayMix`
- **Vocoder:** `vocoderEnable`, `vocoderFormantShift`, `vocoderSpread`, `vocoderAttack`, `vocoderRelease`, `vocoderMix`
- **Atomizer:** `atomizerEnable`, `atomizerMix`
