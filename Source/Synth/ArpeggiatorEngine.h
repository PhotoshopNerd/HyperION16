#pragma once
#include <JuceHeader.h>
#include <array>
#include <atomic>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace Redtails::Synth {

enum class ArpMode : int {
    Off = 0,
    Up = 1,
    Down = 2,
    UpDown = 3,
    Random = 4,
    Chord = 5,
    AsPlayed = 6,
    DownUp = 7,
    Converge = 8,
    Diverge = 9
};

inline ArpMode arpModeFromParameters(int legacyMode, int extensionMode) noexcept {
    if (legacyMode != 6)
        return static_cast<ArpMode>(std::clamp(legacyMode, 0, 6));

    switch (std::clamp(extensionMode, 0, 3)) {
        case 1: return ArpMode::DownUp;
        case 2: return ArpMode::Converge;
        case 3: return ArpMode::Diverge;
        default: return ArpMode::AsPlayed;
    }
}

inline void mapCanonicalArpModeToParameters(int mode, int& legacyMode, int& extensionMode) noexcept {
    extensionMode = 0;
    switch (mode) {
        case 4: legacyMode = 6; extensionMode = 1; break;
        case 5: legacyMode = 4; break;
        case 6: legacyMode = 5; break;
        case 7: legacyMode = 6; extensionMode = 2; break;
        case 8: legacyMode = 6; extensionMode = 3; break;
        default: legacyMode = std::clamp(mode, 0, 3); break;
    }
}

inline void migrateArpModeParameterState(juce::ValueTree& stateTree) {
    constexpr int kCurrentStateFormatVersion = 3;
    const int version = static_cast<int>(stateTree.getProperty("stateFormatVersion", 0));
    if (version >= kCurrentStateFormatVersion)
        return;

    int legacyMode = 0;
    int extensionMode = 0;
    juce::ValueTree arpModeNode;
    juce::ValueTree extensionNode;
    for (int i = 0; i < stateTree.getNumChildren(); ++i) {
        const auto child = stateTree.getChild(i);
        if (!child.hasType("PARAM"))
            continue;

        const auto id = child.getProperty("id").toString();
        if (id == "arpMode") {
            legacyMode = static_cast<int>(child.getProperty("value", 0));
            arpModeNode = child;
        } else if (id == "arpModeExtended") {
            extensionNode = child;
        }
    }

    if (version == 2 && arpModeNode.isValid()) {
        mapCanonicalArpModeToParameters(legacyMode, legacyMode, extensionMode);
        arpModeNode.setProperty("value", legacyMode, nullptr);
    } else if (extensionNode.isValid()) {
        extensionMode = static_cast<int>(extensionNode.getProperty("value", 0));
    } else {
        legacyMode = std::clamp(legacyMode, 0, 6);
        if (arpModeNode.isValid())
            arpModeNode.setProperty("value", legacyMode, nullptr);
    }

    if (extensionNode.isValid()) {
        extensionNode.setProperty("value", extensionMode, nullptr);
    } else {
        juce::ValueTree extension("PARAM");
        extension.setProperty("id", "arpModeExtended", nullptr);
        extension.setProperty("value", extensionMode, nullptr);
        stateTree.addChild(extension, -1, nullptr);
    }
    stateTree.setProperty("stateFormatVersion", kCurrentStateFormatVersion, nullptr);
}

enum class ArpRateDivision : int {
    Div1_4 = 0,   // Quarter note (1.0 beat)
    Div1_8,       // Eighth note (0.5 beat)
    Div1_8T,      // Eighth triplet (1/3 beat)
    Div1_16,      // Sixteenth note (0.25 beat)
    Div1_16T,     // Sixteenth triplet (1/6 beat)
    Div1_32,      // Thirty-second note (0.125 beat)
    Div1_2,       // Half note (2.0 beats)
    Div1_4T       // Quarter triplet (2/3 beat)
};

enum class ArpLaneDirection : int {
    Forward = 0,
    Reverse,
    Pendulum,
    Random
};

enum class ArpScaleType : int {
    Chromatic = 0,
    Major,
    Minor,
    Dorian,
    Phrygian,
    Lydian,
    Mixolydian,
    PentatonicMajor,
    PentatonicMinor,
    HarmonicMinor,
    Blues
};

enum class ArpLaneId : int {
    Gate = 0,
    Hold,
    Octave,
    Velocity,
    Param1,
    Param2,
    Param3,
    Count
};

struct ArpStep {
    bool active = true;
    bool tie = false;            // Hold / Tie into next step (suppresses retrigger)
    uint8_t velocity = 100;      // 1..127
    float gateLength01 = 0.65f;  // 0.10..1.00
    float modValue = 0.5f;       // 0..1 normalized value exposed to Mod Matrix (legacy + Param1 mirror)
    int8_t octaveOffset = 0;     // -2..+2 per-step octave shift
    std::array<float, 3> paramValues { 0.5f, 0.5f, 0.5f }; // 0..1 for 3 Patch Parameter lanes
    std::array<bool, 7> stepLocked { false, false, false, false, false, false, false }; // per-lane lock for Dice
};

struct ArpLaneConfig {
    int length = 16;                                     // 1..32 independent polymetric length
    ArpLaneDirection direction = ArpLaneDirection::Forward;
    bool enabled = true;
};

struct ArpParamLaneConfig {
    int destIndex = 0;           // Maps directly to ModDest (0=Off .. 22=Master Gain)
    float depth = 0.5f;          // -1.0..+1.0 modulation depth
    bool bipolar = true;         // true: (val*2 - 1)*depth, false: val*depth
};

struct ArpConfig {
    ArpMode mode = ArpMode::Off;
    ArpRateDivision rate = ArpRateDivision::Div1_16;
    int numSteps = 16;           // Legacy master length (synced with Gate lane)
    int octaveRange = 1;         // 1..4
    float swing01 = 0.0f;        // 0.0..0.75 (delays even steps)
    bool holdLatch = false;
    bool syncToHost = true;
    double internalBpm = 120.0;

