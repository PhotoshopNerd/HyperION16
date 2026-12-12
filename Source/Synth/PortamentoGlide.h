#pragma once
#include <cmath>
#include <algorithm>

namespace Redtails::Synth {

enum class PortamentoMode : int {
    Off = 0,
    ConstantTime,     // Always glides in glideTimeMs regardless of interval
    ConstantRate,     // Glides at fixed ms-per-octave rate
    FingeredLegato    // ConstantTime only when another note is already held
};

class PortamentoGlide {
public:
    void prepare(double newSampleRate) noexcept {
        sampleRate = std::max(1.0, newSampleRate);
    }

    void reset(float midiNote) noexcept {
        currentNote = midiNote;
        targetNote = midiNote;
        incrementPerSample = 0.0f;
        active = false;
    }

    void triggerNote(float newMidiNote,
                     PortamentoMode mode,
                     float glideTimeMs,
                     bool isLegatoHeld) noexcept
    {
        targetNote = newMidiNote;

        if (mode == PortamentoMode::Off || glideTimeMs <= 0.1f) {
            currentNote = targetNote;
            active = false;
            return;
        }

        if (mode == PortamentoMode::FingeredLegato && !isLegatoHeld) {
            currentNote = targetNote;
            active = false;
            return;
        }

        const float delta = targetNote - currentNote;
        if (std::abs(delta) < 0.0001f) {
            currentNote = targetNote;
            active = false;
            return;
        }

        float durationSec = glideTimeMs * 0.001f;
        if (mode == PortamentoMode::ConstantRate) {
            // glideTimeMs represents time to glide 1 octave (12 semitones)
            durationSec *= (std::abs(delta) / 12.0f);
        }

        const float numSamples = std::max(1.0f, durationSec * static_cast<float>(sampleRate));
        incrementPerSample = delta / numSamples;
        active = true;
    }

    inline float getNextMidiNote() noexcept {
        if (!active)
            return targetNote;

        currentNote += incrementPerSample;
        if ((incrementPerSample > 0.0f && currentNote >= targetNote) ||
            (incrementPerSample < 0.0f && currentNote <= targetNote))
        {
            currentNote = targetNote;
            active = false;
        }
        return currentNote;
    }

    float getCurrentMidiNote() const noexcept { return currentNote; }
    bool isGliding() const noexcept { return active; }

private:
    double sampleRate = 44100.0;
    float currentNote = 60.0f;
    float targetNote = 60.0f;
    float incrementPerSample = 0.0f;
    bool active = false;
};

} // namespace Redtails::Synth
