# HyperION16

**HyperION16** is a 16-voice polyphonic synthesizer plugin built with **JUCE 8.0.4** and **C++17** by **Redtails Audio Lab**, targeting **AU**, **VST3**, and **Standalone** formats.

## Key Features

- **16-Voice Polyphonic Architecture:** Multi-voice synthesis with per-voice analog component tolerance, thermal drift, and stereo voice-card pan spread (`AnalogDriftEngine`).
- **Oscillators, Unison, Sub & Audio-Rate Poly-Mod:**
  - Multi-bank wavetable synthesis (`Virus TI`, `Jupiter-8`, `Sequential / OB`, `Novation Peak`, `Diva Circuit`, and `User Custom WAV`) with per-oscillator waveform selection (`OSC 1`, `OSC 2`, `OSC 3`), wave position morphing, and custom `.wav` / `.aif` / `.aiff` loading (`RawWavLoader`).
  - Unison mode (`1 Voice`, `3 Voices`, `5 Voices`, `7 HyperSaw`) with detune and spread controls.
  - Sub oscillator (`Sine`, `Triangle`, `Pulse`) and colored noise generator.
  - Cross/poly-modulation routing (`OSC3->1 FM`, `OSC3->WAVE`, `OSC3->F1`, `ENV2->1 PT`) alongside a **16-slot modulation matrix** (`MOD MATRIX (16)`).
- **Dual ZDF Filter Section:**
  - Switchable **Serial (`F1->F2`)**, **Parallel**, and **Split** routing (`ZDFFilter`).
  - Multiple Filter 1 models and Filter 2 modes with cutoff, resonance, envelope amount, drive, SEM morphing, key tracking, and stereo spread.
- **Envelopes, Tempo-Synced LFOs & Performance Macros:**
  - Three ADSR envelopes (`ENV 1 (AMP)`, `ENV 2 (FLT)`, `ENV 3 (MOD)`) and three LFOs (`LFO 1`–`LFO 3`) with tempo sync, clock divisions, and retrigger controls.
  - Dual **Animate 1** and **Animate 2** performance macros in the header bar.
- **Effects, Master Dynamics & Metering:**
  - Tabbed FX rack featuring **Chorus**, **Phaser**, **Delay**, **Reverb**, and **Analog Drift** (`ChorusEngine`, `PhaserEngine`, `DelayEngine`, `FDN8Engine`).
  - **Master Glue & Limiter** stage (`MasterDynamicsStage`) with gain reduction readout/bar and stereo peak metering.
- **Preset Browser & Patch Translator:**
  - Built-in factory presets and preset browser with search/filtering, native `.h16` saving, and patch translation/batch conversion support (`.h16`, `.h2p`, `.syx`, `.mid` / `.midi`, `.xml` via `PatchTranslator`).
- **Customizable UI Themes:**
  - Five switchable color themes (`TI Polar`, `Virus Indigo`, `Solar Flare`, `Acid Matrix`, `Chroma Flow`) with optional automatic theme sync to the selected oscillator bank.

## User Manual

📖 **[Read the full User Manual](USER_MANUAL.md)** — a page-by-page guide to every knob, menu and button:

| Page | What it covers |
|---|---|
| [Header Bar](USER_MANUAL.md#2-header-bar) | Page selector, theme, Animate macros, preset navigation |
| [Signal Flow](USER_MANUAL.md#3-signal-flow-page) | Oscillators & Unison, Dual ZDF Filters, Envelopes & LFOs, FX / Master |
| [Mod Matrix (32)](USER_MANUAL.md#4-mod-matrix-32-page) | Sources, destinations and amounts |
| [Presets](USER_MANUAL.md#5-presets-page) | Browser, search, banks, saving and importing |
| [Multi 16](USER_MANUAL.md#6-multi-16-page) | 16-part mixer, MIDI routing, key/velocity zones |
| [Arp 32](USER_MANUAL.md#7-arp-32-page) | Polymetric arpeggiator / step sequencer |

### Quick Start

1. Load the plug-in (or Standalone app) and pick a patch from the preset menu in the header (`<` / `>` step through presets).
2. On **SIGNAL FLOW**, shape the sound: choose a **BANK** and waveform, sweep **WAVE POS**, adjust **F1 CUTOFF / F1 RES**, and set **ENV 1** (amp).
3. Add movement with an LFO or the **ANIMATE 1 / 2** macros routed in the **MOD MATRIX**.
4. Use **MULTI 16** for layers/splits, **ARP 32** for sequenced patterns, and **SAVE** to store your patch.

## Building from Source

### Prerequisites

- **CMake** `3.22` or newer
- A **C++17**-compliant compiler (Xcode / Clang on macOS, MSVC on Windows, or GCC/Clang on Linux)
- Network access on initial configure so CMake `FetchContent` can pull **JUCE `8.0.4`** (unless you pre-populate or point to a local JUCE checkout)

### Configure and Build

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

By default, `CMakeLists.txt` builds **AU**, **VST3**, and **Standalone** targets for `HyperION16` (version `0.7.0`, manufacturer code `Rtal`, plugin code `Hy16`).

## Project Layout

- `CMakeLists.txt` — Top-level build configuration, JUCE `8.0.4` dependency, and plugin target setup.
- `Source/` — Main `HyperION16AudioProcessor` and `HyperION16AudioProcessorEditor` implementation, preset management, wavetable bank, raw WAV loader, and patch translator.
- `Source/Synth/` — Synth voice/DSP modules (`WavetableOscillator`, `ZDFFilter`, `AnalogDriftEngine`, `ModEnvelope`, `TempoSyncLFO`, `PolyModMatrix`, `MasterDynamicsStage`, `FactoryPresetBank`, `PresetManager`, `PatchTranslator`, `RawWavLoader`).
- `Source/UI/` & `Shared/UI/` — Theme engine, custom `LookAndFeel`, live visualizers, and preset browser UI.
- `Shared/DSP/` — Shared DSP utilities and FX engines (`ChorusEngine`, `DelayEngine`, `PhaserEngine`, `ReverbEngines`, dynamics core, LFOs, and filters).
- `Tools/` — Helper scripts such as `prepare_waveforms.py`.