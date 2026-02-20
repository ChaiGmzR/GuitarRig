#include "Compressor.h"
#include <cmath>

Compressor::Compressor() { }

void Compressor::prepare(double sr, int /*samplesPerBlock*/)
{
    sampleRate = sr;
    envelope = 0.0f;
    updateCoefficients();
}

void Compressor::process(juce::AudioBuffer<float>& buffer)
{
    if (!enabled) return;

    const float threshLinear = juce::Decibels::decibelsToGain(threshDB);
    const float makeupLinear = juce::Decibels::decibelsToGain(makeupGainDB);

    for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
    {
        // Peak detection across channels
        float peak = 0.0f;
        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
            peak = std::max(peak, std::abs(buffer.getSample(ch, sample)));

        // Envelope follower
        if (peak > envelope)
            envelope = attackCoeff * envelope + (1.0f - attackCoeff) * peak;
        else
            envelope = releaseCoeff * envelope + (1.0f - releaseCoeff) * peak;

        // Compute gain reduction
        float gain = 1.0f;
        if (envelope > threshLinear)
        {
            float dbOver = juce::Decibels::gainToDecibels(envelope) - threshDB;
            float dbReduction = dbOver * (1.0f - 1.0f / ratio);
            gain = juce::Decibels::decibelsToGain(-dbReduction);
        }

        // Apply gain + makeup
        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
            buffer.setSample(ch, sample, buffer.getSample(ch, sample) * gain * makeupLinear);
    }
}

void Compressor::reset()
{
    envelope = 0.0f;
}

void Compressor::setThreshold(float t) { threshDB = t; }
void Compressor::setRatio(float r) { ratio = std::max(1.0f, r); }
void Compressor::setAttack(float a) { attackMs = a; updateCoefficients(); }
void Compressor::setRelease(float r) { releaseMs = r; updateCoefficients(); }
void Compressor::setMakeupGain(float g) { makeupGainDB = g; }
void Compressor::setEnabled(bool e) { enabled = e; }

void Compressor::updateCoefficients()
{
    if (sampleRate > 0.0)
    {
        attackCoeff = std::exp(-1.0f / (float)(sampleRate * attackMs * 0.001));
        releaseCoeff = std::exp(-1.0f / (float)(sampleRate * releaseMs * 0.001));
    }
}
