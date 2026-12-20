#pragma once

#include "PluginProcessor.h"
#include <JuceHeader.h>
#include <array>
#include <functional>
#include <memory>
#include <vector>

class NeonLookAndFeel final : public juce::LookAndFeel_V4 {
public:
    NeonLookAndFeel();

    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPosProportional, float rotaryStartAngle,
                          float rotaryEndAngle, juce::Slider& slider) override;

    void drawComboBox(juce::Graphics& g, int width, int height, bool isButtonDown,
                      int buttonX, int buttonY, int buttonW, int buttonH,
                      juce::ComboBox& box) override;

    void drawPopupMenuBackground(juce::Graphics& g, int width, int height) override;
    void drawPopupMenuItem(juce::Graphics& g, const juce::Rectangle<int>& area,
                           bool isSeparator, bool isActive, bool isHighlighted,
                           bool isTicked, bool hasSubMenu, const juce::String& text,
                           const juce::String& shortcutKeyText,
                           const juce::Drawable* icon, const juce::Colour* textColour) override;

    void drawScrollbar(juce::Graphics& g, juce::ScrollBar& scrollbar, int x, int y,
                       int width, int height, bool isScrollbarVertical,
                       int thumbStartPosition, int thumbSize, bool isMouseOver,
                       bool isMouseDown) override;
};

class WaveDisplay final : public juce::Component {
public:
    WaveDisplay(juce::AudioProcessorValueTreeState& apvts, const juce::String& waveParamId,
                const juce::String& levelParamId, bool isSecondary);
    void paint(juce::Graphics& g) override;

private:
    juce::AudioProcessorValueTreeState& state;
    juce::String waveId;
    juce::String levelId;
    bool secondary = false;
};

class FilterDisplay final : public juce::Component {
public:
    explicit FilterDisplay(juce::AudioProcessorValueTreeState& apvts);
    void paint(juce::Graphics& g) override;

private:
    juce::AudioProcessorValueTreeState& state;
};

class EnvelopeDisplay final : public juce::Component {
public:
    explicit EnvelopeDisplay(juce::AudioProcessorValueTreeState& apvts);
    void paint(juce::Graphics& g) override;

private:
    juce::AudioProcessorValueTreeState& state;
};

class LfoDisplay final : public juce::Component {
public:
    LfoDisplay() = default;
    void setShape(int shapeIndex) { shape = shapeIndex; repaint(); }
    void paint(juce::Graphics& g) override;

private:
    int shape = 0;
};

class FxCurveDisplay final : public juce::Component {
public:
    FxCurveDisplay(juce::AudioProcessorValueTreeState& apvts, int mode);
    void setMode(int newMode) { mode = newMode; repaint(); }
    void paint(juce::Graphics& g) override;

private:
    juce::AudioProcessorValueTreeState& state;
    int mode = 0;
};

class VuMeterComponent final : public juce::Component {
public:
    void setLevel(float newLevel);
    void paint(juce::Graphics& g) override;

private:
    float level = 0.0f;
};

class PresetBrowserComponent final : public juce::Component, private juce::ListBoxModel {
public:
    explicit PresetBrowserComponent(PluginProcessor& proc);
    ~PresetBrowserComponent() override;

    void resized() override;
    void paint(juce::Graphics& g) override;

    void refreshList();
    void selectNext();
    void selectPrevious();
    void selectIndex(int bankIndex);
    int getCurrentPresetIndex() const noexcept { return currentBankIndex; }
    juce::String getCurrentPresetName() const;

    std::function<void(int, const juce::String&)> onPresetSelected;

private:
    struct RowItem {
        bool isCategory = false;
        juce::String label;
        int bankIndex = -1;
    };

    int getNumRows() override;
    void paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected) override;
    void listBoxItemClicked(int rowNumber, const juce::MouseEvent&) override;

    void rebuildRows();

    PluginProcessor& processor;
    juce::TextEditor searchBox;
    juce::TextButton importFolderBtn{"+ IMPORT ONESHOTS"};
    juce::TextButton rescanBtn{"REFRESH"};
    juce::ListBox listBox;
    std::vector<RowItem> rows;
    std::unique_ptr<juce::FileChooser> fileChooser;
    int currentBankIndex = 0;
};

