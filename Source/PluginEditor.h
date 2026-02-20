#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "UI/HeaderComponent.h"
#include "UI/SignalChainComponent.h"
#include "UI/AmpComponent.h"
#include "UI/PedalBoardComponent.h"

class GuitarRigEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit GuitarRigEditor(GuitarRigProcessor& processor);
    ~GuitarRigEditor() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    GuitarRigProcessor& processorRef;

    HeaderComponent header;
    SignalChainComponent signalChain;
    AmpComponent ampSection;
    PedalBoardComponent pedalBoard;

    juce::Viewport pedalViewport;

    void timerCallback() override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GuitarRigEditor)
};
