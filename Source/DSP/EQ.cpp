#include "EQ.h"

EQ::EQ()
{
    for (int ch = 0; ch < 2; ++ch)
    {
        bassFilter[ch] = std::make_unique<Filter>();
        midFilter[ch] = std::make_unique<Filter>();
        trebleFilter[ch] = std::make_unique<Filter>();
        presenceFilter[ch] = std::make_unique<Filter>();
    }
}

void EQ::prepare(double sr, int /*samplesPerBlock*/)
{
    sampleRate = sr;
    updateFilters();
    for (int ch = 0; ch < 2; ++ch)
    {
        bassFilter[ch]->reset();
        midFilter[ch]->reset();
        trebleFilter[ch]->reset();
        presenceFilter[ch]->reset();
    }
}

void EQ::process(juce::AudioBuffer<float>& buffer)
{
    if (!enabled) return;

    updateFilters();

    for (int ch = 0; ch < buffer.getNumChannels() && ch < 2; ++ch)
    {
        auto* data = buffer.getWritePointer(ch);
        const int numSamples = buffer.getNumSamples();

        for (int i = 0; i < numSamples; ++i)
        {
            float sample = data[i];
            sample = bassFilter[ch]->processSample(sample);
            sample = midFilter[ch]->processSample(sample);
            sample = trebleFilter[ch]->processSample(sample);
            sample = presenceFilter[ch]->processSample(sample);
            data[i] = sample;
        }
    }
}

void EQ::reset()
{
    for (int ch = 0; ch < 2; ++ch)
    {
        bassFilter[ch]->reset();
        midFilter[ch]->reset();
        trebleFilter[ch]->reset();
        presenceFilter[ch]->reset();
    }
}

void EQ::setBass(float b) { bassDB = juce::jlimit(-12.0f, 12.0f, b); }
void EQ::setMid(float m) { midDB = juce::jlimit(-12.0f, 12.0f, m); }
void EQ::setTreble(float t) { trebleDB = juce::jlimit(-12.0f, 12.0f, t); }
void EQ::setPresence(float p) { presenceDB = juce::jlimit(-12.0f, 12.0f, p); }
void EQ::setEnabled(bool e) { enabled = e; }

void EQ::updateFilters()
{
    auto bassCoeffs = FilterCoeffs::makeLowShelf(sampleRate, 200.0, 0.707,
        juce::Decibels::decibelsToGain(bassDB));
    auto midCoeffs = FilterCoeffs::makePeakFilter(sampleRate, 800.0, 1.0,
        juce::Decibels::decibelsToGain(midDB));
    auto trebleCoeffs = FilterCoeffs::makeHighShelf(sampleRate, 3200.0, 0.707,
        juce::Decibels::decibelsToGain(trebleDB));
    auto presCoeffs = FilterCoeffs::makePeakFilter(sampleRate, 5000.0, 1.0,
        juce::Decibels::decibelsToGain(presenceDB));

    for (int ch = 0; ch < 2; ++ch)
    {
        *bassFilter[ch]->coefficients = *bassCoeffs;
        *midFilter[ch]->coefficients = *midCoeffs;
        *trebleFilter[ch]->coefficients = *trebleCoeffs;
        *presenceFilter[ch]->coefficients = *presCoeffs;
    }
}
