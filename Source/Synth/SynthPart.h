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
    PartRoutingConfig() = default;

    PartRoutingConfig(const PartRoutingConfig& other) {
        copyFrom(other);
    }

    PartRoutingConfig& operator=(const PartRoutingConfig& other) {
        if (this != &other)
            copyFrom(other);
        return *this;
    }

    void copyFrom(const PartRoutingConfig& other) noexcept {
        partName = other.partName;
        enabled.store(other.enabled.load(std::memory_order_acquire), std::memory_order_release);
        muted.store(other.muted.load(std::memory_order_acquire), std::memory_order_release);
        solo.store(other.solo.load(std::memory_order_acquire), std::memory_order_release);

        midiChannel.store(other.midiChannel.load(std::memory_order_acquire), std::memory_order_release);
        lowKey.store(other.lowKey.load(std::memory_order_acquire), std::memory_order_release);
        highKey.store(other.highKey.load(std::memory_order_acquire), std::memory_order_release);
        lowVelocity.store(other.lowVelocity.load(std::memory_order_acquire), std::memory_order_release);
        highVelocity.store(other.highVelocity.load(std::memory_order_acquire), std::memory_order_release);
        transposeSemitones.store(other.transposeSemitones.load(std::memory_order_acquire), std::memory_order_release);
        detuneCents.store(other.detuneCents.load(std::memory_order_acquire), std::memory_order_release);

        volume.store(other.volume.load(std::memory_order_acquire), std::memory_order_release);
        pan.store(other.pan.load(std::memory_order_acquire), std::memory_order_release);
        reverbSend.store(other.reverbSend.load(std::memory_order_acquire), std::memory_order_release);
        vocoderSend.store(other.vocoderSend.load(std::memory_order_acquire), std::memory_order_release);
        outputBusIndex.store(other.outputBusIndex.load(std::memory_order_acquire), std::memory_order_release);
        voiceCap.store(other.voiceCap.load(std::memory_order_acquire), std::memory_order_release);
    }

    juce::String partName { "Init Part" };
    std::atomic<bool> enabled { true };
    std::atomic<bool> muted { false };
    std::atomic<bool> solo { false };

    std::atomic<int> midiChannel { 1 };           // 1..16 (0 = Omni)
    std::atomic<int> lowKey { 0 };                // 0..127
    std::atomic<int> highKey { 127 };             // 0..127
    std::atomic<int> lowVelocity { 0 };           // 0..127
    std::atomic<int> highVelocity { 127 };        // 0..127
    std::atomic<int> transposeSemitones { 0 };    // -24..+24
    std::atomic<float> detuneCents { 0.0f };      // -50..+50

    std::atomic<float> volume { 0.85f };          // 0.0..1.5 linear gain
    std::atomic<float> pan { 0.0f };              // -1.0 (L) .. +1.0 (R)
    std::atomic<float> reverbSend { 0.2f };       // 0.0..1.0 global reverb send
    std::atomic<float> vocoderSend { 0.0f };      // 0.0..1.0 global vocoder carrier send
    std::atomic<int> outputBusIndex { 0 };        // 0..15 -> Out 1/2 .. Out 31/32
    std::atomic<int> voiceCap { 32 };             // Max simultaneous voices for this part
};

// Self-contained single timbral slot (1 of 16) for HyperION16 Multi-Timbral Engine
class SynthPart {
public:
    SynthPart() = default;

