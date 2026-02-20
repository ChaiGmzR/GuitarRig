#include "Boost.h"
#include <cmath>

Boost::Boost() { }

void Boost::prepare(double sr, int /*samplesPerBlock*/)
{
    sampleRate = sr;
    reset();
}

void Boost::process(juce::AudioBuffer<float>& buffer)
{
    if (!enabled) return;

    const float linearGain = juce::Decibels::decibelsToGain(gainDB);
    const float trebleBoostFreq = 2000.0f + treble * 6000.0f;
    const float trebleCoeff = std::exp(-2.0f * juce::MathConstants<float>::pi * trebleBoostFreq / (float)sampleRate);

    for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
    {
        float* data = buffer.getWritePointer(ch);
        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            float x = data[i];

            // Clean boost with gain
            x *= linearGain;

            // Treble emphasis (high-shelf approximation via HP mix)
            float hp = x - (trebleCoeff * hpState[ch] + (1.0f - trebleCoeff) * x);
            hpState[ch] = trebleCoeff * hpState[ch] + (1.0f - trebleCoeff) * x;

            x = x + hp * treble * 2.0f;   // Add treble boost

            // Soft limit to prevent clipping
            x = std::tanh(x);

            data[i] = x;
        }
    }
}

void Boost::reset()
{
    hpState[0] = hpState[1] = 0.0f;
    prevSample[0] = prevSample[1] = 0.0f;
}

void Boost::setGain(float g) { gainDB = juce::jlimit(0.0f, 30.0f, g); }
void Boost::setTreble(float t) { treble = juce::jlimit(0.0f, 1.0f, t); }
void Boost::setEnabled(bool e) { enabled = e; }
