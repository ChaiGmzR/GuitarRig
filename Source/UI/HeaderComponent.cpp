#include "HeaderComponent.h"

HeaderComponent::HeaderComponent() { }
HeaderComponent::~HeaderComponent() { }

void HeaderComponent::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    // Dark chrome header bar
    juce::ColourGradient headerGrad(juce::Colour(0xFF2A2A2A), 0.0f, bounds.getY(),
                                     juce::Colour(0xFF1A1A1A), 0.0f, bounds.getBottom(), false);
    g.setGradientFill(headerGrad);
    g.fillRect(bounds);

    // Bottom accent line
    g.setColour(juce::Colour(0xFFCCAA66));
    g.fillRect(bounds.getX(), bounds.getBottom() - 2.0f, bounds.getWidth(), 2.0f);

    // Logo / Title
    g.setColour(juce::Colour(0xFFDDCCAA));
    g.setFont(juce::Font(28.0f, juce::Font::bold));
    g.drawText("GUITAR RIG STUDIO", bounds.reduced(20.0f, 0.0f),
               juce::Justification::centredLeft, true);

    // Subtitle
    g.setColour(juce::Colours::white.withAlpha(0.4f));
    g.setFont(juce::Font(12.0f));
    g.drawText("Amp & Effects Processor  |  v1.0", bounds.reduced(20.0f, 0.0f),
               juce::Justification::centredRight, true);

    // Decorative bolt/rivet details
    float rivetSize = 6.0f;
    float rivetY = bounds.getCentreY();
    for (float x = bounds.getX() + 8.0f; x < bounds.getX() + 40.0f; x += 14.0f)
    {
        g.setColour(juce::Colour(0xFF555555));
        g.fillEllipse(x, rivetY - rivetSize * 0.5f, rivetSize, rivetSize);
        g.setColour(juce::Colour(0xFF333333));
        g.drawEllipse(x, rivetY - rivetSize * 0.5f, rivetSize, rivetSize, 0.5f);
    }
}

void HeaderComponent::resized() { }
