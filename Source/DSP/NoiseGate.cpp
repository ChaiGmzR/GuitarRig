#include "NoiseGate.h"
#include <cmath>

NoiseGate::NoiseGate() { }

void NoiseGate::prepare(double sr, int /*samplesPerBlock*/)
{
    sampleRate = sr;
    envelope = 0.0f;
    gateGain = 0.0f;
    updateCoefficients();
}

void NoiseGate::process(juce::AudioBuffer<float>& buffer)
{
    if (!enabled) return;

    const float thresholdLinear = juce::Decibels::decibelsToGain(thresholdDB);
    const int numSamples = buffer.getNumSamples();
    const int numChannels = buffer.getNumChannels();

    for (int sample = 0; sample < numSamples; ++sample)
    {
        // Detect peak across all channels
        float peak = 0.0f;
        for (int ch = 0; ch < numChannels; ++ch)
            peak = std::max(peak, std::abs(buffer.getSample(ch, sample)));

        // Envelope follower
        if (peak > envelope)
            envelope = attackCoeff * envelope + (1.0f - attackCoeff) * peak;
        else
            envelope = releaseCoeff * envelope + (1.0f - releaseCoeff) * peak;

        // Gate decision with smooth transition
        float targetGain = (envelope > thresholdLinear) ? 1.0f : 0.0f;

        // Smooth gain changes
        const float smoothCoeff = (targetGain > gateGain) ? attackCoeff : releaseCoeff;
        gateGain = smoothCoeff * gateGain + (1.0f - smoothCoeff) * targetGain;

        // Apply gain
        for (int ch = 0; ch < numChannels; ++ch)
            buffer.setSample(ch, sample, buffer.getSample(ch, sample) * gateGain);
    }
}

void NoiseGate::reset()
{
    envelope = 0.0f;
    gateGain = 0.0f;
}

void NoiseGate::setThreshold(float t) { thresholdDB = t; }
void NoiseGate::setAttack(float a) { attackMs = a; updateCoefficients(); }
void NoiseGate::setRelease(float r) { releaseMs = r; updateCoefficients(); }
void NoiseGate::setEnabled(bool e) { enabled = e; }

void NoiseGate::updateCoefficients()
{
    if (sampleRate > 0.0)
    {
        attackCoeff = std::exp(-1.0f / (float)(sampleRate * attackMs * 0.001));
        releaseCoeff = std::exp(-1.0f / (float)(sampleRate * releaseMs * 0.001));
    }
}
