#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

//==============================================================================
// Custom LookAndFeel for realistic knobs, toggle buttons, and pedal aesthetics
//==============================================================================
class KnobLookAndFeel : public juce::LookAndFeel_V4
{
public:
    enum class KnobStyle
    {
        Pedal,      // Small metal/chickenhead knobs for pedals
        Amp,        // Large Marshall/Fender style amp knobs
        Mini        // Tiny trim knobs
    };

    KnobLookAndFeel();
    ~KnobLookAndFeel() override;

    void setKnobStyle(KnobStyle style) { knobStyle = style; }
    void setKnobColour(juce::Colour colour) { knobColour = colour; }

    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float rotaryStartAngle,
                          float rotaryEndAngle, juce::Slider& slider) override;

    void drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                          bool shouldDrawButtonAsHighlighted,
                          bool shouldDrawButtonAsDown) override;

    void drawLabel(juce::Graphics& g, juce::Label& label) override;

private:
    KnobStyle knobStyle = KnobStyle::Pedal;
    juce::Colour knobColour = juce::Colour(0xFF2A2A2A);

    void drawPedalKnob(juce::Graphics& g, float cx, float cy, float radius,
                       float angle, bool isEnabled);
    void drawAmpKnob(juce::Graphics& g, float cx, float cy, float radius,
                     float angle, bool isEnabled);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(KnobLookAndFeel)
};

//==============================================================================
// Stomp switch look and feel (realistic foot switch)
//==============================================================================
class StompSwitchLookAndFeel : public juce::LookAndFeel_V4
{
public:
    StompSwitchLookAndFeel();
    ~StompSwitchLookAndFeel() override;

    void drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                          bool shouldDrawButtonAsHighlighted,
                          bool shouldDrawButtonAsDown) override;

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StompSwitchLookAndFeel)
};
