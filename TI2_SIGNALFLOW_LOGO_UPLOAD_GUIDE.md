# HyperION16 — Signal Flow TI2 Parity, Custom Logo & UI Polish Upload Guide

Extract this ZIP archive locally and upload the `Source/` folder (and optionally this guide) directly to the root of your rolled-back `HyperION16` GitHub repository in a single commit.

## Included Files (6 Files)
1. **`Source/UI/Hyperion16LogoData.h`** — Embedded high-resolution PNG binary (`1158 x 155` RGBA) of your custom `Hyperion16-Logo.png`.
2. **`Source/UI/CyberLookAndFeel.h`** — Sets `Label::outlineColourId` and `Slider::textBoxOutlineColourId` to transparent and overrides `createSliderTextBox()` / `drawLabel()` to eliminate the white border around rotary knob value displays.
3. **`Source/Synth/Phase4ParameterDefs.h`** — Centralized APVTS parameter IDs and `Redtails::Synth::ParamIDs::addPhase4Parameters(layout)` helper for all Access Virus TI2 parity parameters.
4. **`Source/PluginProcessor.cpp`** — Includes `Synth/Phase4ParameterDefs.h` and registers all Phase 4 TI2 parity parameters in `createParameterLayout()`.
5. **`Source/PluginEditor.h`** — Preserves your original 5-page architecture (`SIGNAL FLOW`, `MOD MATRIX (16)`, `PRESETS`, `MULTI 16`, `ARP 32`) while adding the top-left custom logo and Phase 4 TI2 parity control members.
6. **`Source/PluginEditor.cpp`** — Renders your custom top-left logo (with the `"HYPERANALOG SYNTHESIZER // v0.6.0"` subtitle removed), expands the window horizontally to `1540 x 830` while keeping original label font sizes intact, preserves normal-sized Filter 1 & Filter 2 knobs with Analog Cascade and Lo-Fi Saturation in the middle band, compacts the 5-stage ADSTR Envelope rows (`ATTACK`, `DECAY`, `SUSTAIN`, `RELEASE`, `SLOPE`), and adds TI2 LFO modes, Tape Delay (with 200% feedback), and Knob Quantize.

## GitHub Upload Steps
1. Unzip `HyperION16_TI2_SignalFlow_Logo_Update.zip` on your computer.
2. Open your `HyperION16` repository on GitHub (at the rolled-back commit).
3. Click **Add file → Upload files**, drag the extracted `Source/` folder directly onto the page, and commit the changes.
4. No `CMakeLists.txt` changes are required because all new files are header-only `.h` files included directly by `PluginEditor.h` and `PluginProcessor.cpp`.
