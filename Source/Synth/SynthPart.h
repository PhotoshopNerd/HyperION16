#pragma once
#include <JuceHeader.h>
#include <cmath>
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <limits>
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
    float reverbSend = 0.0f;       // 0.0..1.0 global reverb send
    float vocoderSend = 0.0f;      // 0.0..1.0 global vocoder carrier send
    int outputBusIndex = 0;        // 0..15 -> Out 1/2 .. Out 31/32
    int voiceCap = 32;             // Max simultaneous voices for this part
};

struct AtomicRoutingSnapshot {
    std::atomic<bool> enabled { true };
    std::atomic<bool> muted { false };
    std::atomic<bool> solo { false };

    std::atomic<int> midiChannel { 1 };
    std::atomic<int> lowKey { 0 };
    std::atomic<int> highKey { 127 };
    std::atomic<int> lowVelocity { 0 };
    std::atomic<int> highVelocity { 127 };
    std::atomic<int> transposeSemitones { 0 };
    std::atomic<float> detuneCents { 0.0f };

    std::atomic<float> volume { 0.85f };
    std::atomic<float> pan { 0.0f };
    std::atomic<float> reverbSend { 0.0f };
    std::atomic<float> vocoderSend { 0.0f };
    std::atomic<int> outputBusIndex { 0 };
    std::atomic<int> voiceCap { 32 };

    void publishFrom(const PartRoutingConfig& cfg) noexcept {
        enabled.store(cfg.enabled, std::memory_order_release);
        muted.store(cfg.muted, std::memory_order_release);
        solo.store(cfg.solo, std::memory_order_release);

        midiChannel.store(cfg.midiChannel, std::memory_order_release);
        lowKey.store(cfg.lowKey, std::memory_order_release);
        highKey.store(cfg.highKey, std::memory_order_release);
        lowVelocity.store(cfg.lowVelocity, std::memory_order_release);
        highVelocity.store(cfg.highVelocity, std::memory_order_release);
        transposeSemitones.store(cfg.transposeSemitones, std::memory_order_release);
        detuneCents.store(cfg.detuneCents, std::memory_order_release);

        volume.store(cfg.volume, std::memory_order_release);
        pan.store(cfg.pan, std::memory_order_release);
        reverbSend.store(cfg.reverbSend, std::memory_order_release);
        vocoderSend.store(cfg.vocoderSend, std::memory_order_release);
        outputBusIndex.store(cfg.outputBusIndex, std::memory_order_release);
        voiceCap.store(cfg.voiceCap, std::memory_order_release);
    }
};

