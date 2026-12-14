# HYPERION16 — Signal Flow Knob Sizing & 32-Slot Mod Matrix Update (v3)

## Included `Source/` Files
Extract directly into your repository root (or replace the matching files inside `Source/`):

* `Source/Synth/PolyModMatrix.h` — Expanded `ModMatrixEngine::kNumSlots` from `16` to `32` polyphonic & global modulation routing slots (automatically scaling APVTS parameters `mod1`–`mod32`, lock-free parameter caches, and 16-part multi-timbral snapshots in `PluginProcessor.h` and `PluginProcessor.cpp`).
* `Source/PluginEditor.h` — Expanded Mod Matrix UI arrays and APVTS attachments from `16` to `32` slots and updated header view button to `MOD MATRIX (32)`.
* `Source/PluginEditor.cpp` — Updated Signal Flow knob sizing and 32-slot Modulation Matrix overlay:
  * **Filter 1 & Filter 2 Cutoff Knobs:** Matched `F1 CUTOFF` and `F2 CUTOFF` to `MASTER GAIN` (`96px` dial diameter).
  * **Filter 1 Secondary Knobs:** Enlarged `F1 RES`, `F1 ENV AMT`, `F1 DRIVE`, `SEM MORPH`, and `KEY TRACK` to `62px` dial diameter (matching the Envelope knobs in Column 03), while keeping `F2 RES`, `F2 ENV AMT`, and `F2 SPREAD` compact (`40px`).
  * **32-Slot Modulation Matrix Overlay:** Arranged slots `M01`–`M16` in the left column and `M17`–`M32` in the right column.
* `Source/PluginProcessor.h` & `Source/PluginProcessor.cpp` — Multi-timbral DSP & APVTS processor.
* `Source/Synth/Phase4ParameterDefs.h` — Phase 4 TI2 parameter IDs & metadata.
* `Source/UI/CyberLookAndFeel.h` — Custom vector rotary knob & readout renderer.
* `Source/UI/Hyperion16LogoData.h` — Embedded PNG logo binary asset.
