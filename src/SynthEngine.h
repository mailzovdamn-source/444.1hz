#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace hz444 {

struct SynthParameters {
    float masterGain = 0.75f;

    int oscillator1 = 0; // 0 sine, 1 saw, 2 square, 3 triangle
    int oscillator2 = 1;
    float oscillator2Level = 0.35f;
    float detuneCents = 7.0f;
    float subLevel = 0.0f;

    float attackSeconds = 0.01f;
    float decaySeconds = 0.30f;
    float sustain = 0.72f;
    float releaseSeconds = 0.45f;

    float cutoffHz = 8500.0f;
    float resonance = 0.08f;

    float delayMix = 0.0f;
    float delayTimeSeconds = 0.32f;
    float delayFeedback = 0.25f;
    float reverbMix = 0.0f;
};

class SynthEngine {
public:
    static constexpr int maxVoices = 16;

    void prepare(double sampleRate, int maxBlockSize);
    void reset();

    void setParameters(const SynthParameters& parameters);
    const SynthParameters& parameters() const noexcept { return params_; }

    void noteOn(int midiNote, float velocity);
    void noteOff(int midiNote);
    void allNotesOff();

    // output must point to at least numChannels arrays of numSamples floats.
    void render(float* const* output, int numChannels, int numSamples);
private:
    enum class EnvelopeStage : std::uint8_t { off, attack, decay, sustain, release };

    struct Voice {
        bool active = false;
        int midiNote = -1;
        float velocity = 0.0f;
        double phase1 = 0.0;
        double phase2 = 0.0;
        double phaseSub = 0.0;
        float envelope = 0.0f;
        EnvelopeStage envelopeStage = EnvelopeStage::off;
        float filterState = 0.0f;
        std::uint64_t age = 0;
    };

    float nextSample(Voice& voice);
    float oscillator(double phase, int waveform) const noexcept;
    float processFilter(float input, Voice& voice);
    void advanceEnvelope(Voice& voice);
    Voice* allocateVoice(int midiNote);

    double sampleRate_ = 48000.0;
    int maxBlockSize_ = 512;
    SynthParameters params_{};
    std::array<Voice, maxVoices> voices_{};
    std::uint64_t voiceAge_ = 0;

    std::vector<float> delayBuffer_;
    std::size_t delayWriteIndex_ = 0;
    std::array<float, 3> reverbState_{};
};

} // namespace hz444

