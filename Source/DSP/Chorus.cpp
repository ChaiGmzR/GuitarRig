#include "Chorus.h"

Chorus::Chorus() { }

void Chorus::prepare(double sr, int samplesPerBlock)
{
    sampleRate = sr;
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sr;
    spec.maximumBlockSize = (juce::uint32)samplesPerBlock;
    spec.numChannels = 2;
    chorusEngine.prepare(spec);
    chorusEngine.setRate(rateHz);
    chorusEngine.setDepth(depth);
    chorusEngine.setMix(mix);
    chorusEngine.setCentreDelay(7.0f);
    chorusEngine.setFeedback(-0.2f);
}

void Chorus::process(juce::AudioBuffer<float>& buffer)
{
    if (!enabled) return;

    chorusEngine.setRate(rateHz);
    chorusEngine.setDepth(depth);
    chorusEngine.setMix(mix);

    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    chorusEngine.process(context);
}

void Chorus::reset()
{
    chorusEngine.reset();
}

void Chorus::setRate(float r) { rateHz = juce::jlimit(0.1f, 10.0f, r); }
void Chorus::setDepth(float d) { depth = juce::jlimit(0.0f, 1.0f, d); }
void Chorus::setMix(float m) { mix = juce::jlimit(0.0f, 1.0f, m); }
void Chorus::setEnabled(bool e) { enabled = e; }
