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

    g.setColour(juce::Colour::fromRGBA(160, 120, 255, 20));
    g.drawHorizontalLine(static_cast<int>(bounds.getCentreY()), bounds.getX() + 4.0f, bounds.getRight() - 4.0f);
    for (int i = 1; i < 4; ++i) {
        const float gx = bounds.getX() + bounds.getWidth() * (static_cast<float>(i) / 4.0f);
        g.drawVerticalLine(static_cast<int>(gx), bounds.getY() + 4.0f, bounds.getBottom() - 4.0f);
    }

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
    const int steps = 140;
    const float cycles = secondary ? 3.0f : 2.0f;

    for (int i = 0; i <= steps; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(steps);
        const float phase = std::fmod(t * cycles, 1.0f);
        float sample = 0.0f;
        switch (waveform) {
            case 0: sample = std::sin(phase * juce::MathConstants<float>::twoPi); break;
            case 1: sample = 2.0f * phase - 1.0f; break;
            case 2: sample = phase < 0.5f ? 1.0f : -1.0f; break;
            case 3:
            default: sample = 1.0f - 4.0f * std::abs(phase - 0.5f); break;
        }
        const float px = inner.getX() + t * inner.getWidth();
        const float py = midY - sample * halfH;
        if (i == 0) wavePath.startNewSubPath(px, py);
        else wavePath.lineTo(px, py);
    }

    juce::Path fillPath(wavePath);
    fillPath.lineTo(inner.getRight(), midY);
    fillPath.lineTo(inner.getX(), midY);
    fillPath.closeSubPath();

    juce::ColourGradient grad(kNeonPurple.withAlpha(0.36f), inner.getX(), inner.getY(),
                              kNeonPurple.withAlpha(0.03f), inner.getX(), inner.getBottom(), false);
    g.setGradientFill(grad);
    g.fillPath(fillPath);

    g.setColour(kNeonPurple.withAlpha(0.35f));
    g.strokePath(wavePath, juce::PathStrokeType(4.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    g.setColour(kNeonGlow);
    g.strokePath(wavePath, juce::PathStrokeType(1.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}
// ============================================================================
// FilterDisplay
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

    const float normCut = juce::jlimit(0.05f, 0.95f,
                                       std::log(cutoff / 40.0f) / std::log(20000.0f / 40.0f));

    const auto inner = bounds.reduced(8.0f, 10.0f);
    const float passY = inner.getY() + inner.getHeight() * 0.34f;
    const float floorY = inner.getBottom() - 2.0f;
    const float cutX = inner.getX() + normCut * inner.getWidth();
    const float peakY = juce::jmax(inner.getY() + 3.0f, passY - res * inner.getHeight() * 0.32f);

    juce::Path curve;
    const int steps = 100;
    for (int i = 0; i <= steps; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(steps);
        const float x = inner.getX() + t * inner.getWidth();
        const float ratio = (t + 0.001f) / normCut;

        float mag = 1.0f / std::sqrt(1.0f + std::pow(ratio, 6.0f));
        const float dist = (t - normCut) * 14.0f;
        const float bump = res * 0.95f * std::exp(-dist * dist);
        const float total = mag + bump;

        float y = juce::jmap(total, 0.0f, 1.0f, floorY, passY);
        y = juce::jlimit(inner.getY() + 2.0f, floorY, y);

        if (i == 0) curve.startNewSubPath(x, y);
        else curve.lineTo(x, y);
    }

    juce::Path fill(curve);
    fill.lineTo(inner.getRight(), floorY);
    fill.lineTo(inner.getX(), floorY);
    fill.closeSubPath();

    juce::ColourGradient grad(kNeonPurple.withAlpha(0.38f), cutX, peakY,
                              kNeonPurple.withAlpha(0.03f), cutX, floorY, false);
    g.setGradientFill(grad);
    g.fillPath(fill);

    g.setColour(kNeonPurple.withAlpha(0.35f));
    g.strokePath(curve, juce::PathStrokeType(4.0f));
    g.setColour(kNeonGlow);
    g.strokePath(curve, juce::PathStrokeType(1.8f));
}

// ============================================================================
// EnvelopeDisplay
// ============================================================================
EnvelopeDisplay::EnvelopeDisplay(juce::AudioProcessorValueTreeState& apvts) : state(apvts) {}

void EnvelopeDisplay::paint(juce::Graphics& g) {
    auto bounds = getLocalBounds().toFloat().reduced(1.0f);
    g.setColour(juce::Colour::fromRGB(12, 9, 23));
    g.fillRoundedRectangle(bounds, 6.0f);
    g.setColour(kBorderDim);
    g.drawRoundedRectangle(bounds, 6.0f, 1.0f);

    const float att = state.getRawParameterValue("attack")->load();
    const float dec = state.getRawParameterValue("decay")->load();
    const float sus = state.getRawParameterValue("sustain")->load();
    const float rel = state.getRawParameterValue("release")->load();

    const auto inner = bounds.reduced(10.0f, 10.0f);
    const float w = inner.getWidth();
    const float baseY = inner.getBottom();
    const float topY = inner.getY() + 3.0f;

    const float aNorm = std::pow(juce::jlimit(0.0f, 1.0f, att / 5.0f), 0.35f);
    const float dNorm = std::pow(juce::jlimit(0.0f, 1.0f, dec / 5.0f), 0.35f);
    const float rNorm = std::pow(juce::jlimit(0.0f, 1.0f, rel / 8.0f), 0.35f);

    const float p0x = inner.getX();
    const float p1x = p0x + juce::jmax(10.0f, aNorm * w * 0.28f);
    const float p2x = p1x + juce::jmax(14.0f, dNorm * w * 0.28f);
    const float p3x = inner.getRight() - juce::jmax(16.0f, rNorm * w * 0.30f);
    const float p4x = inner.getRight();

    const float susY = juce::jmap(sus, 0.0f, 1.0f, baseY, topY);

    juce::Path envPath;
    envPath.startNewSubPath(p0x, baseY);
    envPath.lineTo(p1x, topY);
    envPath.lineTo(p2x, susY);
    envPath.lineTo(p3x, susY);
    envPath.lineTo(p4x, baseY);

    juce::Path fill(envPath);
    fill.closeSubPath();

    juce::ColourGradient grad(kNeonPurple.withAlpha(0.36f), p1x, topY,
                              kNeonPurple.withAlpha(0.03f), p1x, baseY, false);
    g.setGradientFill(grad);
    g.fillPath(fill);

    g.setColour(kNeonGlow);
    g.strokePath(envPath, juce::PathStrokeType(1.8f));

    const std::array<juce::Point<float>, 5> pts = {{
        {p0x, baseY}, {p1x, topY}, {p2x, susY}, {p3x, susY}, {p4x, baseY}
    }};
    for (const auto& pt : pts) {
        g.setColour(kNeonPurple.withAlpha(0.45f));
        g.fillEllipse(pt.x - 5.0f, pt.y - 5.0f, 10.0f, 10.0f);
        g.setColour(juce::Colours::white);
        g.fillEllipse(pt.x - 2.5f, pt.y - 2.5f, 5.0f, 5.0f);
    }
}

// ============================================================================
// LfoDisplay
// ============================================================================
void LfoDisplay::paint(juce::Graphics& g) {
    auto bounds = getLocalBounds().toFloat().reduced(1.0f);
    g.setColour(juce::Colour::fromRGB(12, 9, 23));
    g.fillRoundedRectangle(bounds, 6.0f);
    g.setColour(kBorderDim);
    g.drawRoundedRectangle(bounds, 6.0f, 1.0f);

    const auto inner = bounds.reduced(10.0f, 10.0f);
    const float w = inner.getWidth();
    const float baseY = inner.getBottom();
    const float topY = inner.getY() + 3.0f;

    juce::Path p;
    if (shape == 0) {
        p.startNewSubPath(inner.getX(), baseY);
        p.lineTo(inner.getCentreX(), topY);
        p.lineTo(inner.getRight(), baseY);
    } else if (shape == 1) {
        for (int i = 0; i <= 60; ++i) {
            const float t = static_cast<float>(i) / 60.0f;
            const float v = 0.5f - 0.5f * std::cos(t * juce::MathConstants<float>::twoPi);
            const float x = inner.getX() + t * w;
            const float y = juce::jmap(v, 0.0f, 1.0f, baseY, topY);
            if (i == 0) p.startNewSubPath(x, y); else p.lineTo(x, y);
        }
    } else if (shape == 2) {
        p.startNewSubPath(inner.getX(), baseY);
        p.lineTo(inner.getRight(), topY);
        p.lineTo(inner.getRight(), baseY);
    } else {
        p.startNewSubPath(inner.getX(), topY);
        p.lineTo(inner.getCentreX(), topY);
        p.lineTo(inner.getCentreX(), baseY);
        p.lineTo(inner.getRight(), baseY);
    }

    juce::Path fill(p);
    fill.lineTo(inner.getRight(), baseY);
    fill.lineTo(inner.getX(), baseY);
    fill.closeSubPath();

    juce::ColourGradient grad(kNeonPurple.withAlpha(0.35f), inner.getCentreX(), topY,
                              kNeonPurple.withAlpha(0.03f), inner.getCentreX(), baseY, false);
    g.setGradientFill(grad);
    g.fillPath(fill);

    g.setColour(kNeonGlow);
    g.strokePath(p, juce::PathStrokeType(1.8f));

    g.setColour(juce::Colours::white);
    g.fillEllipse(inner.getCentreX() - 2.5f, (shape == 0 || shape == 1 ? topY : inner.getCentreY()) - 2.5f, 5.0f, 5.0f);
}

// ============================================================================
// FxCurveDisplay
// ============================================================================
FxCurveDisplay::FxCurveDisplay(juce::AudioProcessorValueTreeState& apvts, int m) : state(apvts), mode(m) {}

void FxCurveDisplay::paint(juce::Graphics& g) {
    auto bounds = getLocalBounds().toFloat().reduced(1.0f);
    g.setColour(juce::Colour::fromRGB(12, 9, 23));
    g.fillRoundedRectangle(bounds, 5.0f);
    g.setColour(kBorderDim);
    g.drawRoundedRectangle(bounds, 5.0f, 1.0f);

    const auto inner = bounds.reduced(6.0f, 6.0f);
    juce::Path p;

    if (mode == 0) {
        const float mix = state.getRawParameterValue("delayMix")->load();
        const float fb = state.getRawParameterValue("delayFeedback")->load();
        const float time = state.getRawParameterValue("delayTime")->load();
        const float spacing = juce::jmap(time, 0.02f, 1.8f, 0.10f, 0.24f);

        for (int tap = 0; tap < 6; ++tap) {
            const float x = inner.getX() + (0.08f + tap * spacing) * inner.getWidth();
            if (x > inner.getRight()) break;
            const float amp = (0.25f + mix * 0.75f) * std::pow(juce::jmax(0.2f, fb), static_cast<float>(tap));
            const float topY = inner.getBottom() - amp * inner.getHeight();
            g.setColour(kNeonGlow.withAlpha(juce::jlimit(0.2f, 1.0f, amp + 0.25f)));
            g.drawLine(x, inner.getBottom(), x, topY, 2.2f);
        }
        return;
    }

    const float val = (mode == 1)
        ? state.getRawParameterValue("reverbMix")->load()
        : juce::jlimit(0.0f, 1.0f, state.getRawParameterValue("master")->load() / 1.5f);

    for (int i = 0; i <= 40; ++i) {
        const float t = static_cast<float>(i) / 40.0f;
        const float yNorm = (mode == 1)
            ? std::exp(-t * (4.2f - val * 2.6f)) * (0.3f + val * 0.7f)
            : std::tanh(t * (1.2f + val * 3.5f));
        const float x = inner.getX() + t * inner.getWidth();
        const float y = inner.getBottom() - yNorm * inner.getHeight();
        if (i == 0) p.startNewSubPath(x, y); else p.lineTo(x, y);
    }

    juce::Path fill(p);
    fill.lineTo(inner.getRight(), inner.getBottom());
    fill.lineTo(inner.getX(), inner.getBottom());
    fill.closeSubPath();
    g.setColour(kNeonPurple.withAlpha(0.25f));
    g.fillPath(fill);

    g.setColour(kNeonGlow);
    g.strokePath(p, juce::PathStrokeType(1.6f));
}
// ============================================================================
// VuMeterComponent
// ============================================================================
void VuMeterComponent::setLevel(float newLevel) {
    level = juce::jmax(newLevel, level * 0.86f);
    repaint();
}

void VuMeterComponent::paint(juce::Graphics& g) {
    auto bounds = getLocalBounds().toFloat().reduced(1.0f);
    g.setColour(juce::Colour::fromRGB(12, 9, 23));
    g.fillRoundedRectangle(bounds, 5.0f);
    g.setColour(kBorderDim);
    g.drawRoundedRectangle(bounds, 5.0f, 1.0f);

    const int segments = 26;
    const auto inner = bounds.reduced(3.0f, 5.0f);
    const float gap = 2.0f;
    const float segH = (inner.getHeight() - gap * (segments - 1)) / static_cast<float>(segments);

    const int activeCount = static_cast<int>(juce::jlimit(0.0f, 1.0f, level) * segments);
    for (int i = 0; i < segments; ++i) {
        const float sy = inner.getBottom() - (i + 1) * segH - i * gap;
        const bool lit = i < activeCount;
        if (lit) {
            g.setColour(i > segments - 4 ? juce::Colour::fromRGB(235, 110, 255) : kNeonPurple);
        } else {
            g.setColour(juce::Colour::fromRGB(28, 22, 46));
        }
        g.fillRoundedRectangle(inner.getX(), sy, inner.getWidth(), segH, 1.5f);
    }
}

// ============================================================================
// PresetBrowserComponent
// ============================================================================
PresetBrowserComponent::PresetBrowserComponent(PluginProcessor& proc) : processor(proc) {
    searchBox.setTextToShowWhenEmpty("Search presets...", kTextMuted);
    searchBox.setJustification(juce::Justification::centredLeft);
    searchBox.onTextChange = [this] { rebuildRows(); };
    addAndMakeVisible(searchBox);

    listBox.setModel(this);
    listBox.setRowHeight(24);
    listBox.setOutlineThickness(0);
    addAndMakeVisible(listBox);

    rebuildRows();
}

PresetBrowserComponent::~PresetBrowserComponent() {
    listBox.setModel(nullptr);
}

void PresetBrowserComponent::resized() {
    auto area = getLocalBounds().reduced(8, 8);
    area.removeFromTop(24);
    searchBox.setBounds(area.removeFromTop(26));
    area.removeFromTop(6);
    listBox.setBounds(area);
}

void PresetBrowserComponent::paint(juce::Graphics& g) {
    auto bounds = getLocalBounds().toFloat().reduced(0.5f);
    g.setColour(kCardBg);
    g.fillRoundedRectangle(bounds, 8.0f);
    g.setColour(kBorderDim);
    g.drawRoundedRectangle(bounds, 8.0f, 1.0f);

    g.setColour(kTextMain);
    g.setFont(juce::Font(13.5f, juce::Font::bold));
    g.drawText("PRESETS", 12, 8, getWidth() - 24, 20, juce::Justification::centredLeft);
}

void PresetBrowserComponent::rebuildRows() {
    rows.clear();
    const auto query = searchBox.getText().trim().toLowerCase();
    const auto& presets = hz444::factoryPresets();

    rows.push_back({true, "v  Wysa 444.1", -1});
    juce::String lastCat;

    for (int i = 0; i < static_cast<int>(presets.size()); ++i) {
        const auto& p = presets[static_cast<std::size_t>(i)];
        const juce::String name(p.name);
        const juce::String cat(p.category.empty() ? "Factory" : p.category);

        if (query.isNotEmpty() && !name.toLowerCase().contains(query) && !cat.toLowerCase().contains(query))
            continue;

        if (cat != lastCat) {
            rows.push_back({true, "    [Folder] " + cat, -1});
            lastCat = cat;
        }
        rows.push_back({false, "      444.1 - " + name, i});
    }
    listBox.updateContent();
    listBox.repaint();
}

int PresetBrowserComponent::getNumRows() {
    return static_cast<int>(rows.size());
}

void PresetBrowserComponent::paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool) {
    if (rowNumber < 0 || rowNumber >= static_cast<int>(rows.size())) return;
    const auto& row = rows[static_cast<std::size_t>(rowNumber)];

    const bool isSelectedPreset = (!row.isCategory && row.presetIndex == currentPresetIndex);
    if (isSelectedPreset) {
        g.setColour(kNeonPurple.withAlpha(0.28f));
        g.fillRoundedRectangle(2.0f, 1.0f, static_cast<float>(width - 4), static_cast<float>(height - 2), 4.0f);
        g.setColour(kNeonGlow);
        g.fillRect(2, 3, 3, height - 6);
    }

    g.setColour(row.isCategory ? kTextMuted : (isSelectedPreset ? juce::Colours::white : kTextMain));
    g.setFont(juce::Font(12.5f, row.isCategory ? juce::Font::bold : juce::Font::plain));
    g.drawText(row.label, 6, 0, width - 12, height, juce::Justification::centredLeft, true);
}

void PresetBrowserComponent::listBoxItemClicked(int rowNumber, const juce::MouseEvent&) {
    if (rowNumber < 0 || rowNumber >= static_cast<int>(rows.size())) return;
    const auto& row = rows[static_cast<std::size_t>(rowNumber)];
    if (!row.isCategory && row.presetIndex >= 0) {
        selectIndex(row.presetIndex);
    }
}

void PresetBrowserComponent::selectIndex(int presetIndex) {
    const auto& presets = hz444::factoryPresets();
    if (presets.empty()) return;
    currentPresetIndex = juce::jlimit(0, static_cast<int>(presets.size()) - 1, presetIndex);
    processor.loadFactoryPreset(currentPresetIndex);
    listBox.repaint();
    if (onPresetSelected)
        onPresetSelected(currentPresetIndex, getCurrentPresetName());
}

void PresetBrowserComponent::selectNext() {
    const int total = static_cast<int>(hz444::factoryPresets().size());
    if (total > 0) selectIndex((currentPresetIndex + 1) % total);
}

void PresetBrowserComponent::selectPrevious() {
    const int total = static_cast<int>(hz444::factoryPresets().size());
    if (total > 0) selectIndex((currentPresetIndex - 1 + total) % total);
}

juce::String PresetBrowserComponent::getCurrentPresetName() const {
    const auto& presets = hz444::factoryPresets();
    if (currentPresetIndex >= 0 && currentPresetIndex < static_cast<int>(presets.size()))
        return juce::String(presets[static_cast<std::size_t>(currentPresetIndex)].name);
    return "wyza lead *";
}
// ============================================================================
// PluginEditor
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
    setSize(1160, 680);

    for (auto* btn : {&tabMain, &tabFx, &tabMatrix, &tabPresets}) {
        btn->setClickingTogglesState(false);
        addAndMakeVisible(*btn);
    }
    tabMain.onClick = [this] { activeTopTab = 0; updateTopTabs(); };
    tabFx.onClick = [this] { activeTopTab = 1; activeFxTab = 0; updateFxTabVisibility(); updateTopTabs(); };
    tabMatrix.onClick = [this] { activeTopTab = 2; updateTopTabs(); };
    tabPresets.onClick = [this] { activeTopTab = 3; updateTopTabs(); };
    updateTopTabs();

    addAndMakeVisible(prevPresetBtn);
    addAndMakeVisible(nextPresetBtn);
    addAndMakeVisible(presetNameDisplay);
    presetNameDisplay.setJustificationType(juce::Justification::centred);
    presetNameDisplay.setFont(juce::Font(14.0f, juce::Font::bold));
    presetNameDisplay.setColour(juce::Label::textColourId, kTextMain);
    presetNameDisplay.setText(presetBrowser.getCurrentPresetName(), juce::dontSendNotification);

    prevPresetBtn.onClick = [this] { presetBrowser.selectPrevious(); };
    nextPresetBtn.onClick = [this] { presetBrowser.selectNext(); };
    presetBrowser.onPresetSelected = [this](int, const juce::String& name) {
        presetNameDisplay.setText(name, juce::dontSendNotification);
        repaint();
    };

    addAndMakeVisible(presetBrowser);

    // OSC 1
    osc1WaveBox.addItemList({"Sine", "Saw", "Square", "Triangle"}, 1);
    addAndMakeVisible(osc1WaveBox);
    osc1WaveAtt = std::make_unique<ComboAttachment>(processor.valueTreeState(), "osc1", osc1WaveBox);
    addAndMakeVisible(osc1Display);

    setupKnob(osc1SubKnob, "sub", "SUB", "", 2);
    setupKnob(osc1DetuneKnob, "detune", "DETUNE", " ct", 1);
    setupKnob(osc1MasterKnob, "master", "LEVEL", "", 2);

    // OSC 2
    osc2WaveBox.addItemList({"Sine", "Saw", "Square", "Triangle"}, 1);
    addAndMakeVisible(osc2WaveBox);
    osc2WaveAtt = std::make_unique<ComboAttachment>(processor.valueTreeState(), "osc2", osc2WaveBox);
    addAndMakeVisible(osc2Display);

    setupKnob(osc2LevelKnob, "osc2Level", "BLEND", "", 2);
    setupKnob(osc2DetuneKnob, "detune", "DETUNE", " ct", 1);
    setupKnob(osc2SubKnob, "sub", "SUB", "", 2);

    // FILTER
    addAndMakeVisible(filterDisplay);
    setupKnob(cutoffKnob, "cutoff", "CUTOFF", "", 0, true);
    setupKnob(resKnob, "resonance", "RES", "", 2);
    setupKnob(filterMasterKnob, "master", "OUTPUT", "", 2);

    addAndMakeVisible(vuMeter);

    // ENVELOPE
    addAndMakeVisible(envDisplay);
    for (auto* b : {&envBtnA, &envBtnD, &envBtnS, &envBtnR}) addAndMakeVisible(*b);
    setupKnob(attackKnob, "attack", "ATTACK", "s", 2);
    setupKnob(decayKnob, "decay", "DECAY", "s", 2);
    setupKnob(sustainKnob, "sustain", "SUSTAIN", "", 2);
    setupKnob(releaseKnob, "release", "RELEASE", "s", 2);

    // LFO
    addAndMakeVisible(lfoDisplay);
    for (auto* b : {&lfoBtn1, &lfoBtn2, &lfoBtn3}) addAndMakeVisible(*b);
    lfoShapeBox.addItemList({"Triangle", "Sine", "Saw", "Square"}, 1);
    lfoShapeBox.setSelectedId(1, juce::dontSendNotification);
    lfoShapeBox.onChange = [this] { lfoDisplay.setShape(lfoShapeBox.getSelectedItemIndex()); };
    addAndMakeVisible(lfoShapeBox);

    lfoRateMockKnob.slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    lfoRateMockKnob.slider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    lfoRateMockKnob.slider.setRange(0.1, 16.0, 0.1);
    lfoRateMockKnob.slider.setValue(4.0, juce::dontSendNotification);
    lfoRateMockKnob.titleLabel.setText("RATE", juce::dontSendNotification);
    lfoRateMockKnob.valueLabel.setText("1/4", juce::dontSendNotification);
    addAndMakeVisible(lfoRateMockKnob.slider);
    addAndMakeVisible(lfoRateMockKnob.titleLabel);
    addAndMakeVisible(lfoRateMockKnob.valueLabel);

    lfoAmountMockKnob.slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    lfoAmountMockKnob.slider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    lfoAmountMockKnob.slider.setRange(0.0, 1.0, 0.01);
    lfoAmountMockKnob.slider.setValue(0.5, juce::dontSendNotification);
    lfoAmountMockKnob.titleLabel.setText("AMOUNT", juce::dontSendNotification);
    lfoAmountMockKnob.valueLabel.setText("0.50", juce::dontSendNotification);
    lfoAmountMockKnob.slider.onValueChange = [this] {
        lfoAmountMockKnob.valueLabel.setText(juce::String(lfoAmountMockKnob.slider.getValue(), 2), juce::dontSendNotification);
    };
    addAndMakeVisible(lfoAmountMockKnob.slider);
    addAndMakeVisible(lfoAmountMockKnob.titleLabel);
    addAndMakeVisible(lfoAmountMockKnob.valueLabel);

    // POLY / MONO
    addAndMakeVisible(polyBtn);
    addAndMakeVisible(monoBtn);
    polySpreadMockKnob.slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    polySpreadMockKnob.slider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    polySpreadMockKnob.slider.setRange(0.0, 1.0, 0.01);
    polySpreadMockKnob.slider.setValue(0.2, juce::dontSendNotification);
    polySpreadMockKnob.titleLabel.setText("SPREAD", juce::dontSendNotification);
    polySpreadMockKnob.valueLabel.setText("0.20", juce::dontSendNotification);
    polySpreadMockKnob.slider.onValueChange = [this] {
        polySpreadMockKnob.valueLabel.setText(juce::String(polySpreadMockKnob.slider.getValue(), 2), juce::dontSendNotification);
    };
    addAndMakeVisible(polySpreadMockKnob.slider);
    addAndMakeVisible(polySpreadMockKnob.titleLabel);
    addAndMakeVisible(polySpreadMockKnob.valueLabel);

    // FX RACK
    for (auto* t : {&fxDelayTab, &fxReverbTab, &fxMasterTab}) addAndMakeVisible(*t);
    fxDelayTab.onClick = [this] { activeFxTab = 0; updateFxTabVisibility(); };
    fxReverbTab.onClick = [this] { activeFxTab = 1; updateFxTabVisibility(); };
    fxMasterTab.onClick = [this] { activeFxTab = 2; updateFxTabVisibility(); };

    addAndMakeVisible(fxCurve1);
    addAndMakeVisible(fxCurve2);

    setupKnob(delayMixKnob, "delayMix", "DELAY MIX", "", 2);
    setupKnob(delayTimeKnob, "delayTime", "TIME", "s", 2);
    setupKnob(delayFeedbackKnob, "delayFeedback", "FEEDBACK", "", 2);

    setupKnob(reverbMixKnob, "reverbMix", "REVERB MIX", "", 2);
    setupKnob(masterGainKnob, "master", "MASTER", "", 2);
    setupKnob(subMixKnob, "sub", "SUB LEVEL", "", 2);

    for (auto* lbl : {&lfoRateMockKnob.titleLabel, &lfoAmountMockKnob.titleLabel, &polySpreadMockKnob.titleLabel}) {
        lbl->setJustificationType(juce::Justification::centred);
        lbl->setFont(juce::Font(10.0f, juce::Font::bold));
        lbl->setColour(juce::Label::textColourId, kTextMuted);
    }
    for (auto* lbl : {&lfoRateMockKnob.valueLabel, &lfoAmountMockKnob.valueLabel, &polySpreadMockKnob.valueLabel}) {
        lbl->setJustificationType(juce::Justification::centred);
        lbl->setFont(juce::Font(11.0f, juce::Font::bold));
        lbl->setColour(juce::Label::textColourId, kTextMain);
    }

    updateFxTabVisibility();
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

    unit.slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    unit.slider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    addAndMakeVisible(unit.slider);

    unit.titleLabel.setText(title, juce::dontSendNotification);
    unit.titleLabel.setJustificationType(juce::Justification::centred);
    unit.titleLabel.setFont(juce::Font(10.0f, juce::Font::bold));
    unit.titleLabel.setColour(juce::Label::textColourId, kTextMuted);
    addAndMakeVisible(unit.titleLabel);

    unit.valueLabel.setJustificationType(juce::Justification::centred);
    unit.valueLabel.setFont(juce::Font(11.0f, juce::Font::bold));
    unit.valueLabel.setColour(juce::Label::textColourId, kTextMain);
    addAndMakeVisible(unit.valueLabel);

    unit.attachment = std::make_unique<SliderAttachment>(processor.valueTreeState(), paramId, unit.slider);
    unit.slider.onValueChange = [this, &unit] { updateValueLabel(unit); };
    updateValueLabel(unit);
}