    // PEACH-inspired polymetric & musical extensions
    float globalGate01 = 0.65f;  // Global gate multiplier (0.10..1.00)
    ArpScaleType scaleType = ArpScaleType::Chromatic;
    int scaleRoot = 0;           // 0=C .. 11=B
    int activePatternIndex = 0;  // Built-in factory pattern index
    std::array<ArpLaneConfig, 7> lanes {
        ArpLaneConfig{ 16, ArpLaneDirection::Forward, true }, // Gate
        ArpLaneConfig{ 16, ArpLaneDirection::Forward, true }, // Hold/Tie
        ArpLaneConfig{ 12, ArpLaneDirection::Forward, true }, // Octave (polymetric default)
        ArpLaneConfig{ 16, ArpLaneDirection::Forward, true }, // Velocity
        ArpLaneConfig{ 16, ArpLaneDirection::Forward, true }, // Patch Param 1
        ArpLaneConfig{ 12, ArpLaneDirection::Forward, true }, // Patch Param 2
        ArpLaneConfig{  8, ArpLaneDirection::Forward, true }  // Patch Param 3
    };
    std::array<ArpParamLaneConfig, 3> paramLanes {
        ArpParamLaneConfig{ 9, 0.55f, true },  // Filter 1 Cutoff
        ArpParamLaneConfig{ 2, 0.45f, true },  // Osc 1 Wave Pos
        ArpParamLaneConfig{ 10, 0.35f, false } // Filter 1 Res
    };
};

class ArpeggiatorEngine {
public:
    static constexpr int kMaxSteps = 32;
    static constexpr int kMaxHeldNotes = 32;
    static constexpr int kNumLanes = 7;
    static constexpr int kNumParamLanes = 3;
    static constexpr int kNumModDests = 23;
    static constexpr int kNumFactoryPatterns = 24;
    using StepArray = std::array<ArpStep, static_cast<size_t>(kMaxSteps)>;

    ArpeggiatorEngine() {
        for (size_t i = 0; i < static_cast<size_t>(kMaxSteps); ++i) {
            const auto fi = static_cast<float>(i);
            steps[i].active = true;
            steps[i].tie = false;
            steps[i].velocity = (i % 4u == 0u) ? 115 : 90;
            steps[i].gateLength01 = 0.65f;
            steps[i].octaveOffset = 0;
            steps[i].modValue = fi / static_cast<float>(kMaxSteps - 1);
            steps[i].paramValues = {
                0.5f + 0.4f * std::sin(fi * 0.392699f),
                static_cast<float>(i % 12u) / 11.0f,
                (i % 4u == 0u) ? 0.85f : 0.25f
            };
        }
        clearParamLaneOutputs();
    }

    void prepare(double newSampleRate, int maxBlockSize = 512) noexcept {
        sampleRate = std::max(1.0, newSampleRate);
        const auto midiCapacity = static_cast<size_t>(std::max(1, maxBlockSize)) * 128u + 4096u;
        inputMidiScratch.ensureSize(midiCapacity);
        outputBuffer.ensureSize(midiCapacity);
        reset();
    }

    void reset() noexcept {
        heldNotesCount = 0;
        latchedNotesCount = 0;
        activeOutNotesCount = 0;
        currentStepIndex = 0;
        noteCursor = 0;
        upDownAscending = true;
        samplesUntilNextStep = 0.0;
        samplesUntilGateOff = -1.0;
        currentModOutput = 0.0f;
        for (int l = 0; l < kNumLanes; ++l) {
            laneCursors[static_cast<size_t>(l)] = 0;
            laneAscending[static_cast<size_t>(l)] = true;
            lanePlayheads[static_cast<size_t>(l)].store(0, std::memory_order_relaxed);
        }
        clearParamLaneOutputs();
    }

    ArpStep& getStep(int index) noexcept {
        return steps[static_cast<size_t>(std::clamp(index, 0, kMaxSteps - 1))];
    }

    const ArpStep& getStep(int index) const noexcept {
        return steps[static_cast<size_t>(std::clamp(index, 0, kMaxSteps - 1))];
    }

    // Returns current step's normalized modulation value (0..1) for the Mod Matrix
    float getModMatrixOutput() const noexcept { return currentModOutput; }
    int getCurrentStepIndex() const noexcept { return currentStepIndex; }

    int getLanePlayhead(int laneIndex) const noexcept {
        return lanePlayheads[static_cast<size_t>(std::clamp(laneIndex, 0, kNumLanes - 1))].load(std::memory_order_relaxed);
    }

    // Lock-free modulation offset for any ModDest index (0..22) driven by the 3 Patch Parameter lanes
    float getParamLaneOffsetForDest(int destIndex) const noexcept {
        if (destIndex <= 0 || destIndex >= kNumModDests)
            return 0.0f;
        return paramDestOffsets[static_cast<size_t>(destIndex)].load(std::memory_order_relaxed);
    }

    // ---- Lane Utilities (Shift & Dice Randomize respecting Step Locks) ----
    void shiftLane(int laneIndex, int delta, int length) noexcept {
        const size_t len = static_cast<size_t>(std::clamp(length, 1, kMaxSteps));
        const int lenInt = static_cast<int>(len);
        const size_t shift = static_cast<size_t>(((delta % lenInt) + lenInt) % lenInt);
        if (shift == 0) return;

        auto rotateBool = [&](auto getter, auto setter) {
            std::array<bool, kMaxSteps> tmp {};
            for (size_t i = 0; i < len; ++i) tmp[i] = getter(steps[i]);
            for (size_t i = 0; i < len; ++i) setter(steps[(i + shift) % len], tmp[i]);
        };

        switch (static_cast<ArpLaneId>(std::clamp(laneIndex, 0, kNumLanes - 1))) {
            case ArpLaneId::Gate:
                rotateBool([](const ArpStep& s) { return s.active; }, [](ArpStep& s, bool v) { s.active = v; });
                break;
            case ArpLaneId::Hold:
                rotateBool([](const ArpStep& s) { return s.tie; }, [](ArpStep& s, bool v) { s.tie = v; });
                break;
            case ArpLaneId::Octave: {
                std::array<int8_t, kMaxSteps> tmp {};
                for (size_t i = 0; i < len; ++i) tmp[i] = steps[i].octaveOffset;
                for (size_t i = 0; i < len; ++i) steps[(i + shift) % len].octaveOffset = tmp[i];
                break;
            }
            case ArpLaneId::Velocity: {
                std::array<uint8_t, kMaxSteps> tmp {};
                for (size_t i = 0; i < len; ++i) tmp[i] = steps[i].velocity;
                for (size_t i = 0; i < len; ++i) steps[(i + shift) % len].velocity = tmp[i];
                break;
            }
            case ArpLaneId::Param1:
            case ArpLaneId::Param2:
            case ArpLaneId::Param3: {
                const auto pIdx = static_cast<size_t>(laneIndex - static_cast<int>(ArpLaneId::Param1));
                std::array<float, kMaxSteps> tmp {};
                for (size_t i = 0; i < len; ++i) tmp[i] = steps[i].paramValues[pIdx];
                for (size_t i = 0; i < len; ++i) {
                    const float v = tmp[i];
                    steps[(i + shift) % len].paramValues[pIdx] = v;
                    if (pIdx == 0) steps[(i + shift) % len].modValue = v;
                }
                break;
            }
            case ArpLaneId::Count:
            default:
                break;
        }
    }

