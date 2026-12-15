# HyperION16 — Second Factory Preset Expansion (+60 Presets -> 190 Total)

## Included Files
Extract this ZIP directly into your `HyperION16` repository root to install **Expansion 2** alongside Expansion 1 (bringing the complete built-in factory library to **190 presets**):

- `Source/Synth/ExpandedFactoryPresets2.h` — **60 new factory presets** (`appendExpandedFactoryPresets2`) across four dedicated collections:
  - **15 Classic Yamaha DX7 FM Icons (`130–144`)**: `DX7 E.Piano 1 Full Tines`, `DX7 Lately Bass`, `DX7 Solid Sub Bass`, `DX7 Tubular Bells`, `DX7 Marimba Wood`, `DX7 Brass 1 Fanfare`, `DX7 Jazz Organ Drawbars`, `DX7 Clavinet Funk`, `DX7 Harp Glissando`, `DX7 Voice Ooh Choir`, `DX7 Harmonica Reed`, `DX7 Koto Pluck`, `DX7 Analog Brass 80s`, `DX7 Synth Bass 2`, `DX7 Celeste Music Box`.
  - **15 Classic Roland Jupiter-8 Analog Icons (`145–159`)**: `JP-8 Rio Arpeggiator`, `JP-8 Silk Brass Pad`, `JP-8 Hollow PWM Strings`, `JP-8 Sync Lead Screamer`, `JP-8 Cross-Mod Bell Pad`, `JP-8 Fat Unison Bass`, `JP-8 Warm Analog Poly`, `JP-8 Detuned Octaves`, `JP-8 Triangle Sub Flute`, `JP-8 Sweep Reso Pad`, `JP-8 Arpeggio Pluck 1982`, `JP-8 Dark Choir Ensemble`, `JP-8 Fifths Power Lead`, `JP-8 Sub Square Punch`, `JP-8 Velvet Sunset Keys`.
  - **15 Sequential Prophet-VS Vector Synthesis Icons (`160–174`)**: `P-VS Vector Glass Pad`, `P-VS Digital Choir Vox`, `P-VS Crystal Bell Pluck`, `P-VS Vector Organ Morph`, `P-VS Curtis Warm Strings`, `P-VS Orbiting Wave Seq`, `P-VS Iceberg Shimmer`, `P-VS Metallic Harpsi`, `P-VS Poly-Mod Vector Lead`, `P-VS Dark Wave Bass`, `P-VS Evolving Horizon`, `P-VS Vector Brass Stab`, `P-VS Ethereal Bells`, `P-VS Lo-Fi 12-Bit Keys`, `P-VS Vector Pulsar`.
  - **15 Cinematic SFX, Risers, Braams & Trailer Impacts (`175–189`)**: `Cine Trailer Tension Riser`, `Cine Sub Drop Impact`, `Cine Dystopian Braam`, `Cine Sonar Ping Abyss`, `Cine Cyber Scanner Sweep`, `Cine Granular Glass Swarm`, `Cine Dark Pulse Underscore`, `Cine Quantum Reverse Swell`, `Cine Alien Hive Drone`, `Cine Orbital Laser Downer`, `Cine Cosmic Wind Tunnel`, `Cine Industrial Anvil Hit`, `Cine Blade Noir Rain Pad`, `Cine Reactor Core Rumble`, `Cine Hyperdrive Warp Riser`.
- `Source/Synth/ExpandedFactoryPresets.h` — Expansion 1 header (`60` presets) bundled so the archive is 100% self-contained.
- `Source/Synth/FactoryPresetBank.h` — Updated to include both expansion headers, reserve `190` slots, and append all 120 expansion patches to the 70 core presets.

## Build Instructions
No `CMakeLists.txt` modifications are needed (`ExpandedFactoryPresets2.h` is header-only):

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```
