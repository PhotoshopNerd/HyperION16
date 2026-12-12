#include "WavetableBank.h"

namespace Redtails::Synth {

namespace {
constexpr double kTwoPi = 6.28318530717958647692;
constexpr double kPi    = 3.14159265358979323846;

void normalizeCycle(std::array<float, kTableSize>& cycle) {
    double mean = 0.0;
    for (float s : cycle)
        mean += static_cast<double>(s);
    mean /= static_cast<double>(kTableSize);

    double sumSq = 0.0;
    float peak = 0.0f;
    for (float& s : cycle) {
        s = static_cast<float>(static_cast<double>(s) - mean);
        sumSq += static_cast<double>(s) * static_cast<double>(s);
        peak = std::max(peak, std::abs(s));
    }

    const float rms = static_cast<float>(std::sqrt(sumSq / static_cast<double>(kTableSize)));
    if (rms > 1.0e-6f) {
        // Target consistent ~0.48 RMS across all synth banks while preventing clipping
        float scale = 0.48f / rms;
        if (peak * scale > 0.96f)
            scale = 0.96f / peak;

        for (float& s : cycle)
            s *= scale;
    }
}

std::array<float, kTableSize> makeSine(double warmth = 0.0) {
    std::array<float, kTableSize> out{};
    for (int i = 0; i < kTableSize; ++i) {
        const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
        double val = std::sin(kTwoPi * t);
        if (warmth > 0.0)
            val = std::tanh(val * (1.0 + warmth)) + 0.04 * warmth * std::sin(2.0 * kTwoPi * t);
        out[static_cast<size_t>(i)] = static_cast<float>(val);
    }
    normalizeCycle(out);
    return out;
}

std::array<float, kTableSize> makeSaw(double analogTilt = 0.0) {
    std::array<float, kTableSize> out{};
    for (int i = 0; i < kTableSize; ++i) {
        const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
        double val = 2.0 * t - 1.0;
        if (analogTilt > 0.0) {
            // Subtle RC capacitor integration curve + even harmonic warmth
            val = std::tanh(val * (1.0 + analogTilt)) + 0.08 * analogTilt * std::sin(kTwoPi * t);
        }
        out[static_cast<size_t>(i)] = static_cast<float>(val);
    }
    normalizeCycle(out);
    return out;
}

std::array<float, kTableSize> makePulse(double width, double edgeSoftness = 0.0) {
    std::array<float, kTableSize> out{};
    const double w = std::clamp(width, 0.04, 0.96);
    for (int i = 0; i < kTableSize; ++i) {
        const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
        double val = (t < w) ? 1.0 : -1.0;
        if (edgeSoftness > 0.0) {
            const double edgeA = std::tanh(std::sin(kTwoPi * t) / edgeSoftness);
            const double edgeB = std::tanh(std::sin(kTwoPi * (t - w)) / edgeSoftness);
            val = 0.5 * (edgeA - edgeB);
        }
        out[static_cast<size_t>(i)] = static_cast<float>(val);
    }
    normalizeCycle(out);
    return out;
}

std::array<float, kTableSize> makeTriangle(double warmth = 0.0) {
    std::array<float, kTableSize> out{};
    for (int i = 0; i < kTableSize; ++i) {
        const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
        double tri = (t < 0.5) ? (4.0 * t - 1.0) : (3.0 - 4.0 * t);
        if (warmth > 0.0)
            tri = std::tanh(tri * (1.0 + warmth)) + 0.05 * warmth * std::sin(3.0 * kTwoPi * t);
        out[static_cast<size_t>(i)] = static_cast<float>(tri);
    }
    normalizeCycle(out);
    return out;
}

std::array<float, kTableSize> makeHardSync(double syncRatio) {
    std::array<float, kTableSize> out{};
    for (int i = 0; i < kTableSize; ++i) {
        const double masterPhase = static_cast<double>(i) / static_cast<double>(kTableSize);
        const double slavePhase = std::fmod(masterPhase * syncRatio, 1.0);
        const double window = std::sin(kPi * masterPhase);
        const double saw = 2.0 * slavePhase - 1.0;
        out[static_cast<size_t>(i)] = static_cast<float>(saw * (0.35 + 0.65 * window));
    }
    normalizeCycle(out);
    return out;
}

std::array<float, kTableSize> makeResonantSaw(double resHarmonic, double resWidth, double resGain, double oddWeight = 1.0) {
    std::array<float, kTableSize> out{};
    for (int i = 0; i < kTableSize; ++i) {
        const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
        double sum = 0.0;
        for (int h = 1; h <= 48; ++h) {
            const double hd = static_cast<double>(h);
            const double base = (1.0 / hd) * ((h % 2 == 0) ? oddWeight : 1.0);
            const double d = (hd - resHarmonic) / resWidth;
            const double peak = resGain * std::exp(-0.5 * d * d);
            sum += (base + peak / std::sqrt(hd)) * std::sin(kTwoPi * hd * t);
        }
        out[static_cast<size_t>(i)] = static_cast<float>(sum);
    }
    normalizeCycle(out);
    return out;
}

std::array<float, kTableSize> makeFM(double carrierRatio, double modRatio, double modIndex, double feedback = 0.0) {
    std::array<float, kTableSize> out{};
    double prev = 0.0;
    for (int i = 0; i < kTableSize; ++i) {
        const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
        const double mod = std::sin(kTwoPi * modRatio * t + feedback * prev);
        const double val = std::sin(kTwoPi * carrierRatio * t + modIndex * mod);
        prev = mod;
        out[static_cast<size_t>(i)] = static_cast<float>(val);
    }
    normalizeCycle(out);
    return out;
}

std::array<float, kTableSize> makePhaseDistort(double warp) {
    std::array<float, kTableSize> out{};
    const double knee = std::clamp(0.5 - 0.44 * warp, 0.04, 0.5);
    for (int i = 0; i < kTableSize; ++i) {
        const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
        const double p = (t < knee)
            ? (0.5 * t / knee)
            : (0.5 + 0.5 * (t - knee) / (1.0 - knee));
        out[static_cast<size_t>(i)] = static_cast<float>(-std::cos(kTwoPi * p));
    }
    normalizeCycle(out);
    return out;
}

std::array<float, kTableSize> makeFormant(double f1, double f2, double f3, double bw1 = 0.16, double bw2 = 0.11) {
    std::array<float, kTableSize> out{};
    for (int i = 0; i < kTableSize; ++i) {
        const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
        double val = 0.0;
        for (int h = 1; h <= 36; ++h) {
            const double hd = static_cast<double>(h);
            const double g1 = std::exp(-bw1 * (hd - f1) * (hd - f1));
            const double g2 = 0.78 * std::exp(-bw2 * (hd - f2) * (hd - f2));
            const double g3 = 0.45 * std::exp(-0.08 * (hd - f3) * (hd - f3));
            val += ((0.28 / hd) + g1 + g2 + g3) * std::sin(kTwoPi * hd * t);
        }
        out[static_cast<size_t>(i)] = static_cast<float>(val);
    }
    normalizeCycle(out);
    return out;
}

std::array<float, kTableSize> blendCycles(const std::array<float, kTableSize>& a,
                                          const std::array<float, kTableSize>& b,
                                          float mixB)
{
    std::array<float, kTableSize> out{};
    const float mixA = 1.0f - mixB;
    for (int i = 0; i < kTableSize; ++i) {
        const auto ui = static_cast<size_t>(i);
        out[ui] = a[ui] * mixA + b[ui] * mixB;
    }
    normalizeCycle(out);
    return out;
}
} // namespace

WavetableBank::WavetableBank() {
    juce::dsp::FFT sharedFft(kTableOrder);
    buildVirusTIBank(sharedFft);
    buildJupiter8Bank(sharedFft);
    buildSequentialOBBank(sharedFft);
    buildNovationPeakBank(sharedFft);
    buildDivaCircuitBank(sharedFft);
}

std::shared_ptr<WavetableSet> WavetableBank::createFromFrameGenerators(
    const juce::String& name,
    SynthBankId bank,
    const std::vector<std::array<float, kTableSize>>& rawFrames,
    juce::dsp::FFT& fft)
{
    auto set = std::make_shared<WavetableSet>();
    set->name = name;
    set->bank = bank;
    set->frames.resize(rawFrames.size());

    for (size_t f = 0; f < rawFrames.size(); ++f) {
        auto cycle = rawFrames[f];
        normalizeCycle(cycle);
        set->frames[f].buildMipMapsFromTimeDomain(cycle, fft);
    }
    return set;
}

// =========================================================================
// BANK 0: ACCESS VIRUS TI / TI2 (16 Wavetables)
// Indices 0..3 preserved identically for factory preset compatibility.
// =========================================================================
void WavetableBank::buildVirusTIBank(juce::dsp::FFT& fft) {
    // 0. TI HyperSaw Stack
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        constexpr int detuneHarmonics[7] = { 1, 2, 3, 4, 5, 6, 7 };
        for (int f = 0; f < 5; ++f) {
            const double spread = 0.15 + 0.2125 * static_cast<double>(f);
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                double sum = 0.0;
                for (int v = 0; v < 7; ++v) {
                    const double phaseOffset = spread * static_cast<double>(detuneHarmonics[v]) * 0.142857;
                    const double p = std::fmod(t + phaseOffset, 1.0);
                    sum += (2.0 * p - 1.0);
                }
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] = static_cast<float>(sum / 7.0);
            }
        }
        builtInBanks[0][0] = createFromFrameGenerators("TI HyperSaw Stack", SynthBankId::VirusTI, frames, fft);
    }

    // 1. TI Spectral Formant
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        static constexpr double f1Table[5] = { 7.5, 5.2, 3.1, 4.8, 3.4 };
        static constexpr double f2Table[5] = { 12.0, 18.5, 22.0, 8.5, 7.2 };
        for (int f = 0; f < 5; ++f) {
            const double f1 = f1Table[f];
            const double f2 = f2Table[f];
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                double val = 0.0;
                for (int h = 1; h <= 28; ++h) {
                    const double hd = static_cast<double>(h);
                    const double g1 = std::exp(-0.18 * (hd - f1) * (hd - f1));
                    const double g2 = 0.75 * std::exp(-0.12 * (hd - f2) * (hd - f2));
                    const double amp = (0.35 / hd) + g1 + g2;
                    val += amp * std::sin(kTwoPi * hd * t);
                }
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] = static_cast<float>(val);
            }
        }
        builtInBanks[0][1] = createFromFrameGenerators("TI Spectral Formant", SynthBankId::VirusTI, frames, fft);
    }

    // 2. TI Hard Sync Sweep
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = makeHardSync(1.25 + 0.85 * static_cast<double>(f));
        builtInBanks[0][2] = createFromFrameGenerators("TI Hard Sync Sweep", SynthBankId::VirusTI, frames, fft);
    }

    // 3. TI FM Metallic
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const double modIndex = 0.3 + 1.15 * static_cast<double>(f);
            frames[static_cast<size_t>(f)] = makeFM(1.0, 3.0, modIndex);
        }
        builtInBanks[0][3] = createFromFrameGenerators("TI FM Metallic", SynthBankId::VirusTI, frames, fft);
    }

    // 4. TI Classic Saw-Pulse (Virus continuous Shape knob: Saw -> Square -> Narrow Pulse)
    {
        const auto saw = makeSaw(0.06);
        const auto sq  = makePulse(0.50, 0.02);
        const auto p28 = makePulse(0.28, 0.02);
        const auto p12 = makePulse(0.12, 0.02);
        std::vector<std::array<float, kTableSize>> frames = {
            saw, blendCycles(saw, sq, 0.5f), sq, p28, p12
        };
        builtInBanks[0][4] = createFromFrameGenerators("TI Classic Saw-Pulse", SynthBankId::VirusTI, frames, fft);
    }

    // 5. TI Acid Resonant (Spectral resonant sawtooth sweep)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        static constexpr double peaks[5] = { 3.0, 6.0, 11.0, 18.0, 28.0 };
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = makeResonantSaw(peaks[f], 1.6, 2.2, 0.85);
        builtInBanks[0][5] = createFromFrameGenerators("TI Acid Resonant", SynthBankId::VirusTI, frames, fft);
    }

    // 6. TI Grain Choir (Airy choral formant sweep)
    {
        std::vector<std::array<float, kTableSize>> frames = {
            makeFormant(3.0, 7.5, 16.0),
            makeFormant(4.5, 10.5, 19.0),
            makeFormant(6.0, 14.0, 22.0),
            makeFormant(4.0, 17.5, 25.0),
            makeFormant(2.5, 20.5, 28.0)
        };
        builtInBanks[0][6] = createFromFrameGenerators("TI Grain Choir", SynthBankId::VirusTI, frames, fft);
    }

    // 7. TI Drawbar Organ (Additive organ registrations)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        static constexpr int bars[6] = { 1, 2, 3, 4, 6, 8 };
        static constexpr double regs[5][6] = {
            { 1.0, 0.2, 0.0, 0.0, 0.0, 0.0 },
            { 1.0, 0.8, 0.6, 0.2, 0.0, 0.0 },
            { 1.0, 0.9, 0.8, 0.7, 0.3, 0.1 },
            { 0.9, 1.0, 0.9, 0.8, 0.7, 0.5 },
            { 1.0, 0.7, 1.0, 0.9, 0.9, 0.8 }
        };
        for (int f = 0; f < 5; ++f) {
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                double sum = 0.0;
                for (int b = 0; b < 6; ++b)
                    sum += regs[f][b] * std::sin(kTwoPi * static_cast<double>(bars[b]) * t);
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] = static_cast<float>(sum);
            }
        }
        builtInBanks[0][7] = createFromFrameGenerators("TI Drawbar Organ", SynthBankId::VirusTI, frames, fft);
    }

    // 8. TI Digital Bell (Prime-partial glassy bell morph)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        static constexpr int bellPartials[6] = { 1, 3, 7, 11, 17, 23 };
        for (int f = 0; f < 5; ++f) {
            const double tilt = 0.25 * static_cast<double>(f);
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                double sum = 0.0;
                for (int p = 0; p < 6; ++p) {
                    const double w = std::pow(static_cast<double>(p + 1), tilt - 0.85);
                    sum += w * std::sin(kTwoPi * static_cast<double>(bellPartials[p]) * t);
                }
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] = static_cast<float>(sum);
            }
        }
        builtInBanks[0][8] = createFromFrameGenerators("TI Digital Bell", SynthBankId::VirusTI, frames, fft);
    }

    // 9. TI Sub-Octave Saw (Sawtooth with reinforced fundamental + octave-up saw)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const double upper = 0.22 * static_cast<double>(f);
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                const double subSq = (t < 0.5) ? 0.65 : -0.65;
                const double saw1 = 2.0 * t - 1.0;
                const double saw2 = 2.0 * std::fmod(t * 2.0, 1.0) - 1.0;
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] =
                    static_cast<float>(0.55 * subSq + 0.55 * saw1 + upper * saw2);
            }
        }
        builtInBanks[0][9] = createFromFrameGenerators("TI Sub-Octave Saw", SynthBankId::VirusTI, frames, fft);
    }

    // 10. TI Phase Distort (CZ-style phase distortion morph)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = makePhaseDistort(0.24 * static_cast<double>(f));
        builtInBanks[0][10] = createFromFrameGenerators("TI Phase Distort", SynthBankId::VirusTI, frames, fft);
    }

    // 11. TI Bit-Crush Step (Stepped lo-fi DAC wavetable)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        static constexpr double steps[5] = { 32.0, 16.0, 10.0, 6.0, 4.0 };
        for (int f = 0; f < 5; ++f) {
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                const double raw = std::sin(kTwoPi * t) + 0.45 * (2.0 * t - 1.0);
                const double q = std::round(raw * steps[f]) / steps[f];
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] = static_cast<float>(q);
            }
        }
        builtInBanks[0][11] = createFromFrameGenerators("TI Bit-Crush Step", SynthBankId::VirusTI, frames, fft);
    }

    // 12. TI Metallic Ring (Ring-modulated sideband sweep)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        static constexpr double ratios[5] = { 2.0, 3.0, 5.0, 7.0, 11.0 };
        for (int f = 0; f < 5; ++f) {
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                const double car = 2.0 * t - 1.0;
                const double mod = std::sin(kTwoPi * ratios[f] * t);
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] =
                    static_cast<float>(0.45 * std::sin(kTwoPi * t) + 0.75 * car * mod);
            }
        }
        builtInBanks[0][12] = createFromFrameGenerators("TI Metallic Ring", SynthBankId::VirusTI, frames, fft);
    }

    // 13. TI Hollow Reed (Odd-harmonic clarinet/woodwind morph)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const double resH = 3.0 + 3.0 * static_cast<double>(f);
            frames[static_cast<size_t>(f)] = makeResonantSaw(resH, 1.8, 1.6, 0.08);
        }
        builtInBanks[0][13] = createFromFrameGenerators("TI Hollow Reed", SynthBankId::VirusTI, frames, fft);
    }

    // 14. TI Fifth Chord (Harmonic root + fifth + octave stack)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const double bright = 0.25 * static_cast<double>(f);
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                const double root  = 2.0 * t - 1.0;
                const double fifth = 2.0 * std::fmod(t * 1.5, 1.0) - 1.0;
                const double oct   = 2.0 * std::fmod(t * 2.0, 1.0) - 1.0;
                const double hi5   = 2.0 * std::fmod(t * 3.0, 1.0) - 1.0;
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] = static_cast<float>(
                    0.50 * root + (0.25 + 0.25 * bright) * fifth + 0.30 * oct + 0.25 * bright * hi5);
            }
        }
        builtInBanks[0][14] = createFromFrameGenerators("TI Fifth Chord", SynthBankId::VirusTI, frames, fft);
    }

    // 15. TI Cyber Glass (Shimmering high-partial spectral wave)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const int startH = 4 + f * 3;
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                double sum = 0.85 * std::sin(kTwoPi * t) + 0.35 * std::sin(2.0 * kTwoPi * t);
                for (int k = 0; k < 6; ++k) {
                    const double h = static_cast<double>(startH + k * 2);
                    sum += (0.45 / (1.0 + 0.35 * k)) * std::sin(kTwoPi * h * t);
                }
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] = static_cast<float>(sum);
            }
        }
        builtInBanks[0][15] = createFromFrameGenerators("TI Cyber Glass", SynthBankId::VirusTI, frames, fft);
    }
}

