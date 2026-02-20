#include "AmpComponent.h"

AmpComponent::AmpComponent(juce::AudioProcessorValueTreeState& apvts)
{
    ampKnobLnF.setKnobStyle(KnobLookAndFeel::KnobStyle::Amp);
    ampKnobLnF.setKnobColour(juce::Colour(0xFF1A1A1A));

    // Enable button
    enableButton.setButtonText("AMP ON");
    enableButton.setLookAndFeel(&switchLnF);
    addAndMakeVisible(enableButton);
    enableAttach = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        apvts, "amp_enabled", enableButton);

    // Model selector
    modelSelector.addItem("Clean Twin", 1);
    modelSelector.addItem("British Crunch", 2);
    modelSelector.addItem("Recto High Gain", 3);
    modelSelector.addItem("AC30 Chime", 4);
    modelSelector.addItem("Modern Metal", 5);
    modelSelector.setSelectedId(2);
    addAndMakeVisible(modelSelector);
    modelAttach = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        apvts, "amp_model", modelSelector);

    // Amp knobs
    setupKnob(gainKnob, gainLabel, "GAIN");
    setupKnob(bassKnob, bassLabel, "BASS");
    setupKnob(midKnob, midLabel, "MID");
    setupKnob(trebleKnob, trebleLabel, "TREBLE");
    setupKnob(presenceKnob, presenceLabel, "PRESENCE");
    setupKnob(masterKnob, masterLabel, "MASTER");

    gainAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "amp_gain", gainKnob);
    bassAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "amp_bass", bassKnob);
    midAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "amp_mid", midKnob);
    trebleAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "amp_treble", trebleKnob);
    presenceAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "amp_presence", presenceKnob);
    masterAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, "amp_master", masterKnob);

    // Cabinet controls
    cabEnable.setButtonText("CAB ON");
    cabEnable.setLookAndFeel(&switchLnF);
    addAndMakeVisible(cabEnable);
    cabEnableAttach = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        apvts, "cab_enabled", cabEnable);

    cabModelSelector.addItem("1x12 Open", 1);
    cabModelSelector.addItem("2x12 Open", 2);
    cabModelSelector.addItem("4x12 Closed", 3);
    cabModelSelector.addItem("4x12 Mesa", 4);
    cabModelSelector.setSelectedId(3);
    addAndMakeVisible(cabModelSelector);
    cabModelAttach = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        apvts, "cab_model", cabModelSelector);

    setupKnob(cabMicKnob, cabMicLabel, "MIC POS");
    cabMicAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        apvts, "cab_mic", cabMicKnob);
}

AmpComponent::~AmpComponent()
{
    enableButton.setLookAndFeel(nullptr);
    cabEnable.setLookAndFeel(nullptr);
    gainKnob.setLookAndFeel(nullptr);
    bassKnob.setLookAndFeel(nullptr);
    midKnob.setLookAndFeel(nullptr);
    trebleKnob.setLookAndFeel(nullptr);
    presenceKnob.setLookAndFeel(nullptr);
    masterKnob.setLookAndFeel(nullptr);
    cabMicKnob.setLookAndFeel(nullptr);
}

void AmpComponent::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    // === AMP HEAD (top 60%) ===
    auto ampBounds = bounds.withHeight(bounds.getHeight() * 0.58f);
    drawAmpBody(g, ampBounds);

    // === CABINET (bottom 40%) ===
    auto cabBounds = bounds.withTrimmedTop(bounds.getHeight() * 0.60f);
    drawCabinetSection(g, cabBounds);
}

