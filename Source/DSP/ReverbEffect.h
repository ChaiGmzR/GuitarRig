#pragma once
#include <juce_dsp/juce_dsp.h>

class ReverbEffect
{
public:
    ReverbEffect();
    void prepare(double sampleRate, int samplesPerBlock);
    void process(juce::AudioBuffer<float>& buffer);
    void reset();

    void setRoomSize(float size);     // 0 to 1
    void setDamping(float damping);   // 0 to 1
    void setMix(float mix);           // 0 to 1
    void setWidth(float width);       // 0 to 1
    void setEnabled(bool enabled);

    float getRoomSize() const { return roomSize; }
    float getDamping() const { return damping; }
    float getMix() const { return mix; }
    float getWidth() const { return width; }
    bool isEnabled() const { return enabled; }

private:
    float roomSize = 0.5f;
    float damping = 0.5f;
    float mix = 0.3f;
    float width = 0.8f;
    bool enabled = true;

    juce::dsp::Reverb reverb;
    juce::dsp::Reverb::Parameters reverbParams;
};
