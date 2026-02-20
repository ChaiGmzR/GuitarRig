#pragma once
#include <juce_dsp/juce_dsp.h>

class Chorus
{
public:
    Chorus();
    void prepare(double sampleRate, int samplesPerBlock);
    void process(juce::AudioBuffer<float>& buffer);
    void reset();

    void setRate(float rateHz);       // 0.1 to 10 Hz
    void setDepth(float depth);       // 0 to 1
    void setMix(float mix);           // 0 to 1
    void setEnabled(bool enabled);

    float getRate() const { return rateHz; }
    float getDepth() const { return depth; }
    float getMix() const { return mix; }
    bool isEnabled() const { return enabled; }

private:
    float rateHz = 1.5f;
    float depth = 0.5f;
    float mix = 0.4f;
    bool enabled = true;
    double sampleRate = 44100.0;

    juce::dsp::Chorus<float> chorusEngine;
};
