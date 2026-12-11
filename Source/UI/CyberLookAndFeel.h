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
        setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xff1e2634));
        setColour(juce::Slider::textBoxTextColourId, pal.textPrimary);
        setColour(juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
        setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);

        setColour(juce::Label::textColourId, pal.textPrimary);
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

    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, const float rotaryStartAngle,
                          const float rotaryEndAngle, juce::Slider& slider) override
    {
        const auto pal = themeEngine.getCurrentPalette();
        const bool useSecondary = slider.getProperties().getWithDefault("secondaryAccent", false);
        const auto activeCol = useSecondary ? pal.accentSecondary : pal.accentPrimary;

        const auto bounds = juce::Rectangle<float>(static_cast<float>(x), static_cast<float>(y),
                                                   static_cast<float>(width), static_cast<float>(height)).reduced(2.5f);
        const float radius = std::min(bounds.getWidth(), bounds.getHeight()) * 0.5f;
        if (radius <= 4.0f)
            return;

        const auto centre = bounds.getCentre();
        const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
        const float arcRadius = radius - 2.5f;

        // Dark recessed track ring
        juce::Path bgArc;
        bgArc.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
        g.setColour(juce::Colour(0xff1c2432));
        g.strokePath(bgArc, juce::PathStrokeType(2.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        // Bipolar or unipolar neon LED arc
        const bool isBipolar = slider.getMinimum() < -0.001 && slider.getMaximum() > 0.001;
        const float startArcAngle = isBipolar
            ? (rotaryStartAngle + 0.5f * (rotaryEndAngle - rotaryStartAngle))
            : rotaryStartAngle;

        if (std::abs(angle - startArcAngle) > 0.01f) {
            juce::Path glowArc;
            glowArc.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f,
                                  std::min(startArcAngle, angle), std::max(startArcAngle, angle), true);
            g.setColour(activeCol.withAlpha(0.24f));
            g.strokePath(glowArc, juce::PathStrokeType(5.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

            g.setColour(slider.isEnabled() ? activeCol : activeCol.withAlpha(0.35f));
            g.strokePath(glowArc, juce::PathStrokeType(2.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }

        // Machined dark metallic knob cap
        const float capR = radius * 0.68f;
        juce::ColourGradient capGrad(juce::Colour(0xff263040), centre.x, centre.y - capR,
                                     juce::Colour(0xff11161f), centre.x, centre.y + capR, false);
        g.setGradientFill(capGrad);
        g.fillEllipse(centre.x - capR, centre.y - capR, capR * 2.0f, capR * 2.0f);

        g.setColour(juce::Colour(0xff38465c).withAlpha(0.65f));
        g.drawEllipse(centre.x - capR, centre.y - capR, capR * 2.0f, capR * 2.0f, 0.9f);

        // Glowing indicator needle
        juce::Path pointer;
        const float pLen = capR * 0.64f;
        pointer.addRoundedRectangle(-1.2f, -capR + 2.5f, 2.4f, pLen, 1.2f);
        pointer.applyTransform(juce::AffineTransform::rotation(angle).translated(centre.x, centre.y));
        g.setColour(activeCol.brighter(0.35f));
        g.fillPath(pointer);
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

            g.setColour(juce::Colour(0xff1b2330));
            g.fillRoundedRectangle(trackX0, trackY - 2.5f, trackX1 - trackX0, 5.0f, 2.5f);

            const bool isBipolar = slider.getMinimum() < -0.001 && slider.getMaximum() > 0.001;
            const float zeroX = isBipolar ? (0.5f * (trackX0 + trackX1)) : trackX0;
            const float clampedPos = std::clamp(sliderPos, trackX0, trackX1);

            const float fillX0 = std::min(zeroX, clampedPos);
            const float fillW  = std::max(2.0f, std::abs(clampedPos - zeroX));

            g.setColour(activeCol.withAlpha(0.32f));
            g.fillRoundedRectangle(fillX0, trackY - 4.0f, fillW, 8.0f, 3.0f);
            g.setColour(activeCol);
            g.fillRoundedRectangle(fillX0, trackY - 2.5f, fillW, 5.0f, 2.5f);

            // Neon hardware thumb
            g.setColour(juce::Colour(0xff232c3b));
            g.fillRoundedRectangle(clampedPos - 5.0f, trackY - 7.0f, 10.0f, 14.0f, 3.0f);
            g.setColour(activeCol);
            g.drawRoundedRectangle(clampedPos - 5.0f, trackY - 7.0f, 10.0f, 14.0f, 3.0f, 1.2f);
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

        auto bg = active ? activeCol.withAlpha(0.22f) : pal.subCardBg;
        if (isDown) bg = bg.brighter(0.18f);
        else if (isHighlighted) bg = bg.brighter(0.08f);

        g.setColour(bg);
        g.fillRoundedRectangle(bounds, 4.5f);

        if (active) {
            g.setColour(activeCol.withAlpha(0.25f));
            g.drawRoundedRectangle(bounds.expanded(0.5f), 5.0f, 2.0f);
        }

        g.setColour(active ? activeCol : pal.borderSubtle);
        g.drawRoundedRectangle(bounds, 4.5f, active ? 1.2f : 1.0f);
    }

    void drawComboBox(juce::Graphics& g, int width, int height, bool,
                      int, int, int, int, juce::ComboBox& box) override
    {
        const auto pal = themeEngine.getCurrentPalette();
        const auto bounds = juce::Rectangle<float>(0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height)).reduced(0.5f);

        g.setColour(pal.subCardBg);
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

        auto bg = on ? pal.accentPrimary.withAlpha(0.22f) : pal.subCardBg;
        if (isDown) bg = bg.brighter(0.15f);
        else if (isHighlighted) bg = bg.brighter(0.08f);

        g.setColour(bg);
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
