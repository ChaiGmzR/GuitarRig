#include "KnobLookAndFeel.h"

//==============================================================================
// KnobLookAndFeel
//==============================================================================
KnobLookAndFeel::KnobLookAndFeel()
{
    setColour(juce::Label::textColourId, juce::Colours::white);
}

KnobLookAndFeel::~KnobLookAndFeel() { }

void KnobLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y,
                                         int width, int height,
                                         float sliderPos,
                                         float rotaryStartAngle,
                                         float rotaryEndAngle,
                                         juce::Slider& slider)
{
    const float radius = (float)juce::jmin(width / 2, height / 2) - 4.0f;
    const float cx = (float)x + (float)width * 0.5f;
    const float cy = (float)y + (float)height * 0.5f;
    const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    switch (knobStyle)
    {
        case KnobStyle::Amp:
            drawAmpKnob(g, cx, cy, radius, angle, slider.isEnabled());
            break;
        case KnobStyle::Mini:
        case KnobStyle::Pedal:
        default:
            drawPedalKnob(g, cx, cy, radius, angle, slider.isEnabled());
            break;
    }

    // Draw tick marks around the knob
    const int numTicks = 11;
    const float tickRadius = radius + 5.0f;
    g.setColour(juce::Colours::white.withAlpha(0.3f));
    for (int i = 0; i < numTicks; ++i)
    {
        float tickAngle = rotaryStartAngle + (float)i / (float)(numTicks - 1) * (rotaryEndAngle - rotaryStartAngle);
        float tx = cx + tickRadius * std::cos(tickAngle - juce::MathConstants<float>::halfPi);
        float ty = cy + tickRadius * std::sin(tickAngle - juce::MathConstants<float>::halfPi);
        g.fillEllipse(tx - 1.5f, ty - 1.5f, 3.0f, 3.0f);
    }
}

void KnobLookAndFeel::drawPedalKnob(juce::Graphics& g, float cx, float cy,
                                       float radius, float angle, bool isEnabled)
{
    // Shadow
    g.setColour(juce::Colours::black.withAlpha(0.4f));
    g.fillEllipse(cx - radius + 2.0f, cy - radius + 3.0f, radius * 2.0f, radius * 2.0f);

    // Outer ring (metal bezel)
    juce::ColourGradient bezelGrad(juce::Colour(0xFF555555), cx - radius, cy - radius,
                                    juce::Colour(0xFF222222), cx + radius, cy + radius, false);
    g.setGradientFill(bezelGrad);
    g.fillEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);

    // Inner knob body
    const float innerR = radius * 0.82f;
    juce::ColourGradient knobGrad(knobColour.brighter(0.3f), cx, cy - innerR,
                                   knobColour.darker(0.4f), cx, cy + innerR, false);
    g.setGradientFill(knobGrad);
    g.fillEllipse(cx - innerR, cy - innerR, innerR * 2.0f, innerR * 2.0f);

    // Knob texture (concentric ridges)
    g.setColour(juce::Colours::white.withAlpha(0.05f));
    for (float r = innerR * 0.3f; r < innerR; r += 3.0f)
        g.drawEllipse(cx - r, cy - r, r * 2.0f, r * 2.0f, 0.5f);

    // Pointer line
    const float pointerLength = innerR * 0.75f;
    const float pointerX = cx + pointerLength * std::cos(angle - juce::MathConstants<float>::halfPi);
    const float pointerY = cy + pointerLength * std::sin(angle - juce::MathConstants<float>::halfPi);

    g.setColour(isEnabled ? juce::Colours::white : juce::Colours::grey);
    g.drawLine(cx, cy, pointerX, pointerY, 2.5f);

    // Center dot
    g.setColour(juce::Colour(0xFF444444));
    g.fillEllipse(cx - 3.0f, cy - 3.0f, 6.0f, 6.0f);
}

