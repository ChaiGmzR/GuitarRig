#include "Fuzz.h"
#include <cmath>

Fuzz::Fuzz() { }

void Fuzz::prepare(double sr, int /*samplesPerBlock*/)
{
    sampleRate = sr;
    reset();
}

void Fuzz::process(juce::AudioBuffer<float>& buffer)
{
    if (!enabled) return;

    const float fuzzGain = 5.0f + fuzz * 95.0f;   // Extreme gain for fuzz
    const float lpFreq = 1500.0f + tone * 5000.0f;
    const float lpCoeff = std::exp(-2.0f * juce::MathConstants<float>::pi * lpFreq / (float)sampleRate);

    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        float* data = buffer.getWritePointer(ch);
        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            float x = data[i];

            // Heavy gain
            x *= fuzzGain;

            // Germanium transistor-style clipping
            // Asymmetric hard clip with smooth transitions
            if (x > 0.0f)
            {
                x = std::tanh(x * 2.0f) * 0.8f;       // Positive: hard tanh clip
            }
            else
            {
                // Negative: even harder clip (diode-like)
                x = -std::tanh(std::abs(x) * 3.0f) * 0.6f;
            }

            // Add some octave-up effect (rectification artifact)
            float rectified = std::abs(x) * 0.15f * fuzz;
            x += rectified;

            // Tone filter
            lpState[ch] = lpCoeff * lpState[ch] + (1.0f - lpCoeff) * x;
            x = lpState[ch];

            data[i] = x * level;
        }
    }
}

void Fuzz::reset()
{
    lpState[0] = lpState[1] = 0.0f;
}

void Fuzz::setFuzz(float f) { fuzz = juce::jlimit(0.0f, 1.0f, f); }
void Fuzz::setTone(float t) { tone = juce::jlimit(0.0f, 1.0f, t); }
void Fuzz::setLevel(float l) { level = juce::jlimit(0.0f, 1.0f, l); }
void Fuzz::setEnabled(bool e) { enabled = e; }
