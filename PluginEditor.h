#pragma once

#include "PluginProcessor.h"

//==============================================================================
class AudioPluginAudioProcessorEditor final : public juce::AudioProcessorEditor,
                                             private juce::Timer
{
public:
    explicit AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor&);
    ~AudioPluginAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;
    using ComboBoxAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    void configureSlider (juce::Slider& slider, juce::Label& label, const juce::String& text);
    void configurePresetButton (juce::TextButton& button, const juce::String& text);
    void applyPreset (int presetIndex);
    void setParameterValue (const juce::String& parameterId, float plainValue);
    void timerCallback() override;

    AudioPluginAudioProcessor& processorRef;

    juce::ToggleButton bypassButton;
    juce::ComboBox modeBox;
    juce::ComboBox delaySyncBox;
    juce::Label modeLabel;
    juce::Label delaySyncLabel;

    juce::Slider inputSlider;
    juce::Slider driveSlider;
    juce::Slider biasSlider;
    juce::Slider lowCutSlider;
    juce::Slider toneSlider;
    juce::Slider highCutSlider;
    juce::Slider deEssSlider;
    juce::Slider compSlider;
    juce::Slider limiterSlider;
    juce::Slider chorusSlider;
    juce::Slider delaySlider;
    juce::Slider feedbackSlider;
    juce::Slider dampingSlider;
    juce::Slider doublerSlider;
    juce::Slider widthSlider;
    juce::Slider mixSlider;
    juce::Slider outputSlider;

    juce::Label inputLabel;
    juce::Label driveLabel;
    juce::Label biasLabel;
    juce::Label lowCutLabel;
    juce::Label toneLabel;
    juce::Label highCutLabel;
    juce::Label deEssLabel;
    juce::Label compLabel;
    juce::Label limiterLabel;
    juce::Label chorusLabel;
    juce::Label delayLabel;
    juce::Label feedbackLabel;
    juce::Label dampingLabel;
    juce::Label doublerLabel;
    juce::Label widthLabel;
    juce::Label mixLabel;
    juce::Label outputLabel;

    juce::TextButton cleanPreset;
    juce::TextButton warmPreset;
    juce::TextButton crunchPreset;
    juce::TextButton destroyPreset;

    std::unique_ptr<ButtonAttachment> bypassAttachment;
    std::unique_ptr<ComboBoxAttachment> modeAttachment;
    std::unique_ptr<ComboBoxAttachment> delaySyncAttachment;
    std::unique_ptr<SliderAttachment> inputAttachment;
    std::unique_ptr<SliderAttachment> driveAttachment;
    std::unique_ptr<SliderAttachment> biasAttachment;
    std::unique_ptr<SliderAttachment> lowCutAttachment;
    std::unique_ptr<SliderAttachment> toneAttachment;
    std::unique_ptr<SliderAttachment> highCutAttachment;
    std::unique_ptr<SliderAttachment> deEssAttachment;
    std::unique_ptr<SliderAttachment> compAttachment;
    std::unique_ptr<SliderAttachment> limiterAttachment;
    std::unique_ptr<SliderAttachment> chorusAttachment;
    std::unique_ptr<SliderAttachment> delayAttachment;
    std::unique_ptr<SliderAttachment> feedbackAttachment;
    std::unique_ptr<SliderAttachment> dampingAttachment;
    std::unique_ptr<SliderAttachment> doublerAttachment;
    std::unique_ptr<SliderAttachment> widthAttachment;
    std::unique_ptr<SliderAttachment> mixAttachment;
    std::unique_ptr<SliderAttachment> outputAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioPluginAudioProcessorEditor)
};
