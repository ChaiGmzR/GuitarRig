#include "SuperOverdrive.h"
#include <cmath>

SuperOverdrive::SuperOverdrive() { }

void SuperOverdrive::prepare(double sr, int /*samplesPerBlock*/)
{
    sampleRate = sr;
    reset();
}

void SuperOverdrive::process(juce::AudioBuffer<float>& buffer)
{
    if (!enabled) return;

    // Boss SD-1 inspired: asymmetric clipping with mid-boost
    const float gainAmount = 2.0f + drive * 40.0f;
    const float toneFreq = 1000.0f + tone * 7000.0f;
    const float lpCoeff = std::exp(-2.0f * juce::MathConstants<float>::pi * toneFreq / (float)sampleRate);
    const float hpFreq = 200.0f;
    const float hpCoeff = std::exp(-2.0f * juce::MathConstants<float>::pi * hpFreq / (float)sampleRate);

    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        float* data = buffer.getWritePointer(ch);
        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            float x = data[i];

            // High-pass to tighten low end
            hpState[ch] = hpCoeff * (hpState[ch] + x - prevIn[ch]);
            prevIn[ch] = x;
            x = hpState[ch];

            // Mid-frequency boost (resonant peak around 1kHz)
            bpState[ch] = bpState[ch] * 0.95f + x * 0.05f;
            x = x + (x - bpState[ch]) * 1.5f;  // boost mids

            // Apply gain
            x *= gainAmount;

            // Asymmetric clipping (SD-1 style with diode pair)
            if (x > 0.0f)
            {
                // Positive: softer clip
                x = std::tanh(x * 0.8f);
            }
            else
            {
                // Negative: harder clip (one diode conducts earlier)
                x = -std::tanh(std::abs(x) * 1.2f) * 0.85f;
            }

            // Tone control
            lpState[ch] = lpCoeff * lpState[ch] + (1.0f - lpCoeff) * x;
            x = lpState[ch];

            data[i] = x * level;
        }
    }
}

void SuperOverdrive::reset()
{
    for (int ch = 0; ch < 2; ++ch)
    {
        lpState[ch] = 0.0f;
        hpState[ch] = 0.0f;
        prevIn[ch] = 0.0f;
        bpState[ch] = 0.0f;
    }
}

void SuperOverdrive::setDrive(float d) { drive = juce::jlimit(0.0f, 1.0f, d); }
void SuperOverdrive::setTone(float t) { tone = juce::jlimit(0.0f, 1.0f, t); }
void SuperOverdrive::setLevel(float l) { level = juce::jlimit(0.0f, 1.0f, l); }
void SuperOverdrive::setEnabled(bool e) { enabled = e; }
