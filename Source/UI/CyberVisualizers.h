#pragma once
#include <JuceHeader.h>
#include <array>
#include <cmath>
#include <algorithm>
#include "CyberThemeEngine.h"
#include "../Synth/WavetableBank.h"
#include "../Synth/ZDFFilter.h"

namespace Redtails::UI {

// =========================================================================
// 1. 3D Isometric Multi-Frame Wavetable & HyperSaw Visualizer
// =========================================================================
class Wavetable3DVisualizer : public juce::Component,
                                public juce::FileDragAndDropTarget {
public:
    Wavetable3DVisualizer(CyberThemeEngine& themeRef,
                          const Redtails::Synth::WavetableBank& bankRef,
                          juce::AudioProcessorValueTreeState& stateRef)
        : themeEngine(themeRef), bank(bankRef), apvts(stateRef) {}

    void paint(juce::Graphics& g) override {
        const auto pal = themeEngine.getCurrentPalette();
        const auto bounds = getLocalBounds().toFloat().reduced(1.0f);

        g.setColour(pal.scopeBg);
        g.fillRoundedRectangle(bounds, 6.0f);

        // Subtle perspective grid
        g.setColour(pal.borderSubtle.withAlpha(0.45f));
        for (int i = 1; i < 4; ++i) {
            const float y = bounds.getY() + bounds.getHeight() * (static_cast<float>(i) / 4.0f);
            g.drawHorizontalLine(static_cast<int>(y), bounds.getX() + 6.0f, bounds.getRight() - 6.0f);
        }
        for (int i = 1; i < 6; ++i) {
            const float x = bounds.getX() + bounds.getWidth() * (static_cast<float>(i) / 6.0f);
            g.drawVerticalLine(static_cast<int>(x), bounds.getY() + 6.0f, bounds.getBottom() - 6.0f);
        }

        const auto bankId = static_cast<Redtails::Synth::SynthBankId>(
            static_cast<int>(apvts.getRawParameterValue("osc1Bank")->load()));
        const int waveIdx = static_cast<int>(apvts.getRawParameterValue("osc1Wave")->load());
        const float morphPos = apvts.getRawParameterValue("wavePos")->load();
        const int unisonIdx = static_cast<int>(apvts.getRawParameterValue("unisonVoices")->load());
        static constexpr int kUnisonCounts[4] = { 1, 3, 5, 7 };
        const int unisonCount = kUnisonCounts[std::clamp(unisonIdx, 0, 3)];

        auto activeTable = bank.getWavetable(bankId, waveIdx);
        if (activeTable != nullptr) {
            // Draw 7 isometric slices behind/in front of active morph position
            constexpr int kNumSlices = 7;
            const float x0 = bounds.getX() + 14.0f;
            const float w  = bounds.getWidth() - 48.0f;
            const float yCenterBase = bounds.getCentreY() + 10.0f;
            const float ampScale = (bounds.getHeight() - 42.0f) * 0.36f;

            for (int s = kNumSlices - 1; s >= 0; --s) {
                const float sliceNorm = static_cast<float>(s) / static_cast<float>(kNumSlices - 1);
                activeTable->renderPreviewCurve(sliceNorm, previewSamples);

                const float depthX = sliceNorm * 22.0f;
                const float depthY = -sliceNorm * 18.0f;
                const float distToActive = std::abs(sliceNorm - morphPos);
                const bool isClosest = distToActive < (0.5f / static_cast<float>(kNumSlices - 1));

                juce::Path slicePath;
                for (int i = 0; i < 256; i += 2) {
                    const float t = static_cast<float>(i) / 255.0f;
                    const float px = x0 + depthX + t * w;
                    const float py = yCenterBase + depthY - previewSamples[static_cast<size_t>(i)] * ampScale;
                    if (i == 0) slicePath.startNewSubPath(px, py);
                    else        slicePath.lineTo(px, py);
                }

                const auto sliceCol = isClosest
                    ? pal.accentPrimary
                    : pal.accentPrimary.interpolatedWith(pal.accentSecondary, sliceNorm).withAlpha(0.28f);

                g.setColour(sliceCol);
                g.strokePath(slicePath, juce::PathStrokeType(isClosest ? 2.0f : 1.0f));
            }

            // Highlight exact active morph slice on top
            activeTable->renderPreviewCurve(morphPos, previewSamples);
            const float activeDepthX = morphPos * 22.0f;
            const float activeDepthY = -morphPos * 18.0f;

            juce::Path activePath;
            for (int i = 0; i < 256; ++i) {
                const float t = static_cast<float>(i) / 255.0f;
                const float px = x0 + activeDepthX + t * w;
                const float py = yCenterBase + activeDepthY - previewSamples[static_cast<size_t>(i)] * ampScale;
                if (i == 0) activePath.startNewSubPath(px, py);
                else        activePath.lineTo(px, py);
            }

            g.setColour(pal.accentPrimary.withAlpha(0.28f));
            g.strokePath(activePath, juce::PathStrokeType(4.5f));
            g.setColour(pal.accentPrimary);
            g.strokePath(activePath, juce::PathStrokeType(2.0f));

            // Mini HyperSaw voice bar indicator in bottom-right corner
            const float barAreaW = 42.0f;
            const float barX0 = bounds.getRight() - barAreaW - 8.0f;
            const float barY1 = bounds.getBottom() - 6.0f;
            for (int u = 0; u < 7; ++u) {
                const bool activeVoice = u < unisonCount;
                const float bh = activeVoice ? (6.0f + static_cast<float>((u % 3) + 1) * 3.0f) : 3.0f;
                g.setColour(activeVoice ? pal.accentSecondary : pal.borderSubtle);
                g.fillRect(barX0 + static_cast<float>(u) * 5.5f, barY1 - bh, 3.5f, bh);
            }

            // Top-left & bottom-left HUD readouts
            g.setColour(pal.textPrimary);
            g.setFont(juce::FontOptions(10.0f, juce::Font::bold));
            g.drawText(activeTable->name.toUpperCase() + " // " + juce::String(unisonCount) + "x UNISON",
                       bounds.reduced(8.0f, 4.0f).removeFromTop(14.0f), juce::Justification::centredLeft);

            g.setColour(pal.textMuted);
            g.setFont(juce::FontOptions(9.0f));
            g.drawText(statusBanner, bounds.reduced(8.0f, 4.0f).removeFromBottom(13.0f), juce::Justification::centredLeft);
        }

        g.setColour(isDragHover ? pal.accentSecondary : pal.borderGlow);
        g.drawRoundedRectangle(bounds, 6.0f, isDragHover ? 2.0f : 1.0f);
    }

    bool isInterestedInFileDrag(const juce::StringArray& files) override {
        for (const auto& f : files)
            if (f.endsWithIgnoreCase(".wav") || f.endsWithIgnoreCase(".aif") || f.endsWithIgnoreCase(".aiff"))
                return true;
        return false;
    }

    void fileDragEnter(const juce::StringArray&, int, int) override { isDragHover = true; repaint(); }
    void fileDragExit(const juce::StringArray&) override { isDragHover = false; repaint(); }

    void filesDropped(const juce::StringArray& files, int, int) override {
        isDragHover = false;
        if (onFilesDropped)
            onFilesDropped(files);
        repaint();
    }

    void setStatusBanner(const juce::String& msg) { statusBanner = msg; repaint(); }
    std::function<void(const juce::StringArray&)> onFilesDropped;

private:
    CyberThemeEngine& themeEngine;
    const Redtails::Synth::WavetableBank& bank;
    juce::AudioProcessorValueTreeState& apvts;
    std::array<float, 256> previewSamples{};
    bool isDragHover = false;
    juce::String statusBanner = "10 MIP BANDS // DROP .WAV";
};

// =========================================================================
// 2. Dual ZDF Multimode Filter Frequency Response Visualizer
// =========================================================================
class DualFilterVisualizer : public juce::Component {
public:
    DualFilterVisualizer(CyberThemeEngine& themeRef, juce::AudioProcessorValueTreeState& stateRef)
        : themeEngine(themeRef), apvts(stateRef) {}