    void initialise(int index) {
        partIndex = std::clamp(index, 0, 15);
        routing.partName = "Part " + juce::String(partIndex + 1);
        routing.midiChannel.store(partIndex + 1, std::memory_order_release);
        routing.outputBusIndex.store(0, std::memory_order_release); // Default to Main Out 1/2
        routing.enabled.store(partIndex == 0, std::memory_order_release); // Only Part 1 active by default
        routing.volume.store(0.85f, std::memory_order_release);
        routing.pan.store(0.0f, std::memory_order_release);
        routing.reverbSend.store(0.2f, std::memory_order_release);
        routing.transposeSemitones.store(0, std::memory_order_release);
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

        // Initialize smoothed gains from current atomic routing values
        const float initVol = std::clamp(routing.volume.load(std::memory_order_acquire), 0.0f, 1.5f);
        const float initPan = std::clamp(routing.pan.load(std::memory_order_acquire), -1.0f, 1.0f);
        const float initRev = std::clamp(routing.reverbSend.load(std::memory_order_acquire), 0.0f, 1.0f);
        const float panAngle = (initPan + 1.0f) * 0.78539816f;

        smoothedGainL.reset(sampleRate, 0.015);
        smoothedGainR.reset(sampleRate, 0.015);
        smoothedRevSend.reset(sampleRate, 0.015);

        smoothedGainL.setCurrentAndTargetValue(initVol * std::cos(panAngle) * 1.41421356f);
        smoothedGainR.setCurrentAndTargetValue(initVol * std::sin(panAngle) * 1.41421356f);
        smoothedRevSend.setCurrentAndTargetValue(initRev);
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

        const float initVol = std::clamp(routing.volume.load(std::memory_order_acquire), 0.0f, 1.5f);
        const float initPan = std::clamp(routing.pan.load(std::memory_order_acquire), -1.0f, 1.0f);
        const float initRev = std::clamp(routing.reverbSend.load(std::memory_order_acquire), 0.0f, 1.0f);
        const float panAngle = (initPan + 1.0f) * 0.78539816f;

        smoothedGainL.setCurrentAndTargetValue(initVol * std::cos(panAngle) * 1.41421356f);
        smoothedGainR.setCurrentAndTargetValue(initVol * std::sin(panAngle) * 1.41421356f);
        smoothedRevSend.setCurrentAndTargetValue(initRev);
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
        if (!routing.enabled.load(std::memory_order_acquire))
            return;

        const int midiCh = routing.midiChannel.load(std::memory_order_acquire);
        const int lowK = routing.lowKey.load(std::memory_order_acquire);
        const int highK = routing.highKey.load(std::memory_order_acquire);
        const int lowV = routing.lowVelocity.load(std::memory_order_acquire);
        const int highV = routing.highVelocity.load(std::memory_order_acquire);
        const int transpose = routing.transposeSemitones.load(std::memory_order_acquire);

        for (const auto meta : incomingMidi) {
            const auto msg = meta.getMessage();
            const int samplePos = meta.samplePosition;

            // Channel filter (0 = Omni)
            if (midiCh > 0 && msg.getChannel() != midiCh)
                continue;

            if (msg.isNoteOn()) {
                const int note = msg.getNoteNumber();
                const int vel  = static_cast<int>(msg.getVelocity());
                if (note < lowK || note > highK)
                    continue;
                if (vel < lowV || vel > highV)
                    continue;

                const int transposed = std::clamp(note + transpose, 0, 127);
                if (note >= 0 && note < 128)
                    activeTransposedNote[static_cast<size_t>(note)] = static_cast<int8_t>(transposed);
                partMidi.addEvent(juce::MidiMessage::noteOn(msg.getChannel(), transposed, msg.getVelocity()), samplePos);
                isSleeping = false;
                tailSilentSamples = 0;
            } else if (msg.isNoteOff()) {
                const int note = msg.getNoteNumber();
                int transposed = std::clamp(note + transpose, 0, 127);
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
        if (!routing.enabled.load(std::memory_order_acquire))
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
        const bool isEnabled = routing.enabled.load(std::memory_order_acquire);
        const bool isMuted = routing.muted.load(std::memory_order_acquire);
        const bool isSolo = routing.solo.load(std::memory_order_acquire);
        const float vol = std::clamp(routing.volume.load(std::memory_order_acquire), 0.0f, 1.5f);
        const float pan = std::clamp(routing.pan.load(std::memory_order_acquire), -1.0f, 1.0f);
        const float revSend = std::clamp(routing.reverbSend.load(std::memory_order_acquire), 0.0f, 1.0f);

        const bool audible = isEnabled && !isSleeping && !isMuted && (!anyPartSoloed || isSolo) && (vol > 0.00001f);
        const float panAngle = (pan + 1.0f) * 0.78539816f; // 0..pi/2
        const float targetGainL = audible ? (vol * std::cos(panAngle) * 1.41421356f) : 0.0f;
        const float targetGainR = audible ? (vol * std::sin(panAngle) * 1.41421356f) : 0.0f;
        const float targetRev   = audible ? revSend : 0.0f;

        smoothedGainL.setTargetValue(targetGainL);
        smoothedGainR.setTargetValue(targetGainR);
        smoothedRevSend.setTargetValue(targetRev);

        if (!audible && !smoothedGainL.isSmoothing() && !smoothedGainR.isSmoothing() && !smoothedRevSend.isSmoothing())
            return;

        const float* srcL = partBuffer.getReadPointer(0);
        const float* srcR = partBuffer.getReadPointer(1);

        if (targetBus.getNumChannels() >= 2) {
            float* dstL = targetBus.getWritePointer(0);
            float* dstR = targetBus.getWritePointer(1);
            for (int i = 0; i < numSamples; ++i) {
                dstL[i] += srcL[i] * smoothedGainL.getNextValue();
                dstR[i] += srcR[i] * smoothedGainR.getNextValue();
            }
            // Advance revSend smoothed value if needed
            if (globalReverbSend.getNumChannels() >= 2) {
                float* revL = globalReverbSend.getWritePointer(0);
                float* revR = globalReverbSend.getWritePointer(1);
                for (int i = 0; i < numSamples; ++i) {
                    const float gL = smoothedGainL.getCurrentValue();
                    const float gR = smoothedGainR.getCurrentValue();
                    const float rS = smoothedRevSend.getNextValue();
                    revL[i] += srcL[i] * gL * rS;
                    revR[i] += srcR[i] * gR * rS;
                }
            } else {
                smoothedRevSend.skip(numSamples);
            }
        } else if (targetBus.getNumChannels() == 1) {
            float* dstM = targetBus.getWritePointer(0);
            for (int i = 0; i < numSamples; ++i) {
                const float gL = smoothedGainL.getNextValue();
                const float gR = smoothedGainR.getNextValue();
                dstM[i] += 0.5f * (srcL[i] * gL + srcR[i] * gR);
            }
            smoothedRevSend.skip(numSamples);
        } else {
            smoothedGainL.skip(numSamples);
            smoothedGainR.skip(numSamples);
            smoothedRevSend.skip(numSamples);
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

    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedGainL;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedGainR;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedRevSend;
};

} // namespace Redtails::Synth
