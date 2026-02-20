#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "KnobLookAndFeel.h"

//==============================================================================
// A realistic guitar pedal component that looks like a physical stomp box
//==============================================================================
class PedalComponent : public juce::Component
{
public:
    enum class PedalType
    {
        NoiseGate,
        Boost,
        Compressor,
        Overdrive,
        Crunch,
        Fuzz,
        SuperOverdrive,
        Chorus,
        Phaser,
        Delay,
        Reverb,
        EQ
    };

    PedalComponent(PedalType type, juce::AudioProcessorValueTreeState& apvts);
    ~PedalComponent() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

    PedalType getPedalType() const { return pedalType; }

private:
    PedalType pedalType;
    juce::Colour pedalColour;
    juce::String pedalName;

    KnobLookAndFeel knobLnF;
    StompSwitchLookAndFeel switchLnF;

    // Common controls
    juce::ToggleButton enableButton;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> enableAttachment;

    // Up to 4 knobs per pedal
    struct KnobInfo
    {
        std::unique_ptr<juce::Slider> slider;
        std::unique_ptr<juce::Label> label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };
    std::vector<KnobInfo> knobs;

    // LED indicator
    bool ledOn = false;

    void setupKnobs(juce::AudioProcessorValueTreeState& apvts);
    void addKnob(const juce::String& paramId, const juce::String& labelText,
                 juce::AudioProcessorValueTreeState& apvts);

    void drawPedalBody(juce::Graphics& g, juce::Rectangle<float> bounds);
    void drawLED(juce::Graphics& g, float cx, float cy, float size);
    void drawScrews(juce::Graphics& g, juce::Rectangle<float> bounds);
    void drawFootSwitch(juce::Graphics& g, juce::Rectangle<float> bounds);

    static juce::Colour getColourForType(PedalType type);
    static juce::String getNameForType(PedalType type);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PedalComponent)
};