void KnobLookAndFeel::drawAmpKnob(juce::Graphics& g, float cx, float cy,
                                     float radius, float angle, bool isEnabled)
{
    // Shadow
    g.setColour(juce::Colours::black.withAlpha(0.5f));
    g.fillEllipse(cx - radius + 3.0f, cy - radius + 4.0f, radius * 2.0f, radius * 2.0f);

    // Chrome bezel
    juce::ColourGradient chromeGrad(juce::Colour(0xFFBBBBBB), cx - radius, cy - radius,
                                     juce::Colour(0xFF666666), cx + radius, cy + radius, false);
    g.setGradientFill(chromeGrad);
    g.fillEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);

    // Black inner
    const float innerR = radius * 0.78f;
    juce::ColourGradient innerGrad(juce::Colour(0xFF3A3A3A), cx, cy - innerR,
                                    juce::Colour(0xFF1A1A1A), cx, cy + innerR, false);
    g.setGradientFill(innerGrad);
    g.fillEllipse(cx - innerR, cy - innerR, innerR * 2.0f, innerR * 2.0f);

    // Skirted knob numbers (like Marshall/Fender)
    const float numberR = radius * 1.15f;
    g.setColour(juce::Colours::white.withAlpha(0.6f));
    g.setFont(juce::Font(10.0f));
    for (int i = 0; i <= 10; ++i)
    {
        float numAngle = juce::MathConstants<float>::pi * 1.25f +
                         (float)i / 10.0f * juce::MathConstants<float>::pi * 1.5f;
        float nx = cx + numberR * std::cos(numAngle - juce::MathConstants<float>::halfPi);
        float ny = cy + numberR * std::sin(numAngle - juce::MathConstants<float>::halfPi);
        g.drawText(juce::String(i), (int)(nx - 8), (int)(ny - 6), 16, 12,
                   juce::Justification::centred, false);
    }

    // Pointer (chicken head style)
    const float pointerLen = innerR * 0.65f;
    juce::Path pointer;
    pointer.addTriangle(-4.0f, 0.0f, 4.0f, 0.0f, 0.0f, -pointerLen);

    g.setColour(isEnabled ? juce::Colours::white : juce::Colours::grey);
    g.fillPath(pointer, juce::AffineTransform::rotation(angle).translated(cx, cy));

    // Center screw
    g.setColour(juce::Colour(0xFF888888));
    g.fillEllipse(cx - 4.0f, cy - 4.0f, 8.0f, 8.0f);
    g.setColour(juce::Colour(0xFF555555));
    g.drawLine(cx - 3.0f, cy, cx + 3.0f, cy, 1.0f);
}

void KnobLookAndFeel::drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                                          bool /*shouldDrawButtonAsHighlighted*/,
                                          bool /*shouldDrawButtonAsDown*/)
{
    auto bounds = button.getLocalBounds().toFloat().reduced(4.0f);

    // LED indicator style toggle
    float ledSize = std::min(bounds.getWidth(), bounds.getHeight()) * 0.3f;
    float ledX = bounds.getCentreX() - ledSize * 0.5f;
    float ledY = bounds.getY() + 4.0f;

    // LED glow
    if (button.getToggleState())
    {
        g.setColour(juce::Colours::red.withAlpha(0.3f));
        g.fillEllipse(ledX - 4.0f, ledY - 4.0f, ledSize + 8.0f, ledSize + 8.0f);
        g.setColour(juce::Colours::red);
    }
    else
    {
        g.setColour(juce::Colour(0xFF400000));
    }
    g.fillEllipse(ledX, ledY, ledSize, ledSize);

    // Label
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(11.0f, juce::Font::bold));
    g.drawText(button.getButtonText(), bounds.withTrimmedTop(ledSize + 8.0f),
               juce::Justification::centredTop, true);
}

void KnobLookAndFeel::drawLabel(juce::Graphics& g, juce::Label& label)
{
    g.setColour(label.findColour(juce::Label::textColourId));
    auto font = label.getFont();
    g.setFont(font);
    g.drawText(label.getText(), label.getLocalBounds(),
               juce::Justification::centred, true);
}

//==============================================================================
// StompSwitchLookAndFeel
//==============================================================================
StompSwitchLookAndFeel::StompSwitchLookAndFeel() { }
StompSwitchLookAndFeel::~StompSwitchLookAndFeel() { }

void StompSwitchLookAndFeel::drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                                                bool shouldDrawButtonAsHighlighted,
                                                bool /*shouldDrawButtonAsDown*/)
{
    auto bounds = button.getLocalBounds().toFloat().reduced(2.0f);
    float switchWidth = std::min(bounds.getWidth(), 50.0f);
    float switchHeight = std::min(bounds.getHeight(), 30.0f);
    float sx = bounds.getCentreX() - switchWidth * 0.5f;
    float sy = bounds.getCentreY() - switchHeight * 0.5f;

    // Switch base plate (metal)
    juce::ColourGradient plateGrad(juce::Colour(0xFF888888), sx, sy,
                                    juce::Colour(0xFF555555), sx + switchWidth, sy + switchHeight, false);
    g.setGradientFill(plateGrad);
    g.fillRoundedRectangle(sx, sy, switchWidth, switchHeight, 4.0f);

    // Switch button
    float buttonWidth = switchWidth * 0.5f;
    float buttonHeight = switchHeight * 0.7f;
    float bx = bounds.getCentreX() - buttonWidth * 0.5f;
    float by = sy + (switchHeight - buttonHeight) * 0.5f;

    juce::ColourGradient switchGrad(
        button.getToggleState() ? juce::Colour(0xFFCCCCCC) : juce::Colour(0xFF999999),
        bx, by,
        button.getToggleState() ? juce::Colour(0xFF999999) : juce::Colour(0xFF666666),
        bx + buttonWidth, by + buttonHeight, false);
    g.setGradientFill(switchGrad);
    g.fillRoundedRectangle(bx, by, buttonWidth, buttonHeight, 3.0f);

    // Highlight on hover
    if (shouldDrawButtonAsHighlighted)
    {
        g.setColour(juce::Colours::white.withAlpha(0.1f));
        g.fillRoundedRectangle(sx, sy, switchWidth, switchHeight, 4.0f);
    }

    // Border
    g.setColour(juce::Colour(0xFF333333));
    g.drawRoundedRectangle(sx, sy, switchWidth, switchHeight, 4.0f, 1.0f);
}