    void paint(juce::Graphics& g) override {
        const auto pal = themeEngine.getCurrentPalette();
        const auto bounds = getLocalBounds().toFloat().reduced(1.0f);

        g.setColour(pal.scopeBg);
        g.fillRoundedRectangle(bounds, 6.0f);

        // Log-frequency grid lines (100 Hz, 1 kHz, 10 kHz) & dB horizontal lines
        g.setColour(pal.borderSubtle.withAlpha(0.45f));
        for (int i = 1; i < 4; ++i) {
            const float y = bounds.getY() + bounds.getHeight() * (static_cast<float>(i) / 4.0f);
            g.drawHorizontalLine(static_cast<int>(y), bounds.getX() + 6.0f, bounds.getRight() - 6.0f);
        }
        const float freqs[3] = { 100.0f, 1000.0f, 10000.0f };
        for (float f : freqs) {
            const float normX = std::log10(f / 20.0f) / std::log10(20000.0f / 20.0f);
            const float x = bounds.getX() + 8.0f + normX * (bounds.getWidth() - 16.0f);
            g.drawVerticalLine(static_cast<int>(x), bounds.getY() + 6.0f, bounds.getBottom() - 6.0f);
        }

        const int f1Model   = static_cast<int>(apvts.getRawParameterValue("filter1Model")->load());
        const float f1Cut   = apvts.getRawParameterValue("filter1Cutoff")->load();
        const float f1Res   = apvts.getRawParameterValue("filter1Res")->load();
        const float semMorph = apvts.getRawParameterValue("semMorph")->load();

        const int f2Mode    = static_cast<int>(apvts.getRawParameterValue("filter2Mode")->load());
        const float f2Cut   = apvts.getRawParameterValue("filter2Cutoff")->load();
        const float f2Res   = apvts.getRawParameterValue("filter2Res")->load();

        const float x0 = bounds.getX() + 8.0f;
        const float w  = bounds.getWidth() - 16.0f;
        const float yZeroDb = bounds.getY() + bounds.getHeight() * 0.44f;
        const float dbScale = bounds.getHeight() * 0.014f;

        juce::Path pathF1, pathF2;
        constexpr int kSteps = 120;

        for (int i = 0; i <= kSteps; ++i) {
            const float t = static_cast<float>(i) / static_cast<float>(kSteps);
            const float freq = 20.0f * std::pow(1000.0f, t); // 20 Hz to 20 kHz
            const float px = x0 + t * w;

            // Filter 1 dB approximation
            const float r1 = freq / std::max(20.0f, f1Cut);
            float db1 = 0.0f;
            if (f1Model == 0) { // Jupiter LP 24dB
                const float denom = std::sqrt(std::pow(1.0f - r1 * r1, 2.0f) + std::pow(r1 * (1.65f - f1Res * 1.52f), 2.0f));
                db1 = -24.0f * std::log10(std::max(0.06f, denom)) - 12.0f * std::log10(1.0f + r1 * r1);
            } else if (f1Model == 1) { // Jupiter LP 12dB
                const float denom = std::sqrt(std::pow(1.0f - r1 * r1, 2.0f) + std::pow(r1 * (1.65f - f1Res * 1.48f), 2.0f));
                db1 = -20.0f * std::log10(std::max(0.07f, denom));
            } else { // Oberheim SEM LP -> Notch -> HP
                const float q = 0.65f + f1Res * 9.0f;
                const float lpMag = 1.0f / std::sqrt(std::pow(1.0f - r1 * r1, 2.0f) + std::pow(r1 / q, 2.0f));
                const float hpMag = (r1 * r1) * lpMag;
                const float mag = (1.0f - semMorph) * lpMag + semMorph * hpMag;
                db1 = 20.0f * std::log10(std::max(0.03f, mag));
            }
            db1 = std::clamp(db1, -34.0f, 18.0f);
            const float py1 = std::clamp(yZeroDb - db1 * dbScale, bounds.getY() + 6.0f, bounds.getBottom() - 6.0f);

            // Filter 2 dB approximation (LP, BP, HP, Notch)
            const float r2 = freq / std::max(20.0f, f2Cut);
            const float q2 = 0.7f + f2Res * 8.5f;
            const float baseDen = std::sqrt(std::pow(1.0f - r2 * r2, 2.0f) + std::pow(r2 / q2, 2.0f));
            float mag2 = 1.0f / baseDen;
            if (f2Mode == 1) mag2 = (r2 / q2) / baseDen;
            else if (f2Mode == 2) mag2 = (r2 * r2) / baseDen;
            else if (f2Mode == 3) mag2 = std::abs(1.0f - r2 * r2) / baseDen;

            const float db2 = std::clamp(20.0f * std::log10(std::max(0.03f, mag2)), -34.0f, 18.0f);
            const float py2 = std::clamp(yZeroDb - db2 * dbScale, bounds.getY() + 6.0f, bounds.getBottom() - 6.0f);

            if (i == 0) {
                pathF1.startNewSubPath(px, py1);
                pathF2.startNewSubPath(px, py2);
            } else {
                pathF1.lineTo(px, py1);
                pathF2.lineTo(px, py2);
            }
        }

        // Draw Filter 2 curve (secondary accent)
        g.setColour(pal.accentSecondary.withAlpha(0.22f));
        g.strokePath(pathF2, juce::PathStrokeType(4.0f));
        g.setColour(pal.accentSecondary);
        g.strokePath(pathF2, juce::PathStrokeType(1.75f));

        // Draw Filter 1 curve (primary accent)
        g.setColour(pal.accentPrimary.withAlpha(0.26f));
        g.strokePath(pathF1, juce::PathStrokeType(4.5f));
        g.setColour(pal.accentPrimary);
        g.strokePath(pathF1, juce::PathStrokeType(2.0f));

        // Cutoff crosshair nodes
        auto drawNode = [&](float cutHz, float resVal, juce::Colour col) {
            const float nx = std::log10(std::clamp(cutHz, 20.0f, 20000.0f) / 20.0f) / 3.0f;
            const float cx = x0 + nx * w;
            const float cy = std::clamp(yZeroDb - (resVal * 15.0f) * dbScale, bounds.getY() + 10.0f, bounds.getBottom() - 10.0f);
            g.setColour(col.withAlpha(0.35f));
            g.fillEllipse(cx - 6.0f, cy - 6.0f, 12.0f, 12.0f);
            g.setColour(col);
            g.fillEllipse(cx - 3.0f, cy - 3.0f, 6.0f, 6.0f);
        };
        drawNode(f1Cut, f1Res, pal.accentPrimary);
        drawNode(f2Cut, f2Res, pal.accentSecondary);

        // Labels
        g.setFont(juce::FontOptions(9.5f, juce::Font::bold));
        g.setColour(pal.accentPrimary);
        g.drawText("FILTER 1: " + juce::String(static_cast<int>(f1Cut)) + " Hz",
                   bounds.reduced(8.0f, 4.0f).removeFromTop(14.0f), juce::Justification::centredLeft);

        g.setColour(pal.accentSecondary);
        g.drawText("FILTER 2: " + juce::String(static_cast<int>(f2Cut)) + " Hz",
                   bounds.reduced(8.0f, 4.0f).removeFromTop(14.0f), juce::Justification::centredRight);

        g.setColour(pal.borderGlow);
        g.drawRoundedRectangle(bounds, 6.0f, 1.0f);
    }

private:
    CyberThemeEngine& themeEngine;
    juce::AudioProcessorValueTreeState& apvts;
};

// =========================================================================
// 3. Full-Width Multi-Envelope Scope Visualizer
// =========================================================================
class EnvLfoVisualizer : public juce::Component {
public:
    EnvLfoVisualizer(CyberThemeEngine& themeRef, juce::AudioProcessorValueTreeState& stateRef)
        : themeEngine(themeRef), apvts(stateRef) {}

