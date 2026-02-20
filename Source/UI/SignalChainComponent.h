#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

//==============================================================================
// Signal chain visualization
//==============================================================================
class SignalChainComponent : public juce::Component
{
public:
    SignalChainComponent();
    ~SignalChainComponent() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

    void setInputLevel(float left, float right);
    void setOutputLevel(float left, float right);

private:
    float inputL = 0.0f, inputR = 0.0f;
    float outputL = 0.0f, outputR = 0.0f;

    void drawMeter(juce::Graphics& g, juce::Rectangle<float> bounds,
                   float level, const juce::String& label);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SignalChainComponent)
};
