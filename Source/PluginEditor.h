#pragma once
#include <JuceHeader.h>
#include <array>
#include "PluginProcessor.h"
#include "UI/SingleSuiteLookAndFeel.h"

class WavetableScopeComponent : public juce::Component,
                                public juce::FileDragAndDropTarget,
                                private juce::Timer {
public:
    explicit WavetableScopeComponent(HyperION16AudioProcessor& processor);
    ~WavetableScopeComponent() override { stopTimer(); }

    void paint(juce::Graphics& g) override;

    bool isInterestedInFileDrag(const juce::StringArray& files) override;
    void fileDragEnter(const juce::StringArray&, int, int) override { isDragHover = true; repaint(); }
    void fileDragExit(const juce::StringArray&) override { isDragHover = false; repaint(); }
    void filesDropped(const juce::StringArray& files, int, int) override;

    void setStatusBanner(const juce::String& text) { statusBanner = text; repaint(); }
    std::function<void()> onCustomWavLoaded;

private:
    void timerCallback() override { repaint(); }

    HyperION16AudioProcessor& audioProcessor;
    std::array<float, 256> previewSamples{};
    bool isDragHover = false;
    juce::String statusBanner = "Drag & drop any single-cycle or multi-frame .WAV onto scope";
};

class HyperION16AudioProcessorEditor : public juce::AudioProcessorEditor {
public:
    explicit HyperION16AudioProcessorEditor(HyperION16AudioProcessor&);
    ~HyperION16AudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    enum class ActivePage : int {
        MainSynth = 0,
        Envelopes = 1,
        LFOsAndXMod = 2,
        ModMatrix = 3
    };

    void setActivePage(ActivePage newPage);
    void updatePageVisibility();
    void configureKnob(juce::Slider& slider, juce::Label& label, const juce::String& text);
    void refreshWaveformMenu();
    void openWavFileChooser();

    HyperION16AudioProcessor& audioProcessor;
    SingleSuite::SingleSuiteLookAndFeel lookAndFeel;
    WavetableScopeComponent waveScope;

    ActivePage currentPage = ActivePage::MainSynth;

    // Header Page Navigation & Animate Performance Macros
    juce::TextButton tabMainBtn   { "MAIN SYNTH" };
    juce::TextButton tabEnvBtn    { "ENVELOPES (3x)" };
    juce::TextButton tabLfoBtn    { "LFO & X-MOD" };
    juce::TextButton tabMatrixBtn { "MOD MATRIX (16)" };

    juce::Slider animate1Slider, animate2Slider;
    juce::Label  animate1Label,  animate2Label;

    // =====================================================================
    // PAGE 0: MAIN SYNTH (Oscillators, Dual ZDF Filters, Drift & FX)
    // =====================================================================
    juce::ComboBox bankBox, waveBox, unisonBox, f1ModelBox, routingBox, f2ModeBox;
    juce::Label    bankLabel, waveLabel, unisonLabel, f1ModelLabel, routingLabel, f2ModeLabel;
    juce::TextButton loadWavButton { "LOAD .WAV" };

    juce::Slider wavePosSlider, unisonDetuneSlider, osc2MixSlider, osc2SemiSlider, osc3MixSlider, subMixSlider;
    juce::Label  wavePosLabel,  unisonDetuneLabel,  osc2MixLabel,  osc2SemiLabel,  osc3MixLabel,  subMixLabel;

    juce::Slider f1CutoffSlider, f1ResSlider, f1EnvAmtSlider, f1DriveSlider, semMorphSlider, f2CutoffSlider;
    juce::Label  f1CutoffLabel,  f1ResLabel,  f1EnvAmtLabel,  f1DriveLabel,  semMorphLabel,  f2CutoffLabel;

    juce::Slider f2ResSlider, vintageSlider, spreadSlider, chorusMixSlider, delayMixSlider, masterGainSlider;
    juce::Label  f2ResLabel,  vintageLabel,  spreadLabel,  chorusMixLabel,  delayMixLabel,  masterGainLabel;

    // =====================================================================
    // PAGE 1: 3 ANALOG ADSR ENVELOPES (Env 1 Amp, Env 2 Filter, Env 3 Mod)
    // =====================================================================
    std::array<juce::Slider, 12> envSliders;
    std::array<juce::Label, 12>  envLabels;

    // =====================================================================
    // PAGE 2: 3 TEMPO-SYNCED LFOs & AUDIO-RATE POLY-MOD / X-MOD
    // =====================================================================
    std::array<juce::ComboBox, 3>     lfoWaveBoxes, lfoDivBoxes;
    std::array<juce::ToggleButton, 3> lfoSyncToggles, lfoRetrigToggles;
    std::array<juce::Slider, 3>       lfoRateSliders;
    std::array<juce::Label, 3>        lfoRateLabels, lfoHeaderLabels;

    juce::Slider xmodOsc3PitchSlider, xmodOsc3WaveSlider, xmodOsc3FiltSlider, xmodEnv2PitchSlider;
    juce::Label  xmodOsc3PitchLabel,  xmodOsc3WaveLabel,  xmodOsc3FiltLabel,  xmodEnv2PitchLabel;

    // =====================================================================
    // PAGE 3: 16-SLOT MODULATION MATRIX
    // =====================================================================
    std::array<juce::Label, 16>    modSlotLabels;
    std::array<juce::ComboBox, 16> modSrcBoxes;
    std::array<juce::ComboBox, 16> modDstBoxes;
    std::array<juce::Slider, 16>   modAmtSliders;

    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAtt  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using ButtonAtt = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<SliderAtt> animate1Att, animate2Att;
    std::unique_ptr<ComboAtt>  bankAtt, waveAtt, unisonAtt, f1ModelAtt, routingAtt, f2ModeAtt;
    std::unique_ptr<SliderAtt> wavePosAtt, unisonDetuneAtt, osc2MixAtt, osc2SemiAtt, osc3MixAtt, subMixAtt;
    std::unique_ptr<SliderAtt> f1CutoffAtt, f1ResAtt, f1EnvAmtAtt, f1DriveAtt, semMorphAtt, f2CutoffAtt;
    std::unique_ptr<SliderAtt> f2ResAtt, vintageAtt, spreadAtt, chorusMixAtt, delayMixAtt, masterGainAtt;

    std::array<std::unique_ptr<SliderAtt>, 12> envAtts;
    std::array<std::unique_ptr<ComboAtt>, 3>   lfoWaveAtts, lfoDivAtts;
    std::array<std::unique_ptr<ButtonAtt>, 3>  lfoSyncAtts, lfoRetrigAtts;
    std::array<std::unique_ptr<SliderAtt>, 3>  lfoRateAtts;
    std::unique_ptr<SliderAtt> xmodOsc3PitchAtt, xmodOsc3WaveAtt, xmodOsc3FiltAtt, xmodEnv2PitchAtt;

    std::array<std::unique_ptr<ComboAtt>, 16>  modSrcAtts, modDstAtts;
    std::array<std::unique_ptr<SliderAtt>, 16> modAmtAtts;

    std::unique_ptr<juce::FileChooser> fileChooser;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HyperION16AudioProcessorEditor)
};
