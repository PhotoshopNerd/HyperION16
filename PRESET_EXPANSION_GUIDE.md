# HyperION16 — Factory Preset Bank Expansion (+60 Presets)

## Included Files
Extract this ZIP archive directly into the root of your `HyperION16` repository (replacing `Source/Synth/FactoryPresetBank.h` and adding `Source/Synth/ExpandedFactoryPresets.h`):

- `Source/Synth/ExpandedFactoryPresets.h` — **60 new factory presets** with verified APVTS parameter IDs, 32-slot Mod Matrix routings, and Virus TI2 Soft Knob assignments:
  - **24 Famous Song Patches** (Van Halen, a-ha, Eurythmics, Darude, The Weeknd, M83, Daft Punk, Jean-Michel Jarre, Michael Jackson, New Order, Nine Inch Nails, Donna Summer, Vangelis, Phil Collins, Prince, Rush, Kate Bush, Kanye West, Stranger Things, Robert Miles, Pink Floyd, The Who).
  - **24 Reference-Synth Studio Staples** covering all 5 built-in banks (`Virus TI`, `Jupiter-8`, `Sequential / OB`, `Novation Peak`, `Diva Circuit`).
  - **12 Sample-Free Synthesized Drum & Percussion Patches** under the new `Drums / Perc` category (`808 Sub Boom Kick`, `909 Punch Techno Kick`, `808 Crispy Snare`, `909 Crack Snare`, `808 Hand Clap`, `909 Closed Hi-Hat`, `909 Open Hi-Hat`, `808 Cowbell`, `Simmons Syndrum Tom`, `FM Metallic Rimshot`, `Industrial Comb Zap`, `Trap 808 Glide Drop`).
- `Source/Synth/FactoryPresetBank.h` — Updated to include `ExpandedFactoryPresets.h`, reserve 130 slots, and append all 60 expansion presets (bringing the factory library from **70 to 130 presets**).

## Build & Verification
No `CMakeLists.txt` changes are required (`ExpandedFactoryPresets.h` is header-only and included directly by `FactoryPresetBank.h`). Rebuild as usual:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

`PresetManager` and `PresetBrowserView` automatically index all 130 presets and display the new `Drums / Perc` category in the browser.

## 16-Part Multi-Timbral TR-808/909 Drum Kit Setup (`.h16m`)
In **MultiMixerView** (`KEY / VEL ZONES` mode), map these 9 parts on **MIDI Channel 10** and save as `TR808_909_SynthKit.h16m`:

| Part | Factory Preset | Low / High Key (MIDI) | MIDI Ch | DAW Out Bus | Pan |
| :--- | :--- | :--- | :--- | :--- | :--- |
| Part 1 | `808 Sub Boom Kick` | C1 / C1 (`36-36`) | 10 | Out 1-2 | 0.00 |
| Part 2 | `909 Punch Techno Kick` | B0 / B0 (`35-35`) | 10 | Out 1-2 | 0.00 |
| Part 3 | `808 Crispy Snare` | D1 / D1 (`38-38`) | 10 | Out 3-4 | 0.00 |
| Part 4 | `909 Crack Snare` | E1 / E1 (`40-40`) | 10 | Out 3-4 | 0.00 |
| Part 5 | `808 Hand Clap` | D#1 / D#1 (`39-39`) | 10 | Out 5-6 | 0.00 |
| Part 6 | `909 Closed Hi-Hat` | F#1 / F#1 (`42-42`) | 10 | Out 7-8 | -0.18 |
| Part 7 | `909 Open Hi-Hat` | A#1 / A#1 (`46-46`) | 10 | Out 7-8 | -0.18 |
| Part 8 | `808 Cowbell` | G#1 / G#1 (`44-44`) | 10 | Out 9-10 | +0.22 |
| Part 9 | `Simmons Syndrum Tom` | F1 / A1 (`41-45`) | 10 | Out 11-12 | 0.00 |