void AmpComponent::resized()
{
    auto bounds = getLocalBounds();
    auto ampArea = bounds.withHeight(bounds.getHeight() * 58 / 100);
    auto cabArea = bounds.withTrimmedTop(bounds.getHeight() * 60 / 100);

    // Control panel area (top portion of amp)
    auto controlPanel = ampArea.reduced(20, 0).withHeight(ampArea.getHeight() * 55 / 100)
                                .withY(ampArea.getY() + 15);

    // Model selector and enable button
    enableButton.setBounds(controlPanel.getX(), controlPanel.getY(),
                          60, 30);
    modelSelector.setBounds(controlPanel.getX() + 70, controlPanel.getY(),
                           160, 28);

    // Knobs row
    int knobY = controlPanel.getY() + 38;
    int knobSize = 65;
    int knobSpacing = (controlPanel.getWidth() - 6 * knobSize) / 7;
    int labelH = 16;

    auto placeKnob = [&](juce::Slider& knob, juce::Label& label, int index) {
        int x = controlPanel.getX() + knobSpacing + index * (knobSize + knobSpacing);
        knob.setBounds(x, knobY, knobSize, knobSize);
        label.setBounds(x, knobY + knobSize, knobSize, labelH);
    };

    placeKnob(gainKnob, gainLabel, 0);
    placeKnob(bassKnob, bassLabel, 1);
    placeKnob(midKnob, midLabel, 2);
    placeKnob(trebleKnob, trebleLabel, 3);
    placeKnob(presenceKnob, presenceLabel, 4);
    placeKnob(masterKnob, masterLabel, 5);

    // Cabinet controls
    auto cabControlArea = cabArea.reduced(20, 10);
    cabEnable.setBounds(cabControlArea.getX(), cabControlArea.getY(), 60, 30);
    cabModelSelector.setBounds(cabControlArea.getX() + 70, cabControlArea.getY(), 140, 28);

    int cabKnobSize = 55;
    cabMicKnob.setBounds(cabControlArea.getX() + 230, cabControlArea.getY() - 5, cabKnobSize, cabKnobSize);
    cabMicLabel.setBounds(cabControlArea.getX() + 230, cabControlArea.getY() + cabKnobSize - 5,
                          cabKnobSize, 16);
}

