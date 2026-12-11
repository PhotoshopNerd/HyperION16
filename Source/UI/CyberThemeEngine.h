#pragma once
#include <JuceHeader.h>
#include <cmath>
#include <algorithm>

namespace Redtails::UI {

enum class CyberThemeId : int {
    TIPolar     = 0, // Cyberpunk Cyan & Electric Magenta (Access Virus TI Polar vibe)
    VirusIndigo = 1, // Deep Indigo, Ultraviolet & Cold White
    SolarFlare  = 2, // Analog Magma Orange & Warm Tungsten Gold
    AcidMatrix  = 3, // Radioactive Cyber Lime & Electric Yellow
    ChromaFlow  = 4  // Smooth slow-cycling LFO hue rotation across the entire UI
};

struct CyberPalette {
    juce::String name;
    juce::String tag;
    juce::Colour chassisTop;
    juce::Colour chassisBottom;
    juce::Colour moduleBg;
    juce::Colour subCardBg;
    juce::Colour scopeBg;
    juce::Colour borderSubtle;
    juce::Colour borderGlow;
    juce::Colour textPrimary;
    juce::Colour textMuted;
    juce::Colour accentPrimary;   // Main LED rings, Osc/Filter 1 traces, active tabs
    juce::Colour accentSecondary; // Filter 2, Envelope 2/3, Parallel/Split highlights
    juce::Colour accentTertiary;  // Level meter peak / sub highlights
};

class CyberThemeEngine {
public:
    void setTheme(CyberThemeId newTheme) noexcept {
        themeId = newTheme;
    }

    CyberThemeId getThemeId() const noexcept {
        return themeId;
    }

    // Advances the Chroma Flow slow hue oscillator (~28 seconds per 360-degree cycle)
    void advance(double deltaSeconds) noexcept {
        chromaPhase += deltaSeconds * 0.036;
        if (chromaPhase >= 1.0)
            chromaPhase -= std::floor(chromaPhase);
    }

    CyberPalette getCurrentPalette() const noexcept {
        CyberPalette p;
        p.chassisTop    = juce::Colour(0xff131822);
        p.chassisBottom = juce::Colour(0xff090c12);
        p.moduleBg      = juce::Colour(0xff10151e);
        p.subCardBg     = juce::Colour(0xff151c27);
        p.scopeBg       = juce::Colour(0xff080b10);
        p.borderSubtle  = juce::Colour(0xff232d3d);
        p.textPrimary   = juce::Colour(0xffeaf0f8);
        p.textMuted     = juce::Colour(0xff7f8ea3);

        switch (themeId) {
            case CyberThemeId::TIPolar:
                p.name            = "TI Polar";
                p.tag             = "CYBERPUNK CYAN // POLAR DSP";
                p.accentPrimary   = juce::Colour(0xff00f0ff);
                p.accentSecondary = juce::Colour(0xffff2a7a);
                p.accentTertiary  = juce::Colour(0xff38bdf8);
                break;

            case CyberThemeId::VirusIndigo:
                p.name            = "Virus Indigo";
                p.tag             = "DARK STAR // ULTRAVIOLET";
                p.chassisTop      = juce::Colour(0xff151324);
                p.chassisBottom   = juce::Colour(0xff090812);
                p.moduleBg        = juce::Colour(0xff110f1d);
                p.subCardBg       = juce::Colour(0xff181529);
                p.accentPrimary   = juce::Colour(0xff9d4edd);
                p.accentSecondary = juce::Colour(0xff00bbf9);
                p.accentTertiary  = juce::Colour(0xffe0aaff);
                break;

            case CyberThemeId::SolarFlare:
                p.name            = "Solar Flare";
                p.tag             = "ANALOG MAGMA // TUNGSTEN";
                p.chassisTop      = juce::Colour(0xff1b1512);
                p.chassisBottom   = juce::Colour(0xff0d0a08);
                p.moduleBg        = juce::Colour(0xff16110e);
                p.subCardBg       = juce::Colour(0xff1f1814);
                p.accentPrimary   = juce::Colour(0xffff6a00);
                p.accentSecondary = juce::Colour(0xffffb703);
                p.accentTertiary  = juce::Colour(0xffff2e00);
                break;

            case CyberThemeId::AcidMatrix:
                p.name            = "Acid Matrix";
                p.tag             = "TOXIC LIME // INDUSTRIAL";
                p.chassisTop      = juce::Colour(0xff111915);
                p.chassisBottom   = juce::Colour(0xff080c0a);
                p.moduleBg        = juce::Colour(0xff0e1511);
                p.subCardBg       = juce::Colour(0xff141f19);
                p.accentPrimary   = juce::Colour(0xff39ff14);
                p.accentSecondary = juce::Colour(0xffdfff00);
                p.accentTertiary  = juce::Colour(0xff00f5d4);
                break;

            case CyberThemeId::ChromaFlow: {
                p.name = "Chroma Flow";
                p.tag  = "CHROMA FLOW // SPECTRAL CYCLE";
                const float h1 = static_cast<float>(chromaPhase);
                const float h2 = std::fmod(h1 + 0.42f, 1.0f);
                const float h3 = std::fmod(h1 + 0.18f, 1.0f);
                p.accentPrimary   = juce::Colour::fromHSV(h1, 0.88f, 1.0f, 1.0f);
                p.accentSecondary = juce::Colour::fromHSV(h2, 0.85f, 1.0f, 1.0f);
                p.accentTertiary  = juce::Colour::fromHSV(h3, 0.80f, 1.0f, 1.0f);
                break;
            }
        }

        p.borderGlow = p.accentPrimary.withAlpha(0.42f);
        return p;
    }

private:
    CyberThemeId themeId = CyberThemeId::TIPolar;
    double chromaPhase = 0.0;
};

} // namespace Redtails::UI
