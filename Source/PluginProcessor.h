#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

#include "DSP/NoiseGate.h"
#include "DSP/Overdrive.h"
#include "DSP/Crunch.h"
#include "DSP/Fuzz.h"
#include "DSP/Boost.h"
#include "DSP/SuperOverdrive.h"
#include "DSP/DelayEffect.h"
#include "DSP/ReverbEffect.h"
#include "DSP/AmpSimulator.h"
#include "DSP/CabSimulator.h"
#include "DSP/Compressor.h"
#include "DSP/Chorus.h"
#include "DSP/Phaser.h"
#include "DSP/EQ.h"

class GuitarRigProcessor : public juce::AudioProcessor
{
public:
    GuitarRigProcessor();
    ~GuitarRigProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 2.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // Public access to DSP modules for UI
    NoiseGate& getNoiseGate() { return noiseGate; }
    Boost& getBoost() { return boost; }
    Compressor& getCompressor() { return compressor; }
    Overdrive& getOverdrive() { return overdrive; }
    Crunch& getCrunch() { return crunch; }
    Fuzz& getFuzz() { return fuzz; }
    SuperOverdrive& getSuperOverdrive() { return superOverdrive; }
    AmpSimulator& getAmpSimulator() { return ampSimulator; }
    CabSimulator& getCabSimulator() { return cabSimulator; }
    EQ& getEQ() { return eq; }
    Chorus& getChorus() { return chorus; }
    Phaser& getPhaser() { return phaser; }
    DelayEffect& getDelay() { return delay; }
    ReverbEffect& getReverb() { return reverb; }

    juce::AudioProcessorValueTreeState& getApvts() { return apvts; }

    // Input level for metering
    std::atomic<float> inputLevelL{ 0.0f };
    std::atomic<float> inputLevelR{ 0.0f };
    std::atomic<float> outputLevelL{ 0.0f };
    std::atomic<float> outputLevelR{ 0.0f };

private:
    // Signal chain order (typical guitar rig):
    // Input -> NoiseGate -> Boost -> Compressor -> Overdrive/Crunch/Fuzz/SuperOD
    //       -> Amp -> Cab -> EQ -> Chorus -> Phaser -> Delay -> Reverb -> Output

    NoiseGate noiseGate;
    Boost boost;
    Compressor compressor;
    Overdrive overdrive;
    Crunch crunch;
    Fuzz fuzz;
    SuperOverdrive superOverdrive;
    AmpSimulator ampSimulator;
    CabSimulator cabSimulator;
    EQ eq;
    Chorus chorus;
    Phaser phaser;
    DelayEffect delay;
    ReverbEffect reverb;

    juce::AudioProcessorValueTreeState apvts;
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    void updateParametersFromAPVTS();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GuitarRigProcessor)
};