// =========================================================================
// BANK 1: ROLAND JUPITER-8 (16 Wavetables)
// Indices 0..3 preserved identically for factory preset compatibility.
// =========================================================================
void WavetableBank::buildJupiter8Bank(juce::dsp::FFT& fft) {
    // 0. JP-8 Classic Saw
    builtInBanks[1][0] = createFromFrameGenerators("JP-8 Classic Saw", SynthBankId::Jupiter8, { makeSaw(0.22) }, fft);

    // 1. JP-8 PWM Sweep
    {
        std::vector<std::array<float, kTableSize>> pwmFrames(5);
        static constexpr double widths[5] = { 0.50, 0.38, 0.26, 0.16, 0.08 };
        for (int f = 0; f < 5; ++f)
            pwmFrames[static_cast<size_t>(f)] = makePulse(widths[f], 0.04);
        builtInBanks[1][1] = createFromFrameGenerators("JP-8 PWM Sweep", SynthBankId::Jupiter8, pwmFrames, fft);
    }

    // 2. JP-8 Warm Triangle
    builtInBanks[1][2] = createFromFrameGenerators("JP-8 Warm Triangle", SynthBankId::Jupiter8, { makeTriangle(0.18) }, fft);

    // 3. JP-8 Saw + Sub
    {
        auto subSaw = makeSaw(0.20);
        for (int i = 0; i < kTableSize; ++i) {
            const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
            const float sub = (t < 0.5) ? 0.55f : -0.55f;
            subSaw[static_cast<size_t>(i)] = 0.65f * subSaw[static_cast<size_t>(i)] + 0.35f * sub;
        }
        builtInBanks[1][3] = createFromFrameGenerators("JP-8 Saw + Sub", SynthBankId::Jupiter8, { subSaw }, fft);
    }

    // 4. JP-8 Pure Sine
    builtInBanks[1][4] = createFromFrameGenerators("JP-8 Pure Sine", SynthBankId::Jupiter8, { makeSine(0.10) }, fft);

    // 5. JP-8 Pure Square
    builtInBanks[1][5] = createFromFrameGenerators("JP-8 Pure Square", SynthBankId::Jupiter8, { makePulse(0.50, 0.045) }, fft);

    // 6. JP-8 Narrow Pulse
    builtInBanks[1][6] = createFromFrameGenerators("JP-8 Narrow Pulse", SynthBankId::Jupiter8, { makePulse(0.14, 0.035) }, fft);

    // 7. JP-8 Tri-to-Saw
    {
        const auto tri = makeTriangle(0.18);
        const auto saw = makeSaw(0.22);
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = blendCycles(tri, saw, 0.25f * static_cast<float>(f));
        builtInBanks[1][7] = createFromFrameGenerators("JP-8 Tri-to-Saw", SynthBankId::Jupiter8, frames, fft);
    }

    // 8. JP-8 Saw-to-Square
    {
        const auto saw = makeSaw(0.22);
        const auto sq  = makePulse(0.50, 0.04);
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = blendCycles(saw, sq, 0.25f * static_cast<float>(f));
        builtInBanks[1][8] = createFromFrameGenerators("JP-8 Saw-to-Square", SynthBankId::Jupiter8, frames, fft);
    }

    // 9. JP-8 Cross-Mod Mild (VCO-1 modulated by VCO-2 at 2:1)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = makeFM(1.0, 2.0, 0.25 + 0.75 * static_cast<double>(f), 0.15);
        builtInBanks[1][9] = createFromFrameGenerators("JP-8 Cross-Mod Mild", SynthBankId::Jupiter8, frames, fft);
    }

    // 10. JP-8 Cross-Mod Wild (Metallic VCO-1 x VCO-2)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = makeFM(1.0, 4.0, 0.5 + 1.35 * static_cast<double>(f), 0.25);
        builtInBanks[1][10] = createFromFrameGenerators("JP-8 Cross-Mod Wild", SynthBankId::Jupiter8, frames, fft);
    }

    // 11. JP-8 Hard Sync (VCO-1 synced to VCO-2)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = makeHardSync(1.30 + 0.80 * static_cast<double>(f));
        builtInBanks[1][11] = createFromFrameGenerators("JP-8 Hard Sync", SynthBankId::Jupiter8, frames, fft);
    }

    // 12. JP-8 Dual Saw Detune (Phase-shifted analog saw pair)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const double off = 0.05 + 0.11 * static_cast<double>(f);
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                const double s1 = std::tanh(1.22 * (2.0 * t - 1.0));
                const double s2 = std::tanh(1.22 * (2.0 * std::fmod(t + off, 1.0) - 1.0));
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] = static_cast<float>(0.55 * (s1 + s2));
            }
        }
        builtInBanks[1][12] = createFromFrameGenerators("JP-8 Dual Saw Detune", SynthBankId::Jupiter8, frames, fft);
    }

    // 13. JP-8 Oct-Up Saw (8' + 4' Roland strings/brass)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const double octMix = 0.20 * static_cast<double>(f);
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                const double s8 = 2.0 * t - 1.0;
                const double s4 = 2.0 * std::fmod(t * 2.0, 1.0) - 1.0;
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] =
                    static_cast<float>(std::tanh(1.18 * (s8 + octMix * s4)));
            }
        }
        builtInBanks[1][13] = createFromFrameGenerators("JP-8 Oct-Up Saw", SynthBankId::Jupiter8, frames, fft);
    }

    // 14. JP-8 Sub Square (16' square + warm triangle/saw bass core)
    {
        const auto sq  = makePulse(0.50, 0.05);
        const auto tri = makeTriangle(0.22);
        const auto saw = makeSaw(0.24);
        std::vector<std::array<float, kTableSize>> frames = {
            blendCycles(tri, sq, 0.35f),
            blendCycles(tri, sq, 0.65f),
            sq,
            blendCycles(sq, saw, 0.35f),
            blendCycles(sq, saw, 0.65f)
        };
        builtInBanks[1][14] = createFromFrameGenerators("JP-8 Sub Square", SynthBankId::Jupiter8, frames, fft);
    }

    // 15. JP-8 Brass Stack (Saturated Saw + 35% Pulse)
    {
        const auto saw = makeSaw(0.28);
        const auto pls = makePulse(0.35, 0.04);
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            auto mix = blendCycles(saw, pls, 0.20f + 0.15f * static_cast<float>(f));
            for (float& s : mix)
                s = std::tanh(s * 1.45f);
            frames[static_cast<size_t>(f)] = mix;
        }
        builtInBanks[1][15] = createFromFrameGenerators("JP-8 Brass Stack", SynthBankId::Jupiter8, frames, fft);
    }
}

