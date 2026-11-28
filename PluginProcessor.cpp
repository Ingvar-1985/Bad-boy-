#include "PluginProcessor.h"
#include "PluginEditor.h"

BadBoyAudioProcessor::BadBoyAudioProcessor()
    : AudioProcessor (BusesProperties()
          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "BADBOY", createParameterLayout())
{
    inputTrim = parameters.getRawParameterValue ("inputTrim");
    boostOn = parameters.getRawParameterValue ("boostOn");
    boostDrive = parameters.getRawParameterValue ("boostDrive");
    boostTone = parameters.getRawParameterValue ("boostTone");
    boostLevel = parameters.getRawParameterValue ("boostLevel");
    gain = parameters.getRawParameterValue ("gain");
    treble = parameters.getRawParameterValue ("treble");
    bass = parameters.getRawParameterValue ("bass");
    middle = parameters.getRawParameterValue ("middle");
    master = parameters.getRawParameterValue ("master");
}

juce::AudioProcessorValueTreeState::ParameterLayout BadBoyAudioProcessor::createParameterLayout()
{
    using APF = juce::AudioParameterFloat;
    using APB = juce::AudioParameterBool;
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add (std::make_unique<APF> ("inputTrim", "Input Trim", juce::NormalisableRange<float> (0.25f, 4.0f, 0.001f, 0.5f), 1.0f));
    layout.add (std::make_unique<APB> ("boostOn", "Boost", true));
    layout.add (std::make_unique<APF> ("boostDrive", "Drive", 0.0f, 1.0f, 0.272f));
    layout.add (std::make_unique<APF> ("boostTone", "Tone", 0.0f, 1.0f, 0.376f));
    layout.add (std::make_unique<APF> ("boostLevel", "Level", 0.0f, 1.0f, 0.640f));
    layout.add (std::make_unique<APF> ("gain", "Gain", 0.0f, 1.0f, 0.868f));
    layout.add (std::make_unique<APF> ("treble", "Treble", 0.0f, 1.0f, 0.760f));
    layout.add (std::make_unique<APF> ("bass", "Bass", 0.0f, 1.0f, 0.692f));
    layout.add (std::make_unique<APF> ("middle", "Middle", 0.0f, 1.0f, 0.264f));
    layout.add (std::make_unique<APF> ("master", "Master", 0.0f, 1.0f, 0.584f));
    return layout;
}

void BadBoyAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    const auto channels = juce::jlimit (1, 2, getTotalNumInputChannels());
    oversampling = std::make_unique<juce::dsp::Oversampling<float>> (
        static_cast<size_t> (channels), 1,
        juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true, true);
    oversampling->initProcessing (static_cast<size_t> (samplesPerBlock));
    setLatencySamples (static_cast<int> (std::ceil (oversampling->getLatencyInSamples())));
    dsp.prepare (sampleRate * 2.0, samplesPerBlock * 2, channels);
}

void BadBoyAudioProcessor::releaseResources()
{
    dsp.reset();
    if (oversampling != nullptr)
        oversampling->reset();
}

bool BadBoyAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto input = layouts.getMainInputChannelSet();
    const auto output = layouts.getMainOutputChannelSet();
    if (input != output)
        return false;
    return input == juce::AudioChannelSet::mono() || input == juce::AudioChannelSet::stereo();
}

void BadBoyAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    juce::ignoreUnused (midiMessages);

    const auto inputChannels = getTotalNumInputChannels();
    const auto outputChannels = getTotalNumOutputChannels();
    for (int ch = inputChannels; ch < outputChannels; ++ch)
        buffer.clear (ch, 0, buffer.getNumSamples());

    BadBoyDSP::Controls c;
    c.inputTrim = inputTrim->load();
    c.boostOn = boostOn->load();
    c.boostDrive = boostDrive->load();
    c.boostTone = boostTone->load();
    c.boostLevel = boostLevel->load();
    c.gain = gain->load();
    c.treble = treble->load();
    c.bass = bass->load();
    c.middle = middle->load();
    c.master = master->load();

    if (oversampling == nullptr)
        return;

    juce::dsp::AudioBlock<float> mainBlock (buffer);
    juce::dsp::AudioBlock<const float> inputBlock (mainBlock);
    auto oversampledBlock = oversampling->processSamplesUp (inputBlock);
    dsp.process (oversampledBlock, c);
    oversampling->processSamplesDown (mainBlock);
}

juce::AudioProcessorEditor* BadBoyAudioProcessor::createEditor()
{
    return new BadBoyAudioProcessorEditor (*this);
}

void BadBoyAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    const auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void BadBoyAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName (parameters.state.getType()))
        parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new BadBoyAudioProcessor();
}
