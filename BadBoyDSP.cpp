#include "BadBoyDSP.h"
#include <cmath>

namespace
{
constexpr float pi = 3.14159265358979323846f;

float safeTanh (float x)
{
    return std::tanh (juce::jlimit (-12.0f, 12.0f, x));
}
}

void BadBoyDSP::OnePole::setLowPass (float cutoffHz, float sampleRate)
{
    const auto fc = juce::jlimit (5.0f, sampleRate * 0.45f, cutoffHz);
    coefficient = 1.0f - std::exp (-2.0f * pi * fc / sampleRate);
}

float BadBoyDSP::OnePole::lowPass (float input)
{
    state += coefficient * (input - state);
    return state;
}

float BadBoyDSP::OnePole::highPass (float input)
{
    return input - lowPass (input);
}

float BadBoyDSP::clamp01 (float x)
{
    return juce::jlimit (0.0f, 1.0f, x);
}

float BadBoyDSP::pot (float position, float minimum, float maximum, bool audioTaper)
{
    auto p = clamp01 (position);
    if (audioTaper)
        p = p * p;
    return minimum + (maximum - minimum) * p;
}

float BadBoyDSP::triodeStage (float x, float drive, float bias, float headroom)
{
    // Smooth asymmetric triode-like transfer. This is a stable real-time model,
    // not a full nonlinear nodal/SPICE solution of Celine's tube model.
    const auto biased = x * drive + bias;
    const auto positive = safeTanh (biased * 1.22f);
    const auto negative = safeTanh (biased * 0.88f);
    const auto asym = biased >= 0.0f ? positive : negative;
    return asym * headroom;
}

float BadBoyDSP::diodePair (float x)
{
    // Symmetric 1N4148 pair approximation in the TS-style feedback path.
    constexpr float knee = 0.58f;
    const auto magnitude = std::abs (x);
    const auto clipped = magnitude <= knee
        ? magnitude
        : knee + (1.0f - knee) * std::tanh ((magnitude - knee) / (1.0f - knee));
    return std::copysign (clipped, x);
}

void BadBoyDSP::prepare (double sampleRate, int, int channels)
{
    currentSampleRate = juce::jmax (22050.0, sampleRate);
    activeChannels = juce::jlimit (1, 2, channels);
    reset();

    const auto sr = static_cast<float> (currentSampleRate);
    for (auto& s : channelStates)
    {
        // Coupling caps and their associated resistive loads from the supplied
        // schematic are represented by the corresponding RC high-pass corners.
        // 22 nF / 470 kOhm ~= 15.4 Hz; 470 pF / 470 kOhm ~= 720 Hz;
        // 2.2 nF / 470 kOhm ~= 154 Hz.
        s.coupling1.setLowPass (15.4f, sr);
        s.coupling2.setLowPass (720.0f, sr);
        s.coupling3.setLowPass (154.0f, sr);
        s.coupling4.setLowPass (15.4f, sr);
        s.boostLow.setLowPass (720.0f, sr); // TS low-frequency shaping
        s.bassLow.setLowPass (180.0f, sr);
        s.trebleHigh.setLowPass (3200.0f, sr);
        s.middleBandLow.setLowPass (450.0f, sr);
        s.middleBandHigh.setLowPass (1800.0f, sr);
    }
}

void BadBoyDSP::reset()
{
    for (auto& s : channelStates)
    {
        s.coupling1.clear(); s.coupling2.clear();
        s.coupling3.clear(); s.coupling4.clear();
        s.boostLow.clear();
        s.bassLow.clear(); s.trebleHigh.clear();
        s.middleBandLow.clear(); s.middleBandHigh.clear();
        s.dcBlockX = 0.0f;
        s.dcBlockY = 0.0f;
    }
}

void BadBoyDSP::processOneSample (float& x, ChannelState& s, const Controls& c, float sr)
{
    x *= c.inputTrim;

    // TS-9-style boost: two op-amp stages, diode feedback clipping and tone/level.
    if (c.boostOn >= 0.5f)
    {
        const auto drive = pot (c.boostDrive, 1.0f, 8.0f, true);
        const auto low = s.boostLow.lowPass (x);
        const auto high = x - low;
        const auto tone = clamp01 (c.boostTone);
        const auto shaped = low * (1.0f - 0.42f * tone) + high * (0.35f + 0.9f * tone);
        const auto opAmpOut = diodePair (shaped * drive * 1.8f);
        const auto level = pot (c.boostLevel, 0.0f, 1.8f, true);
        x = opAmpOut * level;
    }

    // Four 12AX7 gain stages. The source schematic specifies 392 V / 405 V B+;
    // those rails are documented in the project but are not solved as a live DC network.
    const auto gain = pot (c.gain, 0.65f, 5.2f, true);
    x = s.coupling1.highPass (x);
    x = triodeStage (x, 2.05f, -0.035f, 1.15f);

    x = s.coupling2.highPass (x);
    x *= gain;
    x = triodeStage (x, 2.35f, -0.055f, 1.05f);

    x = s.coupling3.highPass (x);
    x = triodeStage (x, 2.15f, -0.045f, 1.08f);

    x = s.coupling4.highPass (x);
    x = triodeStage (x, 1.85f, -0.025f, 1.0f);

    // Marshall-style passive tone-stack controls. The three frequency regions
    // follow the source schematic's 470 pF / 22 nF / 22 nF capacitor network.
    const auto lowBand = s.bassLow.lowPass (x);
    const auto highBand = x - s.trebleHigh.lowPass (x);
    const auto midLow = s.middleBandLow.lowPass (x);
    const auto midBand = midLow - s.middleBandHigh.lowPass (midLow);
    const auto bass = pot (c.bass, 0.15f, 1.55f, true);
    const auto mids = pot (c.middle, 0.10f, 1.45f, true);
    const auto treble = pot (c.treble, 0.15f, 1.65f, true);
    const auto dry = x - lowBand - midBand - highBand;
    x = dry + lowBand * bass + midBand * mids + highBand * treble;

    // Master is the schematic's 1 MOhm output pot. A gentle DC blocker prevents
    // accumulated bias from escaping the model; no cab/IR or power amp is present.
    const auto master = pot (c.master, 0.0f, 1.0f, true);
    x *= master;
    const auto y = x - s.dcBlockX + 0.995f * s.dcBlockY;
    s.dcBlockX = x;
    s.dcBlockY = y;
    x = y;

    // Keep numerical faults from propagating into the host.
    if (! std::isfinite (x))
        x = 0.0f;
    x = juce::jlimit (-8.0f, 8.0f, x);
    juce::ignoreUnused (sr);
}

void BadBoyDSP::process (juce::dsp::AudioBlock<float> block, const Controls& controls)
{
    const auto channels = juce::jmin (static_cast<size_t> (activeChannels), block.getNumChannels());
    const auto sr = static_cast<float> (currentSampleRate);
    for (size_t ch = 0; ch < channels; ++ch)
    {
        auto* data = block.getChannelPointer (ch);
        auto& state = channelStates[ch];
        for (size_t i = 0; i < block.getNumSamples(); ++i)
            processOneSample (data[i], state, controls, sr);
    }
}
