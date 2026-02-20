#include "PedalComponent.h"

PedalComponent::PedalComponent(PedalType type, juce::AudioProcessorValueTreeState& apvts)
    : pedalType(type),
      pedalColour(getColourForType(type)),
      pedalName(getNameForType(type))
{
    knobLnF.setKnobStyle(KnobLookAndFeel::KnobStyle::Pedal);
    knobLnF.setKnobColour(pedalColour.darker(0.6f));

    // Enable button (footswitch)
    enableButton.setLookAndFeel(&switchLnF);
    addAndMakeVisible(enableButton);
    enableButton.onClick = [this]() { ledOn = enableButton.getToggleState(); repaint(); };

    setupKnobs(apvts);
}

PedalComponent::~PedalComponent()
{
    enableButton.setLookAndFeel(nullptr);
    for (auto& k : knobs)
    {
        if (k.slider) k.slider->setLookAndFeel(nullptr);
    }
}

void PedalComponent::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced(4.0f);
    drawPedalBody(g, bounds);

    // LED
    float ledX = bounds.getCentreX();
    float ledY = bounds.getY() + bounds.getHeight() * 0.15f;
    drawLED(g, ledX, ledY, 8.0f);

    // Pedal name
    g.setColour(juce::Colours::white.withAlpha(0.9f));
    g.setFont(juce::Font(14.0f, juce::Font::bold));
    auto nameArea = bounds.withHeight(25.0f).withY(ledY + 14.0f);
    g.drawText(pedalName, nameArea, juce::Justification::centred, true);

    // Screws
    drawScrews(g, bounds);
}

void PedalComponent::resized()
{
    auto bounds = getLocalBounds().reduced(8);
    int knobAreaTop = bounds.getY() + (int)(bounds.getHeight() * 0.30f);
    int knobAreaHeight = (int)(bounds.getHeight() * 0.40f);
    auto knobArea = bounds.withY(knobAreaTop).withHeight(knobAreaHeight);

    // Arrange knobs in a grid
    int numKnobs = (int)knobs.size();
    if (numKnobs > 0)
    {
        int cols = std::min(numKnobs, 3);
        int rows = (numKnobs + cols - 1) / cols;
        int knobW = knobArea.getWidth() / cols;
        int knobH = knobArea.getHeight() / rows;

        for (int i = 0; i < numKnobs; ++i)
        {
            int col = i % cols;
            int row = i / cols;
            auto knobBounds = juce::Rectangle<int>(
                knobArea.getX() + col * knobW,
                knobArea.getY() + row * knobH,
                knobW, knobH
            );

            int sliderSize = std::min(knobW, knobH - 16);
            knobs[i].slider->setBounds(
                knobBounds.getCentreX() - sliderSize / 2,
                knobBounds.getY(),
                sliderSize, sliderSize
            );
            knobs[i].label->setBounds(
                knobBounds.getX(),
                knobBounds.getY() + sliderSize,
                knobBounds.getWidth(), 16
            );
        }
    }

    // Footswitch at bottom
    int switchH = 35;
    enableButton.setBounds(
        bounds.getCentreX() - 30,
        bounds.getBottom() - switchH - 10,
        60, switchH
    );
}

