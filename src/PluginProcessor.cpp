#include "PluginProcessor.h"
#include "PluginEditor.h"

PluginProcessor::PluginProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout()) {
    formatManager.registerBasicFormats();
    ensureDefaultDirectories();
    rescanSoundBank();
    loadFactoryPreset(0);
}

juce::AudioProcessorValueTreeState::ParameterLayout PluginProcessor::createParameterLayout() {
    using Range = juce::NormalisableRange<float>;
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> layout;

    layout.push_back(std::make_unique<juce::AudioParameterFloat>("master", "Master", Range(0.0f, 1.5f, 0.001f), 0.75f));
    layout.push_back(std::make_unique<juce::AudioParameterChoice>("osc1", "Oscillator 1", juce::StringArray{"Sine", "Saw", "Square", "Triangle", "Serum WT"}, 0));
    layout.push_back(std::make_unique<juce::AudioParameterChoice>("osc2", "Oscillator 2", juce::StringArray{"Sine", "Saw", "Square", "Triangle", "Serum WT"}, 1));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("osc2Level", "Osc 2 Level", Range(0.0f, 1.0f, 0.001f), 0.35f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("detune", "Detune", Range(-48.0f, 48.0f, 0.01f), 7.0f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("sub", "Sub", Range(0.0f, 1.0f, 0.001f), 0.0f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("wtPos", "WT Position", Range(0.0f, 1.0f, 0.001f), 0.0f));

    layout.push_back(std::make_unique<juce::AudioParameterBool>("sampleMode", "OneShot Mode", false));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("sampleStart", "Sample Start", Range(0.0f, 0.9f, 0.001f), 0.0f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("sampleTune", "Sample Tune", Range(-24.0f, 24.0f, 0.01f), 0.0f));
    layout.push_back(std::make_unique<juce::AudioParameterBool>("monoMode", "Mono Mode", false));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("glide", "Glide / Spread", Range(0.0f, 1.0f, 0.001f), 0.05f));

    layout.push_back(std::make_unique<juce::AudioParameterFloat>("attack", "Attack", Range(0.001f, 5.0f, 0.001f, 0.35f), 0.01f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("decay", "Decay", Range(0.001f, 5.0f, 0.001f, 0.35f), 0.30f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("sustain", "Sustain", Range(0.0f, 1.0f, 0.001f), 0.72f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("release", "Release", Range(0.01f, 8.0f, 0.001f, 0.35f), 0.45f));

    layout.push_back(std::make_unique<juce::AudioParameterFloat>("cutoff", "Cutoff", Range(40.0f, 20000.0f, 0.1f, 0.25f), 8500.0f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("resonance", "Resonance", Range(0.0f, 0.95f, 0.001f), 0.08f));

    layout.push_back(std::make_unique<juce::AudioParameterChoice>("lfo1Shape", "LFO 1 Shape", juce::StringArray{"Triangle", "Sine", "Saw", "Square"}, 0));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("lfo1Rate", "LFO 1 Rate", Range(0.05f, 20.0f, 0.01f, 0.4f), 2.0f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("lfo1Cutoff", "LFO1 -> Cutoff", Range(-1.0f, 1.0f, 0.01f), 0.0f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("lfo1Pitch", "LFO1 -> Pitch", Range(-1.0f, 1.0f, 0.01f), 0.0f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("lfo1Wt", "LFO1 -> WT", Range(-1.0f, 1.0f, 0.01f), 0.0f));

    layout.push_back(std::make_unique<juce::AudioParameterFloat>("drive", "FX Drive", Range(0.0f, 1.0f, 0.001f), 0.05f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("delayMix", "Delay Mix", Range(0.0f, 1.0f, 0.001f), 0.0f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("delayTime", "Delay Time", Range(0.02f, 1.8f, 0.001f), 0.32f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("delayFeedback", "Delay Feedback", Range(0.0f, 0.92f, 0.001f), 0.25f));
    layout.push_back(std::make_unique<juce::AudioParameterFloat>("reverbMix", "Reverb Mix", Range(0.0f, 1.0f, 0.001f), 0.0f));

    return {layout.begin(), layout.end()};
}

void PluginProcessor::ensureDefaultDirectories() {
    auto docs = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory);
    auto baseDir = docs.getChildFile("444.1hz");
    baseDir.getChildFile("OneShots").createDirectory();
    baseDir.getChildFile("Tables").createDirectory();
}

void PluginProcessor::rescanSoundBank() {
    soundBank.clear();

    const auto& presets = hz444::factoryPresets();
    for (int i = 0; i < static_cast<int>(presets.size()); ++i) {
        SoundBankItem item;
        item.name = presets[static_cast<std::size_t>(i)].name;
        item.category = "SYNTH PRESETS";
        item.factoryIndex = i;
        soundBank.push_back(std::move(item));
    }

    auto docs = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory);
    auto oneShotsDir = docs.getChildFile("444.1hz").getChildFile("OneShots");
    if (oneShotsDir.isDirectory()) {
        auto files = oneShotsDir.findChildFiles(juce::File::findFiles, true, "*.wav;*.aif;*.aiff;*.flac");
        files.sort();
        for (const auto& f : files) {
            SoundBankItem item;
            item.name = f.getFileNameWithoutExtension();
            item.category = "ONE-SHOTS (" + juce::String(files.size()) + ")";
            item.file = f;
            item.isWavetable = false;
            soundBank.push_back(std::move(item));
        }
    }

    std::vector<juce::File> tableFolders = {
        docs.getChildFile("444.1hz").getChildFile("Tables"),
        docs.getChildFile("Xfer").getChildFile("Serum Presets").getChildFile("Tables")
    };

    for (const auto& folder : tableFolders) {
        if (folder.isDirectory()) {
            auto wtFiles = folder.findChildFiles(juce::File::findFiles, true, "*.wav");
            wtFiles.sort();
            int count = 0;
            for (const auto& f : wtFiles) {
                if (++count > 120) break;
                SoundBankItem item;
                item.name = f.getFileNameWithoutExtension();
                item.category = "SERUM TABLES";
                item.file = f;
                item.isWavetable = true;
                soundBank.push_back(std::move(item));
            }
        }
    }
}

void PluginProcessor::importFolderToOneShots(const juce::File& folder) {
    if (!folder.isDirectory())
        return;

    auto docs = juce::File::getSpecialLocation(juce::File::userDocumentsDirectory);
    auto destDir = docs.getChildFile("444.1hz").getChildFile("OneShots");
    destDir.createDirectory();

    auto files = folder.findChildFiles(juce::File::findFiles, true, "*.wav;*.aif;*.aiff");
    for (const auto& f : files)
        f.copyFileTo(destDir.getChildFile(f.getFileName()));

    rescanSoundBank();
}

bool PluginProcessor::loadExternalAudioFile(const juce::File& file, bool forceWavetable) {
    std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(file));
    if (reader == nullptr || reader->lengthInSamples <= 0)
        return false;

    const auto numSamples = static_cast<int>(std::min<juce::int64>(reader->lengthInSamples, 48000 * 12));
    juce::AudioBuffer<float> buffer(static_cast<int>(reader->numChannels), numSamples);
    reader->read(&buffer, 0, numSamples, 0, true, true);

    auto data = std::make_shared<hz444::SampleData>();
    data->sampleRate = reader->sampleRate;
    data->left.resize(static_cast<std::size_t>(numSamples));

    const float* ch0 = buffer.getReadPointer(0);
    std::copy(ch0, ch0 + numSamples, data->left.begin());

    const bool looksLikeSerumWT = forceWavetable ||
        (numSamples >= 2048 && (numSamples % 2048 == 0) && (numSamples / 2048 <= 256));

    data->isWavetable = looksLikeSerumWT;
    data->numFrames = looksLikeSerumWT ? std::max(1, numSamples / 2048) : 1;

    synth.setLoadedSample(data);

    auto setParam = [this](const char* id, float val) {
        if (auto* p = parameters.getParameter(id))
            p->setValueNotifyingHost(p->convertTo0to1(val));
    };

    if (looksLikeSerumWT) {
        setParam("sampleMode", 0.0f);
        setParam("osc1", 4.0f);
    } else {
        setParam("sampleMode", 1.0f);
        setParam("attack", 0.002f);
        setParam("decay", 1.5f);
        setParam("sustain", 1.0f);
        setParam("release", 0.35f);
        setParam("cutoff", 18000.0f);
    }
    return true;
}
void PluginProcessor::selectBankItem(int index) {
    if (index < 0 || index >= static_cast<int>(soundBank.size()))
        return;

    activeBankIndex = index;
    const auto& item = soundBank[static_cast<std::size_t>(index)];
    if (item.factoryIndex >= 0) {
        loadFactoryPreset(item.factoryIndex);
    } else if (item.file.existsAsFile()) {
        loadExternalAudioFile(item.file, item.isWavetable);
    }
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
    p.wtPosition = read("wtPos");
    p.sampleMode = read("sampleMode") > 0.5f;
    p.sampleStart = read("sampleStart");
    p.sampleTuneSemis = read("sampleTune");
    p.monoMode = read("monoMode") > 0.5f;
    p.glideSeconds = read("glide");
    p.attackSeconds = read("attack");
    p.decaySeconds = read("decay");
    p.sustain = read("sustain");
    p.releaseSeconds = read("release");
    p.cutoffHz = read("cutoff");
    p.resonance = read("resonance");
    p.lfo1Shape = static_cast<int>(read("lfo1Shape"));
    p.lfo1RateHz = read("lfo1Rate");
    p.lfo1ToCutoff = read("lfo1Cutoff");
    p.lfo1ToPitch = read("lfo1Pitch");
    p.lfo1ToWtPos = read("lfo1Wt");
    p.driveAmount = read("drive");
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

    set("sampleMode", 0.0f);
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