// =========================================================================
// BANK 2: SEQUENTIAL / OBERHEIM (16 Wavetables)
// Indices 0..3 preserved identically for factory preset compatibility.
// =========================================================================
void WavetableBank::buildSequentialOBBank(juce::dsp::FFT& fft) {
    // 0. CEM3340 Crisp Saw
    builtInBanks[2][0] = createFromFrameGenerators("CEM3340 Crisp Saw", SynthBankId::SequentialOB, { makeSaw(0.08) }, fft);

    // 1. OB-6 Tri-Saw-Pulse
    {
        std::vector<std::array<float, kTableSize>> obMorph(5);
        obMorph[0] = makeTriangle(0.10);
        const auto saw = makeSaw(0.10);
        const auto sq  = makePulse(0.50, 0.03);
        const auto nar = makePulse(0.22, 0.03);
        for (int i = 0; i < kTableSize; ++i) {
            const size_t idx = static_cast<size_t>(i);
            obMorph[1][idx] = 0.5f * obMorph[0][idx] + 0.5f * saw[idx];
            obMorph[2][idx] = saw[idx];
            obMorph[3][idx] = 0.5f * saw[idx] + 0.5f * sq[idx];
            obMorph[4][idx] = nar[idx];
        }
        builtInBanks[2][1] = createFromFrameGenerators("OB-6 Tri-Saw-Pulse", SynthBankId::SequentialOB, obMorph, fft);
    }

    // 2. Prophet Sync Sweep
    {
        std::vector<std::array<float, kTableSize>> propSync(5);
        for (int f = 0; f < 5; ++f)
            propSync[static_cast<size_t>(f)] = makeHardSync(1.5 + 0.9 * static_cast<double>(f));
        builtInBanks[2][2] = createFromFrameGenerators("Prophet Sync Sweep", SynthBankId::SequentialOB, propSync, fft);
    }

    // 3. OB Brassy Pulse
    builtInBanks[2][3] = createFromFrameGenerators("OB Brassy Pulse", SynthBankId::SequentialOB, { makePulse(0.34, 0.03) }, fft);

    // 4. P5 Pure Triangle
    builtInBanks[2][4] = createFromFrameGenerators("P5 Pure Triangle", SynthBankId::SequentialOB, { makeTriangle(0.06) }, fft);

    // 5. P5 Pure Square
    builtInBanks[2][5] = createFromFrameGenerators("P5 Pure Square", SynthBankId::SequentialOB, { makePulse(0.50, 0.025) }, fft);

    // 6. P5 PWM Sweep
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        static constexpr double widths[5] = { 0.50, 0.36, 0.24, 0.14, 0.06 };
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = makePulse(widths[f], 0.025);
        builtInBanks[2][6] = createFromFrameGenerators("P5 PWM Sweep", SynthBankId::SequentialOB, frames, fft);
    }

    // 7. OB-Xa Warm Saw
    builtInBanks[2][7] = createFromFrameGenerators("OB-Xa Warm Saw", SynthBankId::SequentialOB, { makeSaw(0.26) }, fft);

    // 8. OB-Xa Hollow Pulse
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        static constexpr double widths[5] = { 0.46, 0.39, 0.32, 0.25, 0.18 };
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = makePulse(widths[f], 0.05);
        builtInBanks[2][8] = createFromFrameGenerators("OB-Xa Hollow Pulse", SynthBankId::SequentialOB, frames, fft);
    }

    // 9. Prophet Poly-Mod (Audio-rate exponential VCO-B -> VCO-A FM)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = makeFM(1.0, 2.0, 0.4 + 1.05 * static_cast<double>(f), 0.35);
        builtInBanks[2][9] = createFromFrameGenerators("Prophet Poly-Mod", SynthBankId::SequentialOB, frames, fft);
    }

    // 10. P-VS Vector Bell (Prophet-VS style digital crystalline bell)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        static constexpr int pList[5][5] = {
            { 1, 4, 7, 11, 16 },
            { 1, 3, 8, 13, 19 },
            { 1, 5, 9, 15, 22 },
            { 1, 4, 10, 17, 25 },
            { 1, 6, 12, 19, 29 }
        };
        for (int f = 0; f < 5; ++f) {
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                double sum = 0.0;
                for (int p = 0; p < 5; ++p)
                    sum += std::sin(kTwoPi * static_cast<double>(pList[f][p]) * t) / (1.0 + 0.35 * p);
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] = static_cast<float>(sum);
            }
        }
        builtInBanks[2][10] = createFromFrameGenerators("P-VS Vector Bell", SynthBankId::SequentialOB, frames, fft);
    }

    // 11. P-VS Vector Vocal (Prophet-VS nasal digital formant)
    {
        std::vector<std::array<float, kTableSize>> frames = {
            makeFormant(4.0, 11.0, 21.0, 0.22, 0.14),
            makeFormant(5.5, 13.5, 23.0, 0.22, 0.14),
            makeFormant(7.0, 16.0, 25.0, 0.22, 0.14),
            makeFormant(5.0, 19.0, 27.0, 0.22, 0.14),
            makeFormant(3.5, 21.5, 29.0, 0.22, 0.14)
        };
        builtInBanks[2][11] = createFromFrameGenerators("P-VS Vector Vocal", SynthBankId::SequentialOB, frames, fft);
    }

    // 12. P-VS Vector Organ (Bright digital reed/pipe organ)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const int maxH = 5 + f * 4;
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                double sum = 0.0;
                for (int h = 1; h <= maxH; h += 2)
                    sum += (1.0 / std::pow(static_cast<double>(h), 0.75)) * std::sin(kTwoPi * static_cast<double>(h) * t);
                sum += 0.45 * std::sin(2.0 * kTwoPi * t) + 0.30 * std::sin(4.0 * kTwoPi * t);
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] = static_cast<float>(sum);
            }
        }
        builtInBanks[2][12] = createFromFrameGenerators("P-VS Vector Organ", SynthBankId::SequentialOB, frames, fft);
    }

    // 13. P-VS Vector Strings (Bright bowed harmonic cluster)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const double rolloff = 1.15 - 0.14 * static_cast<double>(f);
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                double sum = 0.0;
                for (int h = 1; h <= 32; ++h) {
                    const double hd = static_cast<double>(h);
                    const double phase = 0.37 * hd * hd; // dispersed phase for string sheen
                    sum += (1.0 / std::pow(hd, rolloff)) * std::sin(kTwoPi * hd * t + phase);
                }
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] = static_cast<float>(sum);
            }
        }
        builtInBanks[2][13] = createFromFrameGenerators("P-VS Vector Strings", SynthBankId::SequentialOB, frames, fft);
    }

    // 14. OB Dual-Saw Oct (Oberheim saw + octave-up saw phase motion)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const double shift = 0.12 * static_cast<double>(f);
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                const double s1 = 2.0 * t - 1.0;
                const double s2 = 2.0 * std::fmod(t * 2.0 + shift, 1.0) - 1.0;
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] = static_cast<float>(0.65 * s1 + 0.45 * s2);
            }
        }
        builtInBanks[2][14] = createFromFrameGenerators("OB Dual-Saw Oct", SynthBankId::SequentialOB, frames, fft);
    }

    // 15. CEM Sub-Pulse (Prophet saw + narrow pulse + strong fundamental)
    {
        const auto saw = makeSaw(0.08);
        const auto nar = makePulse(0.18, 0.025);
        const auto sin = makeSine(0.05);
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const float w = 0.25f * static_cast<float>(f);
            frames[static_cast<size_t>(f)] = blendCycles(blendCycles(sin, saw, 0.55f), nar, w * 0.65f);
        }
        builtInBanks[2][15] = createFromFrameGenerators("CEM Sub-Pulse", SynthBankId::SequentialOB, frames, fft);
    }
}

