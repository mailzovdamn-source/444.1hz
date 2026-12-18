#include "PluginProcessor.h"
#include "PluginEditor.h"

PluginProcessor::PluginProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout()) {
    loadFactoryPreset(0);
}

juce::AudioProcessorValueTreeState::ParameterLayout PluginProcessor::createParameterLayout() {
    using Range = juce::NormalisableRange<float>;
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> layout;

    layout.push_back(std::make_unique<juce::AudioParameterFloat>("master", "Master", Range(0.0f, 1.5f, 0.001f), 0.75f));
    layout.push_back(std::make_unique<juce::AudioParameterChoice>("osc1", "Oscillator 1", juce::StringArray{"Sine", "Saw", "Square", "Triangle"}, 0));
    layout.push_back(std::make_unique<juce::AudioParameterChoice>("osc2", "Oscillator 2", juce::StringArray{"Sine", "Saw", "Square", "Triangle"}, 1));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("osc2Level", "Osc 2 Level", Range(0.0f, 1.0f, 0.001f), 0.35f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("detune", "Detune", Range(-48.0f, 48.0f, 0.01f), 7.0f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("sub", "Sub", Range(0.0f, 1.0f, 0.001f), 0.0f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("attack", "Attack", Range(0.001f, 5.0f, 0.001f, 0.35f), 0.01f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("decay", "Decay", Range(0.001f, 5.0f, 0.001f, 0.35f), 0.30f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("sustain", "Sustain", Range(0.0f, 1.0f, 0.001f), 0.72f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("release", "Release", Range(0.01f, 8.0f, 0.001f, 0.35f), 0.45f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("cutoff", "Cutoff", Range(40.0f, 20000.0f, 0.1f, 0.25f), 8500.0f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("resonance", "Resonance", Range(0.0f, 0.95f, 0.001f), 0.08f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("delayMix", "Delay Mix", Range(0.0f, 1.0f, 0.001f), 0.0f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("delayTime", "Delay Time", Range(0.02f, 1.8f, 0.001f), 0.32f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("delayFeedback", "Delay Feedback", Range(0.0f, 0.92f, 0.001f), 0.25f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("reverbMix", "Reverb Mix", Range(0.0f, 1.0f, 0.001f), 0.0f));
    return {layout.begin(), layout.end()};
}

void PluginProcessor::prepareToPlay(double newSampleRate, int samplesPerBlock) {
    sampleRate = newSampleRate;
    synth.prepare(newSampleRate, samplesPerBlock);
    updateSynthParameters();
}

void PluginProcessor::releaseResources() {
    synth.allNotesOff();
}

bool PluginProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
    const auto output = layouts.getMainOutputChannelSet();
    return output == juce::AudioChannelSet::mono() || output == juce::AudioChannelSet::stereo();
}

void PluginProcessor::updateSynthParameters() {
    auto read = [this](const char* id) {
        return parameters.getRawParameterValue(id)->load(std::memory_order_relaxed);
    };

    hz444::SynthParameters p;
    p.masterGain = read("master");
    p.oscillator1 = static_cast<int>(read("osc1"));
    p.oscillator2 = static_cast<int>(read("osc2"));
    p.oscillator2Level = read("osc2Level");
    p.detuneCents = read("detune");
    p.subLevel = read("sub");
    p.attackSeconds = read("attack");
    p.decaySeconds = read("decay");
    p.sustain = read("sustain");
    p.releaseSeconds = read("release");
    p.cutoffHz = read("cutoff");
    p.resonance = read("resonance");
    p.delayMix = read("delayMix");
    p.delayTimeSeconds = read("delayTime");
    p.delayFeedback = read("delayFeedback");
    p.reverbMix = read("reverbMix");
    synth.setParameters(p);
}

void PluginProcessor::processBlock(juce::AudioBuffer<float>& audio, juce::MidiBuffer& midi) {
    juce::ScopedNoDenormals noDenormals;
    updateSynthParameters();

    for (const auto metadata : midi) {
        const auto message = metadata.getMessage();
        if (message.isNoteOn())
            synth.noteOn(message.getNoteNumber(), message.getFloatVelocity());
        else if (message.isNoteOff())
            synth.noteOff(message.getNoteNumber());
        else if (message.isAllNotesOff() || message.isAllSoundOff())
            synth.allNotesOff();
    }

    synth.render(audio.getArrayOfWritePointers(), audio.getNumChannels(), audio.getNumSamples());
}

juce::AudioProcessorEditor* PluginProcessor::createEditor() {
    return new PluginEditor(*this);
}

void PluginProcessor::loadFactoryPreset(int index) {
    const auto& presets = hz444::factoryPresets();
    if (index < 0 || index >= static_cast<int>(presets.size()))
        return;

    const auto& p = presets[static_cast<std::size_t>(index)].parameters;
    auto set = [this](const char* id, float value) {
        if (auto* parameter = parameters.getParameter(id))
            parameter->setValueNotifyingHost(parameter->convertTo0to1(value));
    };
    set("master", p.masterGain);
    set("osc1", static_cast<float>(p.oscillator1));
    set("osc2", static_cast<float>(p.oscillator2));
    set("osc2Level", p.oscillator2Level);
    set("detune", p.detuneCents);
    set("sub", p.subLevel);
    set("attack", p.attackSeconds);
    set("decay", p.decaySeconds);
    set("sustain", p.sustain);
    set("release", p.releaseSeconds);
    set("cutoff", p.cutoffHz);
    set("resonance", p.resonance);
    set("delayMix", p.delayMix);
    set("delayTime", p.delayTimeSeconds);
    set("delayFeedback", p.delayFeedback);
    set("reverbMix", p.reverbMix);
}

void PluginProcessor::getStateInformation(juce::MemoryBlock& destinationData) {
    if (auto xml = parameters.state.createXml())
        copyXmlToBinary(*xml, destinationData);
}

void PluginProcessor::setStateInformation(const void* data, int sizeInBytes) {
    if (auto xml = getXmlFromBinary(data, sizeInBytes))
        if (xml->hasTagName(parameters.state.getType()))
            parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new PluginProcessor();
}

