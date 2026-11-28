#pragma once

#include <JuceHeader.h>
#include "BadBoyDSP.h"

class BadBoyAudioProcessor final : public juce::AudioProcessor
{
public:
    BadBoyAudioProcessor();
    ~BadBoyAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState parameters;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    BadBoyDSP dsp;
    std::unique_ptr<juce::dsp::Oversampling<float>> oversampling;
    std::atomic<float>* inputTrim = nullptr;
    std::atomic<float>* boostOn = nullptr;
    std::atomic<float>* boostDrive = nullptr;
    std::atomic<float>* boostTone = nullptr;
    std::atomic<float>* boostLevel = nullptr;
    std::atomic<float>* gain = nullptr;
    std::atomic<float>* treble = nullptr;
    std::atomic<float>* bass = nullptr;
    std::atomic<float>* middle = nullptr;
    std::atomic<float>* master = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BadBoyAudioProcessor)
};
