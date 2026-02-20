#include "Overdrive.h"
#include <cmath>

Overdrive::Overdrive() { }

void Overdrive::prepare(double sr, int /*samplesPerBlock*/)
{
    sampleRate = sr;
    reset();
}

void Overdrive::process(juce::AudioBuffer<float>& buffer)
{
    if (!enabled) return;

    const float gainAmount = 1.0f + drive * 30.0f;  // up to 31x gain
    const float outputLevel = level;
    const float toneFreq = 800.0f + tone * 7200.0f;  // 800 Hz to 8000 Hz
    const float toneCoeff = std::exp(-2.0f * juce::MathConstants<float>::pi * toneFreq / (float)sampleRate);

    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        float* data = buffer.getWritePointer(ch);
        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            float x = data[i];

            // Pre-gain
            x *= gainAmount;

            // Soft clipping (tube-like asymmetric)
            x = softClip(x);

            // Tone control (one-pole lowpass)
            toneFilterState[ch] = toneCoeff * toneFilterState[ch] + (1.0f - toneCoeff) * x;
            x = toneFilterState[ch];

            // Output level
            x *= outputLevel;

            data[i] = x;
        }
    }
}

void Overdrive::reset()
{
    toneFilterState[0] = toneFilterState[1] = 0.0f;
    preEmphState[0] = preEmphState[1] = 0.0f;
}

void Overdrive::setDrive(float d) { drive = juce::jlimit(0.0f, 1.0f, d); }
void Overdrive::setTone(float t) { tone = juce::jlimit(0.0f, 1.0f, t); }
void Overdrive::setLevel(float l) { level = juce::jlimit(0.0f, 1.0f, l); }
void Overdrive::setEnabled(bool e) { enabled = e; }

float Overdrive::softClip(float x)
{
    // Asymmetric soft clipping inspired by tube overdrive
    if (x > 0.0f)
        return 1.0f - std::exp(-x);       // Positive: exponential saturation
    else
        return -1.0f + std::exp(x);        // Negative: symmetric counterpart
}