void PluginEditor::updateValueLabel(KnobUnit& unit) {
    const double val = unit.slider.getValue();
    juce::String text;
    if (unit.isHz) {
        if (val >= 1000.0)
            text = juce::String(val / 1000.0, 1) + "k";
        else
            text = juce::String(static_cast<int>(val)) + " Hz";
    } else {
        text = juce::String(val, unit.decimals) + unit.suffix;
    }
    unit.valueLabel.setText(text, juce::dontSendNotification);
}

void PluginEditor::updateTopTabs() {
    auto styleTab = [](juce::TextButton& b, bool active) {
        b.setColour(juce::TextButton::buttonColourId, active ? kNeonPurple.withAlpha(0.35f) : juce::Colour::fromRGB(20, 15, 34));
        b.setColour(juce::TextButton::textColourOffId, active ? juce::Colours::white : kTextMuted);
    };
    styleTab(tabMain, activeTopTab == 0);
    styleTab(tabFx, activeTopTab == 1);
    styleTab(tabMatrix, activeTopTab == 2);
    styleTab(tabPresets, activeTopTab == 3);
}
void PluginEditor::updateFxTabVisibility() {
    auto styleFxTab = [](juce::TextButton& b, bool active) {
        b.setColour(juce::TextButton::buttonColourId, active ? kNeonPurple.withAlpha(0.4f) : juce::Colour::fromRGB(22, 17, 38));
        b.setColour(juce::TextButton::textColourOffId, active ? juce::Colours::white : kTextMuted);
    };
    styleFxTab(fxDelayTab, activeFxTab == 0);
    styleFxTab(fxReverbTab, activeFxTab == 1);
    styleFxTab(fxMasterTab, activeFxTab == 2);

    fxCurve1.setMode(activeFxTab == 0 ? 0 : 2);
    fxCurve2.setMode(activeFxTab == 1 ? 1 : 1);
    repaint();
}

