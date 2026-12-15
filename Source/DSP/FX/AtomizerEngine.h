#pragma once
#include <JuceHeader.h>
#include <vector>
#include <array>
#include <cmath>
#include <algorithm>

namespace Redtails::FX {

struct AtomizerParams {
    bool enabled = false;
    int rootMidiNote = 60;      // C3 = 1/1 beat slice, C#3 = 1/2, D3 = 1/4, D#3 = 1/8, E3 = 1/16, F3 = 1/32
    int reverseMidiNote = 66;   // F#3 = Reverse stutter
    int brakeMidiNote = 67;     // G3 = Tape-stop pitch ramp down
    float mix01 = 1.0f;         // Wet level when a slice key is held
};

// Virus TI2-Style Atomizer: Real-Time MIDI-Triggered Beat Slicer, Reverse & Tape Brake
class AtomizerEngine {
public:
    void prepare(double newSampleRate) {
        sampleRate = std::max(1.0, newSampleRate);
        brakeDecayCoef = std::pow(0.99988, 48000.0 / sampleRate);
        // 4 seconds circular capture buffer
        int req = static_cast<int>(sampleRate * 4.0) + 64;
        int sz = 1;
        while (sz < req) sz <<= 1;
        bufMask = sz - 1;
        ringBuf[0].assign(static_cast<size_t>(sz), 0.0f);
        ringBuf[1].assign(static_cast<size_t>(sz), 0.0f);
        reset();
    }

    void reset() noexcept {
        std::fill(ringBuf[0].begin(), ringBuf[0].end(), 0.0f);
        std::fill(ringBuf[1].begin(), ringBuf[1].end(), 0.0f);
        writePos = 0;
        activeNote = -1;
        sliceActive = false;
        readCursor = 0.0;
        playbackRate = 1.0;
        sliceLengthSamples = 1.0;
        sliceStartPos = 0;
    }

    // Processes stereo audio (sidechain or main bus) and slices it in real time via incoming MIDI
    void processBlock(juce::AudioBuffer<float>& audioBuffer,
                      const juce::MidiBuffer& midiMessages,
                      const AtomizerParams& p,
                      double hostBpm) noexcept
    {
        if (!p.enabled || ringBuf[0].empty())
            return;

        const double bpm = (hostBpm > 20.0) ? hostBpm : 120.0;
        const double samplesPerBeat = (60.0 / bpm) * sampleRate;

        const int numSamples = audioBuffer.getNumSamples();
        const bool isStereo = (audioBuffer.getNumChannels() >= 2);
        float* left = audioBuffer.getWritePointer(0);
        float* right = isStereo ? audioBuffer.getWritePointer(1) : nullptr;
        const float wet = std::clamp(p.mix01, 0.0f, 1.0f);
        const float dry = 1.0f - wet;

        auto midiIt = midiMessages.cbegin();
        const auto midiEnd = midiMessages.cend();

        for (int i = 0; i < numSamples; ++i) {
            while (midiIt != midiEnd && (*midiIt).samplePosition <= i) {
                const auto msg = (*midiIt).getMessage();
                if (msg.isNoteOn()) {
                    triggerSlice(msg.getNoteNumber(), p, samplesPerBeat);
                } else if (msg.isNoteOff() && msg.getNoteNumber() == activeNote) {
                    sliceActive = false;
                    activeNote = -1;
                }
                ++midiIt;
            }

            const float inL = left[i];
            const float inR = isStereo ? right[i] : inL;

            // Continuously record into ring buffer when not frozen in a slice
            if (!sliceActive) {
                ringBuf[0][writePos] = inL;
                ringBuf[1][writePos] = inR;
                writePos = (writePos + 1) & bufMask;
            } else {
                // Compute read position inside captured slice
                double offset = isReverse ? (sliceLengthSamples - 1.0 - readCursor) : readCursor;
                offset = std::clamp(offset, 0.0, sliceLengthSamples - 1.0);

                double absPos = static_cast<double>(sliceStartPos) + offset;
                if (absPos < 0.0) absPos += static_cast<double>(bufMask + 1);

                const int idx0 = static_cast<int>(absPos) & bufMask;
                const int idx1 = (idx0 + 1) & bufMask;
                const float frac = static_cast<float>(absPos - std::floor(absPos));

                float sL = ringBuf[0][idx0] + frac * (ringBuf[0][idx1] - ringBuf[0][idx0]);
                float sR = ringBuf[1][idx0] + frac * (ringBuf[1][idx1] - ringBuf[1][idx0]);

                // 64-sample cosine crossfade at slice boundaries to eliminate clicks
                const double fadeSamples = std::min(64.0, sliceLengthSamples * 0.15);
                float env = 1.0f;
                if (readCursor < fadeSamples)
                    env = static_cast<float>(readCursor / fadeSamples);
                else if (readCursor > sliceLengthSamples - fadeSamples)
                    env = static_cast<float>((sliceLengthSamples - readCursor) / fadeSamples);

                left[i] = inL * dry + (sL * env) * wet;
                if (isStereo)
                    right[i] = inR * dry + (sR * env) * wet;

                // Advance playback cursor
                readCursor += playbackRate;
                if (isTapeBrake) {
                    playbackRate = std::max(0.02, playbackRate * brakeDecayCoef);
                }
                if (readCursor >= sliceLengthSamples) {
                    readCursor -= sliceLengthSamples;
                }
            }
        }
    }

private:
    void triggerSlice(int note, const AtomizerParams& p, double samplesPerBeat) noexcept {
        double beats = 0.0;
        isReverse = false;
        isTapeBrake = false;
        playbackRate = 1.0;

        if (note == p.reverseMidiNote) {
            beats = 0.5;
            isReverse = true;
        } else if (note == p.brakeMidiNote) {
            beats = 1.0;
            isTapeBrake = true;
        } else {
            const int offset = note - p.rootMidiNote;
            if (offset < 0 || offset > 5) return;
            // C3=1 beat, C#3=1/2, D3=1/4, D#3=1/8, E3=1/16, F3=1/32
            beats = 1.0 / std::pow(2.0, static_cast<double>(offset));
        }

        const double maxLen = static_cast<double>(bufMask - 16);
        sliceLengthSamples = std::clamp(samplesPerBeat * beats, 128.0, maxLen);
        sliceStartPos = (writePos - static_cast<int>(sliceLengthSamples)) & bufMask;
        readCursor = 0.0;
        activeNote = note;
        sliceActive = true;
    }

    double sampleRate = 44100.0;
    int bufMask = 0;
    int writePos = 0;
    int activeNote = -1;
    bool sliceActive = false;
    bool isReverse = false;
    bool isTapeBrake = false;
    int sliceStartPos = 0;
    double sliceLengthSamples = 1.0;
    double readCursor = 0.0;
    double playbackRate = 1.0;
    double brakeDecayCoef = 0.99988;
    std::array<std::vector<float>, 2> ringBuf {};
};

} // namespace Redtails::FX
