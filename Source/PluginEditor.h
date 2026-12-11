#pragma once
#include <JuceHeader.h>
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
    void configureKnob(juce::Slider& slider, juce::Label& label, const juce::String& text);
    void refreshWaveformMenu();
    void openWavFileChooser();

    HyperION16AudioProcessor& audioProcessor;
    SingleSuite::SingleSuiteLookAndFeel lookAndFeel;
    WavetableScopeComponent waveScope;

    // Top Selectors
    juce::ComboBox bankBox, waveBox, unisonBox, f1ModelBox, routingBox, f2ModeBox;
    juce::Label    bankLabel, waveLabel, unisonLabel, f1ModelLabel, routingLabel, f2ModeLabel;
    juce::TextButton loadWavButton { "LOAD .WAV" };

    // Row 1: Oscillators & Sub (6 knobs)
    juce::Slider wavePosSlider, unisonDetuneSlider, osc2MixSlider, osc2SemiSlider, osc3MixSlider, subMixSlider;
    juce::Label  wavePosLabel,  unisonDetuneLabel,  osc2MixLabel,  osc2SemiLabel,  osc3MixLabel,  subMixLabel;

    // Row 2: Dual ZDF Filters (6 knobs)
    juce::Slider f1CutoffSlider, f1ResSlider, f1EnvAmtSlider, f1DriveSlider, semMorphSlider, f2CutoffSlider;
    juce::Label  f1CutoffLabel,  f1ResLabel,  f1EnvAmtLabel,  f1DriveLabel,  semMorphLabel,  f2CutoffLabel;

    // Row 3: Analog Vintage Drift & Master FX (6 knobs)
    juce::Slider f2ResSlider, vintageSlider, spreadSlider, chorusMixSlider, delayMixSlider, masterGainSlider;
    juce::Label  f2ResLabel,  vintageLabel,  spreadLabel,  chorusMixLabel,  delayMixLabel,  masterGainLabel;

    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAtt  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    std::unique_ptr<ComboAtt>  bankAtt, waveAtt, unisonAtt, f1ModelAtt, routingAtt, f2ModeAtt;
    std::unique_ptr<SliderAtt> wavePosAtt, unisonDetuneAtt, osc2MixAtt, osc2SemiAtt, osc3MixAtt, subMixAtt;
    std::unique_ptr<SliderAtt> f1CutoffAtt, f1ResAtt, f1EnvAmtAtt, f1DriveAtt, semMorphAtt, f2CutoffAtt;
    std::unique_ptr<SliderAtt> f2ResAtt, vintageAtt, spreadAtt, chorusMixAtt, delayMixAtt, masterGainAtt;

    std::unique_ptr<juce::FileChooser> fileChooser;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HyperION16AudioProcessorEditor)
};
