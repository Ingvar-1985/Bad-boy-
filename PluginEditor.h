#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class BadBoyAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit BadBoyAudioProcessorEditor (BadBoyAudioProcessor&);
    ~BadBoyAudioProcessorEditor() override = default;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    BadBoyAudioProcessor& processor;
    juce::Label title;
    juce::Label boostLabel, ampLabel;
    juce::TextButton boostButton { "BOOST ON" };
    juce::Slider inputTrim, drive, tone, level, gain, treble, bass, middle, master;
    juce::Label inputTrimLabel, driveLabel, toneLabel, levelLabel, gainLabel;
    juce::Label trebleLabel, bassLabel, middleLabel, masterLabel;

    std::unique_ptr<SliderAttachment> inputTrimAttachment, driveAttachment, toneAttachment;
    std::unique_ptr<SliderAttachment> levelAttachment, gainAttachment, trebleAttachment;
    std::unique_ptr<SliderAttachment> bassAttachment, middleAttachment, masterAttachment;
    std::unique_ptr<ButtonAttachment> boostAttachment;

    void setupKnob (juce::Slider&, juce::Label&, const juce::String&);
    void drawSection (juce::Graphics&, juce::Rectangle<int>, const juce::String&);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BadBoyAudioProcessorEditor)
};
