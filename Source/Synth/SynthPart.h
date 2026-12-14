#pragma once
#include <JuceHeader.h>
#include <cmath>
#include <algorithm>
#include <atomic>
#include "ArpeggiatorEngine.h"
#include "SoftKnobBank.h"
#include "../DSP/FX/PartEQCharacter.h"
#include "../DSP/FX/FreqShifterEngine.h"
#include "../DSP/FX/FilterDelayEngine.h"

namespace Redtails::Synth {

struct PartRoutingConfig {
    juce::String partName { "Init Part" };
    bool enabled = true;
    bool muted = false;
    bool solo = false;

    int midiChannel = 1;           // 1..16 (0 = Omni)
    int lowKey = 0;                // 0..127
    int highKey = 127;             // 0..127
    int lowVelocity = 0;           // 0..127
    int highVelocity = 127;        // 0..127
    int transposeSemitones = 0;    // -24..+24
    float detuneCents = 0.0f;      // -50..+50

    float volume = 0.85f;          // 0.0..1.5 linear gain
    float pan = 0.0f;              // -1.0 (L) .. +1.0 (R)
    float reverbSend = 0.2f;       // 0.0..1.0 global reverb send
    float vocoderSend = 0.0f;      // 0.0..1.0 global vocoder carrier send
    int outputBusIndex = 0;        // 0..15 -> Out 1/2 .. Out 31/32
    int voiceCap = 32;             // Max simultaneous voices for this part
};

// Self-contained single timbral slot (1 of 16) for HyperION16 Multi-Timbral Engine
class SynthPart {
public:
    SynthPart() = default;

    void initialise(int index) {
        partIndex = std::clamp(index, 0, 15);
        routing.partName = "Part " + juce::String(partIndex + 1);
        routing.midiChannel = partIndex + 1;
        routing.outputBusIndex = 0; // Default to Main Out 1/2
        routing.enabled = (partIndex == 0); // Only Part 1 active by default
        patchState = juce::ValueTree("HyperION16Patch");
        patchId    = "factory::0";
        patchName  = "TI Cyber HyperSaw";
        patchBank  = "Factory";
    }

    void prepare(double newSampleRate, int maxBlockSize) {
        sampleRate = std::max(1.0, newSampleRate);
        arpeggiator.prepare(sampleRate);
        eqCharacter.prepare(sampleRate);
        freqShifter.prepare(sampleRate);
        filterDelay.prepare(sampleRate);

        partBuffer.setSize(2, std::max(64, maxBlockSize), false, true, true);
        partMidi.ensureSize(2048);
        activeTransposedNote.fill(-1);
        tailSilentSamples = 0;
        isSleeping = true;
    }

    void reset() noexcept {
        arpeggiator.reset();
        eqCharacter.reset();
        freqShifter.reset();
        filterDelay.reset();
        partBuffer.clear();
        partMidi.clear();
        tailSilentSamples = 0;
        isSleeping = true;
    }

    int getPartIndex() const noexcept { return partIndex; }

    // Filters incoming MIDI by channel, key zone, velocity window, and transpose,
    // then runs the part's 32-step arpeggiator into `partMidi`.
    void preparePartMidi(const juce::MidiBuffer& incomingMidi,
                         int numSamples,
                         double hostBpm,
                         bool hostIsPlaying) noexcept
    {
        partMidi.clear();
        if (!routing.enabled)
            return;

        for (const auto meta : incomingMidi) {
            const auto msg = meta.getMessage();
            const int samplePos = meta.samplePosition;

            // Channel filter (0 = Omni)
            if (routing.midiChannel > 0 && msg.getChannel() != routing.midiChannel)
                continue;

            if (msg.isNoteOn()) {
                const int note = msg.getNoteNumber();
                const int vel  = static_cast<int>(msg.getVelocity());
                if (note < routing.lowKey || note > routing.highKey)
                    continue;
                if (vel < routing.lowVelocity || vel > routing.highVelocity)
                    continue;

                const int transposed = std::clamp(note + routing.transposeSemitones, 0, 127);
                if (note >= 0 && note < 128)
                    activeTransposedNote[static_cast<size_t>(note)] = static_cast<int8_t>(transposed);
                partMidi.addEvent(juce::MidiMessage::noteOn(msg.getChannel(), transposed, msg.getVelocity()), samplePos);
                isSleeping = false;
                tailSilentSamples = 0;
            } else if (msg.isNoteOff()) {
                const int note = msg.getNoteNumber();
                int transposed = std::clamp(note + routing.transposeSemitones, 0, 127);
                if (note >= 0 && note < 128 && activeTransposedNote[static_cast<size_t>(note)] >= 0) {
                    transposed = static_cast<int>(activeTransposedNote[static_cast<size_t>(note)]);
                    activeTransposedNote[static_cast<size_t>(note)] = -1;
                }
                partMidi.addEvent(juce::MidiMessage::noteOff(msg.getChannel(), transposed, msg.getVelocity()), samplePos);
            } else {
                if (msg.isAllNotesOff() || msg.isAllSoundOff())
                    activeTransposedNote.fill(-1);
                // Pass CC, PitchBend, Aftertouch, Sustain, AllNotesOff
                partMidi.addEvent(msg, samplePos);
            }
        }

        arpeggiator.processBlock(partMidi, numSamples, arpConfig, hostBpm, hostIsPlaying);
    }