    void randomizeLane(int laneIndex, int length) noexcept {
        const size_t len = static_cast<size_t>(std::clamp(length, 1, kMaxSteps));
        const int l = std::clamp(laneIndex, 0, kNumLanes - 1);
        const auto ul = static_cast<size_t>(l);
        for (size_t i = 0; i < len; ++i) {
            auto& st = steps[i];
            if (st.stepLocked[ul])
                continue;
            const uint32_t r = nextEditorRand();
            switch (static_cast<ArpLaneId>(l)) {
                case ArpLaneId::Gate:
                    st.active = (r % 100u) < 72u;
                    break;
                case ArpLaneId::Hold:
                    st.tie = (r % 100u) < 22u;
                    break;
                case ArpLaneId::Octave: {
                    static constexpr int8_t kOctChoices[5] = { -1, 0, 0, 0, 1 };
                    st.octaveOffset = (r % 10u == 0u) ? static_cast<int8_t>((r & 1u) ? 2 : -2)
                                                      : kOctChoices[r % 5u];
                    break;
                }
                case ArpLaneId::Velocity:
                    st.velocity = static_cast<uint8_t>(42u + (r % 86u));
                    break;
                case ArpLaneId::Param1:
                case ArpLaneId::Param2:
                case ArpLaneId::Param3: {
                    const auto pIdx = static_cast<size_t>(l - static_cast<int>(ArpLaneId::Param1));
                    const float val = static_cast<float>(r & 0xFFFFu) / 65535.0f;
                    st.paramValues[pIdx] = val;
                    if (pIdx == 0) st.modValue = val;
                    break;
                }
                case ArpLaneId::Count:
                default:
                    break;
            }
        }
    }

    // ---- 24 Built-In Factory Arpeggio Patterns ----
    static const char* getFactoryPatternName(int index) noexcept {
        static constexpr const char* kNames[kNumFactoryPatterns] = {
            "01: Virus TI2 Classic 16",
            "02: Polymetric 5 vs 7 Techno",
            "03: Berlin School 8-Step",
            "04: Acid 303 Slide & Accent",
            "05: Trance Gate Euphoria",
            "06: Euclidean 5/16 Pulse",
            "07: Euclidean 7/16 Polyrhythm",
            "08: Broken Octave Plucks",
            "09: Pendulum Filter Sweep",
            "10: HyperSaw Stadium Arp",
            "11: Cyberpunk Bassline",
            "12: Ambient Shimmer Drift",
            "13: Syncopated Funk Chords",
            "14: Minimal Dub Chord Pulse",
            "15: Triplet Gallop",
            "16: Converge Spiral",
            "17: Diverge Bloom",
            "18: 3/4 Waltz Polymeter",
            "19: Wavetable Morph Stepper",
            "20: Sub-Octave Bounce",
            "21: Glitch Scatter Random",
            "22: Cinematic Ostinato",
            "23: Electro House Stabs",
            "24: Init Straight 16ths"
        };
        return kNames[std::clamp(index, 0, kNumFactoryPatterns - 1)];
    }