void PedalComponent::setupKnobs(juce::AudioProcessorValueTreeState& apvts)
{
    switch (pedalType)
    {
        case PedalType::NoiseGate:
            enableAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                apvts, "ng_enabled", enableButton);
            addKnob("ng_threshold", "THRESH", apvts);
            addKnob("ng_attack", "ATTACK", apvts);
            addKnob("ng_release", "RELEASE", apvts);
            break;

        case PedalType::Boost:
            enableAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                apvts, "boost_enabled", enableButton);
            addKnob("boost_gain", "GAIN", apvts);
            addKnob("boost_treble", "TREBLE", apvts);
            break;

        case PedalType::Compressor:
            enableAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                apvts, "comp_enabled", enableButton);
            addKnob("comp_threshold", "THRESH", apvts);
            addKnob("comp_ratio", "RATIO", apvts);
            addKnob("comp_attack", "ATTACK", apvts);
            addKnob("comp_release", "RELEASE", apvts);
            break;

        case PedalType::Overdrive:
            enableAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                apvts, "od_enabled", enableButton);
            addKnob("od_drive", "DRIVE", apvts);
            addKnob("od_tone", "TONE", apvts);
            addKnob("od_level", "LEVEL", apvts);
            break;

        case PedalType::Crunch:
            enableAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                apvts, "crunch_enabled", enableButton);
            addKnob("crunch_gain", "GAIN", apvts);
            addKnob("crunch_tone", "TONE", apvts);
            addKnob("crunch_volume", "VOLUME", apvts);
            break;

        case PedalType::Fuzz:
            enableAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                apvts, "fuzz_enabled", enableButton);
            addKnob("fuzz_fuzz", "FUZZ", apvts);
            addKnob("fuzz_tone", "TONE", apvts);
            addKnob("fuzz_level", "LEVEL", apvts);
            break;

        case PedalType::SuperOverdrive:
            enableAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                apvts, "sod_enabled", enableButton);
            addKnob("sod_drive", "DRIVE", apvts);
            addKnob("sod_tone", "TONE", apvts);
            addKnob("sod_level", "LEVEL", apvts);
            break;

        case PedalType::Chorus:
            enableAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                apvts, "chorus_enabled", enableButton);
            addKnob("chorus_rate", "RATE", apvts);
            addKnob("chorus_depth", "DEPTH", apvts);
            addKnob("chorus_mix", "MIX", apvts);
            break;

        case PedalType::Phaser:
            enableAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                apvts, "phaser_enabled", enableButton);
            addKnob("phaser_rate", "RATE", apvts);
            addKnob("phaser_depth", "DEPTH", apvts);
            addKnob("phaser_mix", "MIX", apvts);
            break;

        case PedalType::Delay:
            enableAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                apvts, "delay_enabled", enableButton);
            addKnob("delay_time", "TIME", apvts);
            addKnob("delay_feedback", "FDBK", apvts);
            addKnob("delay_mix", "MIX", apvts);
            break;

        case PedalType::Reverb:
            enableAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                apvts, "reverb_enabled", enableButton);
            addKnob("reverb_size", "SIZE", apvts);
            addKnob("reverb_damping", "DAMP", apvts);
            addKnob("reverb_mix", "MIX", apvts);
            break;

        case PedalType::EQ:
            enableAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
                apvts, "eq_enabled", enableButton);
            addKnob("eq_bass", "BASS", apvts);
            addKnob("eq_mid", "MID", apvts);
            addKnob("eq_treble", "TREBLE", apvts);
            addKnob("eq_presence", "PRES", apvts);
            break;
    }
}

void PedalComponent::addKnob(const juce::String& paramId, const juce::String& labelText,
                               juce::AudioProcessorValueTreeState& apvts)
{
    KnobInfo info;
    info.slider = std::make_unique<juce::Slider>(juce::Slider::RotaryHorizontalVerticalDrag,
                                                   juce::Slider::NoTextBox);
    info.slider->setLookAndFeel(&knobLnF);
    addAndMakeVisible(*info.slider);

    info.label = std::make_unique<juce::Label>("", labelText);
    info.label->setJustificationType(juce::Justification::centred);
    info.label->setFont(juce::Font(10.0f, juce::Font::bold));
    info.label->setColour(juce::Label::textColourId, juce::Colours::white.withAlpha(0.8f));
    addAndMakeVisible(*info.label);

    info.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        apvts, paramId, *info.slider);

    knobs.push_back(std::move(info));
}

void PedalComponent::drawPedalBody(juce::Graphics& g, juce::Rectangle<float> bounds)
{
    // Main body shadow
    g.setColour(juce::Colours::black.withAlpha(0.5f));
    g.fillRoundedRectangle(bounds.translated(3.0f, 4.0f), 8.0f);

    // Metal edge / bezel
    juce::ColourGradient bezelGrad(juce::Colour(0xFF888888), bounds.getX(), bounds.getY(),
                                    juce::Colour(0xFF444444), bounds.getRight(), bounds.getBottom(), true);
    g.setGradientFill(bezelGrad);
    g.fillRoundedRectangle(bounds, 8.0f);

    // Pedal body (powder-coated metal look)
    auto innerBounds = bounds.reduced(3.0f);
    juce::ColourGradient bodyGrad(pedalColour.brighter(0.15f), innerBounds.getX(), innerBounds.getY(),
                                   pedalColour.darker(0.2f), innerBounds.getRight(), innerBounds.getBottom(), false);
    g.setGradientFill(bodyGrad);
    g.fillRoundedRectangle(innerBounds, 6.0f);

    // Subtle texture overlay (brushed metal effect)
    g.setColour(juce::Colours::white.withAlpha(0.03f));
    for (float y = innerBounds.getY(); y < innerBounds.getBottom(); y += 2.0f)
    {
        g.drawHorizontalLine((int)y, innerBounds.getX() + 4.0f, innerBounds.getRight() - 4.0f);
    }

    // Top rubber grip area
    auto gripArea = innerBounds.withHeight(innerBounds.getHeight() * 0.12f);
    g.setColour(juce::Colours::black.withAlpha(0.15f));
    g.fillRoundedRectangle(gripArea.reduced(8.0f, 0.0f), 3.0f);

    // Bottom rubber grip
    auto bottomGrip = innerBounds.withTrimmedTop(innerBounds.getHeight() * 0.85f);
    g.setColour(juce::Colours::black.withAlpha(0.15f));
    g.fillRoundedRectangle(bottomGrip.reduced(8.0f, 0.0f), 3.0f);

    // Input/Output jack indicators
    float jackSize = 6.0f;
    // Input (right side)
    g.setColour(juce::Colour(0xFF666666));
    g.fillEllipse(innerBounds.getRight() - jackSize - 4.0f,
                  innerBounds.getCentreY() - jackSize * 0.5f,
                  jackSize, jackSize);
    // Output (left side)
    g.fillEllipse(innerBounds.getX() + 4.0f,
                  innerBounds.getCentreY() - jackSize * 0.5f,
                  jackSize, jackSize);
}

