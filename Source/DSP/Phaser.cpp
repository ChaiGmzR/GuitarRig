#include "Phaser.h"

Phaser::Phaser() { }

void Phaser::prepare(double sr, int samplesPerBlock)
{
    sampleRate = sr;
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sr;
    spec.maximumBlockSize = (juce::uint32)samplesPerBlock;
    spec.numChannels = 2;
    phaserEngine.prepare(spec);
    phaserEngine.setRate(rateHz);
    phaserEngine.setDepth(depth);
    phaserEngine.setMix(mix);
    phaserEngine.setFeedback(feedback);
    phaserEngine.setCentreFrequency(1000.0f);
}

void Phaser::process(juce::AudioBuffer<float>& buffer)
{
    if (!enabled) return;

    phaserEngine.setRate(rateHz);
    phaserEngine.setDepth(depth);
    phaserEngine.setMix(mix);
    phaserEngine.setFeedback(feedback);

    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    phaserEngine.process(context);
}

void Phaser::reset()
{
    phaserEngine.reset();
}

void Phaser::setRate(float r) { rateHz = juce::jlimit(0.1f, 10.0f, r); }
void Phaser::setDepth(float d) { depth = juce::jlimit(0.0f, 1.0f, d); }
void Phaser::setMix(float m) { mix = juce::jlimit(0.0f, 1.0f, m); }
void Phaser::setFeedback(float f) { feedback = juce::jlimit(-0.95f, 0.95f, f); }
void Phaser::setEnabled(bool e) { enabled = e; }
