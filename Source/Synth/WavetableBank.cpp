#include "WavetableBank.h"

namespace Redtails::Synth {

namespace {
constexpr double kTwoPi = 6.28318530717958647692;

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
        // Window edges slightly at master reset for crisp sync spike
        const double window = std::sin(juce::MathConstants<double>::pi * masterPhase);
        const double saw = 2.0 * slavePhase - 1.0;
        out[static_cast<size_t>(i)] = static_cast<float>(saw * (0.35 + 0.65 * window));
    }
    normalizeCycle(out);
    return out;
}
} // namespace

WavetableBank::WavetableBank() {
    buildVirusTIBank();
    buildJupiter8Bank();
    buildSequentialOBBank();
    buildNovationPeakBank();
    buildDivaCircuitBank();
}

std::shared_ptr<WavetableSet> WavetableBank::createFromFrameGenerators(
    const juce::String& name,
    SynthBankId bank,
    const std::vector<std::array<float, kTableSize>>& rawFrames)
{
    auto set = std::make_shared<WavetableSet>();
    set->name = name;
    set->bank = bank;
    set->frames.resize(rawFrames.size());

    for (size_t f = 0; f < rawFrames.size(); ++f) {
        auto cycle = rawFrames[f];
        normalizeCycle(cycle);
        set->frames[f].buildMipMapsFromTimeDomain(cycle);
    }
    return set;
}

void WavetableBank::buildVirusTIBank() {
    // 1. HyperSaw 7-Stack (5-frame phase/harmonic density morph)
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
        builtInBanks[0][0] = createFromFrameGenerators("TI HyperSaw Stack", SynthBankId::VirusTI, frames);
    }

    // 2. TI Spectral Formant (5-frame vowel A-E-I-O-U harmonic resonance)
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
        builtInBanks[0][1] = createFromFrameGenerators("TI Spectral Formant", SynthBankId::VirusTI, frames);
    }

    // 3. TI Digital Hard Sync (5-frame ratio sweep 1.2x -> 4.6x)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f)
            frames[static_cast<size_t>(f)] = makeHardSync(1.25 + 0.85 * static_cast<double>(f));
        builtInBanks[0][2] = createFromFrameGenerators("TI Hard Sync Sweep", SynthBankId::VirusTI, frames);
    }

    // 4. TI FM Metallic Bell (5-frame 2-operator FM index sweep)
    {
        std::vector<std::array<float, kTableSize>> frames(5);
        for (int f = 0; f < 5; ++f) {
            const double modIndex = 0.3 + 1.15 * static_cast<double>(f);
            for (int i = 0; i < kTableSize; ++i) {
                const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
                const double mod = std::sin(kTwoPi * 3.0 * t);
                frames[static_cast<size_t>(f)][static_cast<size_t>(i)] =
                    static_cast<float>(std::sin(kTwoPi * t + modIndex * mod));
            }
        }
        builtInBanks[0][3] = createFromFrameGenerators("TI FM Metallic", SynthBankId::VirusTI, frames);
    }
}

void WavetableBank::buildJupiter8Bank() {
    builtInBanks[1][0] = createFromFrameGenerators("JP-8 Classic Saw", SynthBankId::Jupiter8, { makeSaw(0.22) });

    // JP-8 PWM Sweep (50% square -> 8% narrow pulse)
    std::vector<std::array<float, kTableSize>> pwmFrames(5);
    static constexpr double widths[5] = { 0.50, 0.38, 0.26, 0.16, 0.08 };
    for (int f = 0; f < 5; ++f)
        pwmFrames[static_cast<size_t>(f)] = makePulse(widths[f], 0.04);
    builtInBanks[1][1] = createFromFrameGenerators("JP-8 PWM Sweep", SynthBankId::Jupiter8, pwmFrames);

    builtInBanks[1][2] = createFromFrameGenerators("JP-8 Warm Triangle", SynthBankId::Jupiter8, { makeTriangle(0.18) });

    // JP-8 Saw + Sub Octave Blend
    auto subSaw = makeSaw(0.20);
    for (int i = 0; i < kTableSize; ++i) {
        const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
        const float sub = (t < 0.5) ? 0.55f : -0.55f;
        subSaw[static_cast<size_t>(i)] = 0.65f * subSaw[static_cast<size_t>(i)] + 0.35f * sub;
    }
    builtInBanks[1][3] = createFromFrameGenerators("JP-8 Saw + Sub", SynthBankId::Jupiter8, { subSaw });
}

