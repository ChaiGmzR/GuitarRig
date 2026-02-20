#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

//==============================================================================
// Header bar with branding and settings
//==============================================================================
class HeaderComponent : public juce::Component
{
public:
    HeaderComponent();
    ~HeaderComponent() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HeaderComponent)
};
