#pragma once
#include <juce_dsp/juce_dsp.h>

class Boost
{
public:
    Boost();
    void prepare(double sampleRate, int samplesPerBlock);
    void process(juce::AudioBuffer<float>& buffer);
    void reset();

    void setGain(float gainDB);       // 0 to 30 dB
    void setTreble(float treble);     // 0 to 1
    void setEnabled(bool enabled);

    float getGain() const { return gainDB; }
    float getTreble() const { return treble; }
    bool isEnabled() const { return enabled; }

private:
    float gainDB = 12.0f;
    float treble = 0.5f;
    bool enabled = true;
    double sampleRate = 44100.0;

    float hpState[2] = { 0.0f, 0.0f };
    float prevSample[2] = { 0.0f, 0.0f };
};
