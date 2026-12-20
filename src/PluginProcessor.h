#pragma once

#include "Presets.h"
#include "SynthEngine.h"

#include <JuceHeader.h>
#include <vector>

class PluginEditor;

struct SoundBankItem {
    juce::String name;
    juce::String category;
    int factoryIndex = -1;
    juce::File file;
    bool isWavetable = false;
};

class PluginProcessor final : public juce::AudioProcessor {
public:
    PluginProcessor();
    ~PluginProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "444.1 hz"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 2.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return "Factory"; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destinationData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    void rescanSoundBank();
    const std::vector<SoundBankItem>& getSoundBank() const noexcept { return soundBank; }
    void selectBankItem(int index);
    bool loadExternalAudioFile(const juce::File& file, bool forceWavetable = false);
    void importFolderToOneShots(const juce::File& folder);
    int getActiveBankIndex() const noexcept { return activeBankIndex; }

    void loadFactoryPreset(int index);
    float getOutputLevel() const noexcept { return synth.getCurrentOutputLevel(); }
    juce::AudioProcessorValueTreeState& valueTreeState() noexcept { return parameters; }

private:
    void updateSynthParameters();
    void ensureDefaultDirectories();

    juce::AudioProcessorValueTreeState parameters;
    hz444::SynthEngine synth;
    juce::AudioFormatManager formatManager;
    std::vector<SoundBankItem> soundBank;
    int activeBankIndex = 0;
    double sampleRate = 48000.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginProcessor)
};
