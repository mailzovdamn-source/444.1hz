#include "SynthEngine.h"

#include <algorithm>
#include <atomic>
#include <cmath>

namespace hz444 {
namespace {

constexpr double pi = 3.1415926535897932384626433832795;

double midiToFrequency(double midiNote) noexcept {
    return 440.0 * std::pow(2.0, (midiNote - 69.0) / 12.0);
}

float clamp01(float value) noexcept {
    return std::clamp(value, 0.0f, 1.0f);
}

} // namespace

void SynthEngine::prepare(double sampleRate, int maxBlockSize) {
    sampleRate_ = std::max(8000.0, sampleRate);
    maxBlockSize_ = std::max(1, maxBlockSize);
    const auto delaySamples = static_cast<std::size_t>(sampleRate_ * 2.0) + 1;
    delayBuffer_.assign(delaySamples, 0.0f);
    reset();
}

void SynthEngine::reset() {
    for (auto& voice : voices_)
        voice = {};
    std::fill(delayBuffer_.begin(), delayBuffer_.end(), 0.0f);
    delayWriteIndex_ = 0;
    reverbState_.fill(0.0f);
    voiceAge_ = 0;
    lfoPhase_ = 0.0;
    currentOutputLevel_ = 0.0f;
}

void SynthEngine::setLoadedSample(std::shared_ptr<const SampleData> sample) {
    std::atomic_store(&activeSample_, std::move(sample));
}

void SynthEngine::clearLoadedSample() {
    std::atomic_store(&activeSample_, std::shared_ptr<const SampleData>{});
}

void SynthEngine::setParameters(const SynthParameters& parameters) {
    params_ = parameters;
    params_.masterGain = std::clamp(params_.masterGain, 0.0f, 1.5f);
    params_.oscillator1 = std::clamp(params_.oscillator1, 0, 4);
    params_.oscillator2 = std::clamp(params_.oscillator2, 0, 4);
    params_.oscillator2Level = clamp01(params_.oscillator2Level);
    params_.detuneCents = std::clamp(params_.detuneCents, -48.0f, 48.0f);
    params_.subLevel = clamp01(params_.subLevel);
    params_.wtPosition = clamp01(params_.wtPosition);
    params_.sampleGain = std::clamp(params_.sampleGain, 0.0f, 1.5f);
    params_.sampleStart = std::clamp(params_.sampleStart, 0.0f, 0.95f);
    params_.sampleTuneSemis = std::clamp(params_.sampleTuneSemis, -24.0f, 24.0f);
    params_.maxPolyphony = std::clamp(params_.maxPolyphony, 1, maxVoices);
    params_.glideSeconds = std::clamp(params_.glideSeconds, 0.0f, 1.0f);
    params_.attackSeconds = std::max(0.001f, params_.attackSeconds);
    params_.decaySeconds = std::max(0.001f, params_.decaySeconds);
    params_.sustain = clamp01(params_.sustain);
    params_.releaseSeconds = std::max(0.01f, params_.releaseSeconds);
    params_.cutoffHz = std::clamp(params_.cutoffHz, 40.0f, static_cast<float>(sampleRate_ * 0.45));
    params_.resonance = std::clamp(params_.resonance, 0.0f, 0.95f);
    params_.lfo1RateHz = std::clamp(params_.lfo1RateHz, 0.05f, 30.0f);
    params_.driveAmount = clamp01(params_.driveAmount);
    params_.delayMix = clamp01(params_.delayMix);
    params_.delayTimeSeconds = std::clamp(params_.delayTimeSeconds, 0.02f, 1.8f);
    params_.delayFeedback = std::clamp(params_.delayFeedback, 0.0f, 0.92f);
    params_.reverbMix = clamp01(params_.reverbMix);
}

SynthEngine::Voice* SynthEngine::allocateVoice(int midiNote) {
    if (params_.monoMode) {
        for (int i = 1; i < maxVoices; ++i)
            voices_[static_cast<std::size_t>(i)].active = false;
        return &voices_[0];
    }

    const int limit = std::clamp(params_.maxPolyphony, 1, maxVoices);
    Voice* selected = nullptr;
    for (int i = 0; i < limit; ++i) {
        auto& voice = voices_[static_cast<std::size_t>(i)];
        if (!voice.active)
            return &voice;
        if (voice.midiNote == midiNote)
            return &voice;
        if (selected == nullptr || voice.age < selected->age)
            selected = &voice;
    }
    return selected != nullptr ? selected : &voices_[0];
}

void SynthEngine::noteOn(int midiNote, float velocity) {
    if (midiNote < 0 || midiNote > 127)
        return;

    auto sample = std::atomic_load(&activeSample_);
    const double newTargetFreq = midiToFrequency(static_cast<double>(midiNote));

    if (params_.monoMode && voices_[0].active && voices_[0].envelopeStage != EnvelopeStage::release) {
        voices_[0].midiNote = midiNote;
        voices_[0].targetFreq = newTargetFreq;
        voices_[0].velocity = clamp01(velocity);
        voices_[0].age = ++voiceAge_;
        if (sample && !sample->isWavetable) {
            voices_[0].samplePos = static_cast<double>(params_.sampleStart) * static_cast<double>(sample->left.size());
            voices_[0].envelopeStage = EnvelopeStage::attack;
        }
        return;
    }

    auto* voice = allocateVoice(midiNote);
    *voice = {};
    voice->active = true;
    voice->midiNote = midiNote;
    voice->currentFreq = newTargetFreq;
    voice->targetFreq = newTargetFreq;
    voice->velocity = clamp01(velocity);
    voice->envelopeStage = EnvelopeStage::attack;
    voice->age = ++voiceAge_;

    if (sample && !sample->left.empty()) {
        voice->samplePos = static_cast<double>(params_.sampleStart) * static_cast<double>(sample->left.size());
    }
}

void SynthEngine::noteOff(int midiNote) {
    for (auto& voice : voices_) {
        if (voice.active && voice.midiNote == midiNote && voice.envelopeStage != EnvelopeStage::release)
            voice.envelopeStage = EnvelopeStage::release;
    }
}

void SynthEngine::allNotesOff() {
    for (auto& voice : voices_)
        if (voice.active)
            voice.envelopeStage = EnvelopeStage::release;
}

float SynthEngine::oscillator(double phase, int waveform, float wtPos, const SampleData* sample) const noexcept {
    const auto normalized = phase - std::floor(phase);

    if (waveform == 4 && sample != nullptr && !sample->left.empty()) {
        constexpr std::size_t frameSize = 2048;
        const std::size_t totalSamples = sample->left.size();
        const int frames = std::max(1, static_cast<int>(totalSamples / frameSize));

        if (frames >= 1 && totalSamples >= frameSize) {
            const float posScaled = clamp01(wtPos) * static_cast<float>(frames - 1);
            const int frameA = static_cast<int>(posScaled);
            const int frameB = std::min(frameA + 1, frames - 1);
            const float fracFrame = posScaled - static_cast<float>(frameA);

            const double idxFloat = normalized * static_cast<double>(frameSize - 1);
            const std::size_t idx0 = static_cast<std::size_t>(idxFloat);
            const std::size_t idx1 = (idx0 + 1) % frameSize;
            const float fracIdx = static_cast<float>(idxFloat - static_cast<double>(idx0));

            const auto readFrame = [&](int frame) -> float {
                const std::size_t base = static_cast<std::size_t>(frame) * frameSize;
                const float s0 = sample->left[base + idx0];
                const float s1 = sample->left[base + idx1];
                return s0 + (s1 - s0) * fracIdx;
            };

            const float valA = readFrame(frameA);
            const float valB = readFrame(frameB);
            return valA + (valB - valA) * fracFrame;
        }
    }

    switch (waveform) {
        case 1: return static_cast<float>(2.0 * normalized - 1.0);
        case 2: return normalized < 0.5 ? 1.0f : -1.0f;
        case 3: {
            const auto triangle = normalized < 0.5 ? normalized * 4.0 - 1.0 : 3.0 - normalized * 4.0;
            return static_cast<float>(triangle);
        }
        default: return static_cast<float>(std::sin(2.0 * pi * normalized));
    }
}

float SynthEngine::readOneShot(Voice& voice, double pitchRatio, const SampleData& sample) const noexcept {
    if (sample.left.empty())
        return 0.0f;

    const std::size_t size = sample.left.size();
    const std::size_t idx0 = static_cast<std::size_t>(voice.samplePos);
    if (idx0 >= size)
        return 0.0f;

    const std::size_t idx1 = std::min(idx0 + 1, size - 1);
    const float frac = static_cast<float>(voice.samplePos - static_cast<double>(idx0));
    const float out = sample.left[idx0] + (sample.left[idx1] - sample.left[idx0]) * frac;

    voice.samplePos += pitchRatio * (sample.sampleRate / sampleRate_);
    return out;
}

void SynthEngine::advanceEnvelope(Voice& voice) {
    const auto attackStep = 1.0f / static_cast<float>(std::max(1.0, params_.attackSeconds * sampleRate_));
    const auto decayStep = 1.0f / static_cast<float>(std::max(1.0, params_.decaySeconds * sampleRate_));
    const auto releaseStep = 1.0f / static_cast<float>(std::max(1.0, params_.releaseSeconds * sampleRate_));

    switch (voice.envelopeStage) {
        case EnvelopeStage::attack:
            voice.envelope = std::min(1.0f, voice.envelope + attackStep);
            if (voice.envelope >= 1.0f)
                voice.envelopeStage = EnvelopeStage::decay;
            break;
        case EnvelopeStage::decay:
            voice.envelope = std::max(params_.sustain, voice.envelope - decayStep);
            if (voice.envelope <= params_.sustain)
                voice.envelopeStage = EnvelopeStage::sustain;
            break;
        case EnvelopeStage::sustain:
            voice.envelope = params_.sustain;
            break;
        case EnvelopeStage::release:
            voice.envelope = std::max(0.0f, voice.envelope - releaseStep);
            if (voice.envelope <= 0.0001f) {
                voice.envelope = 0.0f;
                voice.envelopeStage = EnvelopeStage::off;
                voice.active = false;
                voice.midiNote = -1;
            }
            break;
        case EnvelopeStage::off:
            voice.active = false;
            break;
    }
}
