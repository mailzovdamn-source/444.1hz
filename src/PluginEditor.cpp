#include "PluginEditor.h"
#include <cmath>

namespace {
const juce::Colour kBgDeep       = juce::Colour::fromRGB(10, 8, 18);
const juce::Colour kCardBg       = juce::Colour::fromRGB(18, 14, 32);
const juce::Colour kCardHeader   = juce::Colour::fromRGB(25, 19, 44);
const juce::Colour kBorderDim    = juce::Colour::fromRGBA(135, 92, 230, 85);
const juce::Colour kBorderBright = juce::Colour::fromRGBA(175, 125, 255, 190);
const juce::Colour kNeonPurple   = juce::Colour::fromRGB(157, 92, 255);
const juce::Colour kNeonGlow     = juce::Colour::fromRGB(196, 148, 255);
const juce::Colour kTextMain     = juce::Colour::fromRGB(238, 232, 252);
const juce::Colour kTextMuted    = juce::Colour::fromRGB(145, 132, 178);
} // namespace

// ============================================================================
// NeonLookAndFeel
// ============================================================================
NeonLookAndFeel::NeonLookAndFeel() {
    setColour(juce::ComboBox::backgroundColourId, juce::Colour::fromRGB(22, 17, 38));
    setColour(juce::ComboBox::textColourId, kTextMain);
    setColour(juce::ComboBox::outlineColourId, kBorderDim);
    setColour(juce::ComboBox::arrowColourId, kNeonGlow);
    setColour(juce::TextEditor::backgroundColourId, juce::Colour::fromRGB(20, 15, 35));
    setColour(juce::TextEditor::textColourId, kTextMain);
    setColour(juce::TextEditor::outlineColourId, kBorderDim);
    setColour(juce::TextEditor::focusedOutlineColourId, kNeonPurple);
    setColour(juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
    setColour(juce::ListBox::outlineColourId, juce::Colours::transparentBlack);
}

void NeonLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                       float sliderPosProportional, float rotaryStartAngle,
                                       float rotaryEndAngle, juce::Slider&) {
    const auto bounds = juce::Rectangle<float>(static_cast<float>(x), static_cast<float>(y),
                                               static_cast<float>(width), static_cast<float>(height)).reduced(4.0f);
    const float radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) * 0.5f;
    if (radius <= 4.0f) return;

    const auto centre = bounds.getCentre();
    const float angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

    g.setColour(kNeonPurple.withAlpha(0.14f));
    g.fillEllipse(centre.x - radius - 2.0f, centre.y - radius - 2.0f, (radius + 2.0f) * 2.0f, (radius + 2.0f) * 2.0f);

    const float arcRadius = radius - 1.5f;
    juce::Path bgArc;
    bgArc.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(juce::Colour::fromRGB(40, 32, 68));
    g.strokePath(bgArc, juce::PathStrokeType(2.6f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    if (sliderPosProportional > 0.001f) {
        juce::Path valArc;
        valArc.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f, rotaryStartAngle, angle, true);
        g.setColour(kNeonGlow);
        g.strokePath(valArc, juce::PathStrokeType(2.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    const float bodyR = radius - 5.5f;
    juce::ColourGradient bodyGrad(juce::Colour::fromRGB(48, 40, 74), centre.x - bodyR * 0.5f, centre.y - bodyR * 0.5f,
                                  juce::Colour::fromRGB(14, 11, 24), centre.x + bodyR * 0.7f, centre.y + bodyR * 0.7f, true);
    g.setGradientFill(bodyGrad);
    g.fillEllipse(centre.x - bodyR, centre.y - bodyR, bodyR * 2.0f, bodyR * 2.0f);

    g.setColour(juce::Colour::fromRGBA(210, 185, 255, 55));
    g.drawEllipse(centre.x - bodyR + 0.5f, centre.y - bodyR + 0.5f, (bodyR - 0.5f) * 2.0f, (bodyR - 0.5f) * 2.0f, 1.0f);

    juce::Path pointer;
    const float pLen = bodyR * 0.72f;
    pointer.addRoundedRectangle(-1.3f, -bodyR + 2.0f, 2.6f, pLen, 1.2f);
    g.setColour(juce::Colours::white);
    g.fillPath(pointer, juce::AffineTransform::rotation(angle).translated(centre.x, centre.y));
}

void NeonLookAndFeel::drawComboBox(juce::Graphics& g, int width, int height, bool,
                                   int, int, int, int, juce::ComboBox& box) {
    const auto bounds = juce::Rectangle<float>(0.0f, 0.0f, static_cast<float>(width), static_cast<float>(height)).reduced(0.5f);
    g.setColour(juce::Colour::fromRGB(24, 18, 42));
    g.fillRoundedRectangle(bounds, 5.0f);
    g.setColour(box.hasKeyboardFocus(true) ? kBorderBright : kBorderDim);
    g.drawRoundedRectangle(bounds, 5.0f, 1.0f);

    const float arrowX = static_cast<float>(width) - 14.0f;
    const float arrowY = static_cast<float>(height) * 0.5f;
    juce::Path p;
    p.startNewSubPath(arrowX - 3.5f, arrowY - 1.5f);
    p.lineTo(arrowX, arrowY + 2.0f);
    p.lineTo(arrowX + 3.5f, arrowY - 1.5f);
    g.setColour(kNeonGlow);
    g.strokePath(p, juce::PathStrokeType(1.5f));
}

void NeonLookAndFeel::drawPopupMenuBackground(juce::Graphics& g, int width, int height) {
    g.fillAll(juce::Colour::fromRGB(20, 15, 36));
    g.setColour(kBorderBright);
    g.drawRect(0, 0, width, height, 1);
}

void NeonLookAndFeel::drawPopupMenuItem(juce::Graphics& g, const juce::Rectangle<int>& area,
                                        bool, bool, bool isHighlighted, bool isTicked, bool,
                                        const juce::String& text, const juce::String&,
                                        const juce::Drawable*, const juce::Colour*) {
    auto r = area.reduced(2, 1);
    if (isHighlighted) {
        g.setColour(kNeonPurple.withAlpha(0.35f));
        g.fillRoundedRectangle(r.toFloat(), 4.0f);
    }
    g.setColour(isTicked ? kNeonGlow : kTextMain);
    g.setFont(juce::Font(13.0f, isTicked ? juce::Font::bold : juce::Font::plain));
    g.drawText(text, r.reduced(8, 0), juce::Justification::centredLeft, true);
}

void NeonLookAndFeel::drawScrollbar(juce::Graphics& g, juce::ScrollBar&, int x, int y, int width, int height,
                                    bool isScrollbarVertical, int thumbStartPosition, int thumbSize,
                                    bool isMouseOver, bool) {
    g.setColour(juce::Colour::fromRGBA(255, 255, 255, 12));
    g.fillRoundedRectangle(static_cast<float>(x), static_cast<float>(y), static_cast<float>(width), static_cast<float>(height), 3.0f);

    g.setColour(isMouseOver ? kNeonGlow : kNeonPurple.withAlpha(0.65f));
    if (isScrollbarVertical)
        g.fillRoundedRectangle(static_cast<float>(x + 1), static_cast<float>(thumbStartPosition), static_cast<float>(width - 2), static_cast<float>(thumbSize), 3.0f);
    else
        g.fillRoundedRectangle(static_cast<float>(thumbStartPosition), static_cast<float>(y + 1), static_cast<float>(thumbSize), static_cast<float>(height - 2), 3.0f);
}

// ============================================================================
// WaveDisplay
// ============================================================================
WaveDisplay::WaveDisplay(juce::AudioProcessorValueTreeState& apvts, const juce::String& waveParamId,
                         const juce::String& levelParamId, bool isSecondary)
    : state(apvts), waveId(waveParamId), levelId(levelParamId), secondary(isSecondary) {}

void WaveDisplay::paint(juce::Graphics& g) {
    auto bounds = getLocalBounds().toFloat().reduced(1.0f);
    g.setColour(juce::Colour::fromRGB(12, 9, 23));
    g.fillRoundedRectangle(bounds, 6.0f);
    g.setColour(kBorderDim);
    g.drawRoundedRectangle(bounds, 6.0f, 1.0f);

    const int waveform = static_cast<int>(state.getRawParameterValue(waveId)->load());
    float ampScale = 0.82f;
    if (levelId.isNotEmpty()) {
        if (auto* p = state.getRawParameterValue(levelId))
            ampScale = juce::jlimit(0.18f, 0.90f, p->load() * 0.85f + 0.15f);
    }

    const auto inner = bounds.reduced(8.0f, 10.0f);
    const float midY = inner.getCentreY();
    const float halfH = inner.getHeight() * 0.5f * ampScale;

    juce::Path wavePath;
    const int steps = 120;
    const float cycles = secondary ? 3.0f : 2.0f;

    for (int i = 0; i <= steps; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(steps);
        const float phase = std::fmod(t * cycles, 1.0f);
        float sample = 0.0f;
        switch (waveform) {
            case 0: sample = std::sin(phase * juce::MathConstants<float>::twoPi); break;
            case 1: sample = 2.0f * phase - 1.0f; break;
            case 2: sample = phase < 0.5f ? 1.0f : -1.0f; break;
            case 3: sample = 1.0f - 4.0f * std::abs(phase - 0.5f); break;
            default: sample = std::sin(phase * juce::MathConstants<float>::twoPi) * 0.65f +
                              std::sin(phase * juce::MathConstants<float>::twoPi * 3.0f) * 0.35f; break;
        }
        const float px = inner.getX() + t * inner.getWidth();
        const float py = midY - sample * halfH;
        if (i == 0) wavePath.startNewSubPath(px, py);
        else wavePath.lineTo(px, py);
    }
    g.setColour(kNeonGlow);
    g.strokePath(wavePath, juce::PathStrokeType(1.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    g.setColour(kNeonGlow);
    g.strokePath(wavePath, juce::PathStrokeType(1.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}

// ============================================================================
// FilterDisplay, EnvelopeDisplay, LfoDisplay, FxCurveDisplay, VuMeter
// ============================================================================
FilterDisplay::FilterDisplay(juce::AudioProcessorValueTreeState& apvts) : state(apvts) {}

void FilterDisplay::paint(juce::Graphics& g) {
    auto bounds = getLocalBounds().toFloat().reduced(1.0f);
    g.setColour(juce::Colour::fromRGB(12, 9, 23));
    g.fillRoundedRectangle(bounds, 6.0f);
    g.setColour(kBorderDim);
    g.drawRoundedRectangle(bounds, 6.0f, 1.0f);

    const float cutoff = state.getRawParameterValue("cutoff")->load();
    const float res = state.getRawParameterValue("resonance")->load();
    const float normX = juce::jlimit(0.05f, 0.95f, std::log10(cutoff / 40.0f) / std::log10(20000.0f / 40.0f));

    const auto inner = bounds.reduced(8.0f, 10.0f);
    const float cutX = inner.getX() + normX * inner.getWidth();
    const float baseY = inner.getCentreY();
    const float peakY = inner.getY() + (1.0f - res) * (inner.getHeight() * 0.45f);

    juce::Path p;
    p.startNewSubPath(inner.getX(), baseY);
    p.lineTo(juce::jmax(inner.getX(), cutX - 18.0f), baseY);
    p.quadraticTo(cutX, peakY, juce::jmin(inner.getRight(), cutX + 12.0f), baseY);
    p.lineTo(inner.getRight(), inner.getBottom());

    g.setColour(kNeonGlow);
    g.strokePath(p, juce::PathStrokeType(1.8f));
}
;
    g.drawRoundedRectangle(bounds, 6.0f, 1.0f);

    const float cutoff = state.getRawParameterValue("cutoff")->load();
    const float res = state.getRawParameterValue("resonance")->load();
    const float normX = juce::jlimit(0.05f, 0.95f, std::log10(cutoff / 40.0f) / std::log10(20000.0f / 40.0f));

    const auto inner = bounds.reduced(8.0f, 10.0f);
    const float cutX = inner.getX() + normX * inner.getWidth();
    const float baseY = inner.getCentreY();
    const float peakY = inner.getY() + (1.0f - res) * (inner.getHeight() * 0.45f);

    juce::Path p;
    p.startNewSubPath(inner.getX(), baseY);
    p.lineTo(juce::jmax(inner.getX(), cutX - 18.0f), baseY);
    p.quadraticTo(cutX, peakY, juce::jmin(inner.getRight(), cutX + 12.0f), baseY);
    p.lineTo(inner.getRight(), inner.getBottom());

    g.setColour(kNeonGlow);
    g.strokePath(p, juce::PathStrokeType(1.8f));
}

EnvelopeDisplay::EnvelopeDisplay(juce::AudioProcessorValueTreeState& apvts) : state(apvts) {}

void EnvelopeDisplay::paint(juce::Graphics& g) {
    auto bounds = getLocalBounds().toFloat().reduced(1.0f);
    g.setColour(juce::Colour::fromRGB(12, 9, 23));
    g.fillRoundedRectangle(bounds, 6.0f);
    g.setColour(kBorderDim);
    g.drawRoundedRectangle(bounds, 6.0f, 1.0f);

    const float a = juce::jlimit(0.05f, 0.30f, state.getRawParameterValue("attack")->load() * 0.15f + 0.05f);
    const float d = juce::jlimit(0.05f, 0.30f, state.getRawParameterValue("decay")->load() * 0.12f + 0.08f);
    const float s = state.getRawParameterValue("sustain")->load();
    const float r = juce::jlimit(0.05f, 0.30f, state.getRawParameterValue("release")->load() * 0.08f + 0.08f);

    const auto inner = bounds.reduced(8.0f, 10.0f);
    const float x0 = inner.getX();
    const float xA = x0 + a * inner.getWidth();
    const float xD = xA + d * inner.getWidth();
    const float xS = inner.getRight() - r * inner.getWidth();
    const float yBot = inner.getBottom();
    const float yTop = inner.getY();
    const float ySus = yBot - s * inner.getHeight();

    juce::Path p;
    p.startNewSubPath(x0, yBot);
    p.lineTo(xA, yTop);
    p.lineTo(xD, ySus);
    p.lineTo(juce::jmax(xD, xS), ySus);
    p.lineTo(inner.getRight(), yBot);

    g.setColour(kNeonGlow);
    g.strokePath(p, juce::PathStrokeType(1.8f));
}

void LfoDisplay::paint(juce::Graphics& g) {
    auto bounds = getLocalBounds().toFloat().reduced(1.0f);
    g.setColour(juce::Colour::fromRGB(12, 9, 23));
    g.fillRoundedRectangle(bounds, 6.0f);
    g.setColour(kBorderDim);
    g.drawRoundedRectangle(bounds, 6.0f, 1.0f);

    const auto inner = bounds.reduced(8.0f, 10.0f);
    juce::Path p;
    for (int i = 0; i <= 80; ++i) {
        const float t = static_cast<float>(i) / 80.0f;
        float v = 0.0f;
        switch (shape) {
            case 1: v = std::sin(t * juce::MathConstants<float>::twoPi); break;
            case 2: v = 2.0f * t - 1.0f; break;
            case 3: v = t < 0.5f ? 1.0f : -1.0f; break;
            default: v = 1.0f - 4.0f * std::abs(t - 0.5f); break;
        }
        const float px = inner.getX() + t * inner.getWidth();
        const float py = inner.getCentreY() - v * inner.getHeight() * 0.45f;
        if (i == 0) p.startNewSubPath(px, py);
        else p.lineTo(px, py);
    }
    g.setColour(kNeonGlow);
    g.strokePath(p, juce::PathStrokeType(1.8f));
}

FxCurveDisplay::FxCurveDisplay(juce::AudioProcessorValueTreeState& apvts, int m) : state(apvts), mode(m) {}

void FxCurveDisplay::paint(juce::Graphics& g) {
    auto bounds = getLocalBounds().toFloat().reduced(1.0f);
    g.setColour(juce::Colour::fromRGB(12, 9, 23));
    g.fillRoundedRectangle(bounds, 6.0f);
    g.setColour(kBorderDim);
    g.drawRoundedRectangle(bounds, 6.0f, 1.0f);

    const auto inner = bounds.reduced(8.0f, 8.0f);
    g.setColour(kNeonPurple);
    if (mode == 0) {
        const float fb = state.getRawParameterValue("delayFeedback")->load();
        for (int i = 0; i < 6; ++i) {
            const float x = inner.getX() + (static_cast<float>(i) / 5.0f) * inner.getWidth();
            const float h = inner.getHeight() * std::pow(juce::jmax(0.2f, fb), static_cast<float>(i));
            g.fillRoundedRectangle(x, inner.getBottom() - h, 6.0f, h, 2.0f);
        }
    } else {
        const float mix = state.getRawParameterValue(mode == 1 ? "reverbMix" : "drive")->load();
        juce::Path p;
        p.startNewSubPath(inner.getX(), inner.getBottom());
        p.quadraticTo(inner.getCentreX(), inner.getBottom() - inner.getHeight() * (0.2f + mix * 0.8f),
                      inner.getRight(), inner.getBottom());
        g.strokePath(p, juce::PathStrokeType(2.0f));
    }
}

void VuMeterComponent::setLevel(float newLevel) {
    level = juce::jlimit(0.0f, 1.0f, newLevel);
    repaint();
}

void VuMeterComponent::paint(juce::Graphics& g) {
    auto bounds = getLocalBounds().toFloat().reduced(1.0f);
    g.setColour(juce::Colour::fromRGB(12, 9, 23));
    g.fillRoundedRectangle(bounds, 4.0f);
    const float h = bounds.getHeight() * level;
    g.setColour(kNeonGlow);
    g.fillRoundedRectangle(bounds.getX() + 2.0f, bounds.getBottom() - h, bounds.getWidth() - 4.0f, h, 3.0f);
}

// ============================================================================
// PresetBrowserComponent (поддержка 50+ ваншотов и таблиц Serum)
// ============================================================================
PresetBrowserComponent::PresetBrowserComponent(PluginProcessor& proc) : processor(proc) {
    addAndMakeVisible(searchBox);
    searchBox.setTextToShowWhenEmpty("Search presets / oneshots...", kTextMuted);
    searchBox.onTextChange = [this] { rebuildRows(); };

    addAndMakeVisible(importFolderBtn);
    importFolderBtn.setColour(juce::TextButton::buttonColourId, kNeonPurple.withAlpha(0.3f));
    importFolderBtn.onClick = [this] {
        fileChooser = std::make_unique<juce::FileChooser>("Select Folder with One-Shots",
                                                          juce::File::getSpecialLocation(juce::File::userDesktopDirectory));
        fileChooser->launchAsync(juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectDirectories,
                                 [this](const juce::FileChooser& fc) {
                                     auto dir = fc.getResult();
                                     if (dir.isDirectory()) {
                                         processor.importFolderToOneShots(dir);
                                         refreshList();
                                     }
                                 });
    };

    addAndMakeVisible(rescanBtn);
    rescanBtn.onClick = [this] {
        processor.rescanSoundBank();
        refreshList();
    };

    addAndMakeVisible(listBox);
    listBox.setModel(this);
    listBox.setRowHeight(22);

    refreshList();
}

PresetBrowserComponent::~PresetBrowserComponent() {
    listBox.setModel(nullptr);
}

void PresetBrowserComponent::refreshList() {
    rebuildRows();
}

void PresetBrowserComponent::rebuildRows() {
    rows.clear();
    const auto query = searchBox.getText().trim().toLowerCase();
    const auto& bank = processor.getSoundBank();

    juce::String lastCategory;
    for (int i = 0; i < static_cast<int>(bank.size()); ++i) {
        const auto& item = bank[static_cast<std::size_t>(i)];
        if (query.isNotEmpty() && !item.name.toLowerCase().contains(query))
            continue;

        if (item.category != lastCategory) {
            lastCategory = item.category;
            RowItem catRow;
            catRow.isCategory = true;
            catRow.label = lastCategory;
            rows.push_back(std::move(catRow));
        }

        RowItem row;
        row.isCategory = false;
        row.label = item.name;
        row.bankIndex = i;
        rows.push_back(std::move(row));
    }
    listBox.updateContent();
    repaint();
}

int PresetBrowserComponent::getNumRows() {
    return static_cast<int>(rows.size());
}

void PresetBrowserComponent::paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool) {
    if (rowNumber < 0 || rowNumber >= static_cast<int>(rows.size()))
        return;

    const auto& row = rows[static_cast<std::size_t>(rowNumber)];
    if (row.isCategory) {
        g.setColour(kNeonPurple.withAlpha(0.18f));
        g.fillRect(0, 0, width, height);
        g.setColour(kNeonGlow);
        g.setFont(juce::Font(11.0f, juce::Font::bold));
        g.drawText(row.label, 8, 0, width - 16, height, juce::Justification::centredLeft, true);
        return;
    }

    const bool isActive = (row.bankIndex == currentBankIndex);
    if (isActive) {
        g.setColour(kNeonPurple.withAlpha(0.38f));
        g.fillRoundedRectangle(2.0f, 1.0f, static_cast<float>(width - 4), static_cast<float>(height - 2), 4.0f);
    }

    g.setColour(isActive ? juce::Colours::white : kTextMain);
    g.setFont(juce::Font(12.5f, isActive ? juce::Font::bold : juce::Font::plain));
    g.drawText(row.label, 12, 0, width - 18, height, juce::Justification::centredLeft, true);
}

void PresetBrowserComponent::listBoxItemClicked(int rowNumber, const juce::MouseEvent&) {
    if (rowNumber < 0 || rowNumber >= static_cast<int>(rows.size()))
        return;
    const auto& row = rows[static_cast<std::size_t>(rowNumber)];
    if (!row.isCategory && row.bankIndex >= 0)
        selectIndex(row.bankIndex);
}
void PresetBrowserComponent::selectNext() {
    const auto& bank = processor.getSoundBank();
    if (bank.empty()) return;
    selectIndex((currentBankIndex + 1) % static_cast<int>(bank.size()));
}

void PresetBrowserComponent::selectPrevious() {
    const auto& bank = processor.getSoundBank();
    if (bank.empty()) return;
    const int n = static_cast<int>(bank.size());
    selectIndex((currentBankIndex - 1 + n) % n);
}

juce::String PresetBrowserComponent::getCurrentPresetName() const {
    const auto& bank = processor.getSoundBank();
    if (currentBankIndex >= 0 && currentBankIndex < static_cast<int>(bank.size()))
        return bank[static_cast<std::size_t>(currentBankIndex)].name;
    return "444.1 hz Init";
}

void PresetBrowserComponent::resized() {
    auto r = getLocalBounds().reduced(6);
    searchBox.setBounds(r.removeFromTop(24));
    r.removeFromTop(4);
    auto btnRow = r.removeFromTop(22);
    importFolderBtn.setBounds(btnRow.removeFromLeft(btnRow.getWidth() * 68 / 100));
    btnRow.removeFromLeft(4);
    rescanBtn.setBounds(btnRow);
    r.removeFromTop(4);
    listBox.setBounds(r);
}

void PresetBrowserComponent::paint(juce::Graphics& g) {
    g.setColour(kCardBg);
    g.fillRoundedRectangle(getLocalBounds().toFloat(), 8.0f);
    g.setColour(kBorderDim);
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(0.5f), 8.0f, 1.0f);
}

// ============================================================================
// PluginEditor (конструктор и все рабочие кнопки)
// ============================================================================
PluginEditor::PluginEditor(PluginProcessor& p)
    : AudioProcessorEditor(&p),
      processor(p),
      presetBrowser(p),
      osc1Display(p.valueTreeState(), "osc1", "", false),
      osc2Display(p.valueTreeState(), "osc2", "osc2Level", true),
      filterDisplay(p.valueTreeState()),
      envDisplay(p.valueTreeState()),
      fxCurve1(p.valueTreeState(), 0),
      fxCurve2(p.valueTreeState(), 1) {
    setLookAndFeel(&lookAndFeel);
    auto& apvts = processor.valueTreeState();

    // Верхние вкладки: MAIN / FX / MATRIX / PRESETS
    for (auto* btn : {&tabMain, &tabFx, &tabMatrix, &tabPresets}) {
        addAndMakeVisible(*btn);
        btn->setClickingTogglesState(false);
    }
    tabMain.onClick = [this] { activeTopTab = 0; updateTopTabs(); };
    tabFx.onClick = [this] { activeTopTab = 1; updateTopTabs(); };
    tabMatrix.onClick = [this] { activeTopTab = 2; updateTopTabs(); };
    tabPresets.onClick = [this] { activeTopTab = 3; updateTopTabs(); };

    // Переключение пресетов/ваншотов < и > + кнопка загрузки WAV/Serum
    addAndMakeVisible(prevPresetBtn);
    addAndMakeVisible(nextPresetBtn);
    addAndMakeVisible(loadWavBtn);
    addAndMakeVisible(presetNameDisplay);

    prevPresetBtn.onClick = [this] { presetBrowser.selectPrevious(); };
    nextPresetBtn.onClick = [this] { presetBrowser.selectNext(); };
    loadWavBtn.setColour(juce::TextButton::buttonColourId, kNeonPurple.withAlpha(0.35f));
    loadWavBtn.onClick = [this] {
        topFileChooser = std::make_unique<juce::FileChooser>(
            "Load One-Shot WAV or Serum Wavetable",
            juce::File::getSpecialLocation(juce::File::userDocumentsDirectory),
            "*.wav;*.aif;*.aiff;*.flac");
        topFileChooser->launchAsync(juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                                    [this](const juce::FileChooser& fc) {
                                        auto file = fc.getResult();
                                        if (file.existsAsFile() && processor.loadExternalAudioFile(file, false)) {
                                            presetNameDisplay.setText(file.getFileNameWithoutExtension(), juce::dontSendNotification);
                                            updatePolyMonoButtons();
                                        }
                                    });
    };

    presetNameDisplay.setJustificationType(juce::Justification::centred);
    presetNameDisplay.setFont(juce::Font(14.0f, juce::Font::bold));
    presetNameDisplay.setText(presetBrowser.getCurrentPresetName(), juce::dontSendNotification);

    addAndMakeVisible(presetBrowser);
    presetBrowser.onPresetSelected = [this](int, const juce::String& name) {
        presetNameDisplay.setText(name, juce::dontSendNotification);
        updatePolyMonoButtons();
    };

    // OSC 1 & 2
    addAndMakeVisible(osc1WaveBox);
    addAndMakeVisible(osc2WaveBox);
    osc1WaveBox.addItemList({"Sine", "Saw", "Square", "Triangle", "Serum WT"}, 1);
    osc2WaveBox.addItemList({"Sine", "Saw", "Square", "Triangle", "Serum WT"}, 1);
    osc1WaveAtt = std::make_unique<ComboAttachment>(apvts, "osc1", osc1WaveBox);
    osc2WaveAtt = std::make_unique<ComboAttachment>(apvts, "osc2", osc2WaveBox);
    addAndMakeVisible(osc1Display);
    addAndMakeVisible(osc2Display);

    setupKnob(osc1SubKnob, "sub", "SUB", "%", 0);
    setupKnob(osc1DetuneKnob, "detune", "DETUNE", " ct", 1);
    setupKnob(osc1MasterKnob, "wtPos", "WT POS", "%", 0);
    setupKnob(osc2LevelKnob, "osc2Level", "LEVEL", "%", 0);
    setupKnob(osc2DetuneKnob, "detune", "FINE", " ct", 1);
    setupKnob(osc2SubKnob, "sampleTune", "TUNE", " st", 1);

    // FILTER & VU
    addAndMakeVisible(filterDisplay);
    addAndMakeVisible(vuMeter);
    setupKnob(cutoffKnob, "cutoff", "CUTOFF", " Hz", 0, true);
    setupKnob(resKnob, "resonance", "RES", "%", 0);
    setupKnob(filterMasterKnob, "master", "OUT", " dB", 2);

    // ENVELOPE
    addAndMakeVisible(envDisplay);
    for (auto* b : {&envBtnA, &envBtnD, &envBtnS, &envBtnR}) addAndMakeVisible(*b);
    setupKnob(attackKnob, "attack", "ATK", " s", 2);
    setupKnob(decayKnob, "decay", "DEC", " s", 2);
    setupKnob(sustainKnob, "sustain", "SUS", "%", 0);
    setupKnob(releaseKnob, "release", "REL", " s", 2);

    // LFO & MATRIX
    addAndMakeVisible(lfoDisplay);
    addAndMakeVisible(lfoBtn1);
    addAndMakeVisible(lfoBtn2);
    addAndMakeVisible(lfoBtn3);
    lfoBtn1.onClick = [this] { updateLfoButtons(0); };
    lfoBtn2.onClick = [this] { updateLfoButtons(1); };
    lfoBtn3.onClick = [this] { updateLfoButtons(2); };

    addAndMakeVisible(lfoShapeBox);
    lfoShapeBox.addItemList({"Triangle", "Sine", "Saw", "Square"}, 1);
    lfoShapeAtt = std::make_unique<ComboAttachment>(apvts, "lfo1Shape", lfoShapeBox);
    lfoShapeBox.onChange = [this] { lfoDisplay.setShape(lfoShapeBox.getSelectedItemIndex()); };

    setupKnob(lfoRateKnob, "lfo1Rate", "RATE", " Hz", 2);
    setupKnob(lfoCutoffKnob, "lfo1Cutoff", "-> CUT", "%", 0);
    setupKnob(lfoPitchKnob, "lfo1Pitch", "-> PITCH", "%", 0);
    setupKnob(lfoWtKnob, "lfo1Wt", "-> WT", "%", 0);

    // POLY / MONO / 1-SHOT
    addAndMakeVisible(polyBtn);
    addAndMakeVisible(monoBtn);
    addAndMakeVisible(oneShotToggleBtn);

    polyBtn.onClick = [this] {
        if (auto* param = processor.valueTreeState().getParameter("monoMode"))
            param->setValueNotifyingHost(0.0f);
        updatePolyMonoButtons();
    };
    monoBtn.onClick = [this] {
        if (auto* param = processor.valueTreeState().getParameter("monoMode"))
            param->setValueNotifyingHost(1.0f);
        updatePolyMonoButtons();
    };
    oneShotToggleBtn.onClick = [this] {
        const bool cur = processor.valueTreeState().getRawParameterValue("sampleMode")->load() > 0.5f;
        if (auto* param = processor.valueTreeState().getParameter("sampleMode"))
            param->setValueNotifyingHost(cur ? 0.0f : 1.0f);
        updatePolyMonoButtons();
    };

    setupKnob(glideKnob, "glide", "GLIDE", " s", 2);
    setupKnob(sampleStartKnob, "sampleStart", "START", "%", 0);
    setupKnob(sampleTuneKnob, "sampleTune", "PITCH", " st", 1);

    // FX RACK
    addAndMakeVisible(fxDelayTab);
    addAndMakeVisible(fxReverbTab);
    addAndMakeVisible(fxMasterTab);
    fxDelayTab.onClick = [this] { activeFxTab = 0; updateFxTabVisibility(); };
    fxReverbTab.onClick = [this] { activeFxTab = 1; updateFxTabVisibility(); };
    fxMasterTab.onClick = [this] { activeFxTab = 2; updateFxTabVisibility(); };

    addAndMakeVisible(fxCurve1);
    addAndMakeVisible(fxCurve2);

    setupKnob(delayMixKnob, "delayMix", "DLY MIX", "%", 0);
    setupKnob(delayTimeKnob, "delayTime", "TIME", " s", 2);
    setupKnob(delayFeedbackKnob, "delayFeedback", "FDBK", "%", 0);
    setupKnob(reverbMixKnob, "reverbMix", "REV MIX", "%", 0);
    setupKnob(driveKnob, "drive", "DRIVE", "%", 0);
    setupKnob(masterGainKnob, "master", "MASTER", "", 2);

    updateTopTabs();
    updateFxTabVisibility();
    updatePolyMonoButtons();
    updateLfoButtons(0);

    setSize(980, 620);
    startTimerHz(30);
}

PluginEditor::~PluginEditor() {
    stopTimer();
    setLookAndFeel(nullptr);
}

void PluginEditor::setupKnob(KnobUnit& unit, const juce::String& paramId, const juce::String& title,
                             const juce::String& suffix, int decimals, bool isHz) {
    unit.suffix = suffix;
    unit.decimals = decimals;
    unit.isHz = isHz;

    addAndMakeVisible(unit.slider);
    unit.slider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    unit.slider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    unit.slider.onValueChange = [this, &unit] { updateValueLabel(unit); };

    addAndMakeVisible(unit.titleLabel);
    unit.titleLabel.setText(title, juce::dontSendNotification);
    unit.titleLabel.setJustificationType(juce::Justification::centred);
    unit.titleLabel.setFont(juce::Font(10.5f, juce::Font::bold));
    unit.titleLabel.setColour(juce::Label::textColourId, kTextMuted);

    addAndMakeVisible(unit.valueLabel);
    unit.valueLabel.setJustificationType(juce::Justification::centred);
    unit.valueLabel.setFont(juce::Font(10.5f));
    unit.valueLabel.setColour(juce::Label::textColourId, kTextMain);

    unit.attachment = std::make_unique<SliderAttachment>(processor.valueTreeState(), paramId, unit.slider);
    updateValueLabel(unit);
}
void PluginEditor::updateValueLabel(KnobUnit& unit) {
    const double val = unit.slider.getValue();
    if (unit.suffix == "%")
        unit.valueLabel.setText(juce::String(static_cast<int>(std::round(val * 100.0))) + "%", juce::dontSendNotification);
    else
        unit.valueLabel.setText(juce::String(val, unit.decimals) + unit.suffix, juce::dontSendNotification);
}

void PluginEditor::updatePolyMonoButtons() {
    const bool isMono = processor.valueTreeState().getRawParameterValue("monoMode")->load() > 0.5f;
    const bool isSample = processor.valueTreeState().getRawParameterValue("sampleMode")->load() > 0.5f;

    polyBtn.setColour(juce::TextButton::buttonColourId, !isMono ? kNeonPurple : kCardHeader);
    monoBtn.setColour(juce::TextButton::buttonColourId, isMono ? kNeonPurple : kCardHeader);
    oneShotToggleBtn.setColour(juce::TextButton::buttonColourId, isSample ? kNeonPurple : kCardHeader);
}

void PluginEditor::updateLfoButtons(int activeIdx) {
    activeLfoSlot = activeIdx;
    lfoBtn1.setColour(juce::TextButton::buttonColourId, activeIdx == 0 ? kNeonPurple : kCardHeader);
    lfoBtn2.setColour(juce::TextButton::buttonColourId, activeIdx == 1 ? kNeonPurple : kCardHeader);
    lfoBtn3.setColour(juce::TextButton::buttonColourId, activeIdx == 2 ? kNeonPurple : kCardHeader);
    repaint();
}

void PluginEditor::updateTopTabs() {
    tabMain.setColour(juce::TextButton::buttonColourId, activeTopTab == 0 ? kNeonPurple : kCardHeader);
    tabFx.setColour(juce::TextButton::buttonColourId, activeTopTab == 1 ? kNeonPurple : kCardHeader);
    tabMatrix.setColour(juce::TextButton::buttonColourId, activeTopTab == 2 ? kNeonPurple : kCardHeader);
    tabPresets.setColour(juce::TextButton::buttonColourId, activeTopTab == 3 ? kNeonPurple : kCardHeader);
    resized();
    repaint();
}

void PluginEditor::updateFxTabVisibility() {
    fxDelayTab.setColour(juce::TextButton::buttonColourId, activeFxTab == 0 ? kNeonPurple : kCardHeader);
    fxReverbTab.setColour(juce::TextButton::buttonColourId, activeFxTab == 1 ? kNeonPurple : kCardHeader);
    fxMasterTab.setColour(juce::TextButton::buttonColourId, activeFxTab == 2 ? kNeonPurple : kCardHeader);
    fxCurve1.setMode(activeFxTab);
    fxCurve2.setMode(activeFxTab == 0 ? 1 : 2);
    repaint();
}

void PluginEditor::timerCallback() {
    vuMeter.setLevel(processor.getOutputLevel());
    osc1Display.repaint();
    osc2Display.repaint();
    filterDisplay.repaint();
    envDisplay.repaint();
}

void PluginEditor::layoutKnobRow(std::vector<KnobUnit*> knobs, juce::Rectangle<int> area) {
    if (knobs.empty()) return;
    const int w = area.getWidth() / static_cast<int>(knobs.size());
    for (auto* k : knobs) {
        auto cell = area.removeFromLeft(w).reduced(2);
        k->titleLabel.setBounds(cell.removeFromTop(14));
        k->valueLabel.setBounds(cell.removeFromBottom(14));
        k->slider.setBounds(cell);
    }
}

void PluginEditor::drawCardFrame(juce::Graphics& g, juce::Rectangle<float> bounds, const juce::String& title, bool activeGlow) {
    g.setColour(kCardBg);
    g.fillRoundedRectangle(bounds, 8.0f);
    g.setColour(activeGlow ? kBorderBright : kBorderDim);
    g.drawRoundedRectangle(bounds.reduced(0.5f), 8.0f, 1.0f);
    g.setColour(kNeonGlow);
    g.setFont(juce::Font(11.5f, juce::Font::bold));
    g.drawText(title, bounds.toNearestInt().reduced(10, 4).removeFromTop(18), juce::Justification::centredLeft, true);
}

void PluginEditor::paint(juce::Graphics& g) {
    g.fillAll(kBgDeep);
    auto r = getLocalBounds().toFloat().reduced(8.0f);
    r.removeFromTop(42.0f);

    if (activeTopTab == 3) {
        drawCardFrame(g, r, "SOUND BANK / ONE-SHOTS / SERUM TABLES", true);
        return;
    }

    auto left = r.removeFromLeft(230.0f);
    r.removeFromLeft(8.0f);
    drawCardFrame(g, left, "BROWSER", false);

    auto bottom = r.removeFromBottom(145.0f);
    r.removeFromBottom(8.0f);

    auto topHalf = r.removeFromTop(r.getHeight() * 0.52f);
    r.removeFromTop(8.0f);

    const float colW = (topHalf.getWidth() - 16.0f) / 3.0f;
    drawCardFrame(g, topHalf.removeFromLeft(colW), "OSC 1 / SERUM WT", activeTopTab == 0);
    topHalf.removeFromLeft(8.0f);
    drawCardFrame(g, topHalf.removeFromLeft(colW), "OSC 2", activeTopTab == 0);
    topHalf.removeFromLeft(8.0f);
    drawCardFrame(g, topHalf, "FILTER & OUT", activeTopTab == 0);

    auto midLeft = r.removeFromLeft(r.getWidth() * 0.45f);
    r.removeFromLeft(8.0f);
    drawCardFrame(g, midLeft, "ENVELOPE (ADSR)", activeTopTab == 0);
    drawCardFrame(g, r, activeTopTab == 2 ? "MATRIX MODULATION (ACTIVE)" : "LFO / VOICE / 1-SHOT", activeTopTab == 2);

    drawCardFrame(g, bottom, activeTopTab == 1 ? "FX RACK (ACTIVE)" : "FX RACK", activeTopTab == 1);
}

void PluginEditor::resized() {
    auto area = getLocalBounds().reduced(8);

    auto topBar = area.removeFromTop(34);
    tabMain.setBounds(topBar.removeFromLeft(66).reduced(2));
    tabFx.setBounds(topBar.removeFromLeft(56).reduced(2));
    tabMatrix.setBounds(topBar.removeFromLeft(74).reduced(2));
    tabPresets.setBounds(topBar.removeFromLeft(78).reduced(2));
    topBar.removeFromLeft(8);

    prevPresetBtn.setBounds(topBar.removeFromLeft(28).reduced(2));
    nextPresetBtn.setBounds(topBar.removeFromLeft(28).reduced(2));
    presetNameDisplay.setBounds(topBar.removeFromLeft(250).reduced(2));
    loadWavBtn.setBounds(topBar.removeFromRight(150).reduced(2));

    area.removeFromTop(8);

    if (activeTopTab == 3) {
        presetBrowser.setBounds(area.reduced(8, 24));
        return;
    }

    auto left = area.removeFromLeft(230);
    presetBrowser.setBounds(left.reduced(6, 22));
    area.removeFromLeft(8);

    auto bottom = area.removeFromBottom(145).reduced(8, 22);
    auto fxTabs = bottom.removeFromLeft(110);
    fxDelayTab.setBounds(fxTabs.removeFromTop(28).reduced(2));
    fxReverbTab.setBounds(fxTabs.removeFromTop(28).reduced(2));
    fxMasterTab.setBounds(fxTabs.removeFromTop(28).reduced(2));
    bottom.removeFromLeft(8);

    fxCurve1.setBounds(bottom.removeFromLeft(130).reduced(2));
    fxCurve2.setBounds(bottom.removeFromLeft(130).reduced(2));
    bottom.removeFromLeft(8);
    layoutKnobRow({&delayMixKnob, &delayTimeKnob, &delayFeedbackKnob, &reverbMixKnob, &driveKnob, &masterGainKnob}, bottom);

    area.removeFromBottom(8);

    auto topHalf = area.removeFromTop(area.getHeight() * 52 / 100);
    const int colW = (topHalf.getWidth() - 16) / 3;

    auto osc1Area = topHalf.removeFromLeft(colW).reduced(8, 22);
    osc1WaveBox.setBounds(osc1Area.removeFromTop(22));
    osc1Area.removeFromTop(4);
    osc1Display.setBounds(osc1Area.removeFromTop(68));
    layoutKnobRow({&osc1SubKnob, &osc1DetuneKnob, &osc1MasterKnob}, osc1Area);

    topHalf.removeFromLeft(8);
    auto osc2Area = topHalf.removeFromLeft(colW).reduced(8, 22);
    osc2WaveBox.setBounds(osc2Area.removeFromTop(22));
    osc2Area.removeFromTop(4);
    osc2Display.setBounds(osc2Area.removeFromTop(68));
    layoutKnobRow({&osc2LevelKnob, &osc2DetuneKnob, &osc2SubKnob}, osc2Area);

    topHalf.removeFromLeft(8);
    auto filtArea = topHalf.reduced(8, 22);
    vuMeter.setBounds(filtArea.removeFromRight(16));
    filtArea.removeFromRight(6);
    filterDisplay.setBounds(filtArea.removeFromTop(94));
    layoutKnobRow({&cutoffKnob, &resKnob, &filterMasterKnob}, filtArea);

    area.removeFromTop(8);

    auto envArea = area.removeFromLeft(area.getWidth() * 45 / 100).reduced(8, 22);
    auto envBtns = envArea.removeFromTop(20);
    for (auto* b : {&envBtnA, &envBtnD, &envBtnS, &envBtnR})
        b->setBounds(envBtns.removeFromLeft(28).reduced(1));
    envDisplay.setBounds(envArea.removeFromTop(64));
    layoutKnobRow({&attackKnob, &decayKnob, &sustainKnob, &releaseKnob}, envArea);

    area.removeFromLeft(8);
    auto modArea = area.reduced(8, 22);
    auto modTop = modArea.removeFromTop(22);
    lfoBtn1.setBounds(modTop.removeFromLeft(24).reduced(1));
    lfoBtn2.setBounds(modTop.removeFromLeft(24).reduced(1));
    lfoBtn3.setBounds(modTop.removeFromLeft(24).reduced(1));
    modTop.removeFromLeft(4);
    lfoShapeBox.setBounds(modTop.removeFromLeft(95));
    modTop.removeFromLeft(6);
    polyBtn.setBounds(modTop.removeFromLeft(48).reduced(1));
    monoBtn.setBounds(modTop.removeFromLeft(48).reduced(1));
    oneShotToggleBtn.setBounds(modTop.removeFromLeft(58).reduced(1));

    modArea.removeFromTop(4);
    auto lfoLeft = modArea.removeFromLeft(110);
    lfoDisplay.setBounds(lfoLeft);
    layoutKnobRow({&lfoRateKnob, &lfoCutoffKnob, &lfoPitchKnob, &lfoWtKnob, &glideKnob, &sampleStartKnob}, modArea);
}