void PluginEditor::timerCallback() {
    scopePhase += 0.14f;
    osc1Display.repaint();
    osc2Display.repaint();
    filterDisplay.repaint();
    envDisplay.repaint();
    fxCurve1.repaint();
    fxCurve2.repaint();

    const float master = processor.valueTreeState().getRawParameterValue("master")->load();
    const float pulse = 0.25f + 0.18f * std::abs(std::sin(scopePhase * 0.6f));
    vuMeter.setLevel(juce::jlimit(0.0f, 1.0f, master * pulse));

    repaint(12, getHeight() - 62, 196, 50);
}

void PluginEditor::drawStar(juce::Graphics& g, juce::Point<float> center, float outerR, float innerR,
                            float angleRad, juce::Colour stroke, juce::Colour fill) {
    juce::Path star;
    for (int i = 0; i < 10; ++i) {
        const float r = (i % 2 == 0) ? outerR : innerR;
        const float a = angleRad + i * (juce::MathConstants<float>::pi / 5.0f);
        const float x = center.x + std::cos(a) * r;
        const float y = center.y + std::sin(a) * r;
        if (i == 0) star.startNewSubPath(x, y);
        else star.lineTo(x, y);
    }
    star.closeSubPath();
    g.setColour(fill);
    g.fillPath(star);
    g.setColour(stroke);
    g.strokePath(star, juce::PathStrokeType(1.6f));
}

