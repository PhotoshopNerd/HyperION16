#pragma once
#include <JuceHeader.h>
#include <array>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace Redtails::Synth {

enum class ArpMode : int {
    Off = 0,
    Up,
    Down,
    UpDown,
    Random,
    Chord,
    AsPlayed
};

enum class ArpRateDivision : int {
    Div1_4 = 0,   // Quarter note (1.0 beat)
    Div1_8,       // Eighth note (0.5 beat)
    Div1_8T,      // Eighth triplet (1/3 beat)
    Div1_16,      // Sixteenth note (0.25 beat)
    Div1_16T,     // Sixteenth triplet (1/6 beat)
    Div1_32       // Thirty-second note (0.125 beat)
};

struct ArpStep {
    bool active = true;
    bool tie = false;            // Tie into next step (suppresses retrigger)
    uint8_t velocity = 100;      // 1..127
    float gateLength01 = 0.65f;  // 0.10..1.00
    float modValue = 0.5f;       // 0..1 normalized value exposed to Mod Matrix
};

struct ArpConfig {
    ArpMode mode = ArpMode::Off;
    ArpRateDivision rate = ArpRateDivision::Div1_16;
    int numSteps = 16;           // 1..32
    int octaveRange = 1;         // 1..4
    float swing01 = 0.0f;        // 0.0..0.75 (delays even steps)
    bool holdLatch = false;
    bool syncToHost = true;
    double internalBpm = 120.0;
};

class ArpeggiatorEngine {
public:
    static constexpr int kMaxSteps = 32;
    static constexpr int kMaxHeldNotes = 32;

    ArpeggiatorEngine() {
        for (int i = 0; i < kMaxSteps; ++i) {
            steps[i].active = true;
            steps[i].tie = false;
            steps[i].velocity = (i % 4 == 0) ? 115 : 90;
            steps[i].gateLength01 = 0.65f;
            steps[i].modValue = static_cast<float>(i) / static_cast<float>(kMaxSteps - 1);
        }
    }

    void prepare(double newSampleRate) noexcept {
        sampleRate = std::max(1.0, newSampleRate);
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
    }

    ArpStep& getStep(int index) noexcept {
        return steps[std::clamp(index, 0, kMaxSteps - 1)];
    }

    const ArpStep& getStep(int index) const noexcept {
        return steps[std::clamp(index, 0, kMaxSteps - 1)];
    }

    // Returns current step's normalized modulation value (0..1) for the Mod Matrix
    float getModMatrixOutput() const noexcept { return currentModOutput; }
    int getCurrentStepIndex() const noexcept { return currentStepIndex; }

    // Processes incoming MIDI buffer in-place, replacing held notes with sample-accurate arpeggiated notes
    void processBlock(juce::MidiBuffer& midiMessages,
                      int numSamples,
                      const ArpConfig& cfg,
                      double hostBpm,
                      bool hostIsPlaying) noexcept
    {
        if (cfg.mode == ArpMode::Off) {
            if (activeOutNotesCount > 0)
                flushActiveNotes(midiMessages, 0);
            return;
        }

        const double bpm = (cfg.syncToHost && hostBpm > 20.0) ? hostBpm : cfg.internalBpm;
        const double beatsPerStep = divisionToBeats(cfg.rate);
        const double baseStepSamples = (60.0 / std::max(20.0, bpm)) * beatsPerStep * sampleRate;

        outputBuffer.clear();

        // 1. Collect incoming note events and pass through non-note MIDI (CC, PitchBend, Aftertouch)
        for (const auto metadata : midiMessages) {
            const auto msg = metadata.getMessage();
            const int samplePos = metadata.samplePosition;

            if (msg.isNoteOn()) {
                handleNoteOn(msg.getNoteNumber(), msg.getChannel(), cfg.holdLatch);
            } else if (msg.isNoteOff()) {
                handleNoteOff(msg.getNoteNumber(), cfg.holdLatch);
            } else if (msg.isAllNotesOff() || msg.isAllSoundOff()) {
                heldNotesCount = 0;
                latchedNotesCount = 0;
                flushActiveNotes(outputBuffer, samplePos);
                outputBuffer.addEvent(msg, samplePos);
            } else {
                outputBuffer.addEvent(msg, samplePos);
            }
        }

        const int activePoolCount = cfg.holdLatch ? latchedNotesCount : heldNotesCount;
        if (activePoolCount == 0) {
            if (activeOutNotesCount > 0)
                flushActiveNotes(outputBuffer, 0);
            currentStepIndex = 0;
            samplesUntilNextStep = 0.0;
            samplesUntilGateOff = -1.0;
            midiMessages.swapWith(outputBuffer);
            return;
        }

        // 2. Advance sample-accurate step & gate timers across the block
        int pos = 0;
        while (pos < numSamples) {
            const int remaining = numSamples - pos;

            // Check if gate-off happens before next step
            if (samplesUntilGateOff >= 0.0 && samplesUntilGateOff < samplesUntilNextStep) {
                if (samplesUntilGateOff < static_cast<double>(remaining)) {
                    const int eventSample = pos + static_cast<int>(samplesUntilGateOff);
                    flushActiveNotes(outputBuffer, eventSample);
                    samplesUntilNextStep -= samplesUntilGateOff;
                    pos = eventSample;
                    samplesUntilGateOff = -1.0;
                    continue;
                }
            }

            // Check if next step triggers inside this block
            if (samplesUntilNextStep < static_cast<double>(remaining)) {
                const int eventSample = pos + static_cast<int>(std::max(0.0, samplesUntilNextStep));
                pos = eventSample;

                const int stepLen = std::clamp(cfg.numSteps, 1, kMaxSteps);
                const ArpStep& st = steps[currentStepIndex % stepLen];
                currentModOutput = st.modValue;

                // Apply swing: odd steps shortened, even steps lengthened
                const bool isEvenStep = (currentStepIndex % 2) == 0;
                const double swingOffset = baseStepSamples * static_cast<double>(std::clamp(cfg.swing01, 0.0f, 0.75f)) * 0.5;
                const double thisStepSamples = std::max(64.0, baseStepSamples + (isEvenStep ? swingOffset : -swingOffset));

                if (!st.tie) {
                    flushActiveNotes(outputBuffer, eventSample);
                    if (st.active) {
                        triggerStepNotes(outputBuffer, eventSample, cfg, st);
                    }
                }

                // Schedule gate-off unless tied
                if (st.active && !st.tie) {
                    samplesUntilGateOff = thisStepSamples * static_cast<double>(std::clamp(st.gateLength01, 0.1f, 0.99f));
                } else if (!st.active) {
                    samplesUntilGateOff = -1.0;
                }

                currentStepIndex = (currentStepIndex + 1) % stepLen;
                samplesUntilNextStep = thisStepSamples;
            } else {
                // Advance timers to end of block
                samplesUntilNextStep -= static_cast<double>(remaining);
                if (samplesUntilGateOff >= 0.0)
                    samplesUntilGateOff -= static_cast<double>(remaining);
                break;
            }
        }

        midiMessages.swapWith(outputBuffer);
    }

private:
    struct HeldNote {
        int noteNumber = 60;
        int channel = 1;
    };

