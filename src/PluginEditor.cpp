#include "PluginEditor.h"
#include "PluginProcessor.h"

PluginEditor::PluginEditor(PluginProcessor& owner)
    : AudioProcessorEditor(&owner), processor(owner) {
    setSize(920, 540);

    presetLabel.setText("PRESET", juce::dontSendNotification);
    presetLabel.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    addAndMakeVisible(presetLabel);
    addAndMakeVisible(presetBox);
    const auto& presets = hz444::factoryPresets();
    for (int i = 0; i < static_cast<int>(presets.size()); ++i)
        presetBox.addItem(juce::String(presets[static_cast<std::size_t>(i)].name), i + 1);
    presetBox.setSelectedId(1, juce::dontSendNotification);
    presetBox.onChange = [this] {
        processor.loadFactoryPreset(presetBox.getSelectedItemIndex());
    };

    configureSlider(cutoffSlider, cutoffLabel, "CUTOFF");
    configureSlider(attackSlider, attackLabel, "ATTACK");
    configureSlider(releaseSlider, releaseLabel, "RELEASE");
    configureSlider(masterSlider, masterLabel, "MASTER");

    cutoffAttachment = std::make_unique<SliderAttachment>(processor.valueTreeState(), "cutoff", cutoffSlider);
    attackAttachment = std::make_unique<SliderAttachment>(processor.valueTreeState(), "attack", attackSlider);
    releaseAttachment = std::make_unique<SliderAttachment>(processor.valueTreeState(), "release", releaseSlider);
    masterAttachment = std::make_unique<SliderAttachment>(processor.valueTreeState(), "master", masterSlider);
}

void PluginEditor::configureSlider(juce::Slider& slider, juce::Label& label, const juce::String& name) {
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 84, 20);
    slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffe6b35a));
    slider.setColour(juce::Slider::thumbColourId, juce::Colours::white);
    addAndMakeVisible(slider);

    label.setText(name, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    addAndMakeVisible(label);
}

void PluginEditor::paint(juce::Graphics& graphics) {
    graphics.fillAll(juce::Colour(0xff0c0912));
    graphics.setGradientFill(juce::ColourGradient(juce::Colour(0xff211035), 0, 0, juce::Colour(0xff0c0912), 920, 540, false));
    graphics.fillRect(getLocalBounds());
    graphics.setColour(juce::Colour(0x302a1050));
    graphics.fillEllipse(570.0f, -120.0f, 420.0f, 420.0f);
    graphics.setColour(juce::Colour(0x201c7cf0));
    graphics.fillEllipse(-130.0f, 340.0f, 360.0f, 360.0f);
    graphics.setColour(juce::Colour(0xffc77dff));
    graphics.setFont(juce::Font(28.0f, juce::Font::bold));
    graphics.drawText("444.1 hz", 30, 18, 300, 38, juce::Justification::left);
    graphics.setColour(juce::Colour(0xffa99bb8));
    graphics.setFont(13.0f);
    graphics.drawText("POLYPHONIC SYNTHESIZER  /  LOW CPU MODE", 32, 54, 380, 20, juce::Justification::left);
    graphics.setColour(juce::Colour(0xff241a32));
    graphics.fillRoundedRectangle(24.0f, 92.0f, 872.0f, 380.0f, 18.0f);
    graphics.setColour(juce::Colour(0xff8d4bce));
    graphics.fillRoundedRectangle(24.0f, 92.0f, 872.0f, 42.0f, 18.0f);
    graphics.setColour(juce::Colours::white);
    graphics.setFont(14.0f);
    graphics.drawText("MACROS", 44, 104, 100, 18, juce::Justification::left);
    graphics.drawText("FX", 150, 104, 80, 18, juce::Justification::left);
    graphics.drawText("OSCILLATORS", 200, 104, 150, 18, juce::Justification::left);
    graphics.setColour(juce::Colour(0xffa99bb8));
    graphics.drawText("WAVETABLE  /  PRESET  /  MODULATION", 500, 104, 360, 18, juce::Justification::right);
}

void PluginEditor::resized() {
    presetLabel.setBounds(42, 148, 74, 24);
    presetBox.setBounds(116, 144, 310, 32);

    const int top = 214;
    const int width = 170;
    cutoffSlider.setBounds(42, top, width, 168);
    attackSlider.setBounds(230, top, width, 168);
    releaseSlider.setBounds(418, top, width, 168);
    masterSlider.setBounds(606, top, width, 168);
    cutoffLabel.setBounds(42, top + 132, width, 22);
    attackLabel.setBounds(230, top + 132, width, 22);
    releaseLabel.setBounds(418, top + 132, width, 22);
    masterLabel.setBounds(606, top + 132, width, 22);
}

