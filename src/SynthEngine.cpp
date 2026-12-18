#include "SynthEngine.h"

#include <algorithm>
#include <cmath>

namespace hz444 {
namespace {

constexpr double pi = 3.1415926535897932384626433832795;

double midiToFrequency(int midiNote) noexcept {
    return 440.0 * std::pow(2.0, (static_cast<double>(midiNote) - 69.0) / 12.0);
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
}

void SynthEngine::setParameters(const SynthParameters& parameters) {
    params_ = parameters;
    params_.masterGain = std::clamp(params_.masterGain, 0.0f, 1.5f);
    params_.oscillator1 = std::clamp(params_.oscillator1, 0, 3);
    params_.oscillator2 = std::clamp(params_.oscillator2, 0, 3);
    params_.oscillator2Level = clamp01(params_.oscillator2Level);
    params_.detuneCents = std::clamp(params_.detuneCents, -48.0f, 48.0f);
    params_.subLevel = clamp01(params_.subLevel);
    params_.attackSeconds = std::max(0.001f, params_.attackSeconds);
    params_.decaySeconds = std::max(0.001f, params_.decaySeconds);
    params_.sustain = clamp01(params_.sustain);
    params_.releaseSeconds = std::max(0.01f, params_.releaseSeconds);
    params_.cutoffHz = std::clamp(params_.cutoffHz, 40.0f, static_cast<float>(sampleRate_ * 0.45));
    params_.resonance = std::clamp(params_.resonance, 0.0f, 0.95f);
    params_.delayMix = clamp01(params_.delayMix);
    params_.delayTimeSeconds = std::clamp(params_.delayTimeSeconds, 0.02f, 1.8f);
    params_.delayFeedback = std::clamp(params_.delayFeedback, 0.0f, 0.92f);
    params_.reverbMix = clamp01(params_.reverbMix);
}

SynthEngine::Voice* SynthEngine::allocateVoice(int midiNote) {
    Voice* selected = nullptr;
    for (auto& voice : voices_) {
        if (!voice.active)
            return &voice;
        if (voice.midiNote == midiNote)
            return &voice;
        if (selected == nullptr || voice.age < selected->age)
            selected = &voice;
    }
    return selected;
}

void SynthEngine::noteOn(int midiNote, float velocity) {
    if (midiNote < 0 || midiNote > 127)
        return;
    auto* voice = allocateVoice(midiNote);
    *voice = {};
    voice->active = true;
    voice->midiNote = midiNote;
    voice->velocity = clamp01(velocity);
    voice->envelopeStage = EnvelopeStage::attack;
    voice->age = ++voiceAge_;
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

float SynthEngine::oscillator(double phase, int waveform) const noexcept {
    const auto normalized = phase - std::floor(phase);
    switch (waveform) {
        case 1: return static_cast<float>(2.0 * normalized - 1.0); // saw
        case 2: return normalized < 0.5 ? 1.0f : -1.0f; // square
        case 3: {
            const auto triangle = normalized < 0.5 ? normalized * 4.0 - 1.0 : 3.0 - normalized * 4.0;
            return static_cast<float>(triangle);
        }
        default: return static_cast<float>(std::sin(2.0 * pi * normalized));
    }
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

float SynthEngine::processFilter(float input, Voice& voice) {
    const auto normalizedCutoff = std::clamp(params_.cutoffHz / static_cast<float>(sampleRate_), 0.001f, 0.45f);
    const auto coefficient = 2.0f * std::sin(static_cast<float>(pi) * normalizedCutoff);
    const auto resonance = params_.resonance * 0.75f;
    const auto driven = input - resonance * voice.filterState;
    voice.filterState += coefficient * (driven - voice.filterState);
    return voice.filterState;
}

float SynthEngine::nextSample(Voice& voice) {
    advanceEnvelope(voice);
    if (!voice.active)
        return 0.0f;

    const auto baseFrequency = midiToFrequency(voice.midiNote);
    const auto increment1 = baseFrequency / sampleRate_;
    const auto increment2 = baseFrequency * std::pow(2.0, params_.detuneCents / 1200.0) / sampleRate_;
    const auto incrementSub = (baseFrequency * 0.5) / sampleRate_;

    const auto osc1 = oscillator(voice.phase1, params_.oscillator1);
    const auto osc2 = oscillator(voice.phase2, params_.oscillator2) * params_.oscillator2Level;
    const auto sub = std::sin(2.0 * pi * voice.phaseSub) * params_.subLevel;
    voice.phase1 += increment1;
    voice.phase2 += increment2;
    voice.phaseSub += incrementSub;

    const auto mixed = (osc1 * 0.75f + osc2 * 0.35f + sub * 0.25f) * voice.velocity;
    return processFilter(mixed, voice) * voice.envelope;
}
void SynthEngine::render(float* const* output, int numChannels, int numSamples) {
    if (output == nullptr || numChannels <= 0 || numSamples <= 0)
        return;

    for (int channel = 0; channel < numChannels; ++channel)
        std::fill(output[channel], output[channel] + numSamples, 0.0f);

    if (delayBuffer_.empty())
        return;

    const auto delayLength = delayBuffer_.size();
    const auto delaySamples = static_cast<std::size_t>(params_.delayTimeSeconds * sampleRate_);
    const auto reverb = params_.reverbMix;

    for (int sample = 0; sample < numSamples; ++sample) {
        float dry = 0.0f;
        for (auto& voice : voices_)
            if (voice.active)
                dry += nextSample(voice);
        dry = std::tanh(dry * 1.4f) * params_.masterGain;

        const auto readIndex = (delayWriteIndex_ + delayLength - std::min(delaySamples, delayLength - 1)) % delayLength;
        const auto delayed = delayBuffer_[readIndex];
        delayBuffer_[delayWriteIndex_] = dry + delayed * params_.delayFeedback;
        delayWriteIndex_ = (delayWriteIndex_ + 1) % delayLength;

        reverbState_[0] = reverbState_[0] * 0.997f + dry * 0.003f;
        reverbState_[1] = reverbState_[1] * 0.991f + reverbState_[0] * 0.009f;
        reverbState_[2] = reverbState_[2] * 0.983f + reverbState_[1] * 0.017f;
        const auto wet = delayed * params_.delayMix + reverbState_[2] * reverb;
        const auto value = dry + wet;

        for (int channel = 0; channel < numChannels; ++channel)
            output[channel][sample] = value;
    }
}

} // namespace hz444

