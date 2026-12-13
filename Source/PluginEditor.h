#pragma once
#include <JuceHeader.h>
#include <array>
#include "PluginProcessor.h"
#include "UI/CyberThemeEngine.h"
#include "UI/CyberLookAndFeel.h"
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
    void setSelectedLfoTab(int lfoIndex);
    void setModFxTab(int tabIndex);
    void setTimeFxTab(int tabIndex);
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

    // Live Visualizers
    Redtails::UI::Wavetable3DVisualizer wave3DScope;
    Redtails::UI::DualFilterVisualizer  dualFilterScope;
    Redtails::UI::EnvLfoVisualizer      envLfoScope;
    Redtails::UI::StereoLevelMeter      stereoMeter;

    ActiveView activeView = ActiveView::SignalFlow;
    bool showingMatrixOverlay = false;
    std::vector<Redtails::Synth::PresetManager::PresetEntry> topBarPresets;
    int  selectedLfoTab = 0;
    int  modFxTab = 0;  // 0 = CHORUS, 1 = PHASER
    int  timeFxTab = 0; // 0 = DELAY,  1 = REVERB
    int  dynFxTab = 0;  // 0 = DRIFT,  1 = MASTER DYNAMICS

    // Targeted repaint state (avoids 30 Hz full-window redraws)
    juce::Rectangle<int> grBarBounds;
    int   lastFilterRouting = -1;
    float lastGrDb = -1.0f;
    int   meterDecayTicks = 0;
    float lastWaveHash   = -1.0f;
    float lastFilterHash = -1.0f;
    float lastEnvLfoHash = -1.0f;

    // =====================================================================
    // TOP HEADER BAR (View Toggle, Theme + Auto-Sync, Animate 1/2, Preset Browser)
    // =====================================================================
    juce::TextButton synthViewBtn  { "SIGNAL FLOW" };
    juce::TextButton matrixViewBtn { "MOD MATRIX (16)" };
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
    // COLUMN 01: OSCILLATORS, UNISON, SUB & POLY-MOD
    // =====================================================================
    juce::ComboBox   bankBox, waveBox, osc2WaveBox, osc3WaveBox, unisonBox, subShapeBox;
    juce::Label      bankLabel, waveLabel, osc2WaveLabel, osc3WaveLabel, unisonLabel, subShapeLabel;
    juce::TextButton loadWavButton { "LOAD .WAV" };

    juce::Slider wavePosSlider, unisonDetuneSlider, unisonSpreadSlider;
    juce::Label  wavePosLabel,  unisonDetuneLabel,  unisonSpreadLabel;

    juce::Slider osc2MixSlider, osc2SemiSlider, osc2FineSlider;
    juce::Label  osc2MixLabel,  osc2SemiLabel,  osc2FineLabel;

    juce::Slider osc3MixSlider, osc3SemiSlider, osc3FineSlider;
    juce::Label  osc3MixLabel,  osc3SemiLabel,  osc3FineLabel;

    juce::Slider subMixSlider, noiseLevelSlider, noiseColorSlider;
    juce::Label  subMixLabel,  noiseLevelLabel,  noiseColorLabel;

    juce::Slider xmodOsc3PitchSlider, xmodOsc3WaveSlider, xmodOsc3FiltSlider, xmodEnv2PitchSlider;
    juce::Label  xmodOsc3PitchLabel,  xmodOsc3WaveLabel,  xmodOsc3FiltLabel,  xmodEnv2PitchLabel;

    // =====================================================================
    // COLUMN 02: DUAL ZDF FILTERS (Serial / Parallel / Split)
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

    // =====================================================================
    // COLUMN 03: 3 ANALOG ADSR ENVELOPES & 3 TEMPO-SYNCED LFOs
    // =====================================================================
    std::array<juce::Slider, 12> envSliders;
    std::array<juce::Label, 12>  envLabels;

    std::array<juce::TextButton, 3>   lfoTabBtns {
        juce::TextButton("LFO 1"), juce::TextButton("LFO 2"), juce::TextButton("LFO 3")
    };
    std::array<juce::ComboBox, 3>     lfoWaveBoxes, lfoDivBoxes;
    std::array<juce::ToggleButton, 3> lfoSyncToggles, lfoRetrigToggles;
    std::array<juce::Slider, 3>       lfoRateSliders;
    std::array<juce::Label, 3>        lfoRateLabels;

    // =====================================================================
    // COLUMN 04: AMP, ANALOG DRIFT, MASTER FX & MASTERING DYNAMICS
    // =====================================================================
    juce::TextButton chorusTabBtn { "CHORUS" };
    juce::TextButton phaserTabBtn { "PHASER" };

    juce::Slider chorusMixSlider, chorusRateSlider, chorusDepthSlider;
    juce::Label  chorusMixLabel,  chorusRateLabel,  chorusDepthLabel;

    juce::Slider phaserMixSlider, phaserRateSlider, phaserDepthSlider, phaserFeedbackSlider;
    juce::Label  phaserMixLabel,  phaserRateLabel,  phaserDepthLabel,  phaserFeedbackLabel;

    juce::TextButton delayTabBtn  { "DELAY" };
    juce::TextButton reverbTabBtn { "REVERB" };

    juce::Slider delayMixSlider, delayTimeSlider, delayFeedbackSlider;
    juce::Label  delayMixLabel,  delayTimeLabel,  delayFeedbackLabel;

    juce::Slider reverbMixSlider, reverbDecaySlider, reverbSizeSlider, reverbDampSlider;
    juce::Label  reverbMixLabel,  reverbDecayLabel,  reverbSizeLabel,  reverbDampLabel;

    juce::TextButton driftTabBtn { "DRIFT" };
    juce::TextButton glueTabBtn  { "GLUE / LIM" };

    juce::Slider vintageSlider, spreadSlider;
    juce::Label  vintageLabel,  spreadLabel;

    juce::Slider glueThreshSlider, glueRatioSlider, glueMakeupSlider, limiterCeilingSlider;
    juce::Label  glueThreshLabel,  glueRatioLabel,  glueMakeupLabel,  limiterCeilingLabel;

    juce::Slider masterGainSlider;
    juce::Label  masterGainLabel;
    juce::Label  grReadoutLabel;

    // =====================================================================
    // MODULATION MATRIX OVERLAY (16 SLOTS)
    // =====================================================================
    std::array<juce::Label, 16>    modSlotLabels;
    std::array<juce::ComboBox, 16> modSrcBoxes;
    std::array<juce::ComboBox, 16> modDstBoxes;
    std::array<juce::Slider, 16>   modAmtSliders;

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
    std::unique_ptr<SliderAtt> wavePosAtt, unisonDetuneAtt, unisonSpreadAtt;
    std::unique_ptr<SliderAtt> osc2MixAtt, osc2SemiAtt, osc2FineAtt;
    std::unique_ptr<SliderAtt> osc3MixAtt, osc3SemiAtt, osc3FineAtt;
    std::unique_ptr<SliderAtt> subMixAtt, noiseLevelAtt, noiseColorAtt;
    std::unique_ptr<SliderAtt> xmodOsc3PitchAtt, xmodOsc3WaveAtt, xmodOsc3FiltAtt, xmodEnv2PitchAtt;

    std::unique_ptr<ComboAtt>  f1ModelAtt, f2ModeAtt;
    std::unique_ptr<SliderAtt> f1CutoffAtt, f1ResAtt, f1EnvAmtAtt, f1DriveAtt, semMorphAtt, keyTrackAtt;
    std::unique_ptr<SliderAtt> f2CutoffAtt, f2ResAtt, f2EnvAmtAtt, f2SpreadAtt;

    std::array<std::unique_ptr<SliderAtt>, 12> envAtts;
    std::array<std::unique_ptr<ComboAtt>, 3>   lfoWaveAtts, lfoDivAtts;
    std::array<std::unique_ptr<ButtonAtt>, 3>  lfoSyncAtts, lfoRetrigAtts;
    std::array<std::unique_ptr<SliderAtt>, 3>  lfoRateAtts;

    std::unique_ptr<SliderAtt> chorusMixAtt, chorusRateAtt, chorusDepthAtt;
    std::unique_ptr<SliderAtt> phaserMixAtt, phaserRateAtt, phaserDepthAtt, phaserFeedbackAtt;
    std::unique_ptr<SliderAtt> delayMixAtt, delayTimeAtt, delayFeedbackAtt;
    std::unique_ptr<SliderAtt> reverbMixAtt, reverbDecayAtt, reverbSizeAtt, reverbDampAtt;
    std::unique_ptr<SliderAtt> vintageAtt, spreadAtt;
    std::unique_ptr<SliderAtt> glueThreshAtt, glueRatioAtt, glueMakeupAtt, limiterCeilingAtt;
    std::unique_ptr<SliderAtt> masterGainAtt;

    std::array<std::unique_ptr<ComboAtt>, 16>  modSrcAtts, modDstAtts;
    std::array<std::unique_ptr<SliderAtt>, 16> modAmtAtts;

    std::unique_ptr<juce::FileChooser> fileChooser;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HyperION16AudioProcessorEditor)
};