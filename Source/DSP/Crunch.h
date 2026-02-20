#pragma once
#include <juce_dsp/juce_dsp.h>

class Crunch
{
public:
    Crunch();
    void prepare(double sampleRate, int samplesPerBlock);
    void process(juce::AudioBuffer<float>& buffer);
    void reset();

    void setGain(float gain);         // 0 to 1
    void setTone(float tone);         // 0 to 1
    void setVolume(float volume);     // 0 to 1
    void setEnabled(bool enabled);

    float getGain() const { return gain; }
    float getTone() const { return tone; }
    float getVolume() const { return volume; }
    bool isEnabled() const { return enabled; }

private:
    float gain = 0.6f;
    float tone = 0.5f;
    float volume = 0.7f;
    bool enabled = true;
    double sampleRate = 44100.0;

    // State for filters
    float hpState[2] = { 0.0f, 0.0f };
    float lpState[2] = { 0.0f, 0.0f };
    float prevInput[2] = { 0.0f, 0.0f };
};