    void paint(juce::Graphics& g) override {
        const auto pal = themeEngine.getCurrentPalette();
        const auto bounds = getLocalBounds().toFloat().reduced(1.0f);

        g.setColour(pal.scopeBg);
        g.fillRoundedRectangle(bounds, 6.0f);

        // Draw 3 side-by-side ADSR envelope curves across full scope width
        auto envArea = bounds.reduced(6.0f, 5.0f);
        const float singleEnvW = (envArea.getWidth() - 8.0f) / 3.0f;
        const char* envNames[3] = { "ENV 1", "ENV 2", "ENV 3" };
        const char* prefixes[3] = { "env1", "env2", "env3" };

        for (int e = 0; e < 3; ++e) {
            auto box = envArea.withX(envArea.getX() + static_cast<float>(e) * (singleEnvW + 4.0f))
                              .withWidth(singleEnvW);
            const auto col = (e == 0) ? pal.accentPrimary : ((e == 1) ? pal.accentSecondary : pal.accentTertiary);

            g.setColour(pal.borderSubtle.withAlpha(0.55f));
            g.drawRoundedRectangle(box, 4.0f, 0.8f);

            const juce::String p(prefixes[e]);
            const float a = std::clamp(apvts.getRawParameterValue(p + "A")->load() / 4.0f, 0.04f, 0.32f);
            const float d = std::clamp(apvts.getRawParameterValue(p + "D")->load() / 4.0f, 0.06f, 0.34f);
            const float s = std::clamp(apvts.getRawParameterValue(p + "S")->load(), 0.0f, 1.0f);
            const float r = std::clamp(apvts.getRawParameterValue(p + "R")->load() / 4.0f, 0.06f, 0.30f);

            const float x0 = box.getX() + 5.0f;
            const float w  = box.getWidth() - 10.0f;
            const float yBottom = box.getBottom() - 5.0f;
            const float yTop    = box.getY() + 15.0f;
            const float h       = yBottom - yTop;

            const float xA = x0 + a * w;
            const float xD = xA + d * w;
            const float xS = std::max(xD + 6.0f, box.getRight() - 5.0f - r * w);
            const float xR = box.getRight() - 5.0f;
            const float yS = yBottom - s * h;

            juce::Path envPath;
            envPath.startNewSubPath(x0, yBottom);
            envPath.quadraticTo(x0 + (xA - x0) * 0.35f, yTop + h * 0.15f, xA, yTop);
            envPath.quadraticTo(xA + (xD - xA) * 0.35f, yS, xD, yS);
            envPath.lineTo(xS, yS);
            envPath.quadraticTo(xS + (xR - xS) * 0.35f, yBottom, xR, yBottom);

            g.setColour(col.withAlpha(0.22f));
            g.strokePath(envPath, juce::PathStrokeType(3.5f));
            g.setColour(col);
            g.strokePath(envPath, juce::PathStrokeType(1.7f));

            // Breakpoint nodes
            for (auto pt : { juce::Point<float>(xA, yTop), juce::Point<float>(xD, yS), juce::Point<float>(xS, yS) }) {
                g.fillEllipse(pt.x - 2.3f, pt.y - 2.3f, 4.6f, 4.6f);
            }

            g.setColour(col);
            g.setFont(juce::FontOptions(8.5f, juce::Font::bold));
            g.drawText(envNames[e], box.reduced(5.0f, 2.0f).removeFromTop(12.0f), juce::Justification::centredLeft);
        }

        g.setColour(pal.borderGlow);
        g.drawRoundedRectangle(bounds, 6.0f, 1.0f);
    }

private:
    CyberThemeEngine& themeEngine;
    juce::AudioProcessorValueTreeState& apvts;
};

// =========================================================================
// 3B. Selected LFO Waveform Scope Visualizer (Embedded in LFO Card)
// =========================================================================
class SingleLfoVisualizer : public juce::Component {
public:
    SingleLfoVisualizer(CyberThemeEngine& themeRef, juce::AudioProcessorValueTreeState& stateRef)
        : themeEngine(themeRef), apvts(stateRef) {}