class PluginEditor final : public juce::AudioProcessorEditor, private juce::Timer {
public:
    explicit PluginEditor(PluginProcessor&);
    ~PluginEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    struct KnobUnit {
        juce::Slider slider;
        juce::Label titleLabel;
        juce::Label valueLabel;
        std::unique_ptr<SliderAttachment> attachment;
        juce::String suffix;
        int decimals = 2;
        bool isHz = false;
    };

    void timerCallback() override;
    void setupKnob(KnobUnit& unit, const juce::String& paramId, const juce::String& title,
                   const juce::String& suffix = "", int decimals = 2, bool isHz = false);
    void updateValueLabel(KnobUnit& unit);
    void layoutKnobRow(std::vector<KnobUnit*> knobs, juce::Rectangle<int> area);
    void updateFxTabVisibility();
    void updateTopTabs();
    void updatePolyMonoButtons();
    void updateLfoButtons(int activeIdx);

    void drawGrungeTexture(juce::Graphics& g, juce::Rectangle<float> bounds, uint32_t seed, bool withLogo, bool rightAlignLogo);
    void drawStar(juce::Graphics& g, juce::Point<float> center, float outerR, float innerR, float angleRad, juce::Colour stroke, juce::Colour fill);
    void drawCardFrame(juce::Graphics& g, juce::Rectangle<float> bounds, const juce::String& title, bool activeGlow = true);

    PluginProcessor& processor;
    NeonLookAndFeel lookAndFeel;

    // Top bar
    juce::TextButton tabMain{"MAIN"}, tabFx{"FX"}, tabMatrix{"MATRIX"}, tabPresets{"PRESETS"};
    juce::TextButton prevPresetBtn{"<"}, nextPresetBtn{">"};
    juce::TextButton loadWavBtn{"LOAD WAV / SERUM"};
    juce::Label presetNameDisplay;
    int activeTopTab = 0;

    // Left sidebar
    PresetBrowserComponent presetBrowser;
    float scopePhase = 0.0f;

    // OSC 1 & 2
    juce::ComboBox osc1WaveBox, osc2WaveBox;
    std::unique_ptr<ComboAttachment> osc1WaveAtt, osc2WaveAtt;
    WaveDisplay osc1Display, osc2Display;

    KnobUnit osc1SubKnob, osc1DetuneKnob, osc1MasterKnob;
    KnobUnit osc2LevelKnob, osc2DetuneKnob, osc2SubKnob;

    // FILTER
    FilterDisplay filterDisplay;
    KnobUnit cutoffKnob, resKnob, filterMasterKnob;

    // VU Meter
    VuMeterComponent vuMeter;

    // ENVELOPE
    EnvelopeDisplay envDisplay;
    juce::TextButton envBtnA{"A"}, envBtnD{"D"}, envBtnS{"S"}, envBtnR{"R"};
    KnobUnit attackKnob, decayKnob, sustainKnob, releaseKnob;

    // LFO & MATRIX
    LfoDisplay lfoDisplay;
    juce::TextButton lfoBtn1{"1"}, lfoBtn2{"2"}, lfoBtn3{"3"};
    juce::ComboBox lfoShapeBox;
    std::unique_ptr<ComboAttachment> lfoShapeAtt;
    KnobUnit lfoRateKnob, lfoCutoffKnob, lfoPitchKnob, lfoWtKnob;
    int activeLfoSlot = 0;

    // POLY / MONO & SAMPLE
    juce::TextButton polyBtn{"POLY"}, monoBtn{"MONO"}, oneShotToggleBtn{"1-SHOT"};
    KnobUnit glideKnob, sampleStartKnob, sampleTuneKnob;

    // FX RACK (Bottom)
    int activeFxTab = 0;
    juce::TextButton fxDelayTab{"DELAY"}, fxReverbTab{"REVERB"}, fxMasterTab{"DRIVE / MASTER"};
    FxCurveDisplay fxCurve1, fxCurve2;

    KnobUnit delayMixKnob, delayTimeKnob, delayFeedbackKnob;
    KnobUnit reverbMixKnob, driveKnob, masterGainKnob;

    std::unique_ptr<juce::FileChooser> topFileChooser;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
};
