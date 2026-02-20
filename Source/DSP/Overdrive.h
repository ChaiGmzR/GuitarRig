#pragma once
#include <juce_dsp/juce_dsp.h>

class Overdrive
{
public:
    Overdrive();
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
    float drive = 0.5f;
    float tone = 0.5f;
    float level = 0.7f;
    bool enabled = true;

    double sampleRate = 44100.0;

    // Tone filter (simple one-pole lowpass)
    float toneFilterState[2] = { 0.0f, 0.0f };

    // Pre-emphasis filter
    float preEmphState[2] = { 0.0f, 0.0f };

    float softClip(float x);
};
