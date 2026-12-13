#pragma once
#include <JuceHeader.h>
#include "CyberThemeEngine.h"
#include <cmath>
#include <algorithm>

namespace Redtails::UI {

class CyberLookAndFeel : public juce::LookAndFeel_V4 {
public:
    explicit CyberLookAndFeel(CyberThemeEngine& engineRef) : themeEngine(engineRef) {
        syncColours();
    }

    void syncColours() {
        const auto pal = themeEngine.getCurrentPalette();
        setColour(juce::Slider::thumbColourId, pal.accentPrimary);
        setColour(juce::Slider::rotarySliderFillColourId, pal.accentPrimary);
        setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xff14171c));
        setColour(juce::Slider::textBoxTextColourId, pal.textPrimary);
        setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
        setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);

        setColour(juce::Label::textColourId, pal.textPrimary);
        setColour(juce::Label::backgroundColourId, juce::Colours::transparentBlack);
        setColour(juce::Label::outlineColourId, juce::Colours::transparentBlack);
        setColour(juce::Label::outlineWhenEditingColourId, pal.accentPrimary.withAlpha(0.55f));
        setColour(juce::ComboBox::backgroundColourId, pal.subCardBg);
        setColour(juce::ComboBox::outlineColourId, pal.borderSubtle);
        setColour(juce::ComboBox::textColourId, pal.textPrimary);
        setColour(juce::ComboBox::arrowColourId, pal.accentPrimary);

        setColour(juce::PopupMenu::backgroundColourId, pal.moduleBg);
        setColour(juce::PopupMenu::textColourId, pal.textPrimary);
        setColour(juce::PopupMenu::highlightedBackgroundColourId, pal.accentPrimary.withAlpha(0.28f));
        setColour(juce::PopupMenu::highlightedTextColourId, juce::Colours::white);

        setColour(juce::ToggleButton::textColourId, pal.textPrimary);
        setColour(juce::ToggleButton::tickColourId, pal.accentPrimary);
    }


    juce::Label* createSliderTextBox(juce::Slider& slider) override
    {
        auto* l = juce::LookAndFeel_V4::createSliderTextBox(slider);
        const auto pal = themeEngine.getCurrentPalette();
        l->setColour(juce::Label::textColourId, pal.textPrimary);
        l->setColour(juce::Label::backgroundColourId, juce::Colours::transparentBlack);
        l->setColour(juce::Label::outlineColourId, juce::Colours::transparentBlack);
        l->setColour(juce::Label::outlineWhenEditingColourId, pal.accentPrimary.withAlpha(0.55f));
        l->setBorderSize(juce::BorderSize<int>(0));
        l->setFont(juce::FontOptions(10.0f, juce::Font::bold));
        return l;
    }

    void drawLabel(juce::Graphics& g, juce::Label& label) override
    {
        g.fillAll(label.findColour(juce::Label::backgroundColourId));

        if (!label.isBeingEdited()) {
            const auto alpha = label.isEnabled() ? 1.0f : 0.5f;
            const juce::Font font(getLabelFont(label));

            g.setColour(label.findColour(juce::Label::textColourId).withMultipliedAlpha(alpha));
            g.setFont(font);

            const auto textArea = getLabelBorderSize(label).subtractedFrom(label.getLocalBounds());
            g.drawFittedText(label.getText(), textArea, label.getJustificationType(),
                             juce::jmax(1, static_cast<int>(static_cast<float>(textArea.getHeight()) / font.getHeight())),
                             label.getMinimumHorizontalScale());
        }
    }

    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, const float rotaryStartAngle,
                          const float rotaryEndAngle, juce::Slider& slider) override
    {
        const auto pal = themeEngine.getCurrentPalette();
        const bool useTertiary  = slider.getProperties().getWithDefault("tertiaryAccent", false);
        const bool useSecondary = slider.getProperties().getWithDefault("secondaryAccent", false);
        const auto activeCol    = useTertiary ? pal.accentTertiary
                                              : (useSecondary ? pal.accentSecondary : pal.accentPrimary);

        const auto bounds = juce::Rectangle<float>(static_cast<float>(x), static_cast<float>(y),
                                                   static_cast<float>(width), static_cast<float>(height)).reduced(1.5f);
        const float minDim = std::min(bounds.getWidth(), bounds.getHeight());
        const float outerRadius = minDim * 0.45f;
        if (outerRadius <= 4.5f)
            return;

        const auto centre = bounds.getCentre();
        const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
        const juce::Colour glowCol = slider.isEnabled()
            ? activeCol
            : activeCol.withMultipliedSaturation(0.25f).withAlpha(0.40f);

        // ---------------------------------------------------------------------
        // 1. Recessed LED Track + Dynamic Glowing Value Arc (Bipolar/Unipolar)
        // ---------------------------------------------------------------------
        const float arcRadius = outerRadius * 0.96f;
        const float arcThickness = std::max(2.1f, minDim * 0.048f);

        juce::Path bgArc;
        bgArc.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f,
                            rotaryStartAngle, rotaryEndAngle, true);
        g.setColour(juce::Colour(0xff0b0d10));
        g.strokePath(bgArc, juce::PathStrokeType(arcThickness + 1.3f,
                                                 juce::PathStrokeType::curved,
                                                 juce::PathStrokeType::rounded));
        g.setColour(juce::Colour(0xff1e222a));
        g.strokePath(bgArc, juce::PathStrokeType(arcThickness * 0.72f,
                                                 juce::PathStrokeType::curved,
                                                 juce::PathStrokeType::rounded));

        const bool isBipolar = slider.getMinimum() < -0.001 && slider.getMaximum() > 0.001;
        const float startArcAngle = isBipolar
            ? (rotaryStartAngle + 0.5f * (rotaryEndAngle - rotaryStartAngle))
            : rotaryStartAngle;

        if (std::abs(angle - startArcAngle) > 0.01f) {
            juce::Path valueArc;
            valueArc.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f,
                                   std::min(startArcAngle, angle), std::max(startArcAngle, angle), true);

            // Multi-pass LED bloom
            g.setColour(glowCol.withAlpha(0.15f));
            g.strokePath(valueArc, juce::PathStrokeType(arcThickness * 2.5f,
                                                        juce::PathStrokeType::curved,
                                                        juce::PathStrokeType::rounded));
            g.setColour(glowCol.withAlpha(0.34f));
            g.strokePath(valueArc, juce::PathStrokeType(arcThickness * 1.45f,
                                                        juce::PathStrokeType::curved,
                                                        juce::PathStrokeType::rounded));
            g.setColour(glowCol.brighter(0.22f));
            g.strokePath(valueArc, juce::PathStrokeType(arcThickness * 0.88f,
                                                        juce::PathStrokeType::curved,
                                                        juce::PathStrokeType::rounded));
        }

        // ---------------------------------------------------------------------
        // 2. Soft Directional Cast Shadow + Ambient Occlusion Base
        // ---------------------------------------------------------------------
        const float skirtRadius = outerRadius * 0.78f;
        const juce::Point<float> shadowOffset(skirtRadius * 0.16f, skirtRadius * 0.25f);

        for (int i = 3; i >= 1; --i) {
            const float expand = static_cast<float>(i) * (skirtRadius * 0.075f);
            const float alpha  = 0.30f / static_cast<float>(i);
            const auto sc = centre + shadowOffset * (0.65f + 0.18f * static_cast<float>(i));

            juce::ColourGradient shadowGrad(juce::Colours::black.withAlpha(alpha),
                                            sc.x, sc.y,
                                            juce::Colours::transparentBlack,
                                            sc.x + skirtRadius + expand, sc.y,
                                            true);
            g.setGradientFill(shadowGrad);
            g.fillEllipse(sc.x - (skirtRadius + expand),
                          sc.y - (skirtRadius + expand),
                          (skirtRadius + expand) * 2.0f,
                          (skirtRadius + expand) * 2.0f);
        }

        // Tight dark contact shadow where knob skirt meets faceplate
        g.setColour(juce::Colours::black.withAlpha(0.68f));
        g.fillEllipse(centre.x - skirtRadius * 1.04f, centre.y - skirtRadius * 1.04f,
                      skirtRadius * 2.08f, skirtRadius * 2.08f);

        // ---------------------------------------------------------------------
        // 3. 3D Machined Outer Skirt with Rotating Knurled Grip Flutes
        // ---------------------------------------------------------------------
        {
            juce::ColourGradient skirtGrad(juce::Colour(0xff4c525d),
                                           centre.x - skirtRadius * 0.72f, centre.y - skirtRadius * 0.72f,
                                           juce::Colour(0xff121418),
                                           centre.x + skirtRadius * 0.78f, centre.y + skirtRadius * 0.78f,
                                           false);
            skirtGrad.addColour(0.46, juce::Colour(0xff272b33));
            g.setGradientFill(skirtGrad);
            g.fillEllipse(centre.x - skirtRadius, centre.y - skirtRadius,
                          skirtRadius * 2.0f, skirtRadius * 2.0f);

            constexpr int kFlutes = 24;
            const float fluteInner = skirtRadius * 0.82f;
            for (int i = 0; i < kFlutes; ++i) {
                const float a = angle + static_cast<float>(i) * (juce::MathConstants<float>::twoPi / static_cast<float>(kFlutes));
                const float c = std::cos(a);
                const float s = std::sin(a);
                const float light = 0.5f - 0.5f * std::cos(a + juce::MathConstants<float>::pi * 0.75f);
                g.setColour(light > 0.5f ? juce::Colours::white.withAlpha(0.09f * light)
                                         : juce::Colours::black.withAlpha(0.30f * (1.0f - light)));
                g.drawLine(centre.x + c * fluteInner, centre.y + s * fluteInner,
                           centre.x + c * skirtRadius * 0.99f, centre.y + s * skirtRadius * 0.99f, 1.0f);
            }
        }

        // ---------------------------------------------------------------------
        // 4. Tapered 3D Anodized Top Cap + Specular Bevel Rim
        // ---------------------------------------------------------------------
        const float capRadius = skirtRadius * 0.77f;
        {
            juce::ColourGradient rimGrad(juce::Colour(0xff727b88),
                                         centre.x - capRadius, centre.y - capRadius,
                                         juce::Colour(0xff0b0d10),
                                         centre.x + capRadius, centre.y + capRadius,
                                         false);
            g.setGradientFill(rimGrad);
            g.fillEllipse(centre.x - capRadius, centre.y - capRadius,
                          capRadius * 2.0f, capRadius * 2.0f);

            const float faceRadius = std::max(2.0f, capRadius - 1.25f);
            juce::ColourGradient faceGrad(juce::Colour(0xff383e48),
                                          centre.x - faceRadius * 0.55f, centre.y - faceRadius * 0.65f,
                                          juce::Colour(0xff171a20),
                                          centre.x + faceRadius * 0.80f, centre.y + faceRadius * 0.80f,
                                          true);
            faceGrad.addColour(0.55, juce::Colour(0xff242830));
            g.setGradientFill(faceGrad);
            g.fillEllipse(centre.x - faceRadius, centre.y - faceRadius,
                          faceRadius * 2.0f, faceRadius * 2.0f);
        }

        // ---------------------------------------------------------------------
        // 5. Recessed Glowing Indicator Notch
        // ---------------------------------------------------------------------
        {
            juce::Path pointer;
            const float pW   = std::max(1.8f, capRadius * 0.14f);
            const float pLen = capRadius * 0.56f;
            const float pY   = -capRadius * 0.86f;

            pointer.addRoundedRectangle(-pW * 0.5f, pY, pW, pLen, pW * 0.5f);
            pointer.applyTransform(juce::AffineTransform::rotation(angle).translated(centre.x, centre.y));

            g.setColour(juce::Colours::black.withAlpha(0.75f));
            g.strokePath(pointer, juce::PathStrokeType(1.1f));

            g.setColour(glowCol.interpolatedWith(juce::Colours::white, 0.50f));
            g.fillPath(pointer);
        }
    }

    void drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float, float,
                          const juce::Slider::SliderStyle style, juce::Slider& slider) override
    {
        const auto pal = themeEngine.getCurrentPalette();
        const bool useSecondary = slider.getProperties().getWithDefault("secondaryAccent", false);
        const auto activeCol = useSecondary ? pal.accentSecondary : pal.accentPrimary;

        if (style == juce::Slider::LinearHorizontal) {
            const auto bounds = juce::Rectangle<float>(static_cast<float>(x), static_cast<float>(y),
                                                       static_cast<float>(width), static_cast<float>(height));
            const float trackY = bounds.getCentreY();
            const float trackX0 = bounds.getX() + 4.0f;
            const float trackX1 = bounds.getRight() - 4.0f;

            // Recessed metal fader slot
            g.setColour(juce::Colour(0xff0d0f13));
            g.fillRoundedRectangle(trackX0, trackY - 2.8f, trackX1 - trackX0, 5.6f, 2.8f);
            g.setColour(juce::Colours::white.withAlpha(0.06f));
            g.drawRoundedRectangle(trackX0, trackY - 2.8f, trackX1 - trackX0, 5.6f, 2.8f, 0.7f);

            const bool isBipolar = slider.getMinimum() < -0.001 && slider.getMaximum() > 0.001;
            const float zeroX = isBipolar ? (0.5f * (trackX0 + trackX1)) : trackX0;
            const float clampedPos = std::clamp(sliderPos, trackX0, trackX1);

            const float fillX0 = std::min(zeroX, clampedPos);
            const float fillW  = std::max(2.0f, std::abs(clampedPos - zeroX));

            g.setColour(activeCol.withAlpha(0.32f));
            g.fillRoundedRectangle(fillX0, trackY - 4.0f, fillW, 8.0f, 3.0f);
            g.setColour(activeCol);
            g.fillRoundedRectangle(fillX0, trackY - 2.2f, fillW, 4.4f, 2.2f);

            // 3D hardware fader cap with drop shadow
            g.setColour(juce::Colours::black.withAlpha(0.50f));
            g.fillRoundedRectangle(clampedPos - 4.2f, trackY - 6.0f, 10.0f, 14.0f, 3.0f);

            juce::ColourGradient thumbGrad(juce::Colour(0xff4a515d), clampedPos - 5.0f, trackY - 7.0f,
                                           juce::Colour(0xff1a1d24), clampedPos + 5.0f, trackY + 7.0f, false);
            g.setGradientFill(thumbGrad);
            g.fillRoundedRectangle(clampedPos - 5.0f, trackY - 7.0f, 10.0f, 14.0f, 3.0f);
            g.setColour(activeCol);
            g.drawRoundedRectangle(clampedPos - 5.0f, trackY - 7.0f, 10.0f, 14.0f, 3.0f, 1.15f);
        } else {
            LookAndFeel_V4::drawLinearSlider(g, x, y, width, height, sliderPos, 0.0f, 0.0f, style, slider);
        }
    }

    void drawButtonBackground(juce::Graphics& g, juce::Button& button,
                              const juce::Colour&, bool isHighlighted, bool isDown) override
    {
        const auto pal = themeEngine.getCurrentPalette();
        const bool useSecondary = button.getProperties().getWithDefault("secondaryAccent", false);
        const auto activeCol = useSecondary ? pal.accentSecondary : pal.accentPrimary;

        const auto bounds = button.getLocalBounds().toFloat().reduced(1.0f);
        const bool active = button.getToggleState();

        // Subtle cast shadow under button
        g.setColour(juce::Colours::black.withAlpha(0.38f));
        g.fillRoundedRectangle(bounds.translated(0.0f, 1.0f), 4.5f);

        auto baseCol = active ? activeCol.withAlpha(0.24f) : pal.subCardBg;
        if (isDown) baseCol = baseCol.brighter(0.18f);
        else if (isHighlighted) baseCol = baseCol.brighter(0.09f);

        juce::ColourGradient btnGrad(baseCol.brighter(0.10f), bounds.getX(), bounds.getY(),
                                     baseCol.darker(0.12f), bounds.getX(), bounds.getBottom(), false);
        g.setGradientFill(btnGrad);
        g.fillRoundedRectangle(bounds, 4.5f);

        if (active) {
            g.setColour(activeCol.withAlpha(0.24f));
            g.drawRoundedRectangle(bounds.expanded(0.4f), 5.0f, 1.8f);
        }

        g.setColour(active ? activeCol : pal.borderSubtle);
        g.drawRoundedRectangle(bounds, 4.5f, active ? 1.2f : 1.0f);
    }

    void drawComboBox(juce::Graphics& g, int width, int height, bool,
                      int, int, int, int, juce::ComboBox& box) override
    {
        const auto pal = themeEngine.getCurrentPalette();
        const auto bounds = juce::Rectangle<float>(0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height)).reduced(0.5f);

        juce::ColourGradient cbGrad(pal.subCardBg.darker(0.12f), 0.0f, 0.0f,
                                    pal.subCardBg.brighter(0.05f), 0.0f, static_cast<float>(height), false);
        g.setGradientFill(cbGrad);
        g.fillRoundedRectangle(bounds, 4.0f);

        g.setColour(box.hasKeyboardFocus(true) ? pal.accentPrimary : pal.borderSubtle);
        g.drawRoundedRectangle(bounds, 4.0f, 1.0f);

        // Dropdown chevron
        const float arrowX = static_cast<float>(width) - 13.0f;
        const float arrowY = static_cast<float>(height) * 0.5f - 2.0f;
        juce::Path p;
        p.startNewSubPath(arrowX, arrowY);
        p.lineTo(arrowX + 4.0f, arrowY + 4.5f);
        p.lineTo(arrowX + 8.0f, arrowY);
        g.setColour(pal.accentPrimary);
        g.strokePath(p, juce::PathStrokeType(1.4f));
    }

    void drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                          bool isHighlighted, bool isDown) override
    {
        const auto pal = themeEngine.getCurrentPalette();
        const auto bounds = button.getLocalBounds().toFloat().reduced(1.0f);
        const bool on = button.getToggleState();

        auto bg = on ? pal.accentPrimary.withAlpha(0.24f) : pal.subCardBg;
        if (isDown) bg = bg.brighter(0.15f);
        else if (isHighlighted) bg = bg.brighter(0.08f);

        juce::ColourGradient tgGrad(bg.brighter(0.08f), bounds.getX(), bounds.getY(),
                                    bg.darker(0.10f), bounds.getX(), bounds.getBottom(), false);
        g.setGradientFill(tgGrad);
        g.fillRoundedRectangle(bounds, 4.0f);
        g.setColour(on ? pal.accentPrimary : pal.borderSubtle);
        g.drawRoundedRectangle(bounds, 4.0f, 1.0f);

        g.setColour(on ? juce::Colours::white : pal.textMuted);
        g.setFont(juce::FontOptions(9.5f, juce::Font::bold));
        g.drawText(button.getButtonText(), bounds, juce::Justification::centred);
    }

private:
    CyberThemeEngine& themeEngine;
};

} // namespace Redtails::UI