void PluginEditor::drawGrungeTexture(juce::Graphics& g, juce::Rectangle<float> bounds, uint32_t seed,
                                     bool withLogo, bool rightAlignLogo) {
    juce::Random rng(static_cast<int64_t>(seed));

    for (int i = 0; i < 18; ++i) {
        const float cx = bounds.getX() + rng.nextFloat() * bounds.getWidth();
        const float cy = bounds.getY() + rng.nextFloat() * bounds.getHeight();
        const float r = 18.0f + rng.nextFloat() * 44.0f;
        juce::ColourGradient cloud(kNeonPurple.withAlpha(0.16f), cx, cy,
                                   juce::Colours::transparentBlack, cx + r, cy + r, true);
        g.setGradientFill(cloud);
        g.fillEllipse(cx - r, cy - r, r * 2.0f, r * 2.0f);
    }

    for (int i = 0; i < 95; ++i) {
        const float sx = bounds.getX() + rng.nextFloat() * bounds.getWidth();
        const float sy = bounds.getY() + rng.nextFloat() * bounds.getHeight();
        const float sw = 1.0f + rng.nextFloat() * 4.0f;
        g.setColour(rng.nextBool() ? kNeonGlow.withAlpha(0.28f) : kBgDeep.withAlpha(0.65f));
        g.fillRect(sx, sy, sw, 1.5f);
    }

    if (withLogo) {
        const float logoX = rightAlignLogo ? bounds.getRight() - 142.0f : bounds.getX() + 14.0f;
        const float logoY = bounds.getCentreY() - 18.0f;

        g.setFont(juce::Font("Impact", 34.0f, juce::Font::bold));
        g.setColour(kNeonPurple.withAlpha(0.45f));
        g.drawText("444.1", static_cast<int>(logoX + 2), static_cast<int>(logoY + 2), 115, 36, juce::Justification::centredLeft);
        g.setColour(kNeonGlow);
        g.drawText("444.1", static_cast<int>(logoX), static_cast<int>(logoY), 115, 36, juce::Justification::centredLeft);

        g.setColour(kBgDeep.withAlpha(0.7f));
        g.drawLine(logoX, logoY + 14.0f, logoX + 105.0f, logoY + 19.0f, 1.4f);
        g.drawLine(logoX + 10.0f, logoY + 25.0f, logoX + 95.0f, logoY + 22.0f, 1.1f);

        const float starX = rightAlignLogo ? logoX - 24.0f : logoX + 114.0f;
        drawStar(g, {starX, bounds.getCentreY()}, 15.0f, 6.5f, -0.2f, kNeonGlow, kNeonPurple.withAlpha(0.22f));
    }
}

