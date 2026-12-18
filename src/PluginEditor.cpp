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
// === КОНЕЦ ЧАСТИ 1 ===