    // Clears the part's stereo scratch buffer before voices render into it
    void clearAudioBuffer(int numSamples) noexcept {
        partBuffer.clear(0, numSamples);
    }

    // Processes per-part FX chain on `partBuffer` with automatic -96 dB idle sleep
    void processPartFX(int numSamples, int activeVoiceCountForPart) noexcept {
        if (!routing.enabled)
            return;

        if (activeVoiceCountForPart > 0) {
            isSleeping = false;
            tailSilentSamples = 0;
        }

        if (isSleeping)
            return;

        juce::AudioBuffer<float> blockView(partBuffer.getArrayOfWritePointers(), 2, numSamples);

        // Per-Part FX Chain: 3-Band EQ & Character -> FreqShifter/RingMod -> FilterDelay
        // (Insert existing PhaserEngine / ChorusEngine here per-part as desired)
        eqCharacter.processBlock(blockView, eqParams);
        freqShifter.processBlock(blockView, freqShiftParams);
        filterDelay.processBlock(blockView, delayParams);

        // Detect tail silence (< -96 dB = 1.58e-5) when no voices are active
        if (activeVoiceCountForPart == 0) {
            const float peak = blockView.getMagnitude(0, numSamples);
            if (peak < 1.58e-5f) {
                tailSilentSamples += numSamples;
                if (tailSilentSamples > static_cast<int>(sampleRate * 0.5)) {
                    isSleeping = true;
                }
            } else {
                tailSilentSamples = 0;
            }
        }
    }

    // Mixes this part's processed stereo buffer into its target DAW bus and global sends
    void mixToOutputs(juce::AudioBuffer<float>& targetBus,
                      juce::AudioBuffer<float>& globalReverbSend,
                      int numSamples,
                      bool anyPartSoloed) noexcept
    {
        if (!routing.enabled || isSleeping)
            return;
        if (routing.muted || (anyPartSoloed && !routing.solo))
            return;

        const float vol = std::clamp(routing.volume, 0.0f, 1.5f);
        if (vol <= 0.00001f)
            return;

        // Equal-power stereo pan
        const float panAngle = (std::clamp(routing.pan, -1.0f, 1.0f) + 1.0f) * 0.78539816f; // 0..pi/2
        const float gainL = vol * std::cos(panAngle) * 1.41421356f;
        const float gainR = vol * std::sin(panAngle) * 1.41421356f;

        const float* srcL = partBuffer.getReadPointer(0);
        const float* srcR = partBuffer.getReadPointer(1);

        if (targetBus.getNumChannels() >= 2) {
            targetBus.addFrom(0, 0, srcL, numSamples, gainL);
            targetBus.addFrom(1, 0, srcR, numSamples, gainR);
        } else if (targetBus.getNumChannels() == 1) {
            targetBus.addFrom(0, 0, srcL, numSamples, 0.5f * gainL);
            targetBus.addFrom(0, 0, srcR, numSamples, 0.5f * gainR);
        }

        // Accumulate global Reverb Send
        const float revSend = std::clamp(routing.reverbSend, 0.0f, 1.0f);
        if (revSend > 0.0001f && globalReverbSend.getNumChannels() >= 2) {
            globalReverbSend.addFrom(0, 0, srcL, numSamples, gainL * revSend);
            globalReverbSend.addFrom(1, 0, srcR, numSamples, gainR * revSend);
        }
    }

    juce::AudioBuffer<float>& getAudioBuffer() noexcept { return partBuffer; }
    juce::MidiBuffer& getMidiBuffer() noexcept { return partMidi; }
    bool getIsSleeping() const noexcept { return isSleeping; }

    // Public state structs for UI / Serializer access
    PartRoutingConfig routing {};
    ArpeggiatorEngine arpeggiator {};
    ArpConfig arpConfig {};
    SoftKnobBank softKnobs {};

    Redtails::FX::PartEQCharacter eqCharacter {};
    Redtails::FX::PartEQParams eqParams {};
    Redtails::FX::FreqShifterEngine freqShifter {};
    Redtails::FX::FreqShifterParams freqShiftParams {};
    Redtails::FX::FilterDelayEngine filterDelay {};
    Redtails::FX::FilterDelayParams delayParams {};

    // Per-part synth parameter snapshot & patch metadata (synced with APVTS when selected for editing)
    juce::ValueTree patchState;
    juce::String patchId   { "factory::0" };
    juce::String patchName { "TI Cyber HyperSaw" };
    juce::String patchBank { "Factory" };

private:
    int partIndex = 0;
    double sampleRate = 44100.0;
    juce::AudioBuffer<float> partBuffer;
    juce::MidiBuffer partMidi;
    std::array<int8_t, 128> activeTransposedNote = [] {
        std::array<int8_t, 128> arr {};
        arr.fill(-1);
        return arr;
    }();
    int tailSilentSamples = 0;
    bool isSleeping = true;
};

} // namespace Redtails::Synth