// =========================================================================
// BANK 3: NOVATION PEAK / SUMMIT (16 Wavetables, 5-Frame Oxford FPGA style)
// Indices 0..3 preserved identically for factory preset compatibility.
// =========================================================================
void WavetableBank::buildNovationPeakBank(juce::dsp::FFT& fft) {
    // 0. Peak Wavefold 5F
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const double foldGain = 1.0 + 1.15 * static_cast<double>(f);
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                const double x = foldGain * std::sin(kTwoPi * t);
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] =
                    static_cast<float>(std::sin(juce::MathConstants<double>::halfPi * x));
            }
        }
        builtInBanks[3][0] = createFromFrameGenerators("Peak Wavefold 5F", SynthBankId::NovationPeak, frames, fft);
    }

    // 1. Peak Harmonics 5F
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const int maxOrder = 2 + f * 4;
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                double sum = 0.0;
                for (int h = 1; h <= maxOrder; ++h)
                    sum += std::sin(kTwoPi * static_cast<double>(h) * t) / std::sqrt(static_cast<double>(h));
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] = static_cast<float>(sum);
            }
        }
        builtInBanks[3][1] = createFromFrameGenerators("Peak Harmonics 5F", SynthBankId::NovationPeak, frames, fft);
    }

    // 2. Peak Grit-Saw 5F
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const double drive = 1.0 + 1.5 * static_cast<double>(f);
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                const double saw = 2.0 * t - 1.0;
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] =
                    static_cast<float>(std::tanh(saw * drive + 0.25 * drive * std::sin(2.0 * kTwoPi * t)));
            }
        }
        builtInBanks[3][2] = createFromFrameGenerators("Peak Grit-Saw 5F", SynthBankId::NovationPeak, frames, fft);
    }

    // 3. Peak Glass Pad 5F
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        static constexpr int partials[5][5] = {
            { 1, 2, 4, 8, 12 },
            { 1, 3, 5, 9, 14 },
            { 1, 2, 6, 11, 16 },
            { 1, 4, 7, 13, 19 },
            { 1, 3, 8, 15, 22 }
        };
        for (int f = 0; f < 5; ++f) {
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                double sum = 0.0;
                for (int p = 0; p < 5; ++p)
                    sum += std::sin(kTwoPi * static_cast<double>(partials[f][p]) * t) / (1.0 + 0.45 * p);
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] = static_cast<float>(sum);
            }
        }
        builtInBanks[3][3] = createFromFrameGenerators("Peak Glass Pad 5F", SynthBankId::NovationPeak, frames, fft);
    }

    // 4. Peak Oxford Sine (Pure sine blooming into rich even/odd warmth)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const double bloom = 0.25 * static_cast<double>(f);
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                const double val = std::sin(kTwoPi * t)
                                 + bloom * 0.45 * std::sin(2.0 * kTwoPi * t)
                                 + bloom * 0.30 * std::sin(3.0 * kTwoPi * t)
                                 + bloom * bloom * 0.25 * std::sin(5.0 * kTwoPi * t);
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] = static_cast<float>(val);
            }
        }
        builtInBanks[3][4] = createFromFrameGenerators("Peak Oxford Sine", SynthBankId::NovationPeak, frames, fft);
    }

    // 5. Peak Oxford TriFold (Triangle-core West Coast wavefolder)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        const auto tri = makeTriangle(0.0);
        for (int f = 0; f < 5; ++f) {
            const double gain = 1.0 + 1.35 * static_cast<double>(f);
            for (int i = 0; i < kTableSize; ++i) {
                const double x = static_cast<double>(tri[static_cast<size_t>(i)]) * gain;
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] =
                    static_cast<float>(std::sin(kPi * 0.65 * x));
            }
        }
        builtInBanks[3][5] = createFromFrameGenerators("Peak Oxford TriFold", SynthBankId::NovationPeak, frames, fft);
    }

    // 6. Peak Formant Vox 5F
    {
        std::vector<std::array<float, kTableSize>> frames = {
            makeFormant(3.2, 8.0, 18.0, 0.14, 0.10),
            makeFormant(5.0, 12.0, 21.0, 0.14, 0.10),
            makeFormant(7.2, 15.5, 24.0, 0.14, 0.10),
            makeFormant(4.8, 19.0, 26.0, 0.14, 0.10),
            makeFormant(2.8, 22.0, 29.0, 0.14, 0.10)
        };
        builtInBanks[3][6] = createFromFrameGenerators("Peak Formant Vox 5F", SynthBankId::NovationPeak, frames, fft);
    }

    // 7. Peak Digital Brass (Crisp FM brass bloom)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = makeFM(1.0, 1.0, 0.4 + 1.15 * static_cast<double>(f), 0.35);
        builtInBanks[3][7] = createFromFrameGenerators("Peak Digital Brass", SynthBankId::NovationPeak, frames, fft);
    }

    // 8. Peak Metallic FM 5F (Ratio 5:1 / 7:1 FM percussive)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        static constexpr double mods[5] = { 3.0, 5.0, 6.0, 7.0, 9.0 };
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = makeFM(1.0, mods[f], 0.8 + 0.65 * static_cast<double>(f), 0.2);
        builtInBanks[3][8] = createFromFrameGenerators("Peak Metallic FM 5F", SynthBankId::NovationPeak, frames, fft);
    }

    // 9. Peak Hollow Square (Odd-harmonic square morphing to bell)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        const auto sq = makePulse(0.50, 0.02);
        for (int f = 0; f < 5; ++f) {
            const float b = 0.25f * static_cast<float>(f);
            auto bell = makeFM(1.0, 3.0, 1.5, 0.0);
            frames[static_cast<size_t>(f)] = blendCycles(sq, bell, b);
        }
        builtInBanks[3][9] = createFromFrameGenerators("Peak Hollow Square", SynthBankId::NovationPeak, frames, fft);
    }

    // 10. Peak Chord Fifths (Open fifths harmonic pad)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        static constexpr int chordH[6] = { 1, 2, 3, 4, 6, 9 };
        for (int f = 0; f < 5; ++f) {
            const double spread = 0.25 * static_cast<double>(f);
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                double sum = 0.0;
                for (int k = 0; k < 6; ++k) {
                    const double gain = (k < 2) ? 0.85 : (0.15 + 0.70 * spread) / (1.0 + 0.25 * k);
                    sum += gain * std::sin(kTwoPi * static_cast<double>(chordH[k]) * t);
                }
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] = static_cast<float>(sum);
            }
        }
        builtInBanks[3][10] = createFromFrameGenerators("Peak Chord Fifths", SynthBankId::NovationPeak, frames, fft);
    }

    // 11. Peak Shimmer 5F (Upper-register sparkling cluster)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const double center = 8.0 + 5.5 * static_cast<double>(f);
            frames[static_cast<size_t>(f)] = makeResonantSaw(center, 2.8, 2.5, 0.65);
        }
        builtInBanks[3][11] = createFromFrameGenerators("Peak Shimmer 5F", SynthBankId::NovationPeak, frames, fft);
    }

    // 12. Peak Reso Saw 5F (Baked resonant sweep)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        static constexpr double resH[5] = { 2.5, 5.0, 9.0, 15.0, 24.0 };
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = makeResonantSaw(resH[f], 1.1, 3.0, 1.0);
        builtInBanks[3][12] = createFromFrameGenerators("Peak Reso Saw 5F", SynthBankId::NovationPeak, frames, fft);
    }

    // 13. Peak Acid Squelch (High-Q bandpass-swept pulse/saw)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        static constexpr double resH[5] = { 4.0, 7.5, 13.0, 20.0, 30.0 };
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = makeResonantSaw(resH[f], 0.9, 3.6, 0.25);
        builtInBanks[3][13] = createFromFrameGenerators("Peak Acid Squelch", SynthBankId::NovationPeak, frames, fft);
    }

    // 14. Peak Lo-Fi Alias (Stepped digital grit sweep)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        static constexpr int holdLen[5] = { 4, 12, 28, 56, 96 };
        for (int f = 0; f < 5; ++f) {
            float held = 0.0f;
            for (int i = 0; i < kTableSize; ++i) {
                if ((i % holdLen[f]) == 0) {
                    const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                    held = static_cast<float>(std::sin(kTwoPi * t) + 0.5 * std::sin(3.0 * kTwoPi * t));
                }
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] = held;
            }
        }
        builtInBanks[3][14] = createFromFrameGenerators("Peak Lo-Fi Alias", SynthBankId::NovationPeak, frames, fft);
    }

    // 15. Peak Sub-Growl 5F (Heavy fundamental + folded upper harmonics)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const double growl = 1.0 + 1.6 * static_cast<double>(f);
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                const double sub = std::sin(kTwoPi * t);
                const double upper = std::sin(kPi * growl * std::sin(2.0 * kTwoPi * t));
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] =
                    static_cast<float>(0.70 * sub + 0.45 * upper);
            }
        }
        builtInBanks[3][15] = createFromFrameGenerators("Peak Sub-Growl 5F", SynthBankId::NovationPeak, frames, fft);
    }
}

