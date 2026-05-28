#pragma once

#include <array>
#include <atomic>
#include <vector>
#include <juce_audio_processors/juce_audio_processors.h>

//==============================================================================
class AudioPluginAudioProcessor final : public juce::AudioProcessor
{
public:
    //==============================================================================
    AudioPluginAudioProcessor();
    ~AudioPluginAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState parameters;

    float getMeterLevel (int channel) const;

    static constexpr auto bypassId = "bypass";
    static constexpr auto modeId = "mode";
    static constexpr auto inputGainId = "inputGain";
    static constexpr auto driveId = "drive";
    static constexpr auto biasId = "bias";
    static constexpr auto lowCutId = "lowCut";
    static constexpr auto toneId = "tone";
    static constexpr auto highCutId = "highCut";
    static constexpr auto deEssId = "deEss";
    static constexpr auto compId = "comp";
    static constexpr auto chorusId = "chorus";
    static constexpr auto delayId = "delay";
    static constexpr auto delaySyncId = "delaySync";
    static constexpr auto feedbackId = "feedback";
    static constexpr auto dampingId = "damping";
    static constexpr auto doublerId = "doubler";
    static constexpr auto widthId = "width";
    static constexpr auto mixId = "mix";
    static constexpr auto outputGainId = "outputGain";
    static constexpr auto limiterId = "limiter";

private:
    //==============================================================================
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    struct ChannelFilterState
    {
        float highPassPreviousInput = 0.0f;
        float highPassPreviousOutput = 0.0f;
        float toneLowPass = 0.0f;
        float highCutLowPass = 0.0f;
        float deEssBand = 0.0f;
        float deEssEnvelope = 0.0f;
        float compEnvelope = 0.0f;

        void reset()
        {
            highPassPreviousInput = 0.0f;
            highPassPreviousOutput = 0.0f;
            toneLowPass = 0.0f;
            highCutLowPass = 0.0f;
            deEssBand = 0.0f;
            deEssEnvelope = 0.0f;
            compEnvelope = 0.0f;
        }
    };

    static float processSaturation (float input, float drive, float bias, int mode);
    static float softLimit (float input);
    static float readDelay (const std::vector<float>& delayLine, int writePosition, float delaySamples);
    void updateMeters (const juce::AudioBuffer<float>& buffer);
    void resizeDelayLines();

    std::array<ChannelFilterState, 2> channelStates;
    std::array<std::vector<float>, 2> delayLines;
    int delayWritePosition = 0;
    float chorusPhase = 0.0f;
    float delayDampingLeft = 0.0f;
    float delayDampingRight = 0.0f;
    std::atomic<float> meterLeft { 0.0f };
    std::atomic<float> meterRight { 0.0f };

    double currentSampleRate = 44100.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioPluginAudioProcessor)
};