void WavetableBank::buildSequentialOBBank() {
    // CEM3340 / SEM crisp sawtooth
    builtInBanks[2][0] = createFromFrameGenerators("CEM3340 Crisp Saw", SynthBankId::SequentialOB, { makeSaw(0.08) });

    // OB-6 Continuous Tri -> Saw -> Pulse Morph (5 keyframes)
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
    builtInBanks[2][1] = createFromFrameGenerators("OB-6 Tri-Saw-Pulse", SynthBankId::SequentialOB, obMorph);

    // Prophet Hard Sync
    std::vector<std::array<float, kTableSize>> propSync(5);
    for (int f = 0; f < 5; ++f)
        propSync[static_cast<size_t>(f)] = makeHardSync(1.5 + 0.9 * static_cast<double>(f));
    builtInBanks[2][2] = createFromFrameGenerators("Prophet Sync Sweep", SynthBankId::SequentialOB, propSync);

    // OB Brassy 34% Pulse
    builtInBanks[2][3] = createFromFrameGenerators("OB Brassy Pulse", SynthBankId::SequentialOB, { makePulse(0.34, 0.03) });
}

void WavetableBank::buildNovationPeakBank() {
    // 1. Peak West-Coast Wavefolder (5 keyframes)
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
        builtInBanks[3][0] = createFromFrameGenerators("Peak Wavefold 5F", SynthBankId::NovationPeak, frames);
    }

    // 2. Peak Additive Harmonics (5 keyframes)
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
        builtInBanks[3][1] = createFromFrameGenerators("Peak Harmonics 5F", SynthBankId::NovationPeak, frames);
    }

    // 3. Peak Asymmetric Grit-Saw (5 keyframes)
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
        builtInBanks[3][2] = createFromFrameGenerators("Peak Grit-Saw 5F", SynthBankId::NovationPeak, frames);
    }

    // 4. Peak Glass Pad (5 keyframes)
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
        builtInBanks[3][3] = createFromFrameGenerators("Peak Glass Pad 5F", SynthBankId::NovationPeak, frames);
    }
}

void WavetableBank::buildDivaCircuitBank() {
    // 1. Diva Transistor Ladder Drive (5-frame circuit saturation sweep)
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
        builtInBanks[4][0] = createFromFrameGenerators("Diva Ladder Drive", SynthBankId::DivaCircuit, frames);
    }

    // 2. Diva Dual-VCO Phase Lock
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
        builtInBanks[4][1] = createFromFrameGenerators("Diva Dual-VCO", SynthBankId::DivaCircuit, frames);
    }

    // 3. Diva Feedback Saw
    auto fbSaw = makeSaw(0.35);
    for (int i = 0; i < kTableSize; ++i) {
        const double t = static_cast<double>(i) / static_cast<double>(kTableSize);
        fbSaw[static_cast<size_t>(i)] = static_cast<float>(
            std::tanh(fbSaw[static_cast<size_t>(i)] * 1.35 + 0.22 * std::sin(kTwoPi * 2.0 * t)));
    }
    builtInBanks[4][2] = createFromFrameGenerators("Diva Feedback Saw", SynthBankId::DivaCircuit, { fbSaw });

    // 4. Diva Hollow Analog Square
    builtInBanks[4][3] = createFromFrameGenerators("Diva Hollow Square", SynthBankId::DivaCircuit, { makePulse(0.48, 0.08) });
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
