#include "PluginProcessor.h"
#include "PluginEditor.h"

GuitarRigProcessor::GuitarRigProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

GuitarRigProcessor::~GuitarRigProcessor() { }

void GuitarRigProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    noiseGate.prepare(sampleRate, samplesPerBlock);
    boost.prepare(sampleRate, samplesPerBlock);
    compressor.prepare(sampleRate, samplesPerBlock);
    overdrive.prepare(sampleRate, samplesPerBlock);
    crunch.prepare(sampleRate, samplesPerBlock);
    fuzz.prepare(sampleRate, samplesPerBlock);
    superOverdrive.prepare(sampleRate, samplesPerBlock);
    ampSimulator.prepare(sampleRate, samplesPerBlock);
    cabSimulator.prepare(sampleRate, samplesPerBlock);
    eq.prepare(sampleRate, samplesPerBlock);
    chorus.prepare(sampleRate, samplesPerBlock);
    phaser.prepare(sampleRate, samplesPerBlock);
    delay.prepare(sampleRate, samplesPerBlock);
    reverb.prepare(sampleRate, samplesPerBlock);
}

void GuitarRigProcessor::releaseResources()
{
    noiseGate.reset();
    boost.reset();
    compressor.reset();
    overdrive.reset();
    crunch.reset();
    fuzz.reset();
    superOverdrive.reset();
    ampSimulator.reset();
    cabSimulator.reset();
    eq.reset();
    chorus.reset();
    phaser.reset();
    delay.reset();
    reverb.reset();
}

void GuitarRigProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int totalNumInputChannels = getTotalNumInputChannels();
    const int totalNumOutputChannels = getTotalNumOutputChannels();

    // Clear unused output channels
    for (int i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    // Update parameters from APVTS
    updateParametersFromAPVTS();

    // Measure input level
    inputLevelL.store(buffer.getRMSLevel(0, 0, buffer.getNumSamples()));
    if (buffer.getNumChannels() > 1)
        inputLevelR.store(buffer.getRMSLevel(1, 0, buffer.getNumSamples()));

    // ====== SIGNAL CHAIN ======

    // 1. Noise Gate (first to cut noise before any gain)
    noiseGate.process(buffer);

    // 2. Boost (clean level boost)
    boost.process(buffer);

    // 3. Compressor
    compressor.process(buffer);

    // 4. Drive pedals (typically you use one at a time, but all process if enabled)
    overdrive.process(buffer);
    crunch.process(buffer);
    fuzz.process(buffer);
    superOverdrive.process(buffer);

    // 5. Amplifier
    ampSimulator.process(buffer);

    // 6. Cabinet
    cabSimulator.process(buffer);

    // 7. Post-amp EQ
    eq.process(buffer);

    // 8. Modulation effects
    chorus.process(buffer);
    phaser.process(buffer);

    // 9. Time-based effects
    delay.process(buffer);
    reverb.process(buffer);

    // Measure output level
    outputLevelL.store(buffer.getRMSLevel(0, 0, buffer.getNumSamples()));
    if (buffer.getNumChannels() > 1)
        outputLevelR.store(buffer.getRMSLevel(1, 0, buffer.getNumSamples()));
}

juce::AudioProcessorEditor* GuitarRigProcessor::createEditor()
{
    return new GuitarRigEditor(*this);
}

void GuitarRigProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void GuitarRigProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState != nullptr)
        if (xmlState->hasTagName(apvts.state.getType()))
            apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
}