    void loadFactoryPattern(int patternIndex, ArpConfig& cfg) noexcept {
        const int p = std::clamp(patternIndex, 0, kNumFactoryPatterns - 1);
        cfg.activePatternIndex = p;

        // Reset defaults
        for (size_t i = 0; i < static_cast<size_t>(kMaxSteps); ++i) {
            steps[i].active = true;
            steps[i].tie = false;
            steps[i].velocity = (i % 4u == 0u) ? 115 : 88;
            steps[i].gateLength01 = 0.65f;
            steps[i].octaveOffset = 0;
            steps[i].paramValues = { 0.5f, 0.5f, 0.5f };
            steps[i].modValue = 0.5f;
        }
        for (auto& l : cfg.lanes) {
            l.length = 16;
            l.direction = ArpLaneDirection::Forward;
            l.enabled = true;
        }
        cfg.numSteps = 16;
        cfg.swing01 = 0.0f;
        cfg.globalGate01 = 0.65f;

        auto setGateMask = [&](uint32_t mask, int len) {
            const auto uLen = static_cast<size_t>(std::max(1, len));
            cfg.lanes[0].length = len;
            cfg.numSteps = len;
            for (size_t i = 0; i < static_cast<size_t>(kMaxSteps); ++i)
                steps[i].active = ((mask >> (i % uLen)) & 1u) != 0u;
        };
        auto setHoldMask = [&](uint32_t mask, int len) {
            const auto uLen = static_cast<size_t>(std::max(1, len));
            cfg.lanes[1].length = len;
            for (size_t i = 0; i < static_cast<size_t>(kMaxSteps); ++i)
                steps[i].tie = ((mask >> (i % uLen)) & 1u) != 0u;
        };

        switch (p) {
            case 0: // Virus TI2 Classic 16
                cfg.mode = ArpMode::UpDown; cfg.rate = ArpRateDivision::Div1_16; cfg.octaveRange = 2;
                setGateMask(0b1110111011111011u, 16);
                setHoldMask(0b0000100000000010u, 16);
                cfg.lanes[2].length = 12;
                for (size_t i = 0; i < 12; ++i) steps[i].octaveOffset = (i == 3u || i == 9u) ? 1 : (i == 7u ? -1 : 0);
                for (size_t i = 0; i < 16; ++i) steps[i].paramValues[0] = 0.25f + 0.65f * (static_cast<float>(i % 8u) / 7.0f);
                break;

            case 1: // Polymetric 5 vs 7 Techno
                cfg.mode = ArpMode::Up; cfg.rate = ArpRateDivision::Div1_16; cfg.octaveRange = 2;
                setGateMask(0b10110u, 5);
                cfg.lanes[1].length = 7;
                setHoldMask(0b0100001u, 7);
                cfg.lanes[2].length = 7;
                for (size_t i = 0; i < 7; ++i) steps[i].octaveOffset = (i == 2u || i == 6u) ? 1 : 0;
                cfg.lanes[3].length = 9;
                for (size_t i = 0; i < 9; ++i) steps[i].velocity = static_cast<uint8_t>(65u + ((i * 23u) % 60u));
                cfg.lanes[4].length = 11; cfg.lanes[5].length = 13; cfg.lanes[6].length = 7;
                for (size_t i = 0; i < 16; ++i) {
                    steps[i].paramValues[0] = 0.2f + 0.75f * (static_cast<float>(i % 11u) / 10.0f);
                    steps[i].paramValues[1] = 0.1f + 0.8f * (static_cast<float>(i % 13u) / 12.0f);
                    steps[i].paramValues[2] = (i % 7u == 0u) ? 0.9f : 0.2f;
                }
                break;

            case 2: // Berlin School 8-Step
                cfg.mode = ArpMode::Up; cfg.rate = ArpRateDivision::Div1_16; cfg.octaveRange = 2; cfg.swing01 = 0.14f;
                setGateMask(0b11111111u, 8);
                cfg.lanes[2].length = 8;
                steps[0].octaveOffset = -1; steps[4].octaveOffset = 1; steps[7].octaveOffset = 1;
                cfg.lanes[4].length = 16; cfg.lanes[4].direction = ArpLaneDirection::Pendulum;
                for (size_t i = 0; i < 16; ++i) steps[i].paramValues[0] = static_cast<float>(i) / 15.0f;
                break;

            case 3: // Acid 303 Slide & Accent
                cfg.mode = ArpMode::AsPlayed; cfg.rate = ArpRateDivision::Div1_16; cfg.octaveRange = 1; cfg.swing01 = 0.18f;
                setGateMask(0b1101110110111011u, 16);
                setHoldMask(0b0010010000100100u, 16);
                for (size_t i = 0; i < 16; ++i) {
                    steps[i].octaveOffset = (i == 2u || i == 10u) ? 1 : (i == 6u ? -1 : 0);
                    steps[i].velocity = (i == 0u || i == 5u || i == 10u || i == 14u) ? 126 : 74;
                    steps[i].paramValues[0] = (steps[i].velocity > 110) ? 0.92f : 0.28f;
                    steps[i].paramValues[2] = (steps[i].velocity > 110) ? 0.85f : 0.35f;
                }
                break;

            case 4: // Trance Gate Euphoria
                cfg.mode = ArpMode::Chord; cfg.rate = ArpRateDivision::Div1_16; cfg.globalGate01 = 0.55f;
                setGateMask(0b1011011011011010u, 16);
                setHoldMask(0b0001000000010000u, 16);
                for (size_t i = 0; i < 16; ++i) steps[i].paramValues[0] = 0.35f + 0.55f * std::sin(static_cast<float>(i) * 0.3927f);
                break;

            case 5: // Euclidean 5/16 Pulse
                cfg.mode = ArpMode::Up; cfg.rate = ArpRateDivision::Div1_16; cfg.octaveRange = 2;
                setGateMask(0b0010010010010001u, 16);
                cfg.lanes[2].length = 5;
                for (size_t i = 0; i < 5; ++i) steps[i].octaveOffset = (i == 4u) ? 1 : 0;
                break;

            case 6: // Euclidean 7/16 Polyrhythm
                cfg.mode = ArpMode::Converge; cfg.rate = ArpRateDivision::Div1_16; cfg.octaveRange = 2;
                setGateMask(0b0101001010010101u, 16);
                cfg.lanes[2].length = 7; cfg.lanes[4].length = 12;
                for (size_t i = 0; i < 7; ++i) steps[i].octaveOffset = (i % 3u == 0u) ? 1 : 0;
                for (size_t i = 0; i < 12; ++i) steps[i].paramValues[0] = static_cast<float>(i) / 11.0f;
                break;

            case 7: // Broken Octave Plucks
                cfg.mode = ArpMode::UpDown; cfg.rate = ArpRateDivision::Div1_16; cfg.globalGate01 = 0.42f;
                setGateMask(0b1111111111111111u, 16);
                cfg.lanes[2].length = 8;
                for (size_t i = 0; i < 8; ++i) steps[i].octaveOffset = (i % 2u == 0u) ? 0 : 1;
                break;

            case 8: // Pendulum Filter Sweep
                cfg.mode = ArpMode::UpDown; cfg.rate = ArpRateDivision::Div1_16; cfg.octaveRange = 3;
                cfg.lanes[0].direction = ArpLaneDirection::Pendulum;
                cfg.lanes[4].direction = ArpLaneDirection::Pendulum;
                for (size_t i = 0; i < 16; ++i) steps[i].paramValues[0] = static_cast<float>(i) / 15.0f;
                break;

            case 9: // HyperSaw Stadium Arp
                cfg.mode = ArpMode::Up; cfg.rate = ArpRateDivision::Div1_16; cfg.octaveRange = 3; cfg.globalGate01 = 0.72f;
                setGateMask(0b1110111011101111u, 16);
                for (size_t i = 0; i < 16; ++i) steps[i].velocity = (i % 4u == 0u) ? 124 : 96;
                break;

            case 10: // Cyberpunk Bassline
                cfg.mode = ArpMode::Down; cfg.rate = ArpRateDivision::Div1_16; cfg.octaveRange = 1; cfg.swing01 = 0.12f;
                setGateMask(0b1101111011011011u, 16);
                for (size_t i = 0; i < 16; ++i) {
                    steps[i].octaveOffset = (i % 4u == 3u) ? 1 : -1;
                    steps[i].paramValues[0] = (i % 4u == 0u) ? 0.85f : 0.30f;
                }
                break;

            case 11: // Ambient Shimmer Drift
                cfg.mode = ArpMode::Random; cfg.rate = ArpRateDivision::Div1_8; cfg.octaveRange = 3; cfg.globalGate01 = 0.92f;
                setGateMask(0b101101011010u, 12);
                setHoldMask(0b010010100101u, 12);
                cfg.lanes[4].length = 15; cfg.lanes[5].length = 11;
                for (size_t i = 0; i < 16; ++i) {
                    steps[i].velocity = static_cast<uint8_t>(60u + (i % 5u) * 10u);
                    steps[i].paramValues[0] = 0.3f + 0.5f * std::sin(static_cast<float>(i) * 0.42f);
                    steps[i].paramValues[1] = 0.2f + 0.7f * std::cos(static_cast<float>(i) * 0.57f);
                }
                break;

            case 12: // Syncopated Funk Chords
                cfg.mode = ArpMode::Chord; cfg.rate = ArpRateDivision::Div1_16; cfg.swing01 = 0.24f; cfg.globalGate01 = 0.45f;
                setGateMask(0b0100101000101001u, 16);
                break;

            case 13: // Minimal Dub Chord Pulse
                cfg.mode = ArpMode::Chord; cfg.rate = ArpRateDivision::Div1_8; cfg.swing01 = 0.20f; cfg.globalGate01 = 0.50f;
                setGateMask(0b001001001001u, 12);
                cfg.lanes[4].length = 9;
                for (size_t i = 0; i < 9; ++i) steps[i].paramValues[0] = 0.25f + 0.65f * (static_cast<float>(i) / 8.0f);
                break;

            case 14: // Triplet Gallop
                cfg.mode = ArpMode::Up; cfg.rate = ArpRateDivision::Div1_16T; cfg.octaveRange = 2;
                setGateMask(0b110110110110u, 12);
                break;

            case 15: // Converge Spiral
                cfg.mode = ArpMode::Converge; cfg.rate = ArpRateDivision::Div1_16; cfg.octaveRange = 2;
                cfg.lanes[2].length = 10;
                for (size_t i = 0; i < 10; ++i) steps[i].octaveOffset = (i == 9u) ? 1 : 0;
                break;

            case 16: // Diverge Bloom
                cfg.mode = ArpMode::Diverge; cfg.rate = ArpRateDivision::Div1_16; cfg.octaveRange = 2;
                cfg.lanes[2].length = 14;
                for (size_t i = 0; i < 14; ++i) steps[i].octaveOffset = (i % 7u == 6u) ? 1 : 0;
                break;

            case 17: // 3/4 Waltz Polymeter
                cfg.mode = ArpMode::UpDown; cfg.rate = ArpRateDivision::Div1_8; cfg.octaveRange = 2;
                setGateMask(0b111111111111u, 12);
                cfg.lanes[3].length = 6;
                steps[0].velocity = 122; steps[1].velocity = 78; steps[2].velocity = 84;
                steps[3].velocity = 110; steps[4].velocity = 72; steps[5].velocity = 80;
                break;

            case 18: // Wavetable Morph Stepper
                cfg.mode = ArpMode::Up; cfg.rate = ArpRateDivision::Div1_16; cfg.octaveRange = 1;
                cfg.lanes[5].length = 16;
                for (size_t i = 0; i < 16; ++i) steps[i].paramValues[1] = static_cast<float>(i) / 15.0f;
                break;

            case 19: // Sub-Octave Bounce
                cfg.mode = ArpMode::Up; cfg.rate = ArpRateDivision::Div1_16; cfg.octaveRange = 1;
                cfg.lanes[2].length = 4;
                steps[0].octaveOffset = -1; steps[1].octaveOffset = 0; steps[2].octaveOffset = 1; steps[3].octaveOffset = 0;
                break;

            case 20: // Glitch Scatter Random
                cfg.mode = ArpMode::Random; cfg.rate = ArpRateDivision::Div1_32; cfg.octaveRange = 3; cfg.globalGate01 = 0.35f;
                cfg.lanes[0].direction = ArpLaneDirection::Random;
                cfg.lanes[2].direction = ArpLaneDirection::Random;
                cfg.lanes[4].direction = ArpLaneDirection::Random;
                setGateMask(0b1011001011010011u, 16);
                break;

            case 21: // Cinematic Ostinato
                cfg.mode = ArpMode::AsPlayed; cfg.rate = ArpRateDivision::Div1_16; cfg.octaveRange = 2; cfg.globalGate01 = 0.78f;
                setGateMask(0b1111111111111111u, 16);
                for (size_t i = 0; i < 16; ++i) {
                    steps[i].velocity = (i % 3u == 0u) ? 120 : 82;
                    steps[i].paramValues[0] = 0.35f + 0.45f * (static_cast<float>(i) / 15.0f);
                }
                break;

            case 22: // Electro House Stabs
                cfg.mode = ArpMode::Chord; cfg.rate = ArpRateDivision::Div1_16; cfg.swing01 = 0.16f; cfg.globalGate01 = 0.48f;
                setGateMask(0b1001001010010100u, 16);
                break;

            case 23: // Init Straight 16ths
            default:
                cfg.mode = ArpMode::Up; cfg.rate = ArpRateDivision::Div1_16; cfg.octaveRange = 1;
                break;
        }

        for (size_t i = 0; i < static_cast<size_t>(kMaxSteps); ++i)
            steps[i].modValue = steps[i].paramValues[0];
    }

