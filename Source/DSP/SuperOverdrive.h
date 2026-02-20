#pragma once
#include <juce_dsp/juce_dsp.h>

class SuperOverdrive
{
public:
    SuperOverdrive();
    void prepare(double sampleRate, int samplesPerBlock);
    void process(juce::AudioBuffer<float>& buffer);
    void reset();

    void setDrive(float drive);       // 0 to 1
    void setTone(float tone);         // 0 to 1
    void setLevel(float level);       // 0 to 1
    void setEnabled(bool enabled);

    float getDrive() const { return drive; }
    float getTone() const { return tone; }
    float getLevel() const { return level; }
    bool isEnabled() const { return enabled; }

private:
    float drive = 0.6f;
    float tone = 0.5f;
    float level = 0.6f;
    bool enabled = true;
    double sampleRate = 44100.0;

    float lpState[2] = { 0.0f, 0.0f };
    float hpState[2] = { 0.0f, 0.0f };
    float prevIn[2] = { 0.0f, 0.0f };
    float bpState[2] = { 0.0f, 0.0f };
};
