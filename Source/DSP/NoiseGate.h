#pragma once
#include <juce_dsp/juce_dsp.h>

class NoiseGate
{
public:
    NoiseGate();
    void prepare(double sampleRate, int samplesPerBlock);
    void process(juce::AudioBuffer<float>& buffer);
    void reset();

    void setThreshold(float thresholdDB);    // -80 to 0 dB
    void setAttack(float attackMs);           // 0.1 to 50 ms
    void setRelease(float releaseMs);         // 5 to 500 ms
    void setEnabled(bool enabled);

    float getThreshold() const { return thresholdDB; }
    float getAttack() const { return attackMs; }
    float getRelease() const { return releaseMs; }
    bool isEnabled() const { return enabled; }

private:
    float thresholdDB = -40.0f;
    float attackMs = 1.0f;
    float releaseMs = 50.0f;
    bool enabled = true;

    double sampleRate = 44100.0;
    float envelope = 0.0f;
    float attackCoeff = 0.0f;
    float releaseCoeff = 0.0f;
    float gateGain = 0.0f;

    void updateCoefficients();
};
