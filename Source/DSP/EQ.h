#pragma once
#include <juce_dsp/juce_dsp.h>

class EQ
{
public:
    EQ();
    void prepare(double sampleRate, int samplesPerBlock);
    void process(juce::AudioBuffer<float>& buffer);
    void reset();

    void setBass(float bassDB);       // -12 to +12 dB
    void setMid(float midDB);         // -12 to +12 dB
    void setTreble(float trebleDB);   // -12 to +12 dB
    void setPresence(float presDB);   // -12 to +12 dB
    void setEnabled(bool enabled);

    float getBass() const { return bassDB; }
    float getMid() const { return midDB; }
    float getTreble() const { return trebleDB; }
    float getPresence() const { return presenceDB; }
    bool isEnabled() const { return enabled; }

private:
    float bassDB = 0.0f;
    float midDB = 0.0f;
    float trebleDB = 0.0f;
    float presenceDB = 0.0f;
    bool enabled = true;
    double sampleRate = 44100.0;

    using Filter = juce::dsp::IIR::Filter<float>;
    using FilterCoeffs = juce::dsp::IIR::Coefficients<float>;

    // Stereo filter pairs
    std::unique_ptr<Filter> bassFilter[2];
    std::unique_ptr<Filter> midFilter[2];
    std::unique_ptr<Filter> trebleFilter[2];
    std::unique_ptr<Filter> presenceFilter[2];

    void updateFilters();
};
