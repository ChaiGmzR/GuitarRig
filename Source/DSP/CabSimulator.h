#pragma once
#include <juce_dsp/juce_dsp.h>

class CabSimulator
{
public:
    enum class CabModel
    {
        OneByTwelve,    // 1x12 Open back (Fender style)
        TwoByTwelve,    // 2x12 Open back (Vox style)
        FourByTwelve,   // 4x12 Closed back (Marshall style)
        FourByTwelveMesa // 4x12 Closed back (Mesa style)
    };

    CabSimulator();
    void prepare(double sampleRate, int samplesPerBlock);
    void process(juce::AudioBuffer<float>& buffer);
    void reset();

    void setModel(CabModel model);
    void setMicPosition(float pos);   // 0 (on-axis) to 1 (off-axis)
    void setEnabled(bool enabled);

    CabModel getModel() const { return model; }
    float getMicPosition() const { return micPos; }
    bool isEnabled() const { return enabled; }

    static juce::String getModelName(CabModel m)
    {
        switch (m)
        {
            case CabModel::OneByTwelve:     return "1x12 Open";
            case CabModel::TwoByTwelve:     return "2x12 Open";
            case CabModel::FourByTwelve:    return "4x12 Closed";
            case CabModel::FourByTwelveMesa: return "4x12 Mesa";
            default: return "Unknown";
        }
    }

private:
    CabModel model = CabModel::FourByTwelve;
    float micPos = 0.3f;
    bool enabled = true;
    double sampleRate = 44100.0;

    using Filter = juce::dsp::IIR::Filter<float>;
    using FilterCoeffs = juce::dsp::IIR::Coefficients<float>;

    std::unique_ptr<Filter> lpFilter[2];
    std::unique_ptr<Filter> hpFilter[2];
    std::unique_ptr<Filter> resonanceFilter[2];
    std::unique_ptr<Filter> micFilter[2];

    void updateFilters();
};