void PluginEditor::drawCardFrame(juce::Graphics& g, juce::Rectangle<float> bounds, const juce::String& title, bool activeGlow) {
    g.setColour(kCardBg);
    g.fillRoundedRectangle(bounds, 8.0f);

    if (activeGlow) {
        g.setColour(kNeonPurple.withAlpha(0.08f));
        g.drawRoundedRectangle(bounds.expanded(1.0f), 9.0f, 2.0f);
    }
    g.setColour(kBorderDim);
    g.drawRoundedRectangle(bounds, 8.0f, 1.0f);

    if (title.isNotEmpty()) {
        g.setColour(kTextMain);
        g.setFont(juce::Font(14.5f, juce::Font::bold));
        g.drawText(title, static_cast<int>(bounds.getX() + 12.0f), static_cast<int>(bounds.getY() + 8.0f),
                   140, 22, juce::Justification::centredLeft);
    }
}
void PluginEditor::paint(juce::Graphics& g) {
    g.fillAll(kBgDeep);

    const float w = static_cast<float>(getWidth());
    const float h = static_cast<float>(getHeight());

    auto topBar = juce::Rectangle<float>(8.0f, 8.0f, w - 16.0f, 54.0f);
    g.setColour(kCardHeader);
    g.fillRoundedRectangle(topBar, 8.0f);
    g.setColour(kBorderDim);
    g.drawRoundedRectangle(topBar, 8.0f, 1.0f);

    drawGrungeTexture(g, topBar.withWidth(210.0f), 4441, true, false);
    drawGrungeTexture(g, topBar.withLeft(w - 220.0f), 4442, false, false);
    drawStar(g, {w - 34.0f, topBar.getCentreY()}, 16.0f, 7.0f, 0.15f, kNeonGlow, kNeonPurple.withAlpha(0.25f));

    const float presetBoxW = 280.0f;
    const float presetBoxX = w - 360.0f;
    auto pBox = juce::Rectangle<float>(presetBoxX, topBar.getY() + 10.0f, presetBoxW, 34.0f);
    g.setColour(juce::Colour::fromRGB(14, 11, 26));
    g.fillRoundedRectangle(pBox, 6.0f);
    g.setColour(kBorderBright);
    g.drawRoundedRectangle(pBox, 6.0f, 1.0f);

    auto miniScope = juce::Rectangle<float>(12.0f, h - 62.0f, 196.0f, 50.0f);
    g.setColour(kCardBg);
    g.fillRoundedRectangle(miniScope, 7.0f);
    g.setColour(kBorderDim);
    g.drawRoundedRectangle(miniScope, 7.0f, 1.0f);

    juce::Path miniWave;
    const float mwX = miniScope.getX() + 10.0f;
    const float mwW = 92.0f;
    const float mwY = miniScope.getCentreY();
    for (int i = 0; i <= 40; ++i) {
        const float t = static_cast<float>(i) / 40.0f;
        const float env = std::sin(t * juce::MathConstants<float>::pi);
        const float y = mwY + std::sin(t * 22.0f + scopePhase) * 11.0f * env;
        const float x = mwX + t * mwW;
        if (i == 0) miniWave.startNewSubPath(x, y); else miniWave.lineTo(x, y);
    }
    g.setColour(kNeonGlow);
    g.strokePath(miniWave, juce::PathStrokeType(1.4f));

    g.setColour(kTextMain);
    g.setFont(juce::Font(13.0f, juce::Font::bold));
    g.drawText("444.1 hz", static_cast<int>(miniScope.getX() + 108.0f), static_cast<int>(miniScope.getY()),
               80, 50, juce::Justification::centredLeft);

    const float leftColW = 216.0f;
    const float mainX = leftColW + 8.0f;
    const float mainW = w - mainX - 8.0f;

    const float row1Y = 70.0f;
    const float row1H = 228.0f;
    const float vuW = 24.0f;
    const float cardsW = mainW - vuW - 8.0f;
    const float oscW = (cardsW - 16.0f) * 0.35f;
    const float fltW = cardsW - 16.0f - oscW * 2.0f;

    drawCardFrame(g, {mainX, row1Y, oscW, row1H}, "OSC 1");
    drawCardFrame(g, {mainX + oscW + 8.0f, row1Y, oscW, row1H}, "OSC 2");
    drawCardFrame(g, {mainX + (oscW + 8.0f) * 2.0f, row1Y, fltW, row1H}, "FILTER");

    const float row2Y = row1Y + row1H + 8.0f;
    const float row2H = 196.0f;
    const float envW = mainW * 0.45f;
    const float polyW = 148.0f;
    const float lfoW = mainW - envW - polyW - 16.0f;

    drawCardFrame(g, {mainX, row2Y, envW, row2H}, "ENVELOPE");
    drawCardFrame(g, {mainX + envW + 8.0f, row2Y, lfoW, row2H}, "LFO");
    drawCardFrame(g, {mainX + envW + lfoW + 16.0f, row2Y, polyW, row2H}, "POLY / MONO");

    const float row3Y = row2Y + row2H + 8.0f;
    const float row3H = h - row3Y - 12.0f;
    auto fxBounds = juce::Rectangle<float>(mainX, row3Y, mainW, row3H);
    drawCardFrame(g, fxBounds, "FX");

    auto fxRightBanner = juce::Rectangle<float>(fxBounds.getRight() - 230.0f, fxBounds.getY() + 34.0f,
                                                222.0f, fxBounds.getHeight() - 42.0f);
    g.setColour(juce::Colour::fromRGB(15, 11, 28));
    g.fillRoundedRectangle(fxRightBanner, 6.0f);
    g.setColour(kBorderDim);
    g.drawRoundedRectangle(fxRightBanner, 6.0f, 1.0f);
    drawGrungeTexture(g, fxRightBanner, 4449, true, true);
}

