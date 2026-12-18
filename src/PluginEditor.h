#pragma once

#include <JuceHeader.h>

class PluginProcessor;

class PluginEditor final : public juce::AudioProcessorEditor {
public:
    explicit PluginEditor(PluginProcessor&);
    ~PluginEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;

    void configureSlider(juce::Slider&, juce::Label&, const juce::String& name);

    PluginProcessor& processor;
    juce::ComboBox presetBox;
    juce::Label presetLabel;
    juce::Slider cutoffSlider;
    juce::Slider attackSlider;
    juce::Slider releaseSlider;
    juce::Slider masterSlider;
    juce::Label cutoffLabel;
    juce::Label attackLabel;
    juce::Label releaseLabel;
    juce::Label masterLabel;
    std::unique_ptr<SliderAttachment> cutoffAttachment;
    std::unique_ptr<SliderAttachment> attackAttachment;
    std::unique_ptr<SliderAttachment> releaseAttachment;
    std::unique_ptr<SliderAttachment> masterAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
};

