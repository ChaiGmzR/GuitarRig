#include "SignalChainComponent.h"

SignalChainComponent::SignalChainComponent() { }
SignalChainComponent::~SignalChainComponent() { }

void SignalChainComponent::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    // Background
    g.setColour(juce::Colour(0xFF1A1A1A));
    g.fillRoundedRectangle(bounds, 3.0f);

    // Input meter
    auto inputArea = bounds.withWidth(bounds.getWidth() * 0.15f).reduced(4.0f);
    drawMeter(g, inputArea.withWidth(inputArea.getWidth() * 0.5f), inputL, "IN L");
    drawMeter(g, inputArea.withTrimmedLeft(inputArea.getWidth() * 0.5f), inputR, "IN R");

    // Signal flow arrow
    auto flowArea = bounds.reduced(bounds.getWidth() * 0.16f, bounds.getHeight() * 0.3f);
    g.setColour(juce::Colour(0xFF444444));

    juce::String chainText = "INPUT > Gate > Boost > Comp > Drive > AMP > CAB > EQ > Mod > Delay > Reverb > OUTPUT";
    g.setFont(juce::Font(10.0f));
    g.drawText(chainText, flowArea, juce::Justification::centred, true);

    // Signal flow line
    g.setColour(juce::Colour(0xFF3CB043).withAlpha(0.5f));
    float lineY = flowArea.getCentreY() + 10.0f;
    g.drawLine(flowArea.getX(), lineY, flowArea.getRight(), lineY, 2.0f);

    // Arrow head
    juce::Path arrow;
    arrow.addTriangle(flowArea.getRight() - 8.0f, lineY - 4.0f,
                      flowArea.getRight() - 8.0f, lineY + 4.0f,
                      flowArea.getRight(), lineY);
    g.fillPath(arrow);

    // Output meter
    auto outputArea = bounds.withTrimmedLeft(bounds.getWidth() * 0.85f).reduced(4.0f);
    drawMeter(g, outputArea.withWidth(outputArea.getWidth() * 0.5f), outputL, "OUT L");
    drawMeter(g, outputArea.withTrimmedLeft(outputArea.getWidth() * 0.5f), outputR, "OUT R");
}

void SignalChainComponent::resized() { }

void SignalChainComponent::setInputLevel(float left, float right)
{
    inputL = left;
    inputR = right;
    repaint();
}

void SignalChainComponent::setOutputLevel(float left, float right)
{
    outputL = left;
    outputR = right;
    repaint();
}

void SignalChainComponent::drawMeter(juce::Graphics& g, juce::Rectangle<float> bounds,
                                       float level, const juce::String& label)
{
    // Meter background
    auto meterArea = bounds.reduced(2.0f).withTrimmedBottom(14.0f);
    g.setColour(juce::Colour(0xFF0A0A0A));
    g.fillRoundedRectangle(meterArea, 2.0f);

    // Meter fill
    float displayLevel = juce::jlimit(0.0f, 1.0f, level * 5.0f);  // Amplify for visibility
    float fillHeight = meterArea.getHeight() * displayLevel;

    auto fillArea = meterArea.withTrimmedTop(meterArea.getHeight() - fillHeight);

    // Color gradient: green->yellow->red
    juce::Colour meterColour;
    if (displayLevel < 0.6f)
        meterColour = juce::Colour(0xFF3CB043);
    else if (displayLevel < 0.85f)
        meterColour = juce::Colour(0xFFFFCC00);
    else
        meterColour = juce::Colour(0xFFFF3333);

    g.setColour(meterColour);
    g.fillRoundedRectangle(fillArea, 2.0f);

    // Label
    g.setColour(juce::Colours::white.withAlpha(0.6f));
    g.setFont(juce::Font(8.0f));
    g.drawText(label, bounds.withTrimmedTop(bounds.getHeight() - 12.0f),
               juce::Justification::centred, true);
}