    void setSelectedLfo(int lfoIndex) {
        const int clamped = std::clamp(lfoIndex, 0, 2);
        if (selectedLfo != clamped) {
            selectedLfo = clamped;
            repaint();
        }
    }

    void paint(juce::Graphics& g) override {
        const auto pal = themeEngine.getCurrentPalette();
        const auto bounds = getLocalBounds().toFloat().reduced(1.0f);

        g.setColour(pal.scopeBg);
        g.fillRoundedRectangle(bounds, 5.0f);

        const auto col = (selectedLfo == 0)
            ? pal.accentPrimary
            : ((selectedLfo == 1) ? pal.accentSecondary : pal.accentTertiary);

        const float lx0   = bounds.getX() + 6.0f;
        const float lw    = bounds.getWidth() - 12.0f;
        const float lyMid = bounds.getCentreY() + 4.0f;
        const float lAmp  = (bounds.getHeight() - 20.0f) * 0.44f;

        // Subtle center zero-axis line
        g.setColour(pal.borderSubtle.withAlpha(0.45f));
        g.drawHorizontalLine(static_cast<int>(lyMid), lx0, lx0 + lw);

        const juce::String prefix = "lfo" + juce::String(selectedLfo + 1);
        const int waveType = static_cast<int>(apvts.getRawParameterValue(prefix + "Wave")->load());
        float contour = 0.0f;
        if (selectedLfo < 2) {
            if (auto* cParam = apvts.getRawParameterValue(prefix + "_contour"))
                contour = std::clamp(cParam->load(), -1.0f, 1.0f);
        }

        juce::Path lfoPath;
        constexpr int kPoints = 64;
        for (int i = 0; i <= kPoints; ++i) {
            const float p = static_cast<float>(i) / static_cast<float>(kPoints);
            float val = 0.0f;
            switch (waveType) {
                case 0: val = std::sin(p * juce::MathConstants<float>::twoPi); break;
                case 1: val = (p < 0.5f) ? (4.0f * p - 1.0f) : (3.0f - 4.0f * p); break;
                case 2: val = 2.0f * p - 1.0f; break;
                case 3: val = 1.0f - 2.0f * p; break;
                case 4: val = (p < 0.5f) ? 1.0f : -1.0f; break;
                case 5: val = (i < 16) ? 0.7f : ((i < 32) ? -0.5f : ((i < 48) ? 0.9f : -0.8f)); break;
                default: val = std::sin(p * 6.28318f) * 0.65f + std::cos(p * 12.566f) * 0.35f; break;
            }

            if (std::abs(contour) > 0.001f) {
                const float shaped = std::tanh(val * (1.0f + std::abs(contour) * 2.2f));
                val = (contour > 0.0f)
                    ? juce::jmap(contour, 0.0f, 1.0f, val, shaped)
                    : juce::jmap(-contour, 0.0f, 1.0f, val, val * std::abs(val));
            }

            const float px = lx0 + p * lw;
            const float py = lyMid - std::clamp(val, -1.0f, 1.0f) * lAmp;
            if (i == 0) lfoPath.startNewSubPath(px, py);
            else        lfoPath.lineTo(px, py);
        }

        g.setColour(col.withAlpha(0.24f));
        g.strokePath(lfoPath, juce::PathStrokeType(3.8f));
        g.setColour(col);
        g.strokePath(lfoPath, juce::PathStrokeType(1.75f));

        g.setColour(col);
        g.setFont(juce::FontOptions(8.5f, juce::Font::bold));
        g.drawText("LFO " + juce::String(selectedLfo + 1),
                   bounds.reduced(6.0f, 2.0f).removeFromTop(12.0f), juce::Justification::centredLeft);

        g.setColour(pal.borderGlow);
        g.drawRoundedRectangle(bounds, 5.0f, 1.0f);
    }

private:
    CyberThemeEngine& themeEngine;
    juce::AudioProcessorValueTreeState& apvts;
    int selectedLfo = 0;
};

// =========================================================================
// 4. Stereo LED Peak Output Meter
// =========================================================================
class StereoLevelMeter : public juce::Component {
public:
    explicit StereoLevelMeter(CyberThemeEngine& themeRef) : themeEngine(themeRef) {}

