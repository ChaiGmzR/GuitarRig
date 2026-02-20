#include "PedalBoardComponent.h"

PedalBoardComponent::PedalBoardComponent(juce::AudioProcessorValueTreeState& apvts)
{
    // Create pedals in signal chain order
    pedals.push_back(std::make_unique<PedalComponent>(PedalComponent::PedalType::NoiseGate, apvts));
    pedals.push_back(std::make_unique<PedalComponent>(PedalComponent::PedalType::Boost, apvts));
    pedals.push_back(std::make_unique<PedalComponent>(PedalComponent::PedalType::Compressor, apvts));
    pedals.push_back(std::make_unique<PedalComponent>(PedalComponent::PedalType::Overdrive, apvts));
    pedals.push_back(std::make_unique<PedalComponent>(PedalComponent::PedalType::Crunch, apvts));
    pedals.push_back(std::make_unique<PedalComponent>(PedalComponent::PedalType::Fuzz, apvts));
    pedals.push_back(std::make_unique<PedalComponent>(PedalComponent::PedalType::SuperOverdrive, apvts));
    pedals.push_back(std::make_unique<PedalComponent>(PedalComponent::PedalType::EQ, apvts));
    pedals.push_back(std::make_unique<PedalComponent>(PedalComponent::PedalType::Chorus, apvts));
    pedals.push_back(std::make_unique<PedalComponent>(PedalComponent::PedalType::Phaser, apvts));
    pedals.push_back(std::make_unique<PedalComponent>(PedalComponent::PedalType::Delay, apvts));
    pedals.push_back(std::make_unique<PedalComponent>(PedalComponent::PedalType::Reverb, apvts));

    for (auto& pedal : pedals)
        addAndMakeVisible(*pedal);
}

PedalBoardComponent::~PedalBoardComponent() { }

void PedalBoardComponent::paint(juce::Graphics& g)
{
    drawBoardSurface(g, getLocalBounds().toFloat());
    drawSignalCables(g);
}

void PedalBoardComponent::resized()
{
    auto bounds = getLocalBounds().reduced(10);
    int numPedals = (int)pedals.size();

    // Two rows: gain pedals on top, modulation/time on bottom
    int topRowCount = 7;     // NoiseGate, Boost, Comp, OD, Crunch, Fuzz, SuperOD
    int bottomRowCount = numPedals - topRowCount;  // EQ, Chorus, Phaser, Delay, Reverb

    int pedalW = bounds.getWidth() / std::max(topRowCount, bottomRowCount);
    int pedalH = bounds.getHeight() / 2 - 5;

    // Top row (gain/drive pedals)
    for (int i = 0; i < topRowCount && i < numPedals; ++i)
    {
        pedals[i]->setBounds(bounds.getX() + i * pedalW, bounds.getY(), pedalW, pedalH);
    }

    // Bottom row (modulation/time-based)
    for (int i = topRowCount; i < numPedals; ++i)
    {
        int col = i - topRowCount;
        pedals[i]->setBounds(bounds.getX() + col * pedalW, bounds.getY() + pedalH + 10,
                             pedalW, pedalH);
    }
}

void PedalBoardComponent::drawBoardSurface(juce::Graphics& g, juce::Rectangle<float> bounds)
{
    // Pedalboard surface (aluminum/carpet)
    g.setColour(juce::Colour(0xFF1A1A1A));
    g.fillRoundedRectangle(bounds, 4.0f);

    // Metal texture dots (non-slip surface)
    g.setColour(juce::Colours::white.withAlpha(0.02f));
    for (float y = bounds.getY(); y < bounds.getBottom(); y += 8.0f)
    {
        for (float x = bounds.getX(); x < bounds.getRight(); x += 8.0f)
        {
            g.fillEllipse(x, y, 2.0f, 2.0f);
        }
    }

    // Border
    g.setColour(juce::Colour(0xFF444444));
    g.drawRoundedRectangle(bounds.reduced(1.0f), 4.0f, 2.0f);

    // Section labels
    g.setColour(juce::Colours::white.withAlpha(0.15f));
    g.setFont(juce::Font(10.0f));
    g.drawText("GAIN / DRIVE", bounds.withHeight(15.0f).withY(bounds.getY() + 2.0f),
               juce::Justification::centred, true);
    g.drawText("MODULATION / TIME", bounds.withHeight(15.0f).withY(bounds.getCentreY() + 2.0f),
               juce::Justification::centred, true);
}

void PedalBoardComponent::drawSignalCables(juce::Graphics& g)
{
    // Draw patch cables between pedals
    g.setColour(juce::Colour(0xFF333333));

    auto drawCable = [&](juce::Point<float> from, juce::Point<float> to)
    {
        juce::Path cable;
        cable.startNewSubPath(from);

        // Catenary-like curve (sag in cable)
        float midX = (from.x + to.x) * 0.5f;
        float midY = std::max(from.y, to.y) + 8.0f;
        cable.cubicTo(from.x + (to.x - from.x) * 0.3f, midY,
                      from.x + (to.x - from.x) * 0.7f, midY,
                      to.x, to.y);

        g.setColour(juce::Colour(0xFF222222));
        g.strokePath(cable, juce::PathStrokeType(3.0f));
        g.setColour(juce::Colour(0xFF444444));
        g.strokePath(cable, juce::PathStrokeType(1.5f));
    };

    // Connect pedals in each row
    for (int i = 0; i < (int)pedals.size() - 1; ++i)
    {
        // Only connect within same row
        int row1 = (i < 7) ? 0 : 1;
        int row2 = (i + 1 < 7) ? 0 : 1;
        if (row1 != row2) continue;

        auto r1 = pedals[i]->getBounds();
        auto r2 = pedals[i + 1]->getBounds();

        juce::Point<float> from((float)r1.getRight() - 10.0f, (float)r1.getCentreY());
        juce::Point<float> to((float)r2.getX() + 10.0f, (float)r2.getCentreY());
        drawCable(from, to);
    }

    // Connect top row last pedal to bottom row first pedal
    if (pedals.size() > 7)
    {
        auto r1 = pedals[6]->getBounds();
        auto r2 = pedals[7]->getBounds();

        juce::Point<float> from((float)r1.getRight() - 10.0f, (float)r1.getBottom() - 10.0f);
        juce::Point<float> to((float)r2.getX() + 10.0f, (float)r2.getY() + 10.0f);
        drawCable(from, to);
    }
}