void AmpComponent::setupKnob(juce::Slider& knob, juce::Label& label, const juce::String& text)
{
    knob.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    knob.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    knob.setLookAndFeel(&ampKnobLnF);
    addAndMakeVisible(knob);

    label.setText(text, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setFont(juce::Font(11.0f, juce::Font::bold));
    label.setColour(juce::Label::textColourId, juce::Colour(0xFFDDCCAA));
    addAndMakeVisible(label);
}

void AmpComponent::drawAmpBody(juce::Graphics& g, juce::Rectangle<float> bounds)
{
    // Shadow
    g.setColour(juce::Colours::black.withAlpha(0.6f));
    g.fillRoundedRectangle(bounds.translated(4.0f, 4.0f), 6.0f);

    // Tolex covering
    drawTolex(g, bounds);

    // Chrome face plate (control panel background)
    auto faceplate = bounds.reduced(15.0f, 10.0f).withHeight(bounds.getHeight() * 0.55f);
    juce::ColourGradient faceplateGrad(juce::Colour(0xFF2A2520), faceplate.getX(), faceplate.getY(),
                                        juce::Colour(0xFF1A1815), faceplate.getRight(), faceplate.getBottom(), false);
    g.setGradientFill(faceplateGrad);
    g.fillRoundedRectangle(faceplate, 3.0f);

    // Gold trim line
    g.setColour(juce::Colour(0xFFCCAA66));
    g.drawRoundedRectangle(faceplate, 3.0f, 1.5f);

    // Brand text
    g.setColour(juce::Colour(0xFFDDCCAA));
    g.setFont(juce::Font(22.0f, juce::Font::bold));
    g.drawText("GUITAR RIG STUDIO", faceplate.withTrimmedLeft(faceplate.getWidth() * 0.4f)
               .withHeight(30.0f).translated(0.0f, 2.0f),
               juce::Justification::centredRight, true);

    // Grill cloth (lower part of amp head)
    auto grillArea = bounds.reduced(15.0f).withTrimmedTop(bounds.getHeight() * 0.55f);
    drawGrillCloth(g, grillArea);

    // Metal corners
    float cornerSize = 20.0f;
    g.setColour(juce::Colour(0xFF888888));
    auto drawCorner = [&](float x, float y, float angle)
    {
        juce::Path corner;
        corner.addTriangle(0.0f, 0.0f, cornerSize, 0.0f, 0.0f, cornerSize);
        g.fillPath(corner, juce::AffineTransform::rotation(angle).translated(x, y));
    };
    drawCorner(bounds.getX() + 2.0f, bounds.getY() + 2.0f, 0.0f);
    drawCorner(bounds.getRight() - 2.0f, bounds.getY() + 2.0f, juce::MathConstants<float>::halfPi);
    drawCorner(bounds.getX() + 2.0f, bounds.getBottom() - 2.0f, -juce::MathConstants<float>::halfPi);
    drawCorner(bounds.getRight() - 2.0f, bounds.getBottom() - 2.0f, juce::MathConstants<float>::pi);

    // Handle
    float handleWidth = 120.0f;
    float handleHeight = 12.0f;
    float handleX = bounds.getCentreX() - handleWidth * 0.5f;
    float handleY = bounds.getY() - 2.0f;

    g.setColour(juce::Colour(0xFF333333));
    g.fillRoundedRectangle(handleX, handleY, handleWidth, handleHeight, 4.0f);
    g.setColour(juce::Colour(0xFF555555));
    g.drawRoundedRectangle(handleX, handleY, handleWidth, handleHeight, 4.0f, 1.0f);
}

void AmpComponent::drawTolex(juce::Graphics& g, juce::Rectangle<float> bounds)
{
    // Black tolex texture
    juce::ColourGradient tolexGrad(juce::Colour(0xFF2A2520), bounds.getX(), bounds.getY(),
                                    juce::Colour(0xFF1E1B18), bounds.getRight(), bounds.getBottom(), false);
    g.setGradientFill(tolexGrad);
    g.fillRoundedRectangle(bounds, 6.0f);

    // Subtle grain texture
    g.setColour(juce::Colours::white.withAlpha(0.02f));
    for (float y = bounds.getY(); y < bounds.getBottom(); y += 3.0f)
    {
        for (float x = bounds.getX(); x < bounds.getRight(); x += 4.0f)
        {
            if (((int)(x * 7.0f + y * 13.0f)) % 5 == 0)
                g.fillRect(x, y, 2.0f, 1.0f);
        }
    }

    // Piping (white edge trim)
    g.setColour(juce::Colour(0xFF9B8B6B).withAlpha(0.5f));
    g.drawRoundedRectangle(bounds.reduced(1.0f), 6.0f, 2.0f);
}

void AmpComponent::drawGrillCloth(juce::Graphics& g, juce::Rectangle<float> bounds)
{
    // Grill cloth background
    g.setColour(juce::Colour(0xFF3A3530));
    g.fillRoundedRectangle(bounds, 3.0f);

    // Basket weave pattern
    g.setColour(juce::Colour(0xFF4A453E));
    float step = 6.0f;
    for (float y = bounds.getY(); y < bounds.getBottom(); y += step)
    {
        for (float x = bounds.getX(); x < bounds.getRight(); x += step)
        {
            int ix = (int)(x / step);
            int iy = (int)(y / step);
            if ((ix + iy) % 2 == 0)
                g.fillRect(x, y, step * 0.5f, step * 0.5f);
        }
    }

    // Frame
    g.setColour(juce::Colour(0xFF222222));
    g.drawRoundedRectangle(bounds, 3.0f, 2.0f);
}

void AmpComponent::drawCabinetSection(juce::Graphics& g, juce::Rectangle<float> bounds)
{
    // Cabinet body
    g.setColour(juce::Colours::black.withAlpha(0.5f));
    g.fillRoundedRectangle(bounds.translated(3.0f, 3.0f), 6.0f);

    drawTolex(g, bounds);

    // Speaker grill
    auto grillArea = bounds.reduced(20.0f, 8.0f);
    grillArea = grillArea.withTrimmedLeft(grillArea.getWidth() * 0.45f);
    g.setColour(juce::Colour(0xFF2A2520));
    g.fillRoundedRectangle(grillArea, 3.0f);

    // Speaker cone pattern
    float speakerCx = grillArea.getCentreX();
    float speakerCy = grillArea.getCentreY();
    float speakerR = std::min(grillArea.getWidth(), grillArea.getHeight()) * 0.4f;

    g.setColour(juce::Colour(0xFF333333));
    g.fillEllipse(speakerCx - speakerR, speakerCy - speakerR, speakerR * 2.0f, speakerR * 2.0f);

    // Concentric rings (speaker cone)
    for (float r = speakerR * 0.2f; r < speakerR; r += speakerR * 0.2f)
    {
        g.setColour(juce::Colour(0xFF3A3A3A));
        g.drawEllipse(speakerCx - r, speakerCy - r, r * 2.0f, r * 2.0f, 1.0f);
    }

    // Dust cap
    float capR = speakerR * 0.25f;
    g.setColour(juce::Colour(0xFF444444));
    g.fillEllipse(speakerCx - capR, speakerCy - capR, capR * 2.0f, capR * 2.0f);

    // Cabinet label
    g.setColour(juce::Colour(0xFFDDCCAA));
    g.setFont(juce::Font(14.0f, juce::Font::bold));
    g.drawText("CABINET", bounds.reduced(20.0f, 0.0f).withHeight(25.0f).withY(bounds.getY() + 5.0f),
               juce::Justification::left, true);
}

void AmpComponent::drawControlPanel(juce::Graphics& g, juce::Rectangle<float> bounds)
{
    // Already handled in drawAmpBody
    juce::ignoreUnused(g, bounds);
}
