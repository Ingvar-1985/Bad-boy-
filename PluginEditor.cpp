#include "PluginEditor.h"

namespace
{
const juce::Colour black (0xff171615);
const juce::Colour gold (0xffc5a15a);
const juce::Colour panel (0xffb89a5b);
const juce::Colour cream (0xffffe8b0);
}

BadBoyAudioProcessorEditor::BadBoyAudioProcessorEditor (BadBoyAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setSize (760, 430);
    title.setText ("BAD BOY", juce::dontSendNotification);
    title.setJustificationType (juce::Justification::centred);
    title.setColour (juce::Label::textColourId, cream);
    title.setFont (juce::Font (juce::FontOptions (28.0f, juce::Font::bold)));
    addAndMakeVisible (title);

    boostLabel.setText ("TS-9 BOOST", juce::dontSendNotification);
    ampLabel.setText ("JCM 800 PREAMP", juce::dontSendNotification);
    for (auto* label : { &boostLabel, &ampLabel })
    {
        label->setJustificationType (juce::Justification::centredLeft);
        label->setColour (juce::Label::textColourId, black);
        label->setFont (juce::Font (juce::FontOptions (15.0f, juce::Font::bold)));
        addAndMakeVisible (*label);
    }

    setupKnob (inputTrim, inputTrimLabel, "INPUT");
    setupKnob (drive, driveLabel, "DRIVE");
    setupKnob (tone, toneLabel, "TONE");
    setupKnob (level, levelLabel, "LEVEL");
    setupKnob (gain, gainLabel, "GAIN");
    setupKnob (treble, trebleLabel, "TREBLE");
    setupKnob (bass, bassLabel, "BASS");
    setupKnob (middle, middleLabel, "MIDDLE");
    setupKnob (master, masterLabel, "MASTER");

    boostButton.setClickingTogglesState (true);
    boostButton.setColour (juce::TextButton::buttonColourId, black);
    boostButton.setColour (juce::TextButton::textColourOffId, cream);
    boostButton.setColour (juce::TextButton::textColourOnId, cream);
    addAndMakeVisible (boostButton);

    auto& state = processor.parameters;
    inputTrimAttachment = std::make_unique<SliderAttachment> (state, "inputTrim", inputTrim);
    driveAttachment = std::make_unique<SliderAttachment> (state, "boostDrive", drive);
    toneAttachment = std::make_unique<SliderAttachment> (state, "boostTone", tone);
    levelAttachment = std::make_unique<SliderAttachment> (state, "boostLevel", level);
    gainAttachment = std::make_unique<SliderAttachment> (state, "gain", gain);
    trebleAttachment = std::make_unique<SliderAttachment> (state, "treble", treble);
    bassAttachment = std::make_unique<SliderAttachment> (state, "bass", bass);
    middleAttachment = std::make_unique<SliderAttachment> (state, "middle", middle);
    masterAttachment = std::make_unique<SliderAttachment> (state, "master", master);
    boostAttachment = std::make_unique<ButtonAttachment> (state, "boostOn", boostButton);
}

void BadBoyAudioProcessorEditor::setupKnob (juce::Slider& slider, juce::Label& label, const juce::String& text)
{
    slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 66, 18);
    slider.setColour (juce::Slider::rotarySliderFillColourId, gold);
    slider.setColour (juce::Slider::rotarySliderOutlineColourId, black);
    slider.setColour (juce::Slider::thumbColourId, cream);
    slider.setColour (juce::Slider::textBoxTextColourId, cream);
    slider.setColour (juce::Slider::textBoxBackgroundColourId, black);
    slider.setColour (juce::Slider::textBoxOutlineColourId, gold.withAlpha (0.5f));
    addAndMakeVisible (slider);

    label.setText (text, juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    label.setColour (juce::Label::textColourId, black);
    label.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));
    addAndMakeVisible (label);
}

void BadBoyAudioProcessorEditor::drawSection (juce::Graphics& g, juce::Rectangle<int> area, const juce::String& caption)
{
    g.setColour (panel);
    g.fillRoundedRectangle (area.toFloat(), 7.0f);
    g.setColour (black.withAlpha (0.75f));
    g.drawRoundedRectangle (area.toFloat(), 7.0f, 2.0f);
    g.setColour (black);
    g.setFont (juce::Font (juce::FontOptions (14.0f, juce::Font::bold)));
    g.drawText (caption, area.removeFromTop (28).reduced (10, 0), juce::Justification::centredLeft);
}

void BadBoyAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (black);
    g.setColour (juce::Colour (0xff292725));
    g.fillRoundedRectangle (8.0f, 8.0f, 744.0f, 414.0f, 12.0f);
    g.setColour (gold);
    g.drawRoundedRectangle (8.0f, 8.0f, 744.0f, 414.0f, 12.0f, 2.0f);

    drawSection (g, { 22, 82, 250, 318 }, "BOOST");
    drawSection (g, { 286, 82, 452, 318 }, "AMPLIFIER");

    // Decorative control-panel rivets.
    g.setColour (juce::Colour (0xffe2c98b));
    for (int x : { 20, 740 })
        for (int y : { 20, 410 })
        {
            g.fillEllipse (static_cast<float> (x), static_cast<float> (y), 7.0f, 7.0f);
            g.setColour (black.withAlpha (0.7f));
            g.drawLine (static_cast<float> (x + 1), static_cast<float> (y + 3), static_cast<float> (x + 6), static_cast<float> (y + 3), 1.0f);
            g.setColour (juce::Colour (0xffe2c98b));
        }
}

void BadBoyAudioProcessorEditor::resized()
{
    title.setBounds (250, 20, 260, 48);
    boostLabel.setBounds (35, 92, 210, 24);
    ampLabel.setBounds (300, 92, 420, 24);

    inputTrimLabel.setBounds (38, 128, 92, 18);
    inputTrim.setBounds (38, 148, 92, 108);
    driveLabel.setBounds (136, 128, 92, 18);
    drive.setBounds (136, 148, 92, 108);
    toneLabel.setBounds (38, 268, 92, 18);
    tone.setBounds (38, 286, 92, 104);
    levelLabel.setBounds (136, 268, 92, 18);
    level.setBounds (136, 286, 92, 104);
    boostButton.setBounds (72, 398, 122, 0);

    const int knobW = 92;
    const int startX = 300;
    const int row1Y = 132;
    const int row2Y = 270;
    auto place = [this, knobW] (juce::Slider& slider, juce::Label& label, int x, int y)
    {
        label.setBounds (x, y, knobW, 18);
        slider.setBounds (x, y + 18, knobW, 112);
    };
    place (gain, gainLabel, startX, row1Y);
    place (treble, trebleLabel, startX + 104, row1Y);
    place (middle, middleLabel, startX + 208, row1Y);
    place (bass, bassLabel, startX + 312, row1Y);
    place (master, masterLabel, startX + 156, row2Y);
    boostButton.setBounds (78, 390, 116, 24);
}