    // Processes incoming MIDI buffer in-place, replacing held notes with sample-accurate arpeggiated notes
    void processBlock(juce::MidiBuffer& midiMessages,
                      int numSamples,
                      const ArpConfig& cfg,
                      double hostBpm,
                      bool hostIsPlaying) noexcept
    {
        processBlock(midiMessages, numSamples, cfg, steps, hostBpm, hostIsPlaying);
    }

    void processBlock(juce::MidiBuffer& midiMessages,
                      int numSamples,
                      const ArpConfig& cfg,
                      const StepArray& stepSnapshot,
                      double hostBpm,
                      bool hostIsPlaying) noexcept
    {
        juce::ignoreUnused(hostIsPlaying);

        if (cfg.mode == ArpMode::Off) {
            if (activeOutNotesCount > 0)
                flushActiveNotes(midiMessages, 0);
            clearParamLaneOutputs();
            return;
        }

        const double bpm = (cfg.syncToHost && hostBpm > 20.0) ? hostBpm : cfg.internalBpm;
        const double beatsPerStep = divisionToBeats(cfg.rate);
        const double baseStepSamples = (60.0 / std::max(20.0, bpm)) * beatsPerStep * sampleRate;

        inputMidiScratch.swapWith(midiMessages);
        outputBuffer.clear();

        auto midiIt  = inputMidiScratch.cbegin();
        const auto midiEnd = inputMidiScratch.cend();

        auto resetIdleState = [&]() noexcept {
            currentStepIndex = 0;
            samplesUntilNextStep = 0.0;
            samplesUntilGateOff = -1.0;
            for (int l = 0; l < kNumLanes; ++l) {
                laneCursors[static_cast<size_t>(l)] = 0;
                laneAscending[static_cast<size_t>(l)] = true;
                lanePlayheads[static_cast<size_t>(l)].store(0, std::memory_order_relaxed);
            }
            clearParamLaneOutputs();
        };

        bool wasActive = (cfg.holdLatch ? latchedNotesCount : heldNotesCount) > 0 || activeOutNotesCount > 0;

        for (int s = 0; s < numSamples; ++s) {
            // 1. Ingest incoming MIDI at exact samplePosition
            while (midiIt != midiEnd && (*midiIt).samplePosition <= s) {
                const auto msg = (*midiIt).getMessage();
                if (msg.isNoteOn()) {
                    handleNoteOn(msg.getNoteNumber(), msg.getChannel(), cfg.holdLatch);
                } else if (msg.isNoteOff()) {
                    handleNoteOff(msg.getNoteNumber(), msg.getChannel(), cfg.holdLatch);
                } else if (msg.isAllNotesOff() || msg.isAllSoundOff()) {
                    clearChannelNotes(outputBuffer, s, msg.getChannel());
                    outputBuffer.addEvent(msg, s);
                } else {
                    outputBuffer.addEvent(msg, s);
                }
                ++midiIt;
            }

            const int activePoolCount = cfg.holdLatch ? latchedNotesCount : heldNotesCount;
            if (activePoolCount == 0) {
                if (wasActive || activeOutNotesCount > 0) {
                    if (activeOutNotesCount > 0)
                        flushActiveNotes(outputBuffer, s);
                    resetIdleState();
                    wasActive = false;
                }
                continue;
            }

            wasActive = true;

            // 2. Sample-accurate gate-off check
            if (samplesUntilGateOff >= 0.0 && samplesUntilGateOff < 1.0) {
                flushActiveNotes(outputBuffer, s);
                samplesUntilGateOff = -1.0;
            }

            // 3. Sample-accurate step trigger check
            if (samplesUntilNextStep <= 0.0) {
                // Resolve independent polymetric step index for each of the 7 lanes
                std::array<int, kNumLanes> laneStep {};
                for (int l = 0; l < kNumLanes; ++l) {
                    const auto& lCfg = cfg.lanes[static_cast<size_t>(l)];
                    const int len = std::clamp(lCfg.length, 1, kMaxSteps);
                    laneStep[static_cast<size_t>(l)] = advanceLaneIndex(l, len, lCfg.direction);
                    lanePlayheads[static_cast<size_t>(l)].store(laneStep[static_cast<size_t>(l)], std::memory_order_relaxed);
                }

                currentStepIndex = laneStep[0];

                const bool stepActive = cfg.lanes[0].enabled ? stepSnapshot[static_cast<size_t>(laneStep[0])].active : true;
                const bool stepTie    = cfg.lanes[1].enabled ? stepSnapshot[static_cast<size_t>(laneStep[1])].tie : false;
                const int stepOctOff = cfg.lanes[2].enabled
                    ? static_cast<int>(stepSnapshot[static_cast<size_t>(laneStep[2])].octaveOffset)
                    : 0;
                const uint8_t stepVel = cfg.lanes[3].enabled
                    ? stepSnapshot[static_cast<size_t>(laneStep[3])].velocity
                    : static_cast<uint8_t>(100);

                // Update 3 Patch Parameter lane modulation outputs
                updateParamLaneOutputs(cfg, laneStep, stepSnapshot);

                // Apply swing: odd steps shortened, even steps lengthened
                const bool isEvenStep = (currentStepIndex % 2) == 0;
                const double swingOffset = baseStepSamples * static_cast<double>(std::clamp(cfg.swing01, 0.0f, 0.75f)) * 0.5;
                const double thisStepSamples = std::max(64.0, baseStepSamples + (isEvenStep ? swingOffset : -swingOffset));

                if (!stepTie) {
                    flushActiveNotes(outputBuffer, s);
                    if (stepActive) {
                        triggerStepNotes(outputBuffer, s, cfg, stepVel, stepOctOff);
                    }
                }

                // Schedule gate-off unless tied (combines per-step gateLength01 with globalGate01)
                if (stepActive && !stepTie) {
                    const float stepGate = std::clamp(
                        stepSnapshot[static_cast<size_t>(currentStepIndex)].gateLength01, 0.10f, 1.0f);
                    const float gateFrac = std::clamp(cfg.globalGate01 * (stepGate / 0.65f), 0.10f, 0.99f);
                    samplesUntilGateOff = thisStepSamples * static_cast<double>(gateFrac);
                } else if (!stepActive) {
                    samplesUntilGateOff = -1.0;
                }

                samplesUntilNextStep += thisStepSamples;
            }

            // Advance timers by 1 sample
            samplesUntilNextStep -= 1.0;
            if (samplesUntilGateOff >= 0.0)
                samplesUntilGateOff -= 1.0;
        }

        // Drain any remaining MIDI events stamped past the end of the block
        const int lastSample = std::max(0, numSamples - 1);
        while (midiIt != midiEnd) {
            const auto msg = (*midiIt).getMessage();
            if (msg.isNoteOn()) {
                handleNoteOn(msg.getNoteNumber(), msg.getChannel(), cfg.holdLatch);
            } else if (msg.isNoteOff()) {
                handleNoteOff(msg.getNoteNumber(), msg.getChannel(), cfg.holdLatch);
            } else if (msg.isAllNotesOff() || msg.isAllSoundOff()) {
                clearChannelNotes(outputBuffer, lastSample, msg.getChannel());
                outputBuffer.addEvent(msg, lastSample);
            } else {
                outputBuffer.addEvent(msg, lastSample);
            }
            ++midiIt;
        }

        midiMessages.swapWith(outputBuffer);
    }

private:
    struct HeldNote {
        int noteNumber = 60;
        int channel = 1;
    };

