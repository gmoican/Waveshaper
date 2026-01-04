#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "punk_dsp/punk_dsp.h"

#if (MSVC)
#include "ipps.h"
#endif

namespace Parameters
{
    // In Gain
    constexpr auto inGainId = "inGain";
    constexpr auto inGainName = "Input Gain (dB)";
    constexpr auto inGainDefault = 0.0f;
    constexpr auto inGainMin = -30.0f;
    constexpr auto inGainMax = 60.0f;

    // Out Gain
    constexpr auto outGainId = "outGain";
    constexpr auto outGainName = "Output Gain (dB)";
    constexpr auto outGainDefault = 0.0f;
    constexpr auto outGainMin = -30.0f;
    constexpr auto outGainMax = 30.0f;

    // Bias (Pre in-gain)
    constexpr auto biasPreId = "biasPre";
    constexpr auto biasPreName = "Bias (Pre)";
    constexpr auto biasPreDefault = 0.0f;
    constexpr auto biasPreMin = -1.0f;
    constexpr auto biasPreMax = 1.0f;

    // Bias (Post in-gain)
    constexpr auto biasPostId = "biasPre";
    constexpr auto biasPostName = "Bias (Post)";
    constexpr auto biasPostDefault = 0.0f;
    constexpr auto biasPostMin = -1.0f;
    constexpr auto biasPostMax = 1.0f;
}

class WaveshaperProcessor : public juce::AudioProcessor
{
public:
    WaveshaperProcessor();
    ~WaveshaperProcessor() override;

    // DEFAULT STUFF ===============================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;
    
    // ===== MY STUFF ===============================================================
    juce::AudioProcessorValueTreeState apvts;
    
    void updateParameters();

private:
    juce::AudioProcessorValueTreeState::ParameterLayout createParams();
    
    punk_dsp::Waveshaper waveshaper;
    int waveshaperType = 0; // Index for choosing waveshaper
    
    // =============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WaveshaperProcessor)
};
