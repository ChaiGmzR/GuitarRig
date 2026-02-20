#include "PluginEditor.h"

GuitarRigEditor::GuitarRigEditor(GuitarRigProcessor& p)
    : AudioProcessorEditor(&p),
      processorRef(p),
      ampSection(p.getApvts()),
      pedalBoard(p.getApvts())
{
    // Window size
    setSize(1200, 820);
    setResizable(true, true);
    setResizeLimits(900, 650, 1920, 1200);

    addAndMakeVisible(header);
    addAndMakeVisible(signalChain);
    addAndMakeVisible(ampSection);

    // Pedalboard in a viewport for scrolling if needed
    pedalViewport.setViewedComponent(&pedalBoard, false);
    pedalViewport.setScrollBarsShown(false, true);
    addAndMakeVisible(pedalViewport);

    // Start timer for metering
    startTimerHz(30);
}

GuitarRigEditor::~GuitarRigEditor()
{
    stopTimer();
}

void GuitarRigEditor::paint(juce::Graphics& g)
{
    // Dark background with subtle gradient
    juce::ColourGradient bgGrad(juce::Colour(0xFF0D0D0D), 0.0f, 0.0f,
                                 juce::Colour(0xFF151515), 0.0f, (float)getHeight(), false);
    g.setGradientFill(bgGrad);
    g.fillAll();

    // Section dividers
    auto bounds = getLocalBounds();
    int headerH = 50;
    int signalH = 45;
    int ampH = (int)((bounds.getHeight() - headerH - signalH) * 0.42f);

    g.setColour(juce::Colour(0xFF333333));
    g.drawHorizontalLine(headerH, 0.0f, (float)getWidth());
    g.drawHorizontalLine(headerH + signalH, 0.0f, (float)getWidth());
    g.drawHorizontalLine(headerH + signalH + ampH, 0.0f, (float)getWidth());
}

void GuitarRigEditor::resized()
{
    auto bounds = getLocalBounds();
    int headerH = 50;
    int signalH = 45;
    int ampH = (int)((bounds.getHeight() - headerH - signalH) * 0.42f);
    int pedalH = bounds.getHeight() - headerH - signalH - ampH;

    header.setBounds(bounds.removeFromTop(headerH));
    signalChain.setBounds(bounds.removeFromTop(signalH));
    ampSection.setBounds(bounds.removeFromTop(ampH));

    // Pedalboard - wider than viewport for scrolling
    int pedalBoardWidth = std::max(bounds.getWidth(), 1100);
    pedalBoard.setSize(pedalBoardWidth, pedalH - 4);
    pedalViewport.setBounds(bounds);
}

void GuitarRigEditor::timerCallback()
{
    // Update metering
    signalChain.setInputLevel(processorRef.inputLevelL.load(),
                               processorRef.inputLevelR.load());
    signalChain.setOutputLevel(processorRef.outputLevelL.load(),
                                processorRef.outputLevelR.load());
}