// Self-contained single timbral slot (1 of 16) for HyperION16 Multi-Timbral Engine
class SynthPart {
public:
    struct ArpeggiatorStateSnapshot {
        ArpConfig config {};
        ArpeggiatorEngine::StepArray steps {};
    };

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
        syncRoutingToAudio();
    }

    void syncRoutingToAudio() noexcept {
        audioRouting.publishFrom(routing);
    }

    const AtomicRoutingSnapshot& getAudioRouting() const noexcept {
        return audioRouting;
    }

    void prepare(double newSampleRate, int maxBlockSize) {
        sampleRate = std::max(1.0, newSampleRate);
        syncRoutingToAudio();
        arpeggiator.prepare(sampleRate, maxBlockSize);
        eqCharacter.prepare(sampleRate);
        freqShifter.prepare(sampleRate);
        filterDelay.prepare(sampleRate);

        partBuffer.setSize(2, std::max(64, maxBlockSize), false, true, true);
        partMidi.ensureSize(static_cast<size_t>(std::max(1, maxBlockSize)) * 128u + 4096u);
        passthroughNoteOffMidi.ensureSize(static_cast<size_t>(std::max(1, maxBlockSize)) * 128u + 4096u);
        mergedMidi.ensureSize((static_cast<size_t>(std::max(1, maxBlockSize)) * 128u + 4096u) * 2u);
        clearActiveTransposedNotes();
        clearPassthroughNoteOns();
        tailSilentSamples = 0;
        isSleeping = true;

        const float initVol = std::clamp(audioRouting.volume.load(std::memory_order_acquire), 0.0f, 1.5f);
        const float initPan = std::clamp(audioRouting.pan.load(std::memory_order_acquire), -1.0f, 1.0f);
        const float initRev = std::clamp(audioRouting.reverbSend.load(std::memory_order_acquire), 0.0f, 1.0f);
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
        passthroughNoteOffMidi.clear();
        clearActiveTransposedNotes();
        clearPassthroughNoteOns();
        tailSilentSamples = 0;
        isSleeping = true;

        const float initVol = std::clamp(audioRouting.volume.load(std::memory_order_acquire), 0.0f, 1.5f);
        const float initPan = std::clamp(audioRouting.pan.load(std::memory_order_acquire), -1.0f, 1.0f);
        const float initRev = std::clamp(audioRouting.reverbSend.load(std::memory_order_acquire), 0.0f, 1.0f);
        const float panAngle = (initPan + 1.0f) * 0.78539816f;

        smoothedGainL.setCurrentAndTargetValue(initVol * std::cos(panAngle) * 1.41421356f);
        smoothedGainR.setCurrentAndTargetValue(initVol * std::sin(panAngle) * 1.41421356f);
        smoothedRevSend.setCurrentAndTargetValue(initRev);
    }

    int getPartIndex() const noexcept { return partIndex; }

    template <typename Callback>
    void updateArpeggiatorState(Callback&& callback) {
        const juce::SpinLock::ScopedLockType lock(arpStateLock);
        callback(arpConfig, arpeggiator);
    }

    template <typename Callback>
    bool tryUpdateArpeggiatorConfig(Callback&& callback) noexcept {
        const juce::SpinLock::ScopedTryLockType lock(arpStateLock);
        if (!lock.isLocked())
            return false;
        callback(arpConfig);
        return true;
    }

    ArpeggiatorStateSnapshot getArpeggiatorStateSnapshot() const {
        const juce::SpinLock::ScopedLockType lock(arpStateLock);
        ArpeggiatorStateSnapshot snapshot;
        snapshot.config = arpConfig;
        for (int i = 0; i < ArpeggiatorEngine::kMaxSteps; ++i)
            snapshot.steps[static_cast<size_t>(i)] = arpeggiator.getStep(i);
        return snapshot;
    }

    int getArpeggiatorLanePlayhead(int lane) const noexcept {
        return arpeggiator.getLanePlayhead(lane);
    }

    const ArpeggiatorEngine& getArpeggiatorEngine() const noexcept {
        return arpeggiator;
    }

    // Filters incoming MIDI by channel, key zone, velocity window, and transpose,
    // then runs the part's 32-step arpeggiator into `partMidi`.
    void preparePartMidi(const juce::MidiBuffer& incomingMidi,
                         int numSamples,
                         double hostBpm,
                         bool hostIsPlaying) noexcept
    {
        partMidi.clear();
        passthroughNoteOffMidi.clear();
        if (!audioRouting.enabled.load(std::memory_order_acquire)) {
            clearActiveTransposedNotes();
            clearPassthroughNoteOns();
            return;
        }

        const int midiCh = audioRouting.midiChannel.load(std::memory_order_acquire);
        const int lowK = audioRouting.lowKey.load(std::memory_order_acquire);
        const int highK = audioRouting.highKey.load(std::memory_order_acquire);
        const int lowV = audioRouting.lowVelocity.load(std::memory_order_acquire);
        const int highV = audioRouting.highVelocity.load(std::memory_order_acquire);
        const int transpose = audioRouting.transposeSemitones.load(std::memory_order_acquire);

        {
            const juce::SpinLock::ScopedTryLockType lock(arpStateLock);
            if (lock.isLocked()) {
                audioArpConfig = arpConfig;
                for (int i = 0; i < ArpeggiatorEngine::kMaxSteps; ++i)
                    audioArpSteps[static_cast<size_t>(i)] = arpeggiator.getStep(i);
            }
        }
        const bool arpEnabled = audioArpConfig.mode != ArpMode::Off;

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
                const auto channel = static_cast<size_t>(std::clamp(msg.getChannel() - 1, 0, 15));
                if (note >= 0 && note < 128)
                    activeTransposedNote[channel][static_cast<size_t>(note)] = static_cast<int8_t>(transposed);
                if (!arpEnabled) {
                    auto& count = passthroughNoteOns[channel][static_cast<size_t>(note)];
                    if (count < std::numeric_limits<uint16_t>::max())
                        ++count;
                }
                partMidi.addEvent(juce::MidiMessage::noteOn(msg.getChannel(), transposed, msg.getVelocity()), samplePos);
                isSleeping = false;
                tailSilentSamples = 0;
            } else if (msg.isNoteOff()) {
                const int note = msg.getNoteNumber();
                int transposed = std::clamp(note + transpose, 0, 127);
                const auto channel = static_cast<size_t>(std::clamp(msg.getChannel() - 1, 0, 15));
                if (note >= 0 && note < 128
                    && activeTransposedNote[channel][static_cast<size_t>(note)] >= 0) {
                    transposed = static_cast<int>(activeTransposedNote[channel][static_cast<size_t>(note)]);
                    activeTransposedNote[channel][static_cast<size_t>(note)] = -1;
                }
                const auto noteIndex = static_cast<size_t>(std::clamp(note, 0, 127));
                auto& count = passthroughNoteOns[channel][noteIndex];
                if (count > 0) {
                    --count;
                    if (arpEnabled) {
                        passthroughNoteOffMidi.addEvent(
                            juce::MidiMessage::noteOff(msg.getChannel(), transposed, msg.getVelocity()),
                            samplePos);
                        continue;
                    }
                }
                partMidi.addEvent(juce::MidiMessage::noteOff(msg.getChannel(), transposed, msg.getVelocity()), samplePos);
            } else {
                if (msg.isAllNotesOff() || msg.isAllSoundOff()) {
                    const auto channel = static_cast<size_t>(std::clamp(msg.getChannel() - 1, 0, 15));
                    activeTransposedNote[channel].fill(-1);
                    passthroughNoteOns[channel].fill(0);
                }
                // Pass CC, PitchBend, Aftertouch, Sustain, AllNotesOff
                partMidi.addEvent(msg, samplePos);
            }
        }

        arpeggiator.processBlock(partMidi,
                                 numSamples,
                                 audioArpConfig,
                                 audioArpSteps,
                                 hostBpm,
                                 hostIsPlaying);
        if (arpEnabled && !passthroughNoteOffMidi.isEmpty()) {
            mergedMidi.clear();
            auto arpEvent = partMidi.cbegin();
            const auto arpEnd = partMidi.cend();
            auto passthroughEvent = passthroughNoteOffMidi.cbegin();
            const auto passthroughEnd = passthroughNoteOffMidi.cend();

            while (arpEvent != arpEnd || passthroughEvent != passthroughEnd) {
                const bool takePassthrough =
                    passthroughEvent != passthroughEnd
                    && (arpEvent == arpEnd
                        || (*passthroughEvent).samplePosition <= (*arpEvent).samplePosition);
                if (takePassthrough) {
                    const auto event = *passthroughEvent++;
                    mergedMidi.addEvent(event.getMessage(), event.samplePosition);
                } else {
                    const auto event = *arpEvent++;
                    mergedMidi.addEvent(event.getMessage(), event.samplePosition);
                }
            }
            partMidi.swapWith(mergedMidi);
        }
    }

    // Clears the part's stereo scratch buffer before voices render into it
    void clearAudioBuffer(int numSamples) noexcept {
        partBuffer.clear(0, numSamples);
    }

    // Processes per-part FX chain on `partBuffer` with automatic -96 dB idle sleep
    void processPartFX(int numSamples, int activeVoiceCountForPart) noexcept {
        if (!audioRouting.enabled.load(std::memory_order_acquire))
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
        const bool isEnabled = audioRouting.enabled.load(std::memory_order_acquire);
        const bool isMuted = audioRouting.muted.load(std::memory_order_acquire);
        const bool isSolo = audioRouting.solo.load(std::memory_order_acquire);
        const float vol = std::clamp(audioRouting.volume.load(std::memory_order_acquire), 0.0f, 1.5f);
        const float pan = std::clamp(audioRouting.pan.load(std::memory_order_acquire), -1.0f, 1.0f);
        const float revSend = std::clamp(audioRouting.reverbSend.load(std::memory_order_acquire), 0.0f, 1.0f);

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
            if (globalReverbSend.getNumChannels() >= 2) {
                float* revL = globalReverbSend.getWritePointer(0);
                float* revR = globalReverbSend.getWritePointer(1);
                for (int i = 0; i < numSamples; ++i) {
                    const float gL = smoothedGainL.getNextValue();
                    const float gR = smoothedGainR.getNextValue();
                    const float rS = smoothedRevSend.getNextValue();
                    const float outL = srcL[i] * gL;
                    const float outR = srcR[i] * gR;
                    dstL[i] += outL;
                    dstR[i] += outR;
                    revL[i] += outL * rS;
                    revR[i] += outR * rS;
                }
            } else {
                for (int i = 0; i < numSamples; ++i) {
                    dstL[i] += srcL[i] * smoothedGainL.getNextValue();
                    dstR[i] += srcR[i] * smoothedGainR.getNextValue();
                }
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
    void clearPassthroughNoteOns() noexcept {
        for (auto& channel : passthroughNoteOns)
            channel.fill(0);
    }

    void clearActiveTransposedNotes() noexcept {
        for (auto& channel : activeTransposedNote)
            channel.fill(-1);
    }

    int partIndex = 0;
    double sampleRate = 44100.0;
    mutable juce::SpinLock arpStateLock;
    ArpeggiatorEngine arpeggiator {};
    ArpConfig arpConfig {};
    ArpConfig audioArpConfig {};
    ArpeggiatorEngine::StepArray audioArpSteps {};
    AtomicRoutingSnapshot audioRouting {};
    juce::AudioBuffer<float> partBuffer;
    juce::MidiBuffer partMidi;
    juce::MidiBuffer passthroughNoteOffMidi;
    juce::MidiBuffer mergedMidi;
    std::array<std::array<uint16_t, 128>, 16> passthroughNoteOns {};
    std::array<std::array<int8_t, 128>, 16> activeTransposedNote = [] {
        std::array<std::array<int8_t, 128>, 16> notes {};
        for (auto& channel : notes)
            channel.fill(-1);
        return notes;
    }();
    int tailSilentSamples = 0;
    bool isSleeping = true;

    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedGainL;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedGainR;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> smoothedRevSend;
};

} // namespace Redtails::Synth
