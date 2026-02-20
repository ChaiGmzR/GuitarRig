#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "PedalComponent.h"

//==============================================================================
// Pedalboard - shows all pedals in a realistic board layout
//==============================================================================
class PedalBoardComponent : public juce::Component
{
public:
    PedalBoardComponent(juce::AudioProcessorValueTreeState& apvts);
    ~PedalBoardComponent() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    std::vector<std::unique_ptr<PedalComponent>> pedals;

    void drawBoardSurface(juce::Graphics& g, juce::Rectangle<float> bounds);
    void drawSignalCables(juce::Graphics& g);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PedalBoardComponent)
};
