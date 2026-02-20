#include "DelayEffect.h"
#include <cmath>
#include <cstring>

DelayEffect::DelayEffect() { }

void DelayEffect::prepare(double sr, int /*samplesPerBlock*/)
{
    sampleRate = sr;
    delaySamples = (int)(timeMs * 0.001 * sampleRate);
    if (delaySamples >= MAX_DELAY_SAMPLES) delaySamples = MAX_DELAY_SAMPLES - 1;
    reset();
}

void DelayEffect::process(juce::AudioBuffer<float>& buffer)
{
    if (!enabled) return;

    delaySamples = (int)(timeMs * 0.001 * sampleRate);
    if (delaySamples >= MAX_DELAY_SAMPLES) delaySamples = MAX_DELAY_SAMPLES - 1;
    if (delaySamples < 1) delaySamples = 1;

    for (int ch = 0; ch < buffer.getNumChannels() && ch < 2; ++ch)
    {
        float* data = buffer.getWritePointer(ch);
        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            float x = data[i];

            // Read from delay line
            int readPos = writePos - delaySamples;
            if (readPos < 0) readPos += MAX_DELAY_SAMPLES;

            float delayed = delayBuffer[ch][readPos];

            // Write new sample with feedback
            delayBuffer[ch][writePos] = x + delayed * feedback;

            // Mix dry and wet
            data[i] = x * (1.0f - mix) + delayed * mix;

            writePos = (writePos + 1) % MAX_DELAY_SAMPLES;
        }
    }
}

void DelayEffect::reset()
{
    std::memset(delayBuffer, 0, sizeof(delayBuffer));
    writePos = 0;
}

void DelayEffect::setTime(float t) { timeMs = juce::jlimit(50.0f, 2000.0f, t); }
void DelayEffect::setFeedback(float f) { feedback = juce::jlimit(0.0f, 0.95f, f); }
void DelayEffect::setMix(float m) { mix = juce::jlimit(0.0f, 1.0f, m); }
void DelayEffect::setEnabled(bool e) { enabled = e; }
