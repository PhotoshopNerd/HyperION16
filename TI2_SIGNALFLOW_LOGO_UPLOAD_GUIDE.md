# HYPERION16 — Signal Flow UI Layout Update (v2)

## Included `Source/` Files
Extract directly into your repository root (or replace the matching files inside `Source/`):

* `Source/PluginEditor.cpp` — Updated Signal Flow page layout:
  * **Unchanged Typography + Tight Knob Packing:** Preserves all existing `FontOptions` sizes (`10.2f` knob labels, `10.0f` numeric readouts, `8.6f–9.2f` section/row tags) while packing every above-knob parameter label (`13px`) and below-knob value box (`12px`) flush against the rotary dial.
  * **Column 01 (`[01 // OSCILLATORS & UNISON]`):** Moved `OSC 1`, `OSC 2 / FM`, `OSC 3 / TI2`, `HYPERSAW`, and `POLY-MOD` row names into top-left header strips inside each sub-card, placed the `HYPERSAW` toggle into Row D's header strip, and locked all 23 oscillator/unison rotary knobs to a uniform `52px` diameter.
  * **Column 02 (`[02 // DUAL ZDF FILTERS]`):** Narrowed Column 02 (`25% -> 21%`) to give extra width to Envelopes; kept `F2 CUTOFF` at a `56px` dial and scaled `F2 RES`, `F2 ENV AMT`, and `F2 SPREAD` to compact `40px` dials.
  * **Column 03 (`[03 // ENVELOPES & LFOS]`):** Widened Column 03 (`25% -> 29%`) and compacted the LFO section vertically (`RATE` + `WAVE`/`DIV` on the left; vertically stacked `CONTOUR` & `KEYTRK` knobs at `50px` dial in the center; vertically stacked `SYNC`, `RETRIG`, `TI2 CLK`, and `Mode` buttons on the right), transferring the reclaimed height to expand all three 5-stage ADSTR envelope rows (`80px -> 116px` tall, `62px` knob dials).
  * **Column 04 (`[04 // AMP & MASTER FX]`):** Reduced Sub-Card 3 (`DRIFT / GLUE & LIM`) height and shrank `VINTAGE DRIFT` and `VOICE SPREAD` to `44px` dials while expanding Sub-Card 4 (`MASTER OUTPUT`) so `MASTER GAIN` (`96px` dial) is the largest knob in the section.
* `Source/PluginEditor.h` — Editor class declarations (`542` lines).
* `Source/PluginProcessor.cpp` — DSP & APVTS processor (`2,099` lines).
* `Source/Synth/Phase4ParameterDefs.h` — Phase 4 TI2 parameter IDs & metadata (`154` lines).
* `Source/UI/CyberLookAndFeel.h` — Custom vector rotary knob & readout renderer (`507` lines).
* `Source/UI/Hyperion16LogoData.h` — Embedded PNG logo binary asset (`249 KB`).