    uint32_t nextRand() noexcept {
        return advanceRandomState(rngState);
    }

    uint32_t nextEditorRand() noexcept {
        return advanceRandomState(editorRngState);
    }

    static uint32_t advanceRandomState(uint32_t& state) noexcept {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        return state;
    }

    int advanceLaneIndex(int lane, int length, ArpLaneDirection dir) noexcept {
        const auto ul = static_cast<size_t>(lane);
        if (length <= 1) {
            laneCursors[ul] = 0;
            return 0;
        }
        int cur = std::clamp(laneCursors[ul], 0, length - 1);
        int out = cur;

        switch (dir) {
            case ArpLaneDirection::Forward:
                out = cur;
                laneCursors[ul] = (cur + 1) % length;
                break;

            case ArpLaneDirection::Reverse:
                out = (length - 1) - cur;
                laneCursors[ul] = (cur + 1) % length;
                break;

            case ArpLaneDirection::Pendulum:
                out = cur;
                if (laneAscending[ul]) {
                    if (cur + 1 >= length - 1) {
                        laneCursors[ul] = length - 1;
                        laneAscending[ul] = false;
                    } else {
                        laneCursors[ul] = cur + 1;
                    }
                } else {
                    if (cur - 1 <= 0) {
                        laneCursors[ul] = 0;
                        laneAscending[ul] = true;
                    } else {
                        laneCursors[ul] = cur - 1;
                    }
                }
                break;

            case ArpLaneDirection::Random:
                out = static_cast<int>(nextRand() % static_cast<uint32_t>(length));
                laneCursors[ul] = out;
                break;
        }
        return out;
    }

