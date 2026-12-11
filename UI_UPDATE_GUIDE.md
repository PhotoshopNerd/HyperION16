# HyperION16 — Cyberpunk Left-to-Right UI & 5-Theme Engine Update

Extract this ZIP archive locally and upload its files (`CMakeLists.txt`, `Source/`, and `UI_UPDATE_GUIDE.md`) directly to the root of your `HyperION16` GitHub repository via **Add file -> Upload files**.

## What's Included
1. **5 Selectable Cyberpunk / Virus Color Themes (`Source/UI/CyberThemeEngine.h` & `Source/UI/CyberLookAndFeel.h`):**
   - **TI Polar** (Neon Cyan & Electric Magenta)
   - **Virus Indigo** (Ultraviolet & Deep Cosmic Navy)
   - **Solar Flare** (Analog Magma Orange & Tungsten Gold)
   - **Acid Matrix** (Radioactive Cyber Lime & Industrial Slate)
   - **Chroma Flow** (Smooth slow-cycling LFO spectrum rotation across LED rings, visualizers, and active controls)
2. **Left-to-Right Signal-Flow Layout (`Source/PluginEditor.h` & `Source/PluginEditor.cpp`):**
   - `[01 // OSCILLATORS & UNISON]` -> `[02 // DUAL ZDF FILTERS]` -> `[03 // ENVELOPES & LFOS]` -> `[04 // AMP & MASTER FX]`
   - Dedicated knob-per-parameter layout across all 4 columns, plus top-panel `ANIMATE 1` & `ANIMATE 2` performance macros and a `[MOD MATRIX (16)]` overlay toggle.
3. **Real-Time Hardware Visualizers (`Source/UI/CyberVisualizers.h`):**
   - **3D Isometric Wavetable & HyperSaw Visualizer** with drag-and-drop `.WAV` / `.AIFF` support
   - **Dual ZDF Filter Frequency Response Curve** ($20\text{ Hz}$–$20\text{ kHz}$ live Filter 1 & Filter 2 curves + cutoff/resonance crosshair nodes)
   - **Multi-Envelope & LFO Scope** (live ADSR curves for Env 1/2/3 + LFO 1/2 waveforms)
   - **24-Segment Stereo LED Peak Meter** driven by real-time audio telemetry
4. **Expanded DSP Controls (`Source/PluginProcessor.h` & `Source/PluginProcessor.cpp`):**
   - Adds `osc2Fine`, `osc3Fine`, `unisonSpread`, `subShape` (`Sine`/`Triangle`/`Pulse`), color-filtered analog `noiseLevel` & `noiseColor`, `keyTrack`, `f2EnvAmt`, `f2Spread`, `chorusDepth`, `delayTime`, `delayFeedback`, and persistent `uiTheme` state.
