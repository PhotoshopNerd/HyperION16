# HYPERION16 — Signal Flow Knob Sizing & 32-Slot Mod Matrix Update (v4)

## What Was Fixed in v4
* **`Source/PluginProcessor.cpp` (Crash Fix):** Updated `kDefaultSlots` and the parameter registration loop inside `HyperION16AudioProcessor::createParameterLayout()` from `16` to `Redtails::Synth::ModMatrixEngine::kNumSlots` (`32`). Previously, `mod17Src`–`mod32Amt` were not registered in `APVTS`, causing `ComboBoxAttachment` / `SliderAttachment` in `HyperION16AudioProcessorEditor` to dereference a null `RangedAudioParameter*` and crash immediately when opening the plugin UI in a DAW.

## Included `Source/` Files
Extract directly into your repository root (or replace the matching files inside `Source/`):

* `Source/PluginProcessor.cpp` — Registers all 32 modulation matrix slots (`mod1`–`mod32`) in `APVTS` alongside the 16-part multi-timbral DSP engine.
* `Source/PluginProcessor.h` — Processor declarations & lock-free parameter cache (`kNumSlots = 32`).
* `Source/Synth/PolyModMatrix.h` — `ModMatrixEngine::kNumSlots = 32` polyphonic & global modulation engine.
* `Source/PluginEditor.h` — Expanded Mod Matrix UI arrays and APVTS attachments to 32 slots (`MOD MATRIX (32)`).
* `Source/PluginEditor.cpp` — 32-slot Modulation Matrix overlay (`M01`–`M16` left column, `M17`–`M32` right column) and updated Signal Flow Filter 1 (`96px` cutoff / `62px` secondary) & Filter 2 (`96px` cutoff / `40px` secondary) rotary dial sizing.
* `Source/Synth/Phase4ParameterDefs.h` — Phase 4 TI2 parameter IDs & metadata.
* `Source/UI/CyberLookAndFeel.h` — Custom vector rotary knob & readout renderer.
* `Source/UI/Hyperion16LogoData.h` — Embedded PNG logo binary asset.

## macOS VST3 Code-Signing Reminder
After rebuilding `HyperION16.vst3` on macOS (especially Apple Silicon), strip quarantine attributes and apply an ad-hoc signature to the updated bundle before launching your DAW:
```bash
xattr -cr "/Library/Audio/Plug-Ins/VST3/HyperION16.vst3"
codesign --force --deep --sign - "/Library/Audio/Plug-Ins/VST3/HyperION16.vst3"
codesign --verify --deep --strict --verbose=2 "/Library/Audio/Plug-Ins/VST3/HyperION16.vst3"
```
