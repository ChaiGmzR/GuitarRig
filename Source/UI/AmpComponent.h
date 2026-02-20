#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "KnobLookAndFeel.h"

//==============================================================================
// Realistic guitar amplifier head component
//==============================================================================
class AmpComponent : public juce::Component
{
public:
    AmpComponent(juce::AudioProcessorValueTreeState& apvts);
    ~AmpComponent() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    KnobLookAndFeel ampKnobLnF;
    StompSwitchLookAndFeel switchLnF;

    // Controls
    juce::ToggleButton enableButton;
    juce::ComboBox modelSelector;

    juce::Slider gainKnob, bassKnob, midKnob, trebleKnob, presenceKnob, masterKnob;
    juce::Label gainLabel, bassLabel, midLabel, trebleLabel, presenceLabel, masterLabel;

    // Cabinet controls
    juce::ToggleButton cabEnable;
    juce::ComboBox cabModelSelector;
    juce::Slider cabMicKnob;
    juce::Label cabMicLabel;

    // Attachments
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> enableAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> modelAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> gainAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> bassAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> midAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> trebleAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> presenceAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> masterAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> cabEnableAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> cabModelAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> cabMicAttach;

    void drawAmpBody(juce::Graphics& g, juce::Rectangle<float> bounds);
    void drawTolex(juce::Graphics& g, juce::Rectangle<float> bounds);
    void drawGrillCloth(juce::Graphics& g, juce::Rectangle<float> bounds);
    void drawControlPanel(juce::Graphics& g, juce::Rectangle<float> bounds);
    void drawCabinetSection(juce::Graphics& g, juce::Rectangle<float> bounds);

    void setupKnob(juce::Slider& knob, juce::Label& label, const juce::String& text);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AmpComponent)
};