    static double divisionToBeats(ArpRateDivision div) noexcept {
        switch (div) {
            case ArpRateDivision::Div1_4:   return 1.0;
            case ArpRateDivision::Div1_8:   return 0.5;
            case ArpRateDivision::Div1_8T:  return 1.0 / 3.0;
            case ArpRateDivision::Div1_16:  return 0.25;
            case ArpRateDivision::Div1_16T: return 1.0 / 6.0;
            case ArpRateDivision::Div1_32:  return 0.125;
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

    void handleNoteOff(int note, bool latch) noexcept {
        removeNote(heldNotes, heldNotesCount, note);
        if (!latch) {
            latchedNotesCount = 0;
        }
    }

    static void addUniqueNote(std::array<HeldNote, kMaxHeldNotes>& arr, int& count, int note, int ch) noexcept {
        for (int i = 0; i < count; ++i) {
            if (arr[i].noteNumber == note) return;
        }
        if (count < kMaxHeldNotes) {
            arr[count++] = { note, ch };
        }
    }

    static void removeNote(std::array<HeldNote, kMaxHeldNotes>& arr, int& count, int note) noexcept {
        for (int i = 0; i < count; ++i) {
            if (arr[i].noteNumber == note) {
                for (int j = i; j < count - 1; ++j)
                    arr[j] = arr[j + 1];
                --count;
                return;
            }
        }
    }

    void flushActiveNotes(juce::MidiBuffer& out, int samplePos) noexcept {
        for (int i = 0; i < activeOutNotesCount; ++i) {
            out.addEvent(juce::MidiMessage::noteOff(activeOutNotes[i].channel, activeOutNotes[i].noteNumber), samplePos);
        }
        activeOutNotesCount = 0;
    }

    void triggerStepNotes(juce::MidiBuffer& out, int samplePos, const ArpConfig& cfg, const ArpStep& st) noexcept {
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
                emitNote(out, samplePos, pool[i].channel, pool[i].noteNumber, st.velocity);
            }
            return;
        }

        int idx = 0;
        switch (cfg.mode) {
            case ArpMode::Up:
            case ArpMode::AsPlayed:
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

            case ArpMode::Random: {
                rngState ^= rngState << 13;
                rngState ^= rngState >> 17;
                rngState ^= rngState << 5;
                idx = static_cast<int>(rngState % static_cast<uint32_t>(totalEntries));
                break;
            }

            default:
                idx = 0;
                break;
        }

        const int oct = idx / srcCount;
        const int noteIdx = idx % srcCount;
        const int finalNote = std::clamp(pool[noteIdx].noteNumber + oct * 12, 0, 127);
        emitNote(out, samplePos, pool[noteIdx].channel, finalNote, st.velocity);
    }

    void emitNote(juce::MidiBuffer& out, int samplePos, int channel, int noteNumber, uint8_t velocity) noexcept {
        out.addEvent(juce::MidiMessage::noteOn(channel, noteNumber, velocity), samplePos);
        if (activeOutNotesCount < kMaxHeldNotes) {
            activeOutNotes[activeOutNotesCount++] = { noteNumber, channel };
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
    double samplesUntilNextStep = 0.0;
    double samplesUntilGateOff = -1.0;
    float currentModOutput = 0.0f;
    uint32_t rngState = 0x12345678u;

    juce::MidiBuffer outputBuffer;
};

} // namespace Redtails::Synth
