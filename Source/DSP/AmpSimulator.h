#pragma once
#include <juce_dsp/juce_dsp.h>

class AmpSimulator
{
public:
    // Amp models inspired by classic amps
    enum class AmpModel
    {
        Clean,          // Fender Twin-style clean
        Crunch,         // Marshall JCM800-style crunch
        HighGain,       // Mesa Boogie Dual Rectifier-style
        British,        // Vox AC30-style
        Modern          // Peavey 5150-style high gain
    };

    AmpSimulator();
    void prepare(double sampleRate, int samplesPerBlock);
    void process(juce::AudioBuffer<float>& buffer);
    void reset();

    void setModel(AmpModel model);
    void setInputGain(float gain);        // 0 to 1
    void setBass(float bass);             // 0 to 1
    void setMid(float mid);              // 0 to 1
    void setTreble(float treble);         // 0 to 1
    void setPresence(float presence);     // 0 to 1
    void setMasterVolume(float volume);   // 0 to 1
    void setEnabled(bool enabled);

    AmpModel getModel() const { return model; }
    float getInputGain() const { return inputGain; }
    float getBass() const { return bass; }
    float getMid() const { return mid; }
    float getTreble() const { return treble; }
    float getPresence() const { return presence; }
    float getMasterVolume() const { return masterVolume; }
    bool isEnabled() const { return enabled; }

    static juce::String getModelName(AmpModel m)
    {
        switch (m)
        {
            case AmpModel::Clean:    return "Clean Twin";
            case AmpModel::Crunch:   return "British Crunch";
            case AmpModel::HighGain: return "Recto High Gain";
            case AmpModel::British:  return "AC30 Chime";
            case AmpModel::Modern:   return "Modern Metal";
            default: return "Unknown";
        }
    }

private:
    AmpModel model = AmpModel::Crunch;
    float inputGain = 0.5f;
    float bass = 0.5f;
    float mid = 0.5f;
    float treble = 0.5f;
    float presence = 0.5f;
    float masterVolume = 0.5f;
    bool enabled = true;
    double sampleRate = 44100.0;

    // Pre-amp tube stages
    float tubeStage(float x, float bias, float drive);

    // Filter states
    using Filter = juce::dsp::IIR::Filter<float>;
    using FilterCoeffs = juce::dsp::IIR::Coefficients<float>;

    std::unique_ptr<Filter> inputHPFilter[2];
    std::unique_ptr<Filter> toneStackBass[2];
    std::unique_ptr<Filter> toneStackMid[2];
    std::unique_ptr<Filter> toneStackTreble[2];
    std::unique_ptr<Filter> presenceFilter[2];
    std::unique_ptr<Filter> outputLPFilter[2];

    void updateToneStack();
};
