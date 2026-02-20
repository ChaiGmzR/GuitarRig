#pragma once
#include <juce_dsp/juce_dsp.h>

class DelayEffect
{
public:
    DelayEffect();
    void prepare(double sampleRate, int samplesPerBlock);
    void process(juce::AudioBuffer<float>& buffer);
    void reset();

    void setTime(float timeMs);       // 50 to 2000 ms
    void setFeedback(float fb);       // 0 to 0.95
    void setMix(float mix);           // 0 to 1
    void setEnabled(bool enabled);

    float getTime() const { return timeMs; }
    float getFeedback() const { return feedback; }
    float getMix() const { return mix; }
    bool isEnabled() const { return enabled; }

private:
    float timeMs = 400.0f;
    float feedback = 0.4f;
    float mix = 0.3f;
    bool enabled = true;
    double sampleRate = 44100.0;

    static constexpr int MAX_DELAY_SAMPLES = 192000;  // ~2s at 96kHz
    float delayBuffer[2][MAX_DELAY_SAMPLES] = {};
    int writePos = 0;
    int delaySamples = 0;
};