// =========================================================================
// BANK 4: U-HE DIVA CIRCUIT (16 Wavetables)
// Indices 0..3 preserved identically for factory preset compatibility.
// =========================================================================
void WavetableBank::buildDivaCircuitBank(juce::dsp::FFT& fft) {
    // 0. Diva Ladder Drive
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        const auto baseTri = makeTriangle(0.15);
        const auto baseSaw = makeSaw(0.30);
        for (int f = 0; f < 5; ++f) {
            const double blend = 0.25 * static_cast<double>(f);
            const double sat = 1.1 + 1.4 * blend;
            for (int i = 0; i < kTableSize; ++i) {
                const double x = (1.0 - blend) * baseTri[static_cast<size_t>(i)]
                               + blend * baseSaw[static_cast<size_t>(i)];
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] =
                    static_cast<float>(std::tanh(x * sat + 0.12 * x * x));
            }
        }
        builtInBanks[4][0] = createFromFrameGenerators("Diva Ladder Drive", SynthBankId::DivaCircuit, frames, fft);
    }

    // 1. Diva Dual-VCO
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const double offset = 0.08 * static_cast<double>(f);
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                const double s1 = 2.0 * t - 1.0;
                const double s2 = 2.0 * std::fmod(t + 0.17 + offset, 1.0) - 1.0;
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] =
                    static_cast<float>(std::tanh(0.65 * (s1 + 0.85 * s2)));
            }
        }
        builtInBanks[4][1] = createFromFrameGenerators("Diva Dual-VCO", SynthBankId::DivaCircuit, frames, fft);
    }

    // 2. Diva Feedback Saw
    {
        auto fbSaw = makeSaw(0.35);
        for (int i = 0; i < kTableSize; ++i) {
            const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
            fbSaw[static_cast<size_t>(i)] = static_cast<float>(
                std::tanh(fbSaw[static_cast<size_t>(i)] * 1.35 + 0.22 * std::sin(kTwoPi * 2.0 * t)));
        }
        builtInBanks[4][2] = createFromFrameGenerators("Diva Feedback Saw", SynthBankId::DivaCircuit, { fbSaw }, fft);
    }

    // 3. Diva Hollow Square
    builtInBanks[4][3] = createFromFrameGenerators("Diva Hollow Square", SynthBankId::DivaCircuit, { makePulse(0.48, 0.08) }, fft);

    // 4. Diva Triple Saw (Minimoog-style curved sawtooth morphing to sharktooth)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        const auto tri = makeTriangle(0.25);
        const auto saw = makeSaw(0.42);
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = blendCycles(saw, tri, 0.18f * static_cast<float>(f));
        builtInBanks[4][4] = createFromFrameGenerators("Diva Triple Saw", SynthBankId::DivaCircuit, frames, fft);
    }

    // 5. Diva Sharktooth (Classic Moog triangle-saw hybrid)
    {
        std::array<float, kTableSize> shark{};
        for (int i = 0; i < kTableSize; ++i) {
            const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
            const double tri = (t < 0.5) ? (4.0 * t - 1.0) : (3.0 - 4.0 * t);
            const double saw = 2.0 * t - 1.0;
            shark[static_cast<size_t>(i)] = static_cast<float>(std::tanh(0.70 * tri + 0.65 * saw));
        }
        builtInBanks[4][5] = createFromFrameGenerators("Diva Sharktooth", SynthBankId::DivaCircuit, { shark }, fft);
    }

    // 6. Diva Moog Pulse (Fat soft-edged 50% -> 15% pulse)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        static constexpr double widths[5] = { 0.50, 0.40, 0.30, 0.22, 0.15 };
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = makePulse(widths[f], 0.075);
        builtInBanks[4][6] = createFromFrameGenerators("Diva Moog Pulse", SynthBankId::DivaCircuit, frames, fft);
    }

    // 7. Diva Juno DCO Saw (Ultra-clean Roland DCO saw)
    builtInBanks[4][7] = createFromFrameGenerators("Diva Juno DCO Saw", SynthBankId::DivaCircuit, { makeSaw(0.04) }, fft);

    // 8. Diva Juno DCO PWM (Juno-106 PWM + Sub square)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        static constexpr double widths[5] = { 0.50, 0.38, 0.27, 0.18, 0.10 };
        const auto sub = makePulse(0.50, 0.02);
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = blendCycles(makePulse(widths[f], 0.02), sub, 0.25f);
        builtInBanks[4][8] = createFromFrameGenerators("Diva Juno DCO PWM", SynthBankId::DivaCircuit, frames, fft);
    }

    // 9. Diva JP8K SuperSaw (7-saw detune density morph)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        static constexpr double ratios[7] = { 0.0, 0.11, 0.27, 0.41, 0.59, 0.73, 0.89 };
        for (int f = 0; f < 5; ++f) {
            const double mixSide = 0.20 + 0.20 * static_cast<double>(f);
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                double sum = 2.0 * t - 1.0;
                for (int v = 1; v < 7; ++v) {
                    const double p = std::fmod(t + ratios[v] * (0.4 + 0.15 * f), 1.0);
                    sum += mixSide * (2.0 * p - 1.0);
                }
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] = static_cast<float>(sum / (1.0 + 6.0 * mixSide));
            }
        }
        builtInBanks[4][9] = createFromFrameGenerators("Diva JP8K SuperSaw", SynthBankId::DivaCircuit, frames, fft);
    }

    // 10. Diva JP8K Tri-Mod (JP-8000 modulated/folded triangle)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        const auto tri = makeTriangle(0.05);
        for (int f = 0; f < 5; ++f) {
            const double modAmt = 0.25 * static_cast<double>(f);
            for (int i = 0; i < kTableSize; ++i) {
                const double x = static_cast<double>(tri[static_cast<size_t>(i)]);
                const double folded = std::sin(kPi * (0.5 + 1.15 * modAmt) * x);
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] = static_cast<float>(folded);
            }
        }
        builtInBanks[4][10] = createFromFrameGenerators("Diva JP8K Tri-Mod", SynthBankId::DivaCircuit, frames, fft);
    }

    // 11. Diva JP8K Feedback (Feedback oscillator resonance sweep)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const double fbAmt = 0.35 + 0.55 * static_cast<double>(f);
            frames[static_cast<size_t>(f)] = makeFM(1.0, 1.0, fbAmt, 0.55);
        }
        builtInBanks[4][11] = createFromFrameGenerators("Diva JP8K Feedback", SynthBankId::DivaCircuit, frames, fft);
    }

    // 12. Diva MS-20 Ring (Gritty Korg MS-20 ring-mod sweep)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        static constexpr double mults[5] = { 1.0, 2.0, 3.0, 4.0, 6.0 };
        for (int f = 0; f < 5; ++f) {
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                const double sq1 = (t < 0.5) ? 1.0 : -1.0;
                const double sq2 = (std::fmod(t * mults[f] + 0.15, 1.0) < 0.45) ? 1.0 : -1.0;
                const double saw = 2.0 * t - 1.0;
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] =
                    static_cast<float>(std::tanh(0.65 * saw + 0.65 * (sq1 * sq2)));
            }
        }
        builtInBanks[4][12] = createFromFrameGenerators("Diva MS-20 Ring", SynthBankId::DivaCircuit, frames, fft);
    }

    // 13. Diva Warm Sub-Tri (Saturated transistor triangle-to-sine)
    {
        const auto sin = makeSine(0.28);
        const auto tri = makeTriangle(0.32);
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = blendCycles(sin, tri, 0.25f * static_cast<float>(f));
        builtInBanks[4][13] = createFromFrameGenerators("Diva Warm Sub-Tri", SynthBankId::DivaCircuit, frames, fft);
    }

    // 14. Diva VCO Sync (Saturated analog hard-sync sweep)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            auto s = makeHardSync(1.4 + 0.85 * static_cast<double>(f));
            for (float& x : s)
                x = std::tanh(x * 1.55f);
            frames[static_cast<size_t>(f)] = s;
        }
        builtInBanks[4][14] = createFromFrameGenerators("Diva VCO Sync", SynthBankId::DivaCircuit, frames, fft);
    }

    // 15. Diva Tape Saturate (Asymmetric tape-saturated analog saw)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        const auto saw = makeSaw(0.25);
        for (int f = 0; f < 5; ++f) {
            const double drv = 1.0 + 0.85 * static_cast<double>(f);
            for (int i = 0; i < kTableSize; ++i) {
                const double x = static_cast<double>(saw[static_cast<size_t>(i)]);
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] =
                    static_cast<float>(std::tanh(x * drv + 0.18 * drv * x * x));
            }
        }
        builtInBanks[4][15] = createFromFrameGenerators("Diva Tape Saturate", SynthBankId::DivaCircuit, frames, fft);
    }
}

