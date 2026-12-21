#pragma once
#include <JuceHeader.h>
#include <array>
#include <atomic>
#include <algorithm>
#include "SynthPart.h"
#include "VoicePoolManager.h"

namespace Redtails::Synth {

// Coordinates 16 independent SynthParts, a shared 128-voice pool,
// 16 stereo DAW multi-out buses, and global Reverb/Vocoder send buses.
class MultiTimbralEngine {
public:
    static constexpr int kNumParts = 16;
    static constexpr int kMaxPolyphony = 128;

    MultiTimbralEngine() {
        for (int i = 0; i < kNumParts; ++i)
            parts[static_cast<size_t>(i)].initialise(i);
    }

    // Standard Virus TI2 / Workstation DAW bus layout:
    // - 16 Stereo Outputs: Out 1/2 (default active) + Out 3/4 .. Out 31/32 (optional aux)
    // - 1 Stereo Sidechain Input (optional, for Vocoder & Atomizer)
    // Pass BusesProperties() from inside your juce::AudioProcessor subclass
    // (BusesProperties is a protected type on juce::AudioProcessor).
    template <typename BusesProps>
    static BusesProps populateMultiOutBuses(BusesProps props) {
        props = props
            .withOutput("Out 1/2 (Main)", juce::AudioChannelSet::stereo(), true)
            .withInput("Sidechain", juce::AudioChannelSet::stereo(), false);

        for (int bus = 1; bus < kNumParts; ++bus) {
            const int chStart = bus * 2 + 1;
            const int chEnd   = chStart + 1;
            const juce::String name = "Out " + juce::String(chStart) + "/" + juce::String(chEnd);
            props = props.withOutput(name, juce::AudioChannelSet::stereo(), false);
        }
        return props;
    }

    static bool isMultiOutLayoutSupported(const juce::AudioProcessor::BusesLayout& layouts) {
        // Main output must be stereo
        if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
            return false;

        // Aux output buses must be disabled or stereo
        for (int i = 1; i < layouts.outputBuses.size(); ++i) {
            const auto& set = layouts.outputBuses[i];
            if (!set.isDisabled() && set != juce::AudioChannelSet::stereo())
                return false;
        }

        // Sidechain input bus must be disabled or stereo
        if (!layouts.inputBuses.isEmpty()) {
            const auto& sc = layouts.inputBuses[0];
            if (!sc.isDisabled() && sc != juce::AudioChannelSet::stereo())
                return false;
        }
        return true;
    }

    void prepare(double sampleRate, int maxBlockSize) {
        for (auto& part : parts)
            part.prepare(sampleRate, maxBlockSize);

        globalReverbSendBuffer.setSize(2, std::max(64, maxBlockSize), false, true, true);
        voicePool.reset();
    }

    void reset() noexcept {
        for (auto& part : parts)
            part.reset();
        globalReverbSendBuffer.clear();
        voicePool.reset();
    }

    // Call on the message thread after bulk routing edits or preset deserialization
    // (e.g., MultiPerformanceSerializer / setStateInformation) to publish to the audio thread.
    void syncAllRoutingToAudio() noexcept {
        for (auto& part : parts)
            part.syncRoutingToAudio();
    }

    SynthPart& getPart(int index) noexcept {
        return parts[static_cast<size_t>(std::clamp(index, 0, kNumParts - 1))];
    }

    const SynthPart& getPart(int index) const noexcept {
        return parts[static_cast<size_t>(std::clamp(index, 0, kNumParts - 1))];
    }

    void setActiveEditPart(int index) noexcept {
        activeEditPartIndex.store(std::clamp(index, 0, kNumParts - 1), std::memory_order_release);
    }

    int getActiveEditPart() const noexcept {
        return activeEditPartIndex.load(std::memory_order_acquire);
    }

    bool isAnyPartSoloed() const noexcept {
        for (const auto& p : parts) {
            const auto& ar = p.getAudioRouting();
            if (ar.enabled.load(std::memory_order_acquire) &&
                ar.solo.load(std::memory_order_acquire) &&
                !ar.muted.load(std::memory_order_acquire))
                return true;
        }
        return false;
    }

    // Step 1 of processBlock: Split incoming MIDI into each part's filtered/arpeggiated MidiBuffer
    void routeMidiToParts(const juce::MidiBuffer& incomingMidi,
                          int numSamples,
                          double hostBpm,
                          bool hostIsPlaying) noexcept
    {
        for (auto& part : parts) {
            part.clearAudioBuffer(numSamples);
            part.preparePartMidi(incomingMidi, numSamples, hostBpm, hostIsPlaying);
        }
    }

    // Step 3 of processBlock (after voices render into each part's audioBuffer):
    // Run per-part FX and sum each part to its assigned DAW output bus (or Main Out 1/2 fallback)
    void processFXAndSumToBuses(juce::AudioProcessor& processor,
                                juce::AudioBuffer<float>& totalBuffer,
                                int numSamples) noexcept
    {
        std::array<int, kNumParts> counts {};
        for (int p = 0; p < kNumParts; ++p)
            counts[static_cast<size_t>(p)] = voicePool.countActiveForPart(p);
        processFXAndSumToBuses(processor, totalBuffer, numSamples, counts);
    }

    void processFXAndSumToBuses(juce::AudioProcessor& processor,
                                juce::AudioBuffer<float>& totalBuffer,
                                int numSamples,
                                const std::array<int, kNumParts>& activeVoiceCounts) noexcept
    {
        globalReverbSendBuffer.clear(0, numSamples);
        const bool anySolo = isAnyPartSoloed();
        const int numOutBuses = processor.getBusCount(false);
        auto mainBus = processor.getBusBuffer(totalBuffer, false, 0);

        for (int p = 0; p < kNumParts; ++p) {
            const auto pIdx = static_cast<size_t>(p);
            auto& part = parts[pIdx];
            const int activeVoices = activeVoiceCounts[pIdx];
            part.processPartFX(numSamples, activeVoices);

            // Resolve output bus (fallback to Main Out 1/2 if aux bus is disabled in DAW)
            int busIdx = std::clamp(part.getAudioRouting().outputBusIndex.load(std::memory_order_acquire),
                                     0, std::max(0, numOutBuses - 1));
            auto* busObj = processor.getBus(false, busIdx);
            if (busObj != nullptr && busObj->isEnabled()) {
                auto targetBus = processor.getBusBuffer(totalBuffer, false, busIdx);
                part.mixToOutputs(targetBus, globalReverbSendBuffer, numSamples, anySolo);
            } else {
                part.mixToOutputs(mainBus, globalReverbSendBuffer, numSamples, anySolo);
            }
        }
    }

    juce::AudioBuffer<float>& getGlobalReverbSendBuffer() noexcept { return globalReverbSendBuffer; }
    VoicePoolManager<kMaxPolyphony>& getVoicePool() noexcept { return voicePool; }

private:
    std::array<SynthPart, kNumParts> parts {};
    VoicePoolManager<kMaxPolyphony> voicePool {};
    juce::AudioBuffer<float> globalReverbSendBuffer;
    std::atomic<int> activeEditPartIndex { 0 };
};

} // namespace Redtails::Synth
