#include "AmpSimulator.h"
#include <cmath>

AmpSimulator::AmpSimulator()
{
    for (int ch = 0; ch < 2; ++ch)
    {
        inputHPFilter[ch] = std::make_unique<Filter>();
        toneStackBass[ch] = std::make_unique<Filter>();
        toneStackMid[ch] = std::make_unique<Filter>();
        toneStackTreble[ch] = std::make_unique<Filter>();
        presenceFilter[ch] = std::make_unique<Filter>();
        outputLPFilter[ch] = std::make_unique<Filter>();
    }
}

void AmpSimulator::prepare(double sr, int /*samplesPerBlock*/)
{
    sampleRate = sr;
    updateToneStack();
    for (int ch = 0; ch < 2; ++ch)
    {
        inputHPFilter[ch]->reset();
        toneStackBass[ch]->reset();
        toneStackMid[ch]->reset();
        toneStackTreble[ch]->reset();
        presenceFilter[ch]->reset();
        outputLPFilter[ch]->reset();
    }
}

void AmpSimulator::process(juce::AudioBuffer<float>& buffer)
{
    if (!enabled) return;

    updateToneStack();

    // Compute gain parameters based on amp model
    float preGain, tubesBias, numStages;
    switch (model)
    {
        case AmpModel::Clean:
            preGain = 1.0f + inputGain * 5.0f;
            tubesBias = 0.1f;
            numStages = 1;
            break;
        case AmpModel::Crunch:
            preGain = 2.0f + inputGain * 15.0f;
            tubesBias = 0.2f;
            numStages = 2;
            break;
        case AmpModel::HighGain:
            preGain = 5.0f + inputGain * 40.0f;
            tubesBias = 0.3f;
            numStages = 3;
            break;
        case AmpModel::British:
            preGain = 2.0f + inputGain * 12.0f;
            tubesBias = 0.15f;
            numStages = 2;
            break;
        case AmpModel::Modern:
            preGain = 8.0f + inputGain * 50.0f;
            tubesBias = 0.35f;
            numStages = 4;
            break;
        default:
            preGain = 2.0f;
            tubesBias = 0.2f;
            numStages = 2;
    }

    for (int ch = 0; ch < buffer.getNumChannels() && ch < 2; ++ch)
    {
        float* data = buffer.getWritePointer(ch);
        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            float x = data[i];

            // Input high-pass (coupling cap)
            x = inputHPFilter[ch]->processSample(x);

            // Pre-amp gain
            x *= preGain;

            // Tube stages (cascaded for more gain/saturation)
            for (int stage = 0; stage < (int)numStages; ++stage)
            {
                x = tubeStage(x, tubesBias, 1.0f + (float)stage * 0.5f);
                x *= 0.7f;  // Inter-stage attenuation
            }

            // Tone stack
            float bassOut = toneStackBass[ch]->processSample(x);
            float midOut = toneStackMid[ch]->processSample(x);
            float trebleOut = toneStackTreble[ch]->processSample(x);

            x = bassOut + midOut + trebleOut;
            x *= 0.33f;  // Normalize after summing 3 bands

            // Presence
            x = presenceFilter[ch]->processSample(x);

            // Output low-pass (speaker rolloff simulation)
            x = outputLPFilter[ch]->processSample(x);

            // Master volume
            x *= masterVolume;

            // Final soft limit
            x = std::tanh(x);

            data[i] = x;
        }
    }
}

void AmpSimulator::reset()
{
    for (int ch = 0; ch < 2; ++ch)
    {
        inputHPFilter[ch]->reset();
        toneStackBass[ch]->reset();
        toneStackMid[ch]->reset();
        toneStackTreble[ch]->reset();
        presenceFilter[ch]->reset();
        outputLPFilter[ch]->reset();
    }
}

float AmpSimulator::tubeStage(float x, float bias, float drive)
{
    // Tube triode model with asymmetric saturation
    x += bias;
    x *= drive;

    // Grid conduction (positive half)
    if (x > 0.0f)
    {
        // Softer saturation on positive half (12AX7-like)
        x = 1.0f - std::exp(-x);
    }
    else
    {
        // Harder cutoff on negative half
        float absX = std::abs(x);
        if (absX > 2.0f)
            x = -1.0f;
        else
            x = -(absX - (absX * absX * absX / 12.0f));
            if (x < -1.0f) x = -1.0f;
    }

    return x - bias * 0.5f;  // DC offset correction
}

void AmpSimulator::setModel(AmpModel m) { model = m; }
void AmpSimulator::setInputGain(float g) { inputGain = juce::jlimit(0.0f, 1.0f, g); }
void AmpSimulator::setBass(float b) { bass = juce::jlimit(0.0f, 1.0f, b); }
void AmpSimulator::setMid(float m) { mid = juce::jlimit(0.0f, 1.0f, m); }
void AmpSimulator::setTreble(float t) { treble = juce::jlimit(0.0f, 1.0f, t); }
void AmpSimulator::setPresence(float p) { presence = juce::jlimit(0.0f, 1.0f, p); }
void AmpSimulator::setMasterVolume(float v) { masterVolume = juce::jlimit(0.0f, 1.0f, v); }
void AmpSimulator::setEnabled(bool e) { enabled = e; }

void AmpSimulator::updateToneStack()
{
    float bassFreq = 120.0f;
    float midFreq = 800.0f;
    float trebleFreq = 3200.0f;
    float presFreq = 5000.0f;

    auto bassCoeffs = FilterCoeffs::makeLowShelf(sampleRate, bassFreq, 0.707,
        juce::Decibels::decibelsToGain((bass - 0.5f) * 24.0f));
    auto midCoeffs = FilterCoeffs::makePeakFilter(sampleRate, midFreq, 1.0,
        juce::Decibels::decibelsToGain((mid - 0.5f) * 20.0f));
    auto trebleCoeffs = FilterCoeffs::makeHighShelf(sampleRate, trebleFreq, 0.707,
        juce::Decibels::decibelsToGain((treble - 0.5f) * 24.0f));
    auto presCoeffs = FilterCoeffs::makePeakFilter(sampleRate, presFreq, 1.5,
        juce::Decibels::decibelsToGain((presence - 0.5f) * 16.0f));
    auto inputHPCoeffs = FilterCoeffs::makeHighPass(sampleRate, 80.0, 0.707);
    auto outputLPCoeffs = FilterCoeffs::makeLowPass(sampleRate, 8000.0, 0.5);

    for (int ch = 0; ch < 2; ++ch)
    {
        *inputHPFilter[ch]->coefficients = *inputHPCoeffs;
        *toneStackBass[ch]->coefficients = *bassCoeffs;
        *toneStackMid[ch]->coefficients = *midCoeffs;
        *toneStackTreble[ch]->coefficients = *trebleCoeffs;
        *presenceFilter[ch]->coefficients = *presCoeffs;
        *outputLPFilter[ch]->coefficients = *outputLPCoeffs;
    }
}
