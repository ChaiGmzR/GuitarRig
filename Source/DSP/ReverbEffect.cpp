#include "ReverbEffect.h"

ReverbEffect::ReverbEffect() { }

void ReverbEffect::prepare(double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = (juce::uint32)samplesPerBlock;
    spec.numChannels = 2;
    reverb.prepare(spec);

    reverbParams.roomSize = roomSize;
    reverbParams.damping = damping;
    reverbParams.wetLevel = mix;
    reverbParams.dryLevel = 1.0f - mix;
    reverbParams.width = width;
    reverb.setParameters(reverbParams);
}

void ReverbEffect::process(juce::AudioBuffer<float>& buffer)
{
    if (!enabled) return;

    reverbParams.roomSize = roomSize;
    reverbParams.damping = damping;
    reverbParams.wetLevel = mix;
    reverbParams.dryLevel = 1.0f - mix;
    reverbParams.width = width;
    reverb.setParameters(reverbParams);

    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    reverb.process(context);
}

void ReverbEffect::reset()
{
    reverb.reset();
}

void ReverbEffect::setRoomSize(float s) { roomSize = juce::jlimit(0.0f, 1.0f, s); }
void ReverbEffect::setDamping(float d) { damping = juce::jlimit(0.0f, 1.0f, d); }
void ReverbEffect::setMix(float m) { mix = juce::jlimit(0.0f, 1.0f, m); }
void ReverbEffect::setWidth(float w) { width = juce::jlimit(0.0f, 1.0f, w); }
void ReverbEffect::setEnabled(bool e) { enabled = e; }