void GuitarRigProcessor::updateParametersFromAPVTS()
{
    // Noise Gate
    noiseGate.setEnabled(apvts.getRawParameterValue("ng_enabled")->load() > 0.5f);
    noiseGate.setThreshold(apvts.getRawParameterValue("ng_threshold")->load());
    noiseGate.setAttack(apvts.getRawParameterValue("ng_attack")->load());
    noiseGate.setRelease(apvts.getRawParameterValue("ng_release")->load());

    // Boost
    boost.setEnabled(apvts.getRawParameterValue("boost_enabled")->load() > 0.5f);
    boost.setGain(apvts.getRawParameterValue("boost_gain")->load());
    boost.setTreble(apvts.getRawParameterValue("boost_treble")->load());

    // Compressor
    compressor.setEnabled(apvts.getRawParameterValue("comp_enabled")->load() > 0.5f);
    compressor.setThreshold(apvts.getRawParameterValue("comp_threshold")->load());
    compressor.setRatio(apvts.getRawParameterValue("comp_ratio")->load());
    compressor.setAttack(apvts.getRawParameterValue("comp_attack")->load());
    compressor.setRelease(apvts.getRawParameterValue("comp_release")->load());

    // Overdrive
    overdrive.setEnabled(apvts.getRawParameterValue("od_enabled")->load() > 0.5f);
    overdrive.setDrive(apvts.getRawParameterValue("od_drive")->load());
    overdrive.setTone(apvts.getRawParameterValue("od_tone")->load());
    overdrive.setLevel(apvts.getRawParameterValue("od_level")->load());

    // Crunch
    crunch.setEnabled(apvts.getRawParameterValue("crunch_enabled")->load() > 0.5f);
    crunch.setGain(apvts.getRawParameterValue("crunch_gain")->load());
    crunch.setTone(apvts.getRawParameterValue("crunch_tone")->load());
    crunch.setVolume(apvts.getRawParameterValue("crunch_volume")->load());

    // Fuzz
    fuzz.setEnabled(apvts.getRawParameterValue("fuzz_enabled")->load() > 0.5f);
    fuzz.setFuzz(apvts.getRawParameterValue("fuzz_fuzz")->load());
    fuzz.setTone(apvts.getRawParameterValue("fuzz_tone")->load());
    fuzz.setLevel(apvts.getRawParameterValue("fuzz_level")->load());

    // Super Overdrive
    superOverdrive.setEnabled(apvts.getRawParameterValue("sod_enabled")->load() > 0.5f);
    superOverdrive.setDrive(apvts.getRawParameterValue("sod_drive")->load());
    superOverdrive.setTone(apvts.getRawParameterValue("sod_tone")->load());
    superOverdrive.setLevel(apvts.getRawParameterValue("sod_level")->load());

    // Amp
    ampSimulator.setEnabled(apvts.getRawParameterValue("amp_enabled")->load() > 0.5f);
    ampSimulator.setModel(static_cast<AmpSimulator::AmpModel>((int)apvts.getRawParameterValue("amp_model")->load()));
    ampSimulator.setInputGain(apvts.getRawParameterValue("amp_gain")->load());
    ampSimulator.setBass(apvts.getRawParameterValue("amp_bass")->load());
    ampSimulator.setMid(apvts.getRawParameterValue("amp_mid")->load());
    ampSimulator.setTreble(apvts.getRawParameterValue("amp_treble")->load());
    ampSimulator.setPresence(apvts.getRawParameterValue("amp_presence")->load());
    ampSimulator.setMasterVolume(apvts.getRawParameterValue("amp_master")->load());

    // Cabinet
    cabSimulator.setEnabled(apvts.getRawParameterValue("cab_enabled")->load() > 0.5f);
    cabSimulator.setModel(static_cast<CabSimulator::CabModel>((int)apvts.getRawParameterValue("cab_model")->load()));
    cabSimulator.setMicPosition(apvts.getRawParameterValue("cab_mic")->load());

    // EQ
    eq.setEnabled(apvts.getRawParameterValue("eq_enabled")->load() > 0.5f);
    eq.setBass(apvts.getRawParameterValue("eq_bass")->load());
    eq.setMid(apvts.getRawParameterValue("eq_mid")->load());
    eq.setTreble(apvts.getRawParameterValue("eq_treble")->load());
    eq.setPresence(apvts.getRawParameterValue("eq_presence")->load());

    // Chorus
    chorus.setEnabled(apvts.getRawParameterValue("chorus_enabled")->load() > 0.5f);
    chorus.setRate(apvts.getRawParameterValue("chorus_rate")->load());
    chorus.setDepth(apvts.getRawParameterValue("chorus_depth")->load());
    chorus.setMix(apvts.getRawParameterValue("chorus_mix")->load());

    // Phaser
    phaser.setEnabled(apvts.getRawParameterValue("phaser_enabled")->load() > 0.5f);
    phaser.setRate(apvts.getRawParameterValue("phaser_rate")->load());
    phaser.setDepth(apvts.getRawParameterValue("phaser_depth")->load());
    phaser.setMix(apvts.getRawParameterValue("phaser_mix")->load());

    // Delay
    delay.setEnabled(apvts.getRawParameterValue("delay_enabled")->load() > 0.5f);
    delay.setTime(apvts.getRawParameterValue("delay_time")->load());
    delay.setFeedback(apvts.getRawParameterValue("delay_feedback")->load());
    delay.setMix(apvts.getRawParameterValue("delay_mix")->load());

    // Reverb
    reverb.setEnabled(apvts.getRawParameterValue("reverb_enabled")->load() > 0.5f);
    reverb.setRoomSize(apvts.getRawParameterValue("reverb_size")->load());
    reverb.setDamping(apvts.getRawParameterValue("reverb_damping")->load());
    reverb.setMix(apvts.getRawParameterValue("reverb_mix")->load());
}

