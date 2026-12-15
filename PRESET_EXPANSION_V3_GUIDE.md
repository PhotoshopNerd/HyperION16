# HyperION16 — Third Factory Preset Expansion (+60 Presets -> 250 Total)

## Included Files
Extract this ZIP directly into your `HyperION16` repository root to install **Expansion 3** alongside Expansions 1 and 2 (bringing the complete built-in factory library to **250 presets**):

- `Source/Synth/ExpandedFactoryPresets3.h` — **60 new factory presets** (`appendExpandedFactoryPresets3`) tailored to **Modern Bass**, **Synthwave**, and **Ambient & Cinematic** sound design:
  - **20 Modern Bass (`190–209`)**: `Neuro Reese Razor`, `Metallic FM Growl Sub`, `Acid 303 Squelch Bite`, `Sub Sine Anchor`, `Wavefold Dubstep Growl`, `Foghorn Brass Bass`, `16th Clocked Bass Arp`, `Halftime Wobble Sub`, `Bit-Crushed Grime Bass`, `Cross-Mod Pluck Bass`, `Liquid DnB Reese`, `Formant Bass Talker`, `Trap 808 Punch Slide`, `Industrial EBM Seq Bass`, `Synced Bass Stepper`, `Deep Garage Organ Bass`, `HyperSub Growl Pulse`, `Ring-Mod Bass Stomper`, `Velvet Sub Glide`, `Bassline Pulse Runner`.
  - **20 Synthwave (`210–229`)**: `Outrun Neon Arp`, `Sunset Highway Pad`, `Chrome Velocity Lead`, `Darkwave Octave Pulse`, `VHS Tape Brass Poly`, `Midnight Pluck Sequencer`, `Cyber Grid Chords`, `Starlight Glass Hook`, `Retrowave Sub Bass`, `Mirage Chorus Strings`, `Neon Blade Lead`, `Laser Grid Gate Arp`, `Dusk FM Rhodes`, `Midnight Drift Pad`, `Synthwave Brass Stab`, `Horizon Sequence Lead`, `Electric Palm Pluck`, `SubZero Synth Bass`, `Aurora Analog Sweep`, `Turbo 80s Lead Hook`.
  - **20 Ambient & Cinematic (`230–249`)**: `Vector Cathedral Choir`, `Apocalyptic Pitch Riser`, `Titan Horn Braam`, `Spectral Grain Cloud`, `Void Pulse Drone`, `Solaris Shimmer Pad`, `Sci-Fi Telemetry Ping`, `Subterranean Boom Hit`, `Echoing Vocal Formant`, `Cryo Phase Drift`, `Dark Matter Swell`, `Event Horizon Drone`, `Warp Vortex SFX`, `Harmonic Glass Bells`, `Abyssal Sonar Pulse`, `Nebula Choir Pad`, `Gravity Drop Downer`, `Sub-Zero Wind Storm`, `Tectonic Brass Impact`, `Astral Vector Horizon`.
- `Source/Synth/ExpandedFactoryPresets2.h` — Expansion 2 header (`60` presets) bundled for convenience.
- `Source/Synth/ExpandedFactoryPresets.h` — Expansion 1 header (`60` presets) bundled for convenience.
- `Source/Synth/FactoryPresetBank.h` — Updated to include all three expansion headers, reserve `250` slots, and append all 180 expansion presets to the 70 base presets.

## Build Instructions
No `CMakeLists.txt` changes are required (`ExpandedFactoryPresets3.h` is header-only):

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```
