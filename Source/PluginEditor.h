#pragma once
#include <JuceHeader.h>
#include <array>
#include "PluginProcessor.h"
#include "Synth/Phase4ParameterDefs.h"
#include "UI/CyberThemeEngine.h"
#include "UI/CyberLookAndFeel.h"
#include "UI/Hyperion16LogoData.h"
#include "UI/CyberVisualizers.h"
#include "UI/PresetBrowserView.h"
#include "UI/MultiMixerView.h"
#include "UI/ArpeggiatorGridView.h"

class HyperION16AudioProcessorEditor : public juce::AudioProcessorEditor,
                                       private juce::Timer {
public:
    explicit HyperION16AudioProcessorEditor(HyperION16AudioProcessor&);
    ~HyperION16AudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    enum class ActiveView { SignalFlow = 0, ModMatrix = 1, PresetBrowser = 2, MultiMixer = 3, ArpGrid = 4 };
    void setActiveView(ActiveView newView);
    void refreshPresetMenu();
    void populateFilterMenusForBank(int bankIdx);
    void syncFilterMenusFromAPVTS();
    void setSelectedLfoTab(int lfoIndex);
    void setModFxTab(int tabIndex);
    void setTimeFxTab(int tabIndex);
    void setToneFxTab(int tabIndex);
    void setDynFxTab(int tabIndex);
    void configureKnob(juce::Slider& slider, juce::Label& label, const juce::String& text, bool secondaryAccent = false);
    void refreshWaveformMenu();
    void openWavFileChooser();
    void openImportPatchChooser();
    void openSavePresetChooser();
    void openBatchConvertChooser();
    void openLoadMultiChooser();
    void openSaveMultiChooser();
    void syncThemeToSelectedBank(int bankIdx);
    void syncHeaderLabelColours();

    HyperION16AudioProcessor& audioProcessor;
    Redtails::UI::CyberThemeEngine themeEngine;
    Redtails::UI::CyberLookAndFeel lookAndFeel;
    juce::Image logoImage;

    // Live Visualizers
    Redtails::UI::Wavetable3DVisualizer wave3DScope;
    Redtails::UI::DualFilterVisualizer  dualFilterScope;
    Redtails::UI::EnvLfoVisualizer      envLfoScope;
    Redtails::UI::SingleLfoVisualizer   singleLfoScope;
    Redtails::UI::StereoLevelMeter      stereoMeter;

    ActiveView activeView = ActiveView::SignalFlow;
    bool showingMatrixOverlay = false;
    std::vector<Redtails::Synth::PresetManager::PresetEntry> topBarPresets;
    int  selectedLfoTab = 0;
    int  modFxTab = 0;  // 0 = CHORUS, 1 = PHASER
    int  timeFxTab = 0; // 0 = DELAY,  1 = REVERB
    int  toneFxTab = 0; // 0 = DIST/BOOST, 1 = 3-BAND EQ
    int  dynFxTab = 0;  // 0 = DRIFT,  1 = MASTER DYNAMICS

    // Targeted repaint state (avoids 30 Hz full-window redraws)
    juce::Rectangle<int> grBarBounds;
    int   lastFilterRouting = -1;
    int   lastOsc1Bank      = -1;
    int   lastFilter1Model  = -1;
    int   lastFilter2Mode   = -1;
    float lastGrDb = -1.0f;
    int   meterDecayTicks = 0;
    float lastWaveHash   = -1.0f;
    float lastFilterHash = -1.0f;
    float lastEnvLfoHash = -1.0f;

    // =====================================================================
    // TOP HEADER BAR (Logo, View Toggle, Preset Browser, Theme, Animate 1/2)
    // =====================================================================
    juce::TextButton synthViewBtn  { "SIGNAL FLOW" };
    juce::TextButton matrixViewBtn { "MOD MATRIX (32)" };
    juce::TextButton presetViewBtn { "PRESETS" };
    juce::TextButton multiViewBtn  { "MULTI 16" };
    juce::TextButton arpViewBtn    { "ARP 32" };
    Redtails::UI::PresetBrowserView   presetBrowser;
    Redtails::UI::MultiMixerView      multiMixerView;
    Redtails::UI::ArpeggiatorGridView arpGridView;

    juce::ComboBox     themeBox;
    juce::Label        themeLabel;
    juce::ToggleButton autoThemeToggle { "AUTO" };

    juce::Slider animate1Slider, animate2Slider;
    juce::Label  animate1Label,  animate2Label;

    // Factory Preset & Patch Translator Browser
    juce::TextButton prevPresetBtn  { "<" };
    juce::TextButton nextPresetBtn  { ">" };
    juce::ComboBox   presetBox;
    juce::TextButton importPatchBtn { "IMPORT" };
    juce::TextButton savePresetBtn  { "SAVE" };
    juce::TextButton batchPatchBtn  { "BATCH" };

    // =====================================================================
    // COLUMN 01: OSCILLATORS, UNISON, TI2 PARITY & POLY-MOD
    // =====================================================================
    juce::ComboBox   bankBox, waveBox, osc2WaveBox, osc3WaveBox, unisonBox, subShapeBox;
    juce::Label      bankLabel, waveLabel, osc2WaveLabel, osc3WaveLabel, unisonLabel, subShapeLabel;
    juce::TextButton loadWavButton { "LOAD .WAV" };

    juce::Slider wavePosSlider, unisonDetuneSlider, unisonSpreadSlider, unisonMixSlider;
    juce::Label  wavePosLabel,  unisonDetuneLabel,  unisonSpreadLabel,  unisonMixLabel;

    juce::Slider osc2MixSlider, osc2SemiSlider, osc2FineSlider;
    juce::Label  osc2MixLabel,  osc2SemiLabel,  osc2FineLabel;

    juce::Slider osc3MixSlider, osc3SemiSlider, osc3FineSlider;
    juce::Label  osc3MixLabel,  osc3SemiLabel,  osc3FineLabel;

    juce::Slider subMixSlider, noiseLevelSlider, noiseColorSlider, ringModSlider;
    juce::Label  subMixLabel,  noiseLevelLabel,  noiseColorLabel,  ringModLabel;

    juce::Slider xmodOsc3PitchSlider, xmodOsc3WaveSlider, xmodOsc3FiltSlider, xmodEnv2PitchSlider;
    juce::Label  xmodOsc3PitchLabel,  xmodOsc3WaveLabel,  xmodOsc3FiltLabel,  xmodEnv2PitchLabel;

    // Phase 4 TI2 Oscillator & HyperSaw Controls
    juce::ComboBox     osc3ModeBox, oscFmModeBox;
    juce::Label        osc3ModeLabel, oscFmModeLabel;
    juce::Slider       oscBalanceSlider, oscFmAmtSlider, oscPhaseInitSlider, oscPunchSlider;
    juce::Label        oscBalanceLabel,  oscFmAmtLabel,  oscPhaseInitLabel,  oscPunchLabel;
    juce::Slider       wtInterpSlider, wtFormantSlider;
    juce::Label        wtInterpLabel,  wtFormantLabel;

    juce::ToggleButton hypersawEnableToggle { "HYPERSAW" };
    juce::Slider       hypersawDensitySlider, hypersawDetuneSlider, hypersawSubMixSlider, hypersawSyncSlider;
    juce::Label        hypersawDensityLabel,  hypersawDetuneLabel,  hypersawSubMixLabel,  hypersawSyncLabel;

    // Phase 5 TI2 Osc 1 & Voice Controls
    juce::ComboBox     monoModeBox;
    juce::Label        monoModeLabel;
    juce::ToggleButton oscSyncToggle { "SYNC" };
    juce::Slider       osc1SemiSlider, osc1FineSlider, portamentoSlider, pitchBendUpSlider, pitchBendDownSlider;
    juce::Label        osc1SemiLabel,  osc1FineLabel,  portamentoLabel,  pitchBendUpLabel,  pitchBendDownLabel;

    // =====================================================================
    // COLUMN 02: DUAL ZDF FILTERS + ANALOG CASCADE + LO-FI SATURATION
    // =====================================================================
    juce::TextButton routeSerialBtn   { "SERIAL [F1->F2]" };
    juce::TextButton routeParallelBtn { "PARALLEL" };
    juce::TextButton routeSplitBtn    { "SPLIT" };

    juce::ComboBox f1ModelBox, f2ModeBox;
    juce::Label    f1ModelLabel, f2ModeLabel;

    juce::Slider f1CutoffSlider, f1ResSlider, f1EnvAmtSlider, f1DriveSlider, semMorphSlider, keyTrackSlider;
    juce::Label  f1CutoffLabel,  f1ResLabel,  f1EnvAmtLabel,  f1DriveLabel,  semMorphLabel,  keyTrackLabel;

    juce::Slider f2CutoffSlider, f2ResSlider, f2EnvAmtSlider, f2SpreadSlider;
    juce::Label  f2CutoffLabel,  f2ResLabel,  f2EnvAmtLabel,  f2SpreadLabel;

    // Phase 4 Analog Cascade & Lo-Fi Saturation Controls
    juce::ComboBox fltCascadeModeBox, satLoFiModeBox;
    juce::Label    fltCascadeModeLabel, satLoFiModeLabel;
    juce::Slider   fltCascadeOverloadSlider, fltKeyBaseSlider, satLoFiAmtSlider;
    juce::Label    fltCascadeOverloadLabel,  fltKeyBaseLabel,  satLoFiAmtLabel;

    // =====================================================================
    // COLUMN 03: 5-STAGE ADSTR ENVELOPES & EXTENDED TI2 LFOs
    // =====================================================================
    std::array<juce::Slider, 16> envSliders;
    std::array<juce::Label, 16>  envLabels;

    juce::Slider ampSustainSlopeSlider, fltSustainSlopeSlider;
    juce::Label  ampSustainSlopeLabel,  fltSustainSlopeLabel;

    std::array<juce::TextButton, 3>   lfoTabBtns {
        juce::TextButton("LFO 1"), juce::TextButton("LFO 2"), juce::TextButton("LFO 3")
    };
    std::array<juce::ComboBox, 3>     lfoWaveBoxes, lfoDivBoxes;
    std::array<juce::ToggleButton, 3> lfoSyncToggles, lfoRetrigToggles;
    std::array<juce::Slider, 3>       lfoRateSliders;
    std::array<juce::Label, 3>        lfoRateLabels;

    // Phase 4 Extended TI2 LFO 1 & LFO 2 Controls
    std::array<juce::ComboBox, 2>     lfoTi2ModeBoxes;
    std::array<juce::Slider, 2>       lfoContourSliders, lfoKeyfollowSliders;
    std::array<juce::Label, 2>        lfoContourLabels,  lfoKeyfollowLabels;

    // =====================================================================
    // COLUMN 04: AMP, ANALOG DRIFT, TAPE DELAY 200%, MASTER FX & QUANTIZE
    // =====================================================================
    juce::TextButton chorusTabBtn { "CHORUS" };
    juce::TextButton phaserTabBtn { "PHASER" };

    juce::Slider chorusMixSlider, chorusRateSlider, chorusDepthSlider;
    juce::Label  chorusMixLabel,  chorusRateLabel,  chorusDepthLabel;

    juce::Slider phaserMixSlider, phaserRateSlider, phaserDepthSlider, phaserFeedbackSlider;
    juce::Label  phaserMixLabel,  phaserRateLabel,  phaserDepthLabel,  phaserFeedbackLabel;

    juce::TextButton delayTabBtn  { "DELAY" };
    juce::TextButton reverbTabBtn { "REVERB" };

    juce::ComboBox delayTapeModeBox, delayClockDivBox;
    juce::Slider   delayMixSlider, delayTimeSlider, delayFeedbackSlider, delayTapeFdbk200Slider;
    juce::Label    delayMixLabel,  delayTimeLabel,  delayFeedbackLabel,  delayTapeFdbk200Label;

    juce::Slider reverbMixSlider, reverbDecaySlider, reverbSizeSlider, reverbDampSlider;
    juce::Label  reverbMixLabel,  reverbDecayLabel,  reverbSizeLabel,  reverbDampLabel;

    juce::TextButton distTabBtn { "DIST / BST" };
    juce::TextButton eqTabBtn   { "3-BAND EQ" };
    juce::ComboBox   distTypeBox;
    juce::Slider     distIntensitySlider, analogBoostSlider, analogBoostTuneSlider;
    juce::Label      distIntensityLabel,  analogBoostLabel,  analogBoostTuneLabel;
    juce::Slider     eqLowGainSlider, eqMidGainSlider, eqHighGainSlider;
    juce::Label      eqLowGainLabel,  eqMidGainLabel,  eqHighGainLabel;
    juce::Slider     eqLowFreqSlider, eqMidFreqSlider, eqMidQSlider, eqHighFreqSlider;
    juce::Label      eqLowFreqLabel,  eqMidFreqLabel,  eqMidQLabel,  eqHighFreqLabel;

    juce::TextButton driftTabBtn { "DRIFT" };
    juce::TextButton glueTabBtn  { "GLUE / LIM" };

    juce::Slider vintageSlider, spreadSlider;
    juce::Label  vintageLabel,  spreadLabel;

    juce::Slider glueThreshSlider, glueRatioSlider, glueMakeupSlider, limiterCeilingSlider;
    juce::Label  glueThreshLabel,  glueRatioLabel,  glueMakeupLabel,  limiterCeilingLabel;

    juce::ComboBox knobQuantizeBox;
    juce::Label    knobQuantizeLabel;

    juce::Slider masterGainSlider;
    juce::Label  masterGainLabel;
    juce::Label  grReadoutLabel;

    // =====================================================================
    // MODULATION MATRIX OVERLAY (32 SLOTS)
    // =====================================================================
    std::array<juce::Label, 32>    modSlotLabels;
    std::array<juce::ComboBox, 32> modSrcBoxes;
    std::array<juce::ComboBox, 32> modDstBoxes;
    std::array<juce::Slider, 32>   modAmtSliders;

    // =====================================================================
    // APVTS ATTACHMENTS
    // =====================================================================
    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAtt  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using ButtonAtt = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<ComboAtt>  themeAtt;
    std::unique_ptr<ButtonAtt> autoThemeAtt;
    std::unique_ptr<SliderAtt> animate1Att, animate2Att;

    std::unique_ptr<ComboAtt>  bankAtt, waveAtt, osc2WaveAtt, osc3WaveAtt, unisonAtt, subShapeAtt;
    std::unique_ptr<SliderAtt> wavePosAtt, unisonDetuneAtt, unisonSpreadAtt, unisonMixAtt;
    std::unique_ptr<SliderAtt> osc2MixAtt, osc2SemiAtt, osc2FineAtt;
    std::unique_ptr<SliderAtt> osc3MixAtt, osc3SemiAtt, osc3FineAtt;
    std::unique_ptr<SliderAtt> subMixAtt, noiseLevelAtt, noiseColorAtt, ringModAtt;
    std::unique_ptr<SliderAtt> xmodOsc3PitchAtt, xmodOsc3WaveAtt, xmodOsc3FiltAtt, xmodEnv2PitchAtt;

    std::unique_ptr<ComboAtt>  osc3ModeAtt, oscFmModeAtt;
    std::unique_ptr<SliderAtt> oscBalanceAtt, oscFmAmtAtt, oscPhaseInitAtt, oscPunchAtt;
    std::unique_ptr<SliderAtt> wtInterpAtt, wtFormantAtt;
    std::unique_ptr<ButtonAtt> hypersawEnableAtt;
    std::unique_ptr<SliderAtt> hypersawDensityAtt, hypersawDetuneAtt, hypersawSubMixAtt, hypersawSyncAtt;
    std::unique_ptr<ComboAtt>  monoModeAtt;
    std::unique_ptr<ButtonAtt> oscSyncAtt;
    std::unique_ptr<SliderAtt> osc1SemiAtt, osc1FineAtt, portamentoAtt, pitchBendUpAtt, pitchBendDownAtt;

    std::unique_ptr<ComboAtt>  f1ModelAtt, f2ModeAtt;
    std::unique_ptr<SliderAtt> f1CutoffAtt, f1ResAtt, f1EnvAmtAtt, f1DriveAtt, semMorphAtt, keyTrackAtt;
    std::unique_ptr<SliderAtt> f2CutoffAtt, f2ResAtt, f2EnvAmtAtt, f2SpreadAtt;

    std::unique_ptr<ComboAtt>  fltCascadeModeAtt, satLoFiModeAtt;
    std::unique_ptr<SliderAtt> fltCascadeOverloadAtt, fltKeyBaseAtt, satLoFiAmtAtt;

    std::array<std::unique_ptr<SliderAtt>, 16> envAtts;
    std::unique_ptr<SliderAtt> ampSustainSlopeAtt, fltSustainSlopeAtt;

    std::array<std::unique_ptr<ComboAtt>, 3>   lfoWaveAtts, lfoDivAtts;
    std::array<std::unique_ptr<ButtonAtt>, 3>  lfoSyncAtts, lfoRetrigAtts;
    std::array<std::unique_ptr<SliderAtt>, 3>  lfoRateAtts;

    std::array<std::unique_ptr<ComboAtt>, 2>   lfoTi2ModeAtts;
    std::array<std::unique_ptr<SliderAtt>, 2>  lfoContourAtts, lfoKeyfollowAtts;

    std::unique_ptr<SliderAtt> chorusMixAtt, chorusRateAtt, chorusDepthAtt;
    std::unique_ptr<SliderAtt> phaserMixAtt, phaserRateAtt, phaserDepthAtt, phaserFeedbackAtt;
    std::unique_ptr<ComboAtt>  delayTapeModeAtt, delayClockDivAtt;
    std::unique_ptr<ComboAtt>  distTypeAtt;
    std::unique_ptr<SliderAtt> distIntensityAtt, analogBoostAtt, analogBoostTuneAtt;
    std::unique_ptr<SliderAtt> eqLowGainAtt, eqMidGainAtt, eqHighGainAtt;
    std::unique_ptr<SliderAtt> eqLowFreqAtt, eqMidFreqAtt, eqMidQAtt, eqHighFreqAtt;
    std::unique_ptr<SliderAtt> delayMixAtt, delayTimeAtt, delayFeedbackAtt, delayTapeFdbk200Att;
    std::unique_ptr<SliderAtt> reverbMixAtt, reverbDecayAtt, reverbSizeAtt, reverbDampAtt;
    std::unique_ptr<SliderAtt> vintageAtt, spreadAtt;
    std::unique_ptr<SliderAtt> glueThreshAtt, glueRatioAtt, glueMakeupAtt, limiterCeilingAtt;
    std::unique_ptr<ComboAtt>  knobQuantizeAtt;
    std::atomic<float>* knobQuantizeParam = nullptr;
    std::unique_ptr<SliderAtt> masterGainAtt;

    std::array<std::unique_ptr<ComboAtt>, 32>  modSrcAtts, modDstAtts;
    std::array<std::unique_ptr<SliderAtt>, 32> modAmtAtts;

    std::unique_ptr<juce::FileChooser> fileChooser;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HyperION16AudioProcessorEditor)
};