juce::AudioProcessorValueTreeState::ParameterLayout GuitarRigProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    auto addBool = [&](const juce::String& id, const juce::String& name, bool def) {
        params.push_back(std::make_unique<juce::AudioParameterBool>(
            juce::ParameterID{ id, 1 }, name, def));
    };
    auto addFloat = [&](const juce::String& id, const juce::String& name,
                        float min, float max, float def) {
        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{ id, 1 }, name,
            juce::NormalisableRange<float>(min, max, 0.01f), def));
    };
    auto addChoice = [&](const juce::String& id, const juce::String& name,
                         juce::StringArray choices, int def) {
        params.push_back(std::make_unique<juce::AudioParameterChoice>(
            juce::ParameterID{ id, 1 }, name, choices, def));
    };

    // Noise Gate
    addBool("ng_enabled", "Noise Gate On", true);
    addFloat("ng_threshold", "NG Threshold", -80.0f, 0.0f, -40.0f);
    addFloat("ng_attack", "NG Attack", 0.1f, 50.0f, 1.0f);
    addFloat("ng_release", "NG Release", 5.0f, 500.0f, 50.0f);

    // Boost
    addBool("boost_enabled", "Boost On", false);
    addFloat("boost_gain", "Boost Gain", 0.0f, 30.0f, 12.0f);
    addFloat("boost_treble", "Boost Treble", 0.0f, 1.0f, 0.5f);

    // Compressor
    addBool("comp_enabled", "Compressor On", false);
    addFloat("comp_threshold", "Comp Threshold", -60.0f, 0.0f, -20.0f);
    addFloat("comp_ratio", "Comp Ratio", 1.0f, 20.0f, 4.0f);
    addFloat("comp_attack", "Comp Attack", 0.1f, 100.0f, 10.0f);
    addFloat("comp_release", "Comp Release", 10.0f, 1000.0f, 100.0f);

    // Overdrive
    addBool("od_enabled", "Overdrive On", false);
    addFloat("od_drive", "OD Drive", 0.0f, 1.0f, 0.5f);
    addFloat("od_tone", "OD Tone", 0.0f, 1.0f, 0.5f);
    addFloat("od_level", "OD Level", 0.0f, 1.0f, 0.7f);

    // Crunch
    addBool("crunch_enabled", "Crunch On", false);
    addFloat("crunch_gain", "Crunch Gain", 0.0f, 1.0f, 0.6f);
    addFloat("crunch_tone", "Crunch Tone", 0.0f, 1.0f, 0.5f);
    addFloat("crunch_volume", "Crunch Volume", 0.0f, 1.0f, 0.7f);

    // Fuzz
    addBool("fuzz_enabled", "Fuzz On", false);
    addFloat("fuzz_fuzz", "Fuzz Amount", 0.0f, 1.0f, 0.7f);
    addFloat("fuzz_tone", "Fuzz Tone", 0.0f, 1.0f, 0.5f);
    addFloat("fuzz_level", "Fuzz Level", 0.0f, 1.0f, 0.5f);

    // Super Overdrive
    addBool("sod_enabled", "Super OD On", false);
    addFloat("sod_drive", "SOD Drive", 0.0f, 1.0f, 0.6f);
    addFloat("sod_tone", "SOD Tone", 0.0f, 1.0f, 0.5f);
    addFloat("sod_level", "SOD Level", 0.0f, 1.0f, 0.6f);

    // Amplifier
    addBool("amp_enabled", "Amp On", true);
    addChoice("amp_model", "Amp Model",
        { "Clean Twin", "British Crunch", "Recto High Gain", "AC30 Chime", "Modern Metal" }, 1);
    addFloat("amp_gain", "Amp Gain", 0.0f, 1.0f, 0.5f);
    addFloat("amp_bass", "Amp Bass", 0.0f, 1.0f, 0.5f);
    addFloat("amp_mid", "Amp Mid", 0.0f, 1.0f, 0.5f);
    addFloat("amp_treble", "Amp Treble", 0.0f, 1.0f, 0.5f);
    addFloat("amp_presence", "Amp Presence", 0.0f, 1.0f, 0.5f);
    addFloat("amp_master", "Amp Master", 0.0f, 1.0f, 0.5f);

    // Cabinet
    addBool("cab_enabled", "Cabinet On", true);
    addChoice("cab_model", "Cab Model",
        { "1x12 Open", "2x12 Open", "4x12 Closed", "4x12 Mesa" }, 2);
    addFloat("cab_mic", "Mic Position", 0.0f, 1.0f, 0.3f);

    // EQ
    addBool("eq_enabled", "EQ On", false);
    addFloat("eq_bass", "EQ Bass", -12.0f, 12.0f, 0.0f);
    addFloat("eq_mid", "EQ Mid", -12.0f, 12.0f, 0.0f);
    addFloat("eq_treble", "EQ Treble", -12.0f, 12.0f, 0.0f);
    addFloat("eq_presence", "EQ Presence", -12.0f, 12.0f, 0.0f);

    // Chorus
    addBool("chorus_enabled", "Chorus On", false);
    addFloat("chorus_rate", "Chorus Rate", 0.1f, 10.0f, 1.5f);
    addFloat("chorus_depth", "Chorus Depth", 0.0f, 1.0f, 0.5f);
    addFloat("chorus_mix", "Chorus Mix", 0.0f, 1.0f, 0.4f);

    // Phaser
    addBool("phaser_enabled", "Phaser On", false);
    addFloat("phaser_rate", "Phaser Rate", 0.1f, 10.0f, 0.5f);
    addFloat("phaser_depth", "Phaser Depth", 0.0f, 1.0f, 0.6f);
    addFloat("phaser_mix", "Phaser Mix", 0.0f, 1.0f, 0.5f);

    // Delay
    addBool("delay_enabled", "Delay On", false);
    addFloat("delay_time", "Delay Time", 50.0f, 2000.0f, 400.0f);
    addFloat("delay_feedback", "Delay Feedback", 0.0f, 0.95f, 0.4f);
    addFloat("delay_mix", "Delay Mix", 0.0f, 1.0f, 0.3f);

    // Reverb
    addBool("reverb_enabled", "Reverb On", false);
    addFloat("reverb_size", "Reverb Size", 0.0f, 1.0f, 0.5f);
    addFloat("reverb_damping", "Reverb Damping", 0.0f, 1.0f, 0.5f);
    addFloat("reverb_mix", "Reverb Mix", 0.0f, 1.0f, 0.3f);

    return { params.begin(), params.end() };
}

// Plugin instantiation
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new GuitarRigProcessor();
}