    void setLevels(float newL, float newR) noexcept {
        levelL = std::max(newL, levelL * 0.84f);
        levelR = std::max(newR, levelR * 0.84f);
    }

    void paint(juce::Graphics& g) override {
        const auto pal = themeEngine.getCurrentPalette();
        const auto bounds = getLocalBounds().toFloat().reduced(1.0f);

        g.setColour(pal.scopeBg);
        g.fillRoundedRectangle(bounds, 5.0f);

        auto inner = bounds.reduced(4.0f, 6.0f);
        const float colW = (inner.getWidth() - 3.0f) * 0.5f;
        auto barL = inner.removeFromLeft(colW);
        inner.removeFromLeft(3.0f);
        auto barR = inner;

        constexpr int kSegments = 24;
        const float segH = (barL.getHeight() - static_cast<float>(kSegments - 1) * 1.5f) / static_cast<float>(kSegments);

        auto drawBar = [&](juce::Rectangle<float> bar, float lvl) {
            const float db = juce::Decibels::gainToDecibels(std::max(1.0e-5f, lvl), -60.0f);
            const float norm = std::clamp((db + 60.0f) / 63.0f, 0.0f, 1.0f);
            const int litCount = static_cast<int>(norm * static_cast<float>(kSegments));

            for (int s = 0; s < kSegments; ++s) {
                const float y = bar.getBottom() - static_cast<float>(s + 1) * (segH + 1.5f) + 1.5f;
                const bool lit = s < litCount;
                juce::Colour col = pal.accentPrimary;
                if (s >= kSegments - 3) col = pal.accentSecondary;
                else if (s >= kSegments - 7) col = pal.accentTertiary;

                g.setColour(lit ? col : col.withAlpha(0.14f));
                g.fillRoundedRectangle(bar.getX(), y, bar.getWidth(), segH, 1.0f);
            }
        };

        drawBar(barL, levelL);
        drawBar(barR, levelR);

        g.setColour(pal.borderSubtle);
        g.drawRoundedRectangle(bounds, 5.0f, 1.0f);
    }

private:
    CyberThemeEngine& themeEngine;
    float levelL = 0.0f;
    float levelR = 0.0f;
};

} // namespace Redtails::UI
