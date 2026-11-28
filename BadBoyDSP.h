#pragma once

#include <JuceHeader.h>

class BadBoyDSP
{
public:
    struct Controls
    {
        float inputTrim = 1.0f;   // linear, 0.25 .. 4.0
        float boostOn = 1.0f;
        float boostDrive = 0.272f;
        float boostTone = 0.376f;
        float boostLevel = 0.640f;
        float gain = 0.868f;
        float treble = 0.760f;
        float bass = 0.692f;
        float middle = 0.264f;
        float master = 0.584f;
    };

    void prepare (double sampleRate, int maximumBlockSize, int channels);
    void reset();
    void process (juce::dsp::AudioBlock<float> block, const Controls& controls);

private:
    struct OnePole
    {
        float state = 0.0f;
        float coefficient = 0.0f;

        void setLowPass (float cutoffHz, float sampleRate);
        float lowPass (float input);
        float highPass (float input);
        void clear() { state = 0.0f; }
    };

    struct ChannelState
    {
        OnePole coupling1, coupling2, coupling3, coupling4;
        OnePole boostLow;
        OnePole bassLow, trebleHigh, middleBandLow, middleBandHigh;
        float dcBlockX = 0.0f;
        float dcBlockY = 0.0f;
    };

    static float clamp01 (float x);
    static float pot (float position, float minimum, float maximum, bool audioTaper = false);
    static float triodeStage (float x, float drive, float bias, float headroom);
    static float diodePair (float x);

    void processOneSample (float& sample, ChannelState& state, const Controls& c, float sampleRate);

    double currentSampleRate = 44100.0;
    int activeChannels = 2;
    ChannelState channelStates[2];
};