void PluginEditor::layoutKnobRow(std::vector<KnobUnit*> knobs, juce::Rectangle<int> area) {
    if (knobs.empty()) return;
    const int colW = area.getWidth() / static_cast<int>(knobs.size());
    for (size_t i = 0; i < knobs.size(); ++i) {
        auto slot = area.removeFromLeft(colW);
        auto* k = knobs[i];
        k->valueLabel.setBounds(slot.removeFromBottom(14));
        k->titleLabel.setBounds(slot.removeFromBottom(13));
        const int sz = juce::jmin(slot.getWidth(), slot.getHeight());
        k->slider.setBounds(slot.withSizeKeepingCentre(sz, sz));
    }
}

void PluginEditor::resized() {
    const int w = getWidth();
    const int h = getHeight();

    int tabX = 236;
    for (auto* btn : {&tabMain, &tabFx, &tabMatrix, &tabPresets}) {
        btn->setBounds(tabX, 19, 76, 32);
        tabX += 82;
    }

    const int presetBoxW = 280;
    const int presetBoxX = w - 360;
    prevPresetBtn.setBounds(presetBoxX + 4, 21, 28, 28);
    nextPresetBtn.setBounds(presetBoxX + presetBoxW - 32, 21, 28, 28);
    presetNameDisplay.setBounds(presetBoxX + 34, 21, presetBoxW - 68, 28);

    presetBrowser.setBounds(12, 70, 196, h - 140);

    const int mainX = 224;
    const int mainW = w - mainX - 8;

    const int row1Y = 70;
    const int row1H = 228;
    const int vuW = 24;
    const int cardsW = mainW - vuW - 8;
    const int oscW = static_cast<int>((cardsW - 16) * 0.35f);
    const int fltW = cardsW - 16 - oscW * 2;

    auto osc1Rect = juce::Rectangle<int>(mainX, row1Y, oscW, row1H).reduced(10, 8);
    osc1WaveBox.setBounds(osc1Rect.getRight() - 125, osc1Rect.getY(), 125, 24);
    osc1Rect.removeFromTop(30);
    osc1Display.setBounds(osc1Rect.removeFromTop(102));
    osc1Rect.removeFromTop(6);
    layoutKnobRow({&osc1SubKnob, &osc1DetuneKnob, &osc1MasterKnob}, osc1Rect);

    auto osc2Rect = juce::Rectangle<int>(mainX + oscW + 8, row1Y, oscW, row1H).reduced(10, 8);
    osc2WaveBox.setBounds(osc2Rect.getRight() - 125, osc2Rect.getY(), 125, 24);
    osc2Rect.removeFromTop(30);
    osc2Display.setBounds(osc2Rect.removeFromTop(102));
    osc2Rect.removeFromTop(6);
    layoutKnobRow({&osc2LevelKnob, &osc2DetuneKnob, &osc2SubKnob}, osc2Rect);

    auto fltRect = juce::Rectangle<int>(mainX + (oscW + 8) * 2, row1Y, fltW, row1H).reduced(10, 8);
    fltRect.removeFromTop(30);
    filterDisplay.setBounds(fltRect.removeFromTop(102));
    fltRect.removeFromTop(6);
    layoutKnobRow({&cutoffKnob, &resKnob, &filterMasterKnob}, fltRect);

    vuMeter.setBounds(mainX + mainW - vuW, row1Y, vuW, row1H);

    const int row2Y = row1Y + row1H + 8;
    const int row2H = 196;
    const int envW = static_cast<int>(mainW * 0.45f);
    const int polyW = 148;
    const int lfoW = mainW - envW - polyW - 16;

    auto envRect = juce::Rectangle<int>(mainX, row2Y, envW, row2H).reduced(10, 8);
    int adsrBtnX = envRect.getX() + 115;
    for (auto* b : {&envBtnA, &envBtnD, &envBtnS, &envBtnR}) {
        b->setBounds(adsrBtnX, envRect.getY(), 24, 22);
        adsrBtnX += 28;
    }
    envRect.removeFromTop(28);
    auto envDisplayArea = envRect.removeFromLeft(static_cast<int>(envRect.getWidth() * 0.46f));
    envDisplay.setBounds(envDisplayArea);
    envRect.removeFromLeft(8);
    layoutKnobRow({&attackKnob, &decayKnob, &sustainKnob, &releaseKnob}, envRect.reduced(0, 26));

    auto lfoRect = juce::Rectangle<int>(mainX + envW + 8, row2Y, lfoW, row2H).reduced(10, 8);
    int lfoBtnX = lfoRect.getX() + 52;
    for (auto* b : {&lfoBtn1, &lfoBtn2, &lfoBtn3}) {
        b->setBounds(lfoBtnX, lfoRect.getY(), 24, 22);
        lfoBtnX += 28;
    }
    lfoShapeBox.setBounds(lfoRect.getRight() - 102, lfoRect.getY(), 102, 22);
    lfoRect.removeFromTop(28);
    auto lfoDispArea = lfoRect.removeFromLeft(static_cast<int>(lfoRect.getWidth() * 0.56f));
    lfoDisplay.setBounds(lfoDispArea);
    lfoRect.removeFromLeft(8);
    layoutKnobRow({&lfoRateMockKnob, &lfoAmountMockKnob}, lfoRect.reduced(0, 26));

    auto polyRect = juce::Rectangle<int>(mainX + envW + lfoW + 16, row2Y, polyW, row2H).reduced(10, 8);
    polyRect.removeFromTop(30);
    auto modeRow = polyRect.removeFromTop(28);
    polyBtn.setBounds(modeRow.removeFromLeft(modeRow.getWidth() / 2).reduced(2, 0));
    monoBtn.setBounds(modeRow.reduced(2, 0));
    polyRect.removeFromTop(10);
    layoutKnobRow({&polySpreadMockKnob}, polyRect.reduced(16, 4));

    const int row3Y = row2Y + row2H + 8;
    const int row3H = h - row3Y - 12;
    auto fxRect = juce::Rectangle<int>(mainX, row3Y, mainW, row3H).reduced(10, 6);

    int fxTabX = fxRect.getX() + 48;
    for (auto* t : {&fxDelayTab, &fxReverbTab, &fxMasterTab}) {
        t->setBounds(fxTabX, fxRect.getY(), 86, 24);
        fxTabX += 92;
    }

    fxRect.removeFromTop(30);
    fxRect.removeFromRight(234);

    auto c1Area = fxRect.removeFromLeft(115);
    fxCurve1.setBounds(c1Area.reduced(2, 4));
    fxRect.removeFromLeft(6);

    auto knobsLeft = fxRect.removeFromLeft(220);
    layoutKnobRow({&delayMixKnob, &delayTimeKnob, &delayFeedbackKnob}, knobsLeft);
    fxRect.removeFromLeft(8);

    auto c2Area = fxRect.removeFromLeft(115);
    fxCurve2.setBounds(c2Area.reduced(2, 4));
    fxRect.removeFromLeft(6);

    layoutKnobRow({&reverbMixKnob, &masterGainKnob, &subMixKnob}, fxRect);
}
