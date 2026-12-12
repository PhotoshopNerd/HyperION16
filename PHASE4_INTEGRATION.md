# HyperION16 — Phase 4 Integration Guide (16-Part Multi-Timbral Workstation)

## Included Files
Extract `Source/` into the root of your `HyperION16` repository:
- `Source/Synth/SynthPart.h` — Self-contained timbral part with MIDI channel/key/velocity filtering, transpose, 32-step `ArpeggiatorEngine`, `SoftKnobBank`, per-part FX chain (`PartEQCharacter`, `FreqShifterEngine`, `FilterDelayEngine`), and `-96 dB` idle sleep.
- `Source/Synth/MultiTimbralEngine.h` — 16-part coordinator with 128-voice `VoicePoolManager`, 16 stereo DAW multi-out `BusesProperties`, and global Reverb send bus.
- `Source/Synth/MultiPerformanceSerializer.h` — `.h16p` (single part) and `.h16m` (16-part multi performance) serialization plus automatic v0.7.0 monotimbral preset migration into Part 1.
- `Source/UI/MultiMixerView.h` — 16-strip Multi Mixer UI (Active Edit Part, On/Off, Mute, Solo, MIDI Ch, DAW Out Bus, Pan, Reverb Send, Volume) styled with `CyberThemeEngine`.

## 1. Enable 16 Stereo Outputs + Sidechain in `PluginProcessor.cpp`
Replace your `BusesProperties` constructor and `isBusesLayoutSupported(...)` with:
```cpp
HyperION16AudioProcessor::HyperION16AudioProcessor()
    : AudioProcessor(Redtails::Synth::MultiTimbralEngine::createMultiOutBusesProperties()),
      apvts(*this, nullptr, "HyperION16Patch", createParameterLayout())
{}

bool HyperION16AudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
    return Redtails::Synth::MultiTimbralEngine::isMultiOutLayoutSupported(layouts);
}
```

## 2. Multi-Timbral `processBlock(...)` Flow
1. Clear all output channels in `buffer`.
2. Call `multiEngine.routeMidiToParts(midiMessages, numSamples, hostBpm, isPlaying);`
3. For each enabled part `p` (0..15):
   - Render voices assigned to `p` using `multiEngine.getPart(p).getMidiBuffer()` into `multiEngine.getPart(p).getAudioBuffer()`.
4. Call `multiEngine.processFXAndSumToBuses(*this, buffer, numSamples);`
5. Process `multiEngine.getGlobalReverbSendBuffer()` through `reverbEngine` and sum the wet reverb return into Main Out 1/2 (`getBusBuffer(buffer, false, 0)`), followed by `MasterDynamicsStage`.

## 3. Switching the Active Edited Part in `PluginEditor`
Add `ActiveView::MultiMixer` to `PluginEditor.h` and wire `MultiMixerView`'s `onSelectEditPart` callback:
1. Snapshot current `apvts.copyState()` into `multiEngine.getPart(oldPart).patchState`.
2. Load `multiEngine.getPart(newPart).patchState` into `apvts.replaceState(...)`.

## 4. State Save/Load (`getStateInformation` / `setStateInformation`)
Use `MultiPerformanceSerializer::serializeMultiPerformance(...)` and `MultiPerformanceSerializer::deserializeMultiOrMigrateLegacy(...)` so DAW sessions seamlessly restore all 16 parts while older v0.7.0 projects auto-migrate into Part 1.
