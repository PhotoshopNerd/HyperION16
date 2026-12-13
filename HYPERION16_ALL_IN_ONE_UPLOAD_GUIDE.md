# HyperION16 — All-In-One Upload Guide (Phases 1–5 + PluginProcessor Patch)

Extract this ZIP archive locally and drag-and-drop the `Source/` and `Tests/` folders directly into the root of your `HyperION16` GitHub repository in a single commit.

## What's Included (Latest Version of Every File)

### Core Processor & Audio-Thread Bridge
- `Source/PluginProcessor.h` & `Source/PluginProcessor.cpp` — Merged with your exact 16-part engine, wiring `addAllPhasedParameters(layout)`, `PhasedAudioLoopBridge`, per-voice + bus-level `PolyModMatrix32`, and `SchemaV3Migrator`
- `Source/Synth/PhasedAudioLoopBridge.h` — Lock-free audio-thread bridge with `copySlotsTo()` for polyphonic voice evaluation

### Parameter Definitions, DSP & Schema v3 Migration
- `Source/Synth/Phase2ParameterDefs.h` — Sub/Noise/RingMod, Unison, Dual Filter Router, Per-Voice Saturation, Glide, Analog Drift, Master Glue
- `Source/Synth/Phase3ParameterDefs.h` — Part 3-Band EQ & Character, Frequency Shifter, FX Rack, and the 32-Destination `ModDestination32` registry
- `Source/Synth/Phase4ParameterDefs.h` — Access Virus TI2 parity parameters (Osc 3, HyperSaw, FM/Phase/Punch/Formant, ADSTR, LFO Modes, Analog Cascade, Lo-Fi Sat, Tape Delay 200%, Knob Quantize)
- `Source/Synth/AllPhaseParameterLayout.h` — Single `addAllPhasedParameters(layout)` helper + neutral legacy defaults
- `Source/Synth/PolyModMatrix32.h` — Zero-allocation 6 Slots x 3 Targets -> 32 Destinations engine
- `Source/Synth/VirusTI2ParityDSP.h` — `ADSTREnvelope`, `AnalogCascadeFilter`, `DigitalLoFiSaturation`, `KnobQuantizer`
- `Source/Synth/SchemaV3Migrator.h` — Backward-compatible v1/v2 -> v3 `.h16p` / `.h16m` migration & NaN sanitization

### UI Views & Editor (7-Tab Layout)
- `Source/PluginEditor.h` & `Source/PluginEditor.cpp` — Final 7-tab editor mounting all views + global right-click MIDI Learn
- `Source/UI/MasterBusStrip.h`, `Source/UI/TopHeaderBar.h`, `Source/UI/SoftKnobBar.h`
- `Source/UI/DualFilterSaturationPanel.h`, `Source/UI/SynthMainView.h`
- `Source/UI/FxCharacterView.h`, `Source/UI/ModMatrixView.h`, `Source/UI/MidiLearnOverlay.h`
- `Source/UI/VirusParityView.h`

### Automated QA Tests
- `Tests/HyperION16Phase5QATests.cpp` — JUCE `UnitTest` suite for parameter uniqueness, Schema v3 migration, all 32 `PolyModMatrix32` destinations, and `VirusTI2ParityDSP` stability