void PedalComponent::drawLED(juce::Graphics& g, float cx, float cy, float size)
{
    ledOn = enableButton.getToggleState();

    if (ledOn)
    {
        // LED glow
        g.setColour(juce::Colours::red.withAlpha(0.4f));
        g.fillEllipse(cx - size * 1.5f, cy - size * 1.5f, size * 3.0f, size * 3.0f);

        // LED body
        juce::ColourGradient ledGrad(juce::Colours::red.brighter(0.5f), cx, cy - size * 0.3f,
                                      juce::Colours::darkred, cx, cy + size * 0.3f, false);
        g.setGradientFill(ledGrad);
    }
    else
    {
        g.setColour(juce::Colour(0xFF400000));
    }
    g.fillEllipse(cx - size * 0.5f, cy - size * 0.5f, size, size);

    // LED bezel
    g.setColour(juce::Colour(0xFF333333));
    g.drawEllipse(cx - size * 0.5f - 1.0f, cy - size * 0.5f - 1.0f, size + 2.0f, size + 2.0f, 1.0f);
}

void PedalComponent::drawScrews(juce::Graphics& g, juce::Rectangle<float> bounds)
{
    float screwSize = 8.0f;
    float inset = 10.0f;

    auto drawScrew = [&](float x, float y)
    {
        // Screw head
        juce::ColourGradient screwGrad(juce::Colour(0xFFAAAAAA), x - screwSize * 0.3f, y - screwSize * 0.3f,
                                        juce::Colour(0xFF666666), x + screwSize * 0.3f, y + screwSize * 0.3f, false);
        g.setGradientFill(screwGrad);
        g.fillEllipse(x - screwSize * 0.5f, y - screwSize * 0.5f, screwSize, screwSize);

        // Phillips cross
        g.setColour(juce::Colour(0xFF444444));
        g.drawLine(x - 2.5f, y, x + 2.5f, y, 1.0f);
        g.drawLine(x, y - 2.5f, x, y + 2.5f, 1.0f);
    };

    drawScrew(bounds.getX() + inset, bounds.getY() + inset);
    drawScrew(bounds.getRight() - inset, bounds.getY() + inset);
    drawScrew(bounds.getX() + inset, bounds.getBottom() - inset);
    drawScrew(bounds.getRight() - inset, bounds.getBottom() - inset);
}

juce::Colour PedalComponent::getColourForType(PedalType type)
{
    switch (type)
    {
        case PedalType::NoiseGate:      return juce::Colour(0xFF2B2B2B);   // Black
        case PedalType::Boost:          return juce::Colour(0xFFD4A017);   // Gold
        case PedalType::Compressor:     return juce::Colour(0xFF4169E1);   // Royal Blue
        case PedalType::Overdrive:      return juce::Colour(0xFF3CB043);   // Green (TS808)
        case PedalType::Crunch:         return juce::Colour(0xFFCC5500);   // Orange
        case PedalType::Fuzz:           return juce::Colour(0xFF8B008B);   // Purple
        case PedalType::SuperOverdrive: return juce::Colour(0xFFFFD700);   // Yellow (SD-1)
        case PedalType::Chorus:         return juce::Colour(0xFF00CED1);   // Cyan
        case PedalType::Phaser:         return juce::Colour(0xFFFF6347);   // Tomato red
        case PedalType::Delay:          return juce::Colour(0xFF4682B4);   // Steel Blue
        case PedalType::Reverb:         return juce::Colour(0xFF708090);   // Slate Grey
        case PedalType::EQ:            return juce::Colour(0xFF8B4513);   // Brown
        default:                        return juce::Colour(0xFF555555);
    }
}

juce::String PedalComponent::getNameForType(PedalType type)
{
    switch (type)
    {
        case PedalType::NoiseGate:      return "NOISE GATE";
        case PedalType::Boost:          return "BOOST";
        case PedalType::Compressor:     return "COMPRESSOR";
        case PedalType::Overdrive:      return "OVERDRIVE";
        case PedalType::Crunch:         return "CRUNCH";
        case PedalType::Fuzz:           return "FUZZ";
        case PedalType::SuperOverdrive: return "SUPER OD";
        case PedalType::Chorus:         return "CHORUS";
        case PedalType::Phaser:         return "PHASER";
        case PedalType::Delay:          return "DELAY";
        case PedalType::Reverb:         return "REVERB";
        case PedalType::EQ:            return "EQ";
        default:                        return "PEDAL";
    }
}
