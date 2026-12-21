# HyperION16 User Manual

**HyperION16** by Redtails Audio Lab — a 16-voice, 16-part multitimbral wavetable / virtual-analog synthesizer (VST3, AU, Standalone).

This manual describes every page, knob, menu and button in the plug-in window, in the order they appear.

## Contents

1. [Interface Overview](#1-interface-overview)
2. [Header Bar](#2-header-bar)
3. [SIGNAL FLOW Page](#3-signal-flow-page)
   - [Column 01 — Oscillators & Unison](#column-01--oscillators--unison)
   - [Column 02 — Dual ZDF Filters](#column-02--dual-zdf-filters)
   - [Column 03 — Envelopes & LFOs](#column-03--envelopes--lfos)
   - [Column 04 — Amp & Master FX](#column-04--amp--master-fx)
4. [MOD MATRIX (32) Page](#4-mod-matrix-32-page)
5. [PRESETS Page](#5-presets-page)
6. [MULTI 16 Page](#6-multi-16-page)
7. [ARP 32 Page](#7-arp-32-page)
8. [Importing Waveforms and Patches](#8-importing-waveforms-and-patches)
9. [Tips & Conventions](#9-tips--conventions)

---

## 1. Interface Overview

The window is a single fixed-size panel. A **header bar** stays visible at all times; below it, one of five **pages** is shown. Switch pages with the five view buttons in the header.

| Page button | Purpose |
|---|---|
| **SIGNAL FLOW** | The main sound-design page: oscillators → filters → envelopes/LFOs → effects → output. |
| **MOD MATRIX (32)** | 32 source → destination modulation routings. |
| **PRESETS** | Browse, search, save, import and organize patches. |
| **MULTI 16** | Mixer, MIDI routing and key/velocity zones for 16 parts. |
| **ARP 32** | Per-part polymetric arpeggiator / step sequencer with up to 32 steps per lane. |

**Controls**

- **Knobs:** drag vertically/circularly to change; **double-click** to reset to the default value (where supported); a value readout appears below each knob.
- **Combo boxes:** click to open a drop-down list.
- **Toggle / tab buttons:** click to enable, or to switch which panel in a card is shown (tab buttons share one card, e.g. CHORUS / PHASER).
- Knobs in the secondary accent colour are simply grouped differently by the theme; they work identically.
- All sound parameters are DAW-automatable.

---

## 2. Header Bar

| Control | Description |
|---|---|
| **Logo** | Redtails Audio Lab / HyperION16 branding. A **MODE: … [16V]** pill shows the current theme name. |
| **SIGNAL FLOW / MOD MATRIX (32) / PRESETS / MULTI 16 / ARP 32** | Page selectors (see above). |
| **THEME** | Selects the colour scheme: *TI Polar*, *Virus Indigo*, *Solar Flare*, *Acid Matrix*, *Chroma Flow*. |
| **AUTO** | When on, the theme follows the OSC 1 **BANK** automatically. Turn off to keep a manually chosen theme. |
| **ANIMATE 1 / ANIMATE 2** | Two performance macros (0–1). They do nothing by themselves: assign them as sources in the [Mod Matrix](#4-mod-matrix-32-page) (sources *Animate 1* / *Animate 2*) to sweep many destinations with one knob. They are automatable and well suited to MIDI control. |
| **< / >** | Step to the previous / next preset. |
| **Preset menu** | Drop-down of all available presets; shows the current patch name. |
| **IMPORT** | Import a patch or bank file (`.h16`, `.h2p`, `.syx`, `.mid`/`.midi`, `.xml`). |
| **SAVE** | Save the current sound as a preset file. |
| **BATCH** | Convert a whole folder of foreign patches in one go. |
| **Stereo meter** | Output peak meter. |

---

## 3. SIGNAL FLOW Page

The page is divided into four columns that follow the signal path: **01 Oscillators → 02 Filters → 03 Envelopes & LFOs → 04 Amp & Master FX**. Live visualizers (3-D wavetable scope, dual-filter response, envelope/LFO display) update as you turn knobs.

### Column 01 — Oscillators & Unison

#### Wavetable scope
A 3-D display of the current OSC 1 wavetable and the position being played. **Drag a `.wav` / `.aif` / `.aiff` file onto it** to load your own waveform (see [section 8](#8-importing-waveforms-and-patches)); a banner confirms the load.

#### Bank & waveform selection

| Control | Description |
|---|---|
| **BANK** | Wavetable family: *Virus TI*, *Jupiter-8*, *Sequential / OB*, *Novation Peak*, *Diva Circuit*, *User Custom WAV*. The bank also determines which filter models are listed first (see Column 02) and, with **AUTO** theme on, the colour scheme. |
| **OSC 1 WAVE / OSC 2 WAVE / OSC 3 WAVE** | Waveform (Wave 1–16, or the names of loaded user waves) for each oscillator. |
| **LOAD .WAV** | Opens a file browser to load a user waveform into the *User Custom WAV* bank. |
| **WAVE POS** | Morphs through the frames of OSC 1's wavetable. |
| **WT INTERP** | Wavetable interpolation / smoothness between frames. |
| **FORMANT** | Shifts the spectral formant of the wavetable without changing pitch. |

#### Unison / HyperSaw

| Control | Description |
|---|---|
| **UNISON** | Number of stacked voices for OSC 1: *1 Voice*, *3 Voices*, *5 Voices*, *7 SuperSaw*, *9 HyperSaw*. |
| **DETUNE** | Amount of detune between unison voices. |
| **UNISON SPREAD** | Stereo spread of the unison voices. |
| **UNISON MIX** | Level of the unison stack in the mix. |
| **HYPERSAW** (toggle) | Enables the dedicated HyperSaw engine. |
| **HS DENS** | HyperSaw density (how many/how tightly packed the saw layers are). |
| **HS DET** | HyperSaw detune. |
| **HS SUB** | Level of the sub layer under the HyperSaw. |
| **HS SYNC** | Amount of hard-sync applied inside the HyperSaw stack. |

#### Oscillator 1 / 2 / 3 mix and tuning

| Control | Description |
|---|---|
| **OSC1/2 BAL** | Balance between OSC 1 and OSC 2. |
| **OSC 1 SEMI / OSC 1 FINE** | OSC 1 coarse (semitones) and fine tuning. |
| **OSC 2 MIX / SEMI / FINE** | OSC 2 level, coarse and fine tuning. |
| **OSC 3 MIX / SEMI / FINE** | OSC 3 level, coarse and fine tuning. |
| **TI2 O3 MODE** | OSC 3 behaviour: *Off*, *Slave* (follows OSC 2), *Saw*, *Pulse*, *Triangle*, *Sine*. |
| **SYNC** (toggle) | Oscillator hard-sync. |
| **PHASE INIT** | Starting phase of the oscillators at note-on. |
| **PUNCH** | Adds an attack transient ("punch") at note-on. |

#### FM, sub, noise and ring mod

| Control | Description |
|---|---|
| **FM MODE** | FM source: *Pos-Tri*, *Wave*, *Noise*, *In L/R* (external input). |
| **FM AMT** | Depth of FM applied to the oscillators. |
| **SUB SHAPE** | Sub-oscillator waveform: *Sine*, *Triangle*, *Pulse*. |
| **SUB LEVEL** | Sub-oscillator level. |
| **NOISE LEVEL** | Noise generator level. |
| **NOISE COLOR** | Tone of the noise (dark ↔ bright). |
| **RING MOD** | Ring-modulator mix. |

#### Audio-rate poly-modulation

| Control | Description |
|---|---|
| **OSC3->1 FM** | OSC 3 frequency-modulates OSC 1 pitch. |
| **OSC3->WAVE** | OSC 3 modulates OSC 1 wave position. |
| **OSC3->F1** | OSC 3 modulates Filter 1 cutoff. |
| **ENV2->1 PT** | Envelope 2 modulates OSC 1 pitch (pitch-envelope amount). |

#### Voice / performance

| Control | Description |
|---|---|
| **KEY MODE** | *Poly* (up to 16 voices) or *Mono 1–4* (monophonic behaviours with differing legato/retrigger handling). |
| **GLIDE** | Portamento time between notes. |
| **PB UP / PB DN** | Pitch-bend range up and down. |

### Column 02 — Dual ZDF Filters

Two zero-delay-feedback filters process each voice. A dual-filter display shows the combined response.

| Control | Description |
|---|---|
| **SERIAL [F1->F2]** | Filter 1 feeds Filter 2. |
| **PARALLEL** | Both filters process the signal side by side and are summed. |
| **SPLIT** | Oscillators 1+2 are routed to one filter and oscillator 3 + sub to the other. |
| **F1 MODEL** | Filter 1 type (17 models: Jupiter-8, Sequential/OB, Virus TI Cascade, Novation Peak, Diva Circuit ladders and more — LP 24 dB/12 dB, SEM morph, band-pass/notch, high-pass, etc.). Models matching the current BANK are listed first. |
| **F1 CUTOFF** | Filter 1 cutoff frequency (15 Hz – 22 kHz). |
| **F1 RES** | Filter 1 resonance. |
| **F1 ENV AMT** | How much Envelope 2 (filter envelope) moves the cutoff; negative values invert it. |
| **F1 DRIVE** | Input drive into Filter 1. |
| **SEM MORPH** | Morphs the SEM-style filter between LP / notch / HP responses (active for SEM Morph models). |
| **KEY TRACK** | How much the cutoff follows the keyboard (−100 % to +200 %). |
| **KEY BASE** | Note around which key tracking is centred. |
| **F2 MODE** | Filter 2 type (LP/BP/HP/Notch 12 dB, 24 dB variants, Sculptor, Vowel/Formant, Diva Bite, Peak overdrive, Tilt Morph, etc.). |
| **F2 CUTOFF / F2 RES** | Filter 2 cutoff and resonance. |
| **F2 ENV AMT** | Envelope 2 amount applied to Filter 2 cutoff. |
| **F2 SPREAD** | Offsets Filter 2 cutoff from Filter 1 (in Serial/Parallel) for formant-like or wide sounds. |
| **CASCADE** | Analog cascade overload stage: *Off*, *1-Pole*–*4-Pole*. |
| **OVERLOAD** | Amount of saturation in the cascade stage. |
| **LO-FI SAT** | Lo-fi saturation type: *Off*, *Bit Reducer*, *Rate Reducer*, *Rectifier*, *WaveShaper*, *LP Sat*, *HP Sat*. |
| **SAT AMT** | Amount of the selected lo-fi saturation. |

### Column 03 — Envelopes & LFOs

#### Envelopes
Four ADSR envelopes, each with **ATTACK**, **DECAY**, **SUSTAIN**, **RELEASE**:

| Envelope | Default role |
|---|---|
| **ENV 1 (AMP)** | Controls the voice amplitude. |
| **ENV 2 (FLT)** | Filter envelope (used by F1/F2 ENV AMT and ENV2->1 PT). |
| **ENV 3 (MOD)** | General modulation source (Mod Matrix: *Env 3 (Mod)*). |
| **ENV 4 (AUX)** | Auxiliary modulation source (Mod Matrix: *Env 4 (Mod)*). |

**SLOPE** (beside ENV 1 and ENV 2): makes the sustain stage rise or fall over time instead of holding level.

#### LFOs
Select **LFO 1 / LFO 2 / LFO 3** with the tab buttons; a scope shows the current shape.

| Control | Description |
|---|---|
| **Wave menu** | *Sine*, *Triangle*, *Saw Up*, *Ramp Down*, *Square*, *S&H Random*, *Smooth Rand*. |
| **RATE** | LFO speed in Hz when SYNC is off. |
| **SYNC** | Locks the LFO to host tempo using the division menu. |
| **Division menu** | Used when SYNC is on: 4/1, 2/1, 1/1, 1/2D, 1/2, 1/2T, 1/4D, 1/4, 1/4T, 1/8D, 1/8, 1/8T, 1/16, 1/32. |
| **RETRIG** | Restarts the LFO phase on every note-on. |
| **Mode menu** (LFO 1 & 2) | *Mode: Poly* (independent per voice), *Mode: Mono* (one shared LFO), *Mode: Env* (one-shot, envelope-like). |
| **CONTOUR** (LFO 1 & 2) | Reshapes the LFO waveform (curvature/skew). |
| **KEYTRK** (LFO 1 & 2) | How much LFO rate follows the keyboard. |

LFOs only affect sound when routed in the Mod Matrix.

### Column 04 — Amp & Master FX

The effects area is a set of **tabbed cards**; click a tab to show that effect's controls. All effects remain active even when their tab is hidden.

#### Chorus / Phaser (tabs: CHORUS, PHASER)

| Chorus | |
|---|---|
| **MIX** | Wet/dry balance. |
| **RATE** | Modulation speed. |
| **DEPTH** | Modulation depth. |

| Phaser | |
|---|---|
| **MIX** | Wet/dry balance. |
| **RATE** | Sweep speed. |
| **SWEEP** | Sweep depth. |
| **FEEDBACK** | Resonance of the phaser notches. |

#### Delay / Reverb (tabs: DELAY, REVERB)

| Delay | |
|---|---|
| **Tape mode menu** | *Classic*, *Tape Clocked*, *Tape Free*, *Tape Doppler*. |
| **Clock div menu** | Tempo-synced time: *Off*, 1/16, 1/8, 1/4, 1/2, 3/16, 3/8, 1/8T, 1/4T. *Off* uses TIME. |
| **MIX** | Wet/dry balance. |
| **TIME** | Delay time in ms (1 – 2500 ms) when clock div is *Off*. |
| **FEEDBACK** | Repeats; values above ~100 % self-oscillate. |
| **Tape feedback (200 %)** | Extended tape-style feedback control for runaway repeats. |

| Reverb (8×8 feedback-delay network) | |
|---|---|
| **MIX** | Wet/dry balance. |
| **DECAY** | Tail length. |
| **SIZE** | Room size. |
| **DAMPING** | High-frequency absorption in the tail. |

#### Distortion / EQ (tabs: DIST / BST, 3-BAND EQ)

| Distortion / Boost | |
|---|---|
| **Type menu** | *Off*, *Light*, *Soft*, *Middle*, *Hard*, *Digital*, *Shaper*, *Rectifier*, *BitReducer*, *RateReducer*. |
| **DIST AMT** | Distortion intensity. |
| **ANLG BST** | Analog bass-boost amount. |
| **BST TUNE** | Centre frequency of the analog boost. |

| 3-Band EQ | |
|---|---|
| **LOW dB / MID dB / HIGH dB** | Gain for each band. |
| **LOW FRQ / MID FRQ / HI FRQ** | Band frequencies. |
| **MID Q** | Bandwidth of the mid band. |

#### Drift / Glue (tabs: DRIFT, GLUE / LIM)

| Analog Drift | |
|---|---|
| **VINTAGE DRIFT** | Per-voice random pitch/component drift, emulating analog tolerances. |
| **VOICE SPREAD** | Random stereo pan spread across voices. |

| Master Glue / Limiter | |
|---|---|
| **GLUE THR** | Compressor threshold (−40 to 0 dB). |
| **RATIO** | Compression ratio (1:1 – 20:1). |
| **MAKEUP** | Makeup gain. |
| **CEILING** | Output limiter ceiling. |

#### Master section

| Control | Description |
|---|---|
| **QUANTIZE** | Knob quantize: *Off*, 1/4, 1/8, 1/16, 1/32 — snaps knob movement to musical step values when set. |
| **MASTER GAIN** | Final output level (0 – 150 %). |
| **GR readout & bar** | Shows gain reduction in dB from the Glue/Limiter (e.g. `GR -3.2 dB`). |
| **Stereo meter** | Left/right output peak meter. |

---

## 4. MOD MATRIX (32) Page

Title: *32-slot polyphonic & global modulation matrix*. Each of the 32 slots (**M01 – M32**) has three controls:

| Control | Description |
|---|---|
| **Source** | Where modulation comes from. |
| **Destination** | The parameter being modulated. |
| **Amount** | Depth of modulation (use negative values to invert). |

**Sources (14):** Off, Env 1 (Amp), Env 2 (Filter), Env 3 (Mod), Env 4 (Mod), LFO 1, LFO 2, LFO 3, Velocity, Mod Wheel, Aftertouch, Key Track, Animate 1, Animate 2.

**Destinations (23):** Off, Osc 1 Pitch, Osc 1 Wave Pos, Osc 2 Pitch, Osc 3 Pitch, Unison Detune, Osc 2 Mix, Osc 3 Mix, Sub Mix, Filter 1 Cutoff, Filter 1 Res, Filter 1 Drive, SEM Morph, Filter 2 Cutoff, Filter 2 Res, Voice Spread, LFO 1 Rate, LFO 2 Rate, Chorus Mix, Delay Mix, Phaser Mix, Reverb Mix, Master Gain.

**Example:** Slot M01 = *Mod Wheel* → *Filter 1 Cutoff*, amount +50 %: pushing the mod wheel opens the filter. Slot M02 = *Animate 1* → *Reverb Mix* plus slot M03 = *Animate 1* → *Delay Mix* makes one knob blend in both effects.

Several slots may target the same destination; their effects add.

---

## 5. PRESETS Page

A three-column library browser.

**Left columns — filters**

| Element | Description |
|---|---|
| **Search box** | Filters by preset name, tags and author as you type. |
| **CLEAR** | Clears the search and all filters. |
| **Bank list** | *All Banks*, *Favorites*, *Factory*, *User* and any custom/imported banks. |
| **+ BANK / DEL BANK** | Create a new bank (name typed into the NAME field), or delete the selected custom/imported bank. *All Banks*, *Favorites*, *Factory* and *User* cannot be deleted. |
| **CATEGORIES** | Filter by category (Bass, Lead, Pad, Pluck, Keys, Arp, Brass, FX, drums, etc.). |
| **Tag list** | Filter by tag. |

**Centre — preset list**
Columns: **PATCH NAME**, **BANK**, **CATEGORY**. Click a preset to load it; a star marks favorites. The status line (top right) reports what just happened.

**Toolbar**

| Button | Description |
|---|---|
| **IMPORT...** | Import a single patch or bank (`.h16`, `.h2p`, `.syx`, `.mid`/`.midi`, `.xml`). |
| **BATCH IMPORT...** | Convert and import a whole folder. |
| **RESCAN** | Rescan the preset folders on disk. |

**Inspector / user-preset creator**

| Field / Button | Description |
|---|---|
| **NAME / AUTHOR / TAGS / NOTES** | Metadata for the patch. Tags are comma-separated. |
| **BANK / CATEGORY** | Where the patch is saved and how it is categorized. |
| **SAVE USER PRESET** | Saves the current sound as a new user preset. |
| **UPDATE METADATA** | Edits name, tags, etc. of the selected user preset. |
| **TOGGLE FAV \*** | Adds or removes the selected preset from *Favorites*. |
| **DELETE PRESET** | Deletes the selected user preset. |

Factory presets are read-only: to modify one, change it and use **SAVE USER PRESET**.

---

## 6. MULTI 16 Page

HyperION16 is 16-part multitimbral: each **part** holds its own full patch. Parts are laid out as 16 strips (2 columns × 8 rows).

**Sub-header**

| Control | Description |
|---|---|
| **MIXER** | Shows volume / pan / reverb-send on every strip. |
| **KEY / VEL ZONES** | Shows key range, velocity range and transpose on every strip. |
| **LOAD .H16M / SAVE .H16M** | Load or save the entire 16-part performance (all patches, routing, mixer and arpeggiators). |
| **Active part label** | Shows which part is being edited on the other pages. |

**Per-part strip (common)**

| Control | Description |
|---|---|
| **P01 – P16** | Select this part for editing — the SIGNAL FLOW, MOD MATRIX and ARP pages then edit that part. |
| **Patch button** | Shows the part's patch (initially *Init Patch*). Click to open a menu: *Open Preset Browser for Part n…* or choose a patch grouped by Bank → Category. |
| **ON** | Enables/disables the part. |
| **M** | Mute. |
| **S** | Solo. |
| **MIDI CH** | *Omni* or channel 1–16 that this part listens to. |
| **OUT BUS** | Output pair (Out 1/2 … Out 31/32) for multi-output hosts. |

**MIXER page**

| Control | Description |
|---|---|
| **VOLUME** | Part level (0 – 150 %); readout in dB. Default 85 %. |
| **PAN** | −1.0 (L) to +1.0 (R). |
| **REV SEND** | Amount sent to the global reverb. |

**KEY / VEL ZONES page**

| Control | Description |
|---|---|
| **KEY LOW / KEY HIGH** | Note range (0–127) that triggers the part. Lets you split or layer the keyboard. |
| **VEL LOW / VEL HIGH** | Velocity range (0–127) that triggers the part — for velocity layers. |
| **TRANSPOSE** | ±24 semitones. |

Typical setups: *Layer* (same range, several parts), *Split* (non-overlapping KEY ranges), *Velocity switch* (different VEL ranges).

---

## 7. ARP 32 Page

Each part has its own **polymetric arpeggiator**. The header reads `PART n // POLYMETRIC ARP` for the active part. Lanes can have different lengths (1–32 steps), so patterns shift against each other.

**Top controls**

| Control | Description |
|---|---|
| **Pattern menu** | 24 factory patterns (e.g. *Virus TI2 Classic 16*, *Acid 303 Slide & Accent*, *Euclidean 5/16 Pulse*, *Triplet Gallop*, *Init Straight 16ths*). Loading one fills every lane. |
| **Mode** | Note order: *Off*, *Up*, *Down*, *Up/Down*, *Random*, *Chord*, *As Played*, *Converge*, *Diverge*. |
| **Rate** | Step length: 1/4, 1/8, 1/8T, 1/16, 1/16T, 1/32, 1/2, 1/4T. |
| **Octave range** | 1 – 4 octaves. |
| **Scale / Root** | Quantizes notes to a scale: *Chromatic, Major, Minor, Dorian, Phrygian, Lydian, Mixolydian, Pent Maj, Pent Min, Harm Min, Blues*, with root C – B. |
| **Gate** | Note length, 10 – 99 %. |
| **Swing** | 0 – 75 %. |
| **LATCH** | Keeps the arp running after keys are released. |
| **SYNC** | Locks the arp to host tempo. |
| **DICE ALL** | Randomizes every lane (locked steps are preserved). |

**Step grid (7 lanes):** **GATE**, **HOLD**, **OCTAVE**, **VELOCITY**, **PARAM 1**, **PARAM 2**, **PARAM 3**.
Click/drag on a step to set its value. **Right-click** a step to **lock** it (a white dot appears) so dice cannot change it.

**Per-lane controls**

| Control | Description |
|---|---|
| **ON** | Enables the lane. |
| **− / STEPS / +** | Lane length (1–32); drag or double-click the STEPS field to type. |
| **Direction** | *FWD*, *REV*, *PND* (pendulum), *RND* (random). |
| **< SHIFT / SHIFT >** | Rotate the lane's steps left / right. |
| **DICE** | Randomizes this lane's unlocked steps. |

**PARAM 1–3 lanes** can control any [Mod Matrix destination](#4-mod-matrix-32-page) per step:

| Control | Description |
|---|---|
| **Destination menu** | Parameter to sequence. |
| **Depth** | −100 % to +100 %. |
| **BI** | Bipolar: step values swing both above and below centre. |

---

## 8. Importing Waveforms and Patches

**Waveforms** — drag a `.wav`, `.aif` or `.aiff` onto the wavetable scope, or click **LOAD .WAV**. File layouts are detected automatically: AKWF (600 samples), Virus/Serum (2048), Novation Peak (5×512), WaveEdit (64×256), or any single-cycle capture. Loaded waves appear in the *User Custom WAV* bank.

**Patches** — use **IMPORT** (header or Presets page) for `.h16`, `.h2p`, `.syx`, `.mid`/`.midi` and `.xml`; use **BATCH** to convert whole folders. File types used by the synth itself: `.h16p` (single patch), `.h16m` (16-part multi performance).

---

## 9. Tips & Conventions

- **Start simple:** pick a preset, then adjust F1 CUTOFF, ENV 1 and the FX mixes.
- **Add movement:** assign an LFO or ANIMATE knob to Filter 1 Cutoff / Osc 1 Wave Pos in the Mod Matrix.
- **Fat sounds:** UNISON 7/9 + DETUNE + HYPERSAW, then SERIAL filtering and Chorus.
- **Analog feel:** raise VINTAGE DRIFT and VOICE SPREAD.
- **CPU:** reduce unison voices and the number of enabled parts in MULTI 16.
- **Parameter ranges and exact units** can be seen on each knob's value readout or in your DAW's automation list.
- Multi-part editing: the part chosen with P01–P16 on MULTI 16 is the one all other pages edit.
