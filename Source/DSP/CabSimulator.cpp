#include "CabSimulator.h"
#include <cmath>

CabSimulator::CabSimulator()
{
    for (int ch = 0; ch < 2; ++ch)
    {
        lpFilter[ch] = std::make_unique<Filter>();
        hpFilter[ch] = std::make_unique<Filter>();
        resonanceFilter[ch] = std::make_unique<Filter>();
        micFilter[ch] = std::make_unique<Filter>();
    }
}

void CabSimulator::prepare(double sr, int /*samplesPerBlock*/)
{
    sampleRate = sr;
    updateFilters();
    for (int ch = 0; ch < 2; ++ch)
    {
        lpFilter[ch]->reset();
        hpFilter[ch]->reset();
        resonanceFilter[ch]->reset();
        micFilter[ch]->reset();
    }
}

void CabSimulator::process(juce::AudioBuffer<float>& buffer)
{
    if (!enabled) return;

    updateFilters();

    for (int ch = 0; ch < buffer.getNumChannels() && ch < 2; ++ch)
    {
        float* data = buffer.getWritePointer(ch);
        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            float x = data[i];
            x = hpFilter[ch]->processSample(x);
            x = resonanceFilter[ch]->processSample(x);
            x = lpFilter[ch]->processSample(x);
            x = micFilter[ch]->processSample(x);
            data[i] = x;
        }
    }
}

void CabSimulator::reset()
{
    for (int ch = 0; ch < 2; ++ch)
    {
        lpFilter[ch]->reset();
        hpFilter[ch]->reset();
        resonanceFilter[ch]->reset();
        micFilter[ch]->reset();
    }
}

void CabSimulator::setModel(CabModel m) { model = m; }
void CabSimulator::setMicPosition(float p) { micPos = juce::jlimit(0.0f, 1.0f, p); }
void CabSimulator::setEnabled(bool e) { enabled = e; }

void CabSimulator::updateFilters()
{
    float lpFreq, hpFreq, resFreq, resQ, resGainDB;

    switch (model)
    {
        case CabModel::OneByTwelve:
            lpFreq = 5000.0f;
            hpFreq = 100.0f;
            resFreq = 2500.0f;
            resQ = 1.5f;
            resGainDB = 3.0f;
            break;
        case CabModel::TwoByTwelve:
            lpFreq = 5500.0f;
            hpFreq = 90.0f;
            resFreq = 2000.0f;
            resQ = 1.2f;
            resGainDB = 4.0f;
            break;
        case CabModel::FourByTwelve:
            lpFreq = 4500.0f;
            hpFreq = 80.0f;
            resFreq = 1800.0f;
            resQ = 1.0f;
            resGainDB = 5.0f;
            break;
        case CabModel::FourByTwelveMesa:
            lpFreq = 4000.0f;
            hpFreq = 70.0f;
            resFreq = 1500.0f;
            resQ = 0.8f;
            resGainDB = 6.0f;
            break;
        default:
            lpFreq = 5000.0f;
            hpFreq = 80.0f;
            resFreq = 2000.0f;
            resQ = 1.0f;
            resGainDB = 3.0f;
    }

    // Mic position affects rolloff frequency
    float micLPFreq = lpFreq - micPos * 2000.0f;  // More off-axis = darker
    micLPFreq = std::max(micLPFreq, 2000.0f);

    auto lpCoeffs = FilterCoeffs::makeLowPass(sampleRate, lpFreq, 0.707);
    auto hpCoeffs = FilterCoeffs::makeHighPass(sampleRate, hpFreq, 0.707);
    auto resCoeffs = FilterCoeffs::makePeakFilter(sampleRate, resFreq, resQ,
        juce::Decibels::decibelsToGain(resGainDB));
    auto micCoeffs = FilterCoeffs::makeLowPass(sampleRate, micLPFreq, 0.5);

    for (int ch = 0; ch < 2; ++ch)
    {
        *lpFilter[ch]->coefficients = *lpCoeffs;
        *hpFilter[ch]->coefficients = *hpCoeffs;
        *resonanceFilter[ch]->coefficients = *resCoeffs;
        *micFilter[ch]->coefficients = *micCoeffs;
    }
}