std::shared_ptr<const WavetableSet> WavetableBank::getWavetable(SynthBankId bank, int tableIndex) const noexcept {
    if (bank == SynthBankId::UserCustom) {
        auto custom = std::atomic_load(&userCustomTable);
        if (custom != nullptr && !custom->frames.empty())
            return custom;
        // Fallback gracefully to Virus TI HyperSaw if no custom WAV has been loaded yet
        return builtInBanks[0][0];
    }

    const int bIdx = std::clamp(static_cast<int>(bank), 0, 4);
    const int tIdx = std::clamp(tableIndex, 0, kTablesPerBuiltInBank - 1);
    return builtInBanks[static_cast<size_t>(bIdx)][static_cast<size_t>(tIdx)];
}

void WavetableBank::setUserCustomWavetable(std::shared_ptr<const WavetableSet> customTable) noexcept {
    std::atomic_store(&userCustomTable, std::move(customTable));
}

bool WavetableBank::hasUserCustomWavetable() const noexcept {
    auto custom = std::atomic_load(&userCustomTable);
    return custom != nullptr && !custom->frames.empty();
}

juce::String WavetableBank::getUserCustomWavetableName() const {
    auto custom = std::atomic_load(&userCustomTable);
    if (custom != nullptr && !custom->frames.empty())
        return custom->name;
    return "No WAV Loaded (Drop .wav)";
}

juce::StringArray WavetableBank::getTableNamesForBank(SynthBankId bank) const {
    juce::StringArray names;
    if (bank == SynthBankId::UserCustom) {
        names.add(getUserCustomWavetableName());
        return names;
    }

    const int bIdx = std::clamp(static_cast<int>(bank), 0, 4);
    for (int t = 0; t < kTablesPerBuiltInBank; ++t)
        names.add(builtInBanks[static_cast<size_t>(bIdx)][static_cast<size_t>(t)]->name);
    return names;
}

} // namespace Redtails::Synth
