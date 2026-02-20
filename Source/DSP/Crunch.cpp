#include "Crunch.h"
#include <cmath>

Crunch::Crunch() { }

void Crunch::prepare(double sr, int /*samplesPerBlock*/)
{
    sampleRate = sr;
    reset();
}

void Crunch::process(juce::AudioBuffer<float>& buffer)
{
    if (!enabled) return;

    const float gainAmount = 1.0f + gain * 20.0f;
    const float hpFreq = 120.0f;
    const float lpFreq = 2000.0f + tone * 6000.0f;
    const float hpCoeff = std::exp(-2.0f * juce::MathConstants<float>::pi * hpFreq / (float)sampleRate);
    const float lpCoeff = std::exp(-2.0f * juce::MathConstants<float>::pi * lpFreq / (float)sampleRate);

    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        float* data = buffer.getWritePointer(ch);
        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            float x = data[i];

            // High-pass filter to remove low-end mud
            hpState[ch] = hpCoeff * (hpState[ch] + x - prevInput[ch]);
            prevInput[ch] = x;
            x = hpState[ch];

            // Apply gain
            x *= gainAmount;

            // Hard clip with slight asymmetry (Marshall-like crunch)
            const float threshold = 0.7f;
            if (x > threshold)
                x = threshold + (x - threshold) / (1.0f + std::pow((x - threshold) / (1.0f - threshold), 2.0f));
            else if (x < -threshold * 0.9f)
                x = -threshold * 0.9f - (std::abs(x) - threshold * 0.9f) / (1.0f + std::pow((std::abs(x) - threshold * 0.9f) / (1.0f - threshold * 0.9f), 2.0f));

            // Low-pass tone filter
            lpState[ch] = lpCoeff * lpState[ch] + (1.0f - lpCoeff) * x;
            x = lpState[ch];

            // Volume
            data[i] = x * volume;
        }
    }
}

void Crunch::reset()
{
    for (int ch = 0; ch < 2; ++ch)
    {
        hpState[ch] = 0.0f;
        lpState[ch] = 0.0f;
        prevInput[ch] = 0.0f;
    }
}

void Crunch::setGain(float g) { gain = juce::jlimit(0.0f, 1.0f, g); }
void Crunch::setTone(float t) { tone = juce::jlimit(0.0f, 1.0f, t); }
void Crunch::setVolume(float v) { volume = juce::jlimit(0.0f, 1.0f, v); }
void Crunch::setEnabled(bool e) { enabled = e; }
