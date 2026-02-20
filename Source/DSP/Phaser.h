#pragma once
#include <juce_dsp/juce_dsp.h>

class Phaser
{
public:
    Phaser();
    void prepare(double sampleRate, int samplesPerBlock);
    void process(juce::AudioBuffer<float>& buffer);
    void reset();

    void setRate(float rateHz);
    void setDepth(float depth);
    void setMix(float mix);
    void setFeedback(float feedback);
    void setEnabled(bool enabled);

    float getRate() const { return rateHz; }
    float getDepth() const { return depth; }
    float getMix() const { return mix; }
    float getFeedback() const { return feedback; }
    bool isEnabled() const { return enabled; }

private:
    float rateHz = 0.5f;
    float depth = 0.6f;
    float mix = 0.5f;
    float feedback = 0.3f;
    bool enabled = true;
    double sampleRate = 44100.0;

    juce::dsp::Phaser<float> phaserEngine;
};
