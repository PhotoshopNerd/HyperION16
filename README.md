# HyperION16 — HyperAnalog Wavetable Synthesizer

**Developed by Redtails Audio Lab**

HyperION16 is a 16-voice polyphonic virtual-analog and wavetable synthesizer built with C++17 and JUCE 8 (`VST3`, `AU`, and `Standalone`).

## Current Build Status (Step 2 Complete)
- **10-Octave FFT MIP-Mapped Wavetable Engine (`Source/Synth/`):** Alias-free 2048-sample/frame playback with raised-cosine harmonic roll-off, wrap-around guard samples, and 4-point Catmull-Rom cubic interpolation.
- **5 Built-In Synth Banks:** Curated single-cycle and 5-frame morphing waveforms inspired by **Access Virus TI**, **Roland Jupiter-8**, **Sequential / Oberheim**, **Novation Peak**, and **U-He Diva**, plus a **User Custom WAV** bank.
- **Drag-and-Drop Raw `.WAV` / `.AIFF` Ingestion:** Automatically detects AKWF (`600`), Virus/Serum (`2048`), Novation Peak (`5x512`), WaveEdit (`64x256`), and arbitrary raw single-cycle captures.
- **1-to-7 Voice Stereo HyperSaw Unison:** Golden-ratio phase dispersion and stereo spread.
- **Shared Redtails Audio Lab DSP Core (`Shared/DSP/`):** Includes reusable stereo Chorus, Delay, Phaser, and 8x8 FDN Reverb engines.

## Roadmap
- **Step 3:** Dual Zero-Delay Feedback (ZDF) multimode filters (Jupiter cascade LP + Oberheim SEM morphing SVF) & per-voice Analog Vintage drift engine.
- **Step 4:** 3 ADSR envelopes, 3 tempo-synced LFOs, audio-rate Poly-Mod / X-Mod, 16-slot modulation matrix, and dual Animate macros.
- **Step 5:** Patch translation layer for `.syx`, `.mid`, and `.h2p` synthesizer patches + batch factory preset converter.
- **Step 6:** Full master FX rack integration and signal-flow front-panel UI.