    void clearParamLaneOutputs() noexcept {
        for (auto& a : paramDestOffsets)
            a.store(0.0f, std::memory_order_relaxed);
    }

    void updateParamLaneOutputs(const ArpConfig& cfg,
                                const std::array<int, kNumLanes>& laneStep,
                                const StepArray& stepSnapshot) noexcept {
        std::array<float, kNumModDests> accum {};
        for (int p = 0; p < kNumParamLanes; ++p) {
            const int laneIdx = static_cast<int>(ArpLaneId::Param1) + p;
            if (!cfg.lanes[static_cast<size_t>(laneIdx)].enabled)
                continue;
            const auto& pCfg = cfg.paramLanes[static_cast<size_t>(p)];
            const auto stepIdx = static_cast<size_t>(laneStep[static_cast<size_t>(laneIdx)]);
            const float rawVal = std::clamp(
                stepSnapshot[stepIdx].paramValues[static_cast<size_t>(p)], 0.0f, 1.0f);
            if (p == 0)
                currentModOutput = rawVal;
            if (pCfg.destIndex > 0 && pCfg.destIndex < kNumModDests) {
                const float shaped = pCfg.bipolar ? ((rawVal * 2.0f) - 1.0f) : rawVal;
                accum[static_cast<size_t>(pCfg.destIndex)] += shaped * pCfg.depth;
            }
        }
        for (int d = 0; d < kNumModDests; ++d)
            paramDestOffsets[static_cast<size_t>(d)].store(accum[static_cast<size_t>(d)], std::memory_order_relaxed);
    }

    static int quantizeNoteToScale(int midiNote, ArpScaleType scale, int root) noexcept {
        if (scale == ArpScaleType::Chromatic)
            return std::clamp(midiNote, 0, 127);

        // 12-bit scale pitch-class masks (bit 0 = root)
        static constexpr uint16_t kScaleMasks[11] = {
            0x0FFFu, // Chromatic
            0x0AB5u, // Major:      0,2,4,5,7,9,11
            0x05ADu, // Minor:      0,2,3,5,7,8,10
            0x06ADu, // Dorian:     0,2,3,5,7,9,10
            0x05ABu, // Phrygian:   0,1,3,5,7,8,10
            0x0AD5u, // Lydian:     0,2,4,6,7,9,11
            0x06B5u, // Mixolydian: 0,2,4,5,7,9,10
            0x0295u, // Pent Maj:   0,2,4,7,9
            0x04A9u, // Pent Min:   0,3,5,7,10
            0x09ADu, // Harm Minor: 0,2,3,5,7,8,11
            0x04E9u  // Blues:      0,3,5,6,7,10
        };

        const uint16_t mask = kScaleMasks[std::clamp(static_cast<int>(scale), 0, 10)];
        const int r = ((root % 12) + 12) % 12;
        const int pc = ((midiNote - r) % 12 + 12) % 12;
        if ((mask & (1u << pc)) != 0u)
            return std::clamp(midiNote, 0, 127);

        for (int delta = 1; delta <= 6; ++delta) {
            if ((mask & (1u << ((pc + delta) % 12))) != 0u)
                return std::clamp(midiNote + delta, 0, 127);
            if ((mask & (1u << ((pc - delta + 12) % 12))) != 0u)
                return std::clamp(midiNote - delta, 0, 127);
        }
        return std::clamp(midiNote, 0, 127);
    }

    static double divisionToBeats(ArpRateDivision div) noexcept {
        switch (div) {
            case ArpRateDivision::Div1_4:   return 1.0;
            case ArpRateDivision::Div1_8:   return 0.5;
            case ArpRateDivision::Div1_8T:  return 1.0 / 3.0;
            case ArpRateDivision::Div1_16:  return 0.25;
            case ArpRateDivision::Div1_16T: return 1.0 / 6.0;
            case ArpRateDivision::Div1_32:  return 0.125;
            case ArpRateDivision::Div1_2:   return 2.0;
            case ArpRateDivision::Div1_4T:  return 2.0 / 3.0;
            default:                        return 0.25;
        }
    }

    void handleNoteOn(int note, int channel, bool latch) noexcept {
        if (latch && heldNotesCount == 0) {
            latchedNotesCount = 0;
        }
        addUniqueNote(heldNotes, heldNotesCount, note, channel);
        if (latch) {
            addUniqueNote(latchedNotes, latchedNotesCount, note, channel);
        }
    }

    void handleNoteOff(int note, int channel, bool latch) noexcept {
        removeNote(heldNotes, heldNotesCount, note, channel);
        if (!latch) {
            latchedNotesCount = 0;
        }
    }

    static void addUniqueNote(std::array<HeldNote, kMaxHeldNotes>& arr, int& count, int note, int ch) noexcept {
        for (int i = 0; i < count; ++i) {
            const auto& held = arr[static_cast<size_t>(i)];
            if (held.noteNumber == note && held.channel == ch) return;
        }
        if (count < kMaxHeldNotes) {
            arr[static_cast<size_t>(count++)] = { note, ch };
        }
    }

    static void removeNote(std::array<HeldNote, kMaxHeldNotes>& arr, int& count,
                           int note, int channel) noexcept {
        for (int i = 0; i < count; ++i) {
            const auto& held = arr[static_cast<size_t>(i)];
            if (held.noteNumber == note && held.channel == channel) {
                for (int j = i; j < count - 1; ++j)
                    arr[static_cast<size_t>(j)] = arr[static_cast<size_t>(j + 1)];
                --count;
                return;
            }
        }
    }

    static void removeChannelNotes(std::array<HeldNote, kMaxHeldNotes>& arr,
                                   int& count, int channel) noexcept {
        int kept = 0;
        for (int i = 0; i < count; ++i) {
            const auto note = arr[static_cast<size_t>(i)];
            if (note.channel != channel)
                arr[static_cast<size_t>(kept++)] = note;
        }
        count = kept;
    }

    void flushActiveNotesForChannel(juce::MidiBuffer& out, int samplePos, int channel) noexcept {
        int kept = 0;
        for (int i = 0; i < activeOutNotesCount; ++i) {
            const auto note = activeOutNotes[static_cast<size_t>(i)];
            if (note.channel == channel) {
                out.addEvent(juce::MidiMessage::noteOff(note.channel, note.noteNumber), samplePos);
            } else {
                activeOutNotes[static_cast<size_t>(kept++)] = note;
            }
        }
        activeOutNotesCount = kept;
    }

