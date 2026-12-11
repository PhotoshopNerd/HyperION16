# HyperION16 — Step 4 Repository Update Guide

Extract this ZIP archive locally and upload its files (`CMakeLists.txt`, `Source/`, and `STEP4_UPLOAD_GUIDE.md`) directly to the root of your `HyperION16` GitHub repository via **Add file -> Upload files**.

## Replacement Files (Overwrite Existing)
1. `CMakeLists.txt` — Bumps project version to `0.4.0`.
2. `Source/Synth/WavetableOscillator.h` — Adds `processSampleModulated()` for per-sample audio-rate frequency modulation (`X-Mod FM`) and audio-rate wavetable frame modulation (`Wave Pos`).
3. `Source/PluginProcessor.h` & `Source/PluginProcessor.cpp` — Integrates 3 analog RC-curved ADSR envelopes, 3 host tempo-synced LFOs, audio-rate Poly-Mod/X-Mod, MIDI CC1 Mod Wheel & Aftertouch tracking, dual `Animate 1/2` macros, and the 16-slot Modulation Matrix.
4. `Source/PluginEditor.h` & `Source/PluginEditor.cpp` — Adds top-panel `ANIMATE 1` & `ANIMATE 2` performance macros and a 4-page switcher (`MAIN SYNTH`, `ENVELOPES (3x)`, `LFO & X-MOD`, `MOD MATRIX (16)`).

## New Files (Created Automatically on Upload)
1. `Source/Synth/ModEnvelope.h` — Analog RC-curved ADSR envelope generator (`Env 1 Amp`, `Env 2 Filter`, `Env 3 Mod`) with per-voice thermal/component time scaling.
2. `Source/Synth/TempoSyncLFO.h` — Multi-waveform LFO (`Sine`, `Triangle`, `Saw Up`, `Ramp Down`, `Square`, `S&H Random`, `Smooth Rand`) with DAW host BPM sync (`4/1` to `1/32`), free Hz mode, key retrigger, and rate modulation.
3. `Source/Synth/PolyModMatrix.h` — Audio-rate Poly-Mod/X-Mod settings and real-time allocation-free 16-slot Modulation Matrix evaluator.
