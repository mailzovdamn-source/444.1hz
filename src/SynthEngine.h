#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

namespace hz444 {

struct SampleData {
    std::vector<float> left;
    std::vector<float> right;
    double sampleRate = 48000.0;
    int rootMidiNote = 60;
    bool isWavetable = false;
    int numFrames = 1;
};

struct SynthParameters {
    float masterGain = 0.75f;

    int oscillator1 = 0; // 0 Sine, 1 Saw, 2 Square, 3 Triangle, 4 Serum WT
    int oscillator2 = 1;
    float oscillator2Level = 0.35f;
    float detuneCents = 7.0f;
    float subLevel = 0.0f;
    float wtPosition = 0.0f;

    bool sampleMode = false;
    float sampleGain = 0.9f;
    float sampleStart = 0.0f;
    float sampleTuneSemis = 0.0f;

    bool monoMode = false;
    int maxPolyphony = 16;
    float glideSeconds = 0.04f;

    float attackSeconds = 0.01f;
    float decaySeconds = 0.30f;
    float sustain = 0.72f;
    float releaseSeconds = 0.45f;

    float cutoffHz = 8500.0f;
    float resonance = 0.08f;

    int lfo1Shape = 0;
    float lfo1RateHz = 2.0f;
    float lfo1ToCutoff = 0.0f;
    float lfo1ToPitch = 0.0f;
    float lfo1ToWtPos = 0.0f;

    float driveAmount = 0.0f;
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

    void setLoadedSample(std::shared_ptr<const SampleData> sample);
    void clearLoadedSample();

    void noteOn(int midiNote, float velocity);
    void noteOff(int midiNote);
    void allNotesOff();

    float getCurrentOutputLevel() const noexcept { return currentOutputLevel_; }

    void render(float* const* output, int numChannels, int numSamples);

private:
    enum class EnvelopeStage : std::uint8_t { off, attack, decay, sustain, release };

    struct Voice {
        bool active = false;
        int midiNote = -1;
        double currentFreq = 440.0;
        double targetFreq = 440.0;
        float velocity = 0.0f;
        double phase1 = 0.0;
        double phase2 = 0.0;
        double phaseSub = 0.0;
        double samplePos = 0.0;
        float envelope = 0.0f;
        EnvelopeStage envelopeStage = EnvelopeStage::off;
        float filterState = 0.0f;
        std::uint64_t age = 0;
    };

    float nextSample(Voice& voice, float lfoValue);
    float oscillator(double phase, int waveform, float wtPos, const SampleData* sample) const noexcept;
    float readOneShot(Voice& voice, double pitchRatio, const SampleData& sample) const noexcept;
    float processFilter(float input, Voice& voice, float modCutoffHz);
    void advanceEnvelope(Voice& voice);
    Voice* allocateVoice(int midiNote);

    double sampleRate_ = 48000.0;
    int maxBlockSize_ = 512;
    SynthParameters params_{};
    std::array<Voice, maxVoices> voices_{};
    std::uint64_t voiceAge_ = 0;
    double lfoPhase_ = 0.0;
    float currentOutputLevel_ = 0.0f;

    std::shared_ptr<const SampleData> activeSample_;

    std::vector<float> delayBuffer_;
    std::size_t delayWriteIndex_ = 0;
    std::array<float, 3> reverbState_{};
};

} // namespace hz444
