#pragma once
#include <juce_dsp/juce_dsp.h>

class Fuzz
{
public:
    Fuzz();
    void prepare(double sampleRate, int samplesPerBlock);
    void process(juce::AudioBuffer<float>& buffer);
    void reset();

    void setFuzz(float fuzz);         // 0 to 1
    void setTone(float tone);         // 0 to 1
    void setLevel(float level);       // 0 to 1
    void setEnabled(bool enabled);

    float getFuzz() const { return fuzz; }
    float getTone() const { return tone; }
    float getLevel() const { return level; }
    bool isEnabled() const { return enabled; }

private:
    float fuzz = 0.7f;
    float tone = 0.5f;
    float level = 0.5f;
    bool enabled = true;
    double sampleRate = 44100.0;

    float lpState[2] = { 0.0f, 0.0f };
};