    void clearChannelNotes(juce::MidiBuffer& out, int samplePos, int channel) noexcept {
        removeChannelNotes(heldNotes, heldNotesCount, channel);
        removeChannelNotes(latchedNotes, latchedNotesCount, channel);
        flushActiveNotesForChannel(out, samplePos, channel);
    }

    void flushActiveNotes(juce::MidiBuffer& out, int samplePos) noexcept {
        for (int i = 0; i < activeOutNotesCount; ++i) {
            const auto& activeNote = activeOutNotes[static_cast<size_t>(i)];
            out.addEvent(juce::MidiMessage::noteOff(activeNote.channel, activeNote.noteNumber), samplePos);
        }
        activeOutNotesCount = 0;
    }

    void triggerStepNotes(juce::MidiBuffer& out, int samplePos, const ArpConfig& cfg,
                          uint8_t velocity, int stepOctaveOffset) noexcept
    {
        const auto& src = cfg.holdLatch ? latchedNotes : heldNotes;
        const int srcCount = cfg.holdLatch ? latchedNotesCount : heldNotesCount;
        if (srcCount <= 0) return;

        // Build sorted/ordered playback pool
        std::array<HeldNote, kMaxHeldNotes> pool = src;
        if (cfg.mode != ArpMode::AsPlayed) {
            std::sort(pool.begin(), pool.begin() + srcCount,
                      [](const HeldNote& a, const HeldNote& b) { return a.noteNumber < b.noteNumber; });
        }

        const int octaves = std::clamp(cfg.octaveRange, 1, 4);
        const int totalEntries = srcCount * octaves;

        if (cfg.mode == ArpMode::Chord) {
            for (int i = 0; i < srcCount; ++i) {
                const auto& held = pool[static_cast<size_t>(i)];
                const int rawNote = std::clamp(held.noteNumber + stepOctaveOffset * 12, 0, 127);
                const int finalNote = quantizeNoteToScale(rawNote, cfg.scaleType, cfg.scaleRoot);
                emitNote(out, samplePos, held.channel, finalNote, velocity);
            }
            return;
        }

        int idx = 0;
        switch (cfg.mode) {
            case ArpMode::Up:
                idx = noteCursor % totalEntries;
                noteCursor = (noteCursor + 1) % totalEntries;
                break;

            case ArpMode::Down:
                idx = (totalEntries - 1) - (noteCursor % totalEntries);
                noteCursor = (noteCursor + 1) % totalEntries;
                break;

            case ArpMode::UpDown:
                if (totalEntries == 1) {
                    idx = 0;
                } else {
                    idx = std::clamp(noteCursor, 0, totalEntries - 1);
                    if (upDownAscending) {
                        if (++noteCursor >= totalEntries - 1) upDownAscending = false;
                    } else {
                        if (--noteCursor <= 0) upDownAscending = true;
                    }
                }
                break;

            case ArpMode::DownUp:
                if (totalEntries == 1) {
                    idx = 0;
                } else {
                    if (noteCursor == 0 && upDownAscending)
                        noteCursor = totalEntries - 1;
                    idx = std::clamp(noteCursor, 0, totalEntries - 1);
                    if (!upDownAscending) {
                        if (++noteCursor >= totalEntries - 1) upDownAscending = true;
                    } else {
                        if (--noteCursor <= 0) upDownAscending = false;
                    }
                }
                break;

            case ArpMode::Converge: {
                const int pos = noteCursor % totalEntries;
                idx = (pos % 2 == 0) ? (pos / 2) : (totalEntries - 1 - (pos / 2));
                noteCursor = (noteCursor + 1) % totalEntries;
                break;
            }

            case ArpMode::Diverge: {
                const int pos = noteCursor % totalEntries;
                const int mid = totalEntries / 2;
                const int offset = (pos + 1) / 2;
                idx = std::clamp((pos % 2 == 0) ? (mid + offset) : (mid - offset), 0, totalEntries - 1);
                noteCursor = (noteCursor + 1) % totalEntries;
                break;
            }

            case ArpMode::Random:
                idx = static_cast<int>(nextRand() % static_cast<uint32_t>(totalEntries));
                break;

            case ArpMode::AsPlayed:
                idx = noteCursor % totalEntries;
                noteCursor = (noteCursor + 1) % totalEntries;
                break;

            case ArpMode::Off:
            case ArpMode::Chord:
            default:
                idx = 0;
                break;
        }

        const int oct = idx / srcCount;
        const int noteIdx = idx % srcCount;
        const auto& chosenNote = pool[static_cast<size_t>(noteIdx)];
        const int rawNote = std::clamp(chosenNote.noteNumber + (oct + stepOctaveOffset) * 12, 0, 127);
        const int finalNote = quantizeNoteToScale(rawNote, cfg.scaleType, cfg.scaleRoot);
        emitNote(out, samplePos, chosenNote.channel, finalNote, velocity);
    }

    void emitNote(juce::MidiBuffer& out, int samplePos, int channel, int noteNumber, uint8_t velocity) noexcept {
        out.addEvent(juce::MidiMessage::noteOn(channel, noteNumber, velocity), samplePos);
        if (activeOutNotesCount < kMaxHeldNotes) {
            activeOutNotes[static_cast<size_t>(activeOutNotesCount++)] = { noteNumber, channel };
        }
    }

    double sampleRate = 44100.0;
    std::array<ArpStep, kMaxSteps> steps {};
    std::array<HeldNote, kMaxHeldNotes> heldNotes {};
    std::array<HeldNote, kMaxHeldNotes> latchedNotes {};
    std::array<HeldNote, kMaxHeldNotes> activeOutNotes {};
    int heldNotesCount = 0;
    int latchedNotesCount = 0;
    int activeOutNotesCount = 0;

    int currentStepIndex = 0;
    int noteCursor = 0;
    bool upDownAscending = true;
    std::array<int, kNumLanes> laneCursors {};
    std::array<bool, kNumLanes> laneAscending { true, true, true, true, true, true, true };
    std::array<std::atomic<int>, kNumLanes> lanePlayheads {};
    std::array<std::atomic<float>, kNumModDests> paramDestOffsets {};

    double samplesUntilNextStep = 0.0;
    double samplesUntilGateOff = -1.0;
    float currentModOutput = 0.0f;
    uint32_t rngState = 0x12345678u;
    uint32_t editorRngState = 0x9E3779B9u;

    juce::MidiBuffer inputMidiScratch;
    juce::MidiBuffer outputBuffer;
};

} // namespace Redtails::Synth
