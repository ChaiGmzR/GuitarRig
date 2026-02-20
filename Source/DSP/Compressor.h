#pragma once
#include <juce_dsp/juce_dsp.h>

class Compressor
{
public:
    Compressor();
    void prepare(double sampleRate, int samplesPerBlock);
    void process(juce::AudioBuffer<float>& buffer);
    void reset();

    void setThreshold(float threshDB);
    void setRatio(float ratio);
    void setAttack(float attackMs);
    void setRelease(float releaseMs);
    void setMakeupGain(float gainDB);
    void setEnabled(bool enabled);

    float getThreshold() const { return threshDB; }
    float getRatio() const { return ratio; }
    float getAttack() const { return attackMs; }
    float getRelease() const { return releaseMs; }
    float getMakeupGain() const { return makeupGainDB; }
    bool isEnabled() const { return enabled; }

private:
    float threshDB = -20.0f;
    float ratio = 4.0f;
    float attackMs = 10.0f;
    float releaseMs = 100.0f;
    float makeupGainDB = 0.0f;
    bool enabled = true;
    double sampleRate = 44100.0;

    float envelope = 0.0f;
    float attackCoeff = 0.0f;
    float releaseCoeff = 0.0f;

    void updateCoefficients();
};
