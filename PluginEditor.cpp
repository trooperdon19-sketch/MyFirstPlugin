#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AudioPluginAudioProcessorEditor::AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    bypassButton.setButtonText ("Bypass");
    bypassButton.setColour (juce::ToggleButton::textColourId, juce::Colour (0xfff7f2e8));
    addAndMakeVisible (bypassButton);

    modeBox.addItem ("Clean", 1);
    modeBox.addItem ("Warm", 2);
    modeBox.addItem ("Clip", 3);
    modeBox.addItem ("Fold", 4);
    modeBox.setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xff1a222b));
    modeBox.setColour (juce::ComboBox::textColourId, juce::Colour (0xfff7f2e8));
    modeBox.setColour (juce::ComboBox::outlineColourId, juce::Colour (0xff3f5265));
    addAndMakeVisible (modeBox);

    delaySyncBox.addItem ("1/16", 1);
    delaySyncBox.addItem ("1/8", 2);
    delaySyncBox.addItem ("1/4", 3);
    delaySyncBox.addItem ("1/2", 4);
    delaySyncBox.addItem ("1 Bar", 5);
    delaySyncBox.setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xff1a222b));
    delaySyncBox.setColour (juce::ComboBox::textColourId, juce::Colour (0xfff7f2e8));
    delaySyncBox.setColour (juce::ComboBox::outlineColourId, juce::Colour (0xff3f5265));
    addAndMakeVisible (delaySyncBox);

    modeLabel.setText ("Mode", juce::dontSendNotification);
    modeLabel.setJustificationType (juce::Justification::centredRight);
    modeLabel.setColour (juce::Label::textColourId, juce::Colour (0xff9fb6c8));
    addAndMakeVisible (modeLabel);

    delaySyncLabel.setText ("Sync", juce::dontSendNotification);
    delaySyncLabel.setJustificationType (juce::Justification::centredRight);
    delaySyncLabel.setColour (juce::Label::textColourId, juce::Colour (0xff9fb6c8));
    addAndMakeVisible (delaySyncLabel);

    configureSlider (inputSlider, inputLabel, "Input");
    configureSlider (driveSlider, driveLabel, "Drive");
    configureSlider (biasSlider, biasLabel, "Bias");
    configureSlider (lowCutSlider, lowCutLabel, "Low Cut");
    configureSlider (toneSlider, toneLabel, "Tone");
    configureSlider (highCutSlider, highCutLabel, "High Cut");
    configureSlider (deEssSlider, deEssLabel, "De-Esser");
    configureSlider (compSlider, compLabel, "Comp");
    configureSlider (limiterSlider, limiterLabel, "Limiter");
    configureSlider (chorusSlider, chorusLabel, "Chorus");
    configureSlider (delaySlider, delayLabel, "Delay");
    configureSlider (feedbackSlider, feedbackLabel, "Feedback");
    configureSlider (dampingSlider, dampingLabel, "Damping");
    configureSlider (doublerSlider, doublerLabel, "Doubler");
    configureSlider (widthSlider, widthLabel, "Width");
    configureSlider (mixSlider, mixLabel, "Mix");
    configureSlider (outputSlider, outputLabel, "Output");

    configurePresetButton (cleanPreset, "Clean");
    configurePresetButton (warmPreset, "Warm");
    configurePresetButton (crunchPreset, "Crunch");
    configurePresetButton (destroyPreset, "Destroy");

    cleanPreset.onClick = [this] { applyPreset (0); };
    warmPreset.onClick = [this] { applyPreset (1); };
    crunchPreset.onClick = [this] { applyPreset (2); };
    destroyPreset.onClick = [this] { applyPreset (3); };

    bypassAttachment = std::make_unique<ButtonAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::bypassId, bypassButton);
    modeAttachment = std::make_unique<ComboBoxAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::modeId, modeBox);
    delaySyncAttachment = std::make_unique<ComboBoxAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::delaySyncId, delaySyncBox);
    inputAttachment = std::make_unique<SliderAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::inputGainId, inputSlider);
    driveAttachment = std::make_unique<SliderAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::driveId, driveSlider);
    biasAttachment = std::make_unique<SliderAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::biasId, biasSlider);
    lowCutAttachment = std::make_unique<SliderAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::lowCutId, lowCutSlider);
    toneAttachment = std::make_unique<SliderAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::toneId, toneSlider);
    highCutAttachment = std::make_unique<SliderAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::highCutId, highCutSlider);
    deEssAttachment = std::make_unique<SliderAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::deEssId, deEssSlider);
    compAttachment = std::make_unique<SliderAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::compId, compSlider);
    limiterAttachment = std::make_unique<SliderAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::limiterId, limiterSlider);
    chorusAttachment = std::make_unique<SliderAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::chorusId, chorusSlider);
    delayAttachment = std::make_unique<SliderAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::delayId, delaySlider);
    feedbackAttachment = std::make_unique<SliderAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::feedbackId, feedbackSlider);
    dampingAttachment = std::make_unique<SliderAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::dampingId, dampingSlider);
    doublerAttachment = std::make_unique<SliderAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::doublerId, doublerSlider);
    widthAttachment = std::make_unique<SliderAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::widthId, widthSlider);
    mixAttachment = std::make_unique<SliderAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::mixId, mixSlider);
    outputAttachment = std::make_unique<SliderAttachment> (
        processorRef.parameters, AudioPluginAudioProcessor::outputGainId, outputSlider);

    setSize (980, 700);
    startTimerHz (24);
}

AudioPluginAudioProcessorEditor::~AudioPluginAudioProcessorEditor()
{
}

//==============================================================================
void AudioPluginAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff111318));

    auto bounds = getLocalBounds().toFloat();
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff202833), 0.0f, 0.0f,
                                             juce::Colour (0xff111318), bounds.getRight(), bounds.getBottom(),
                                             false));
    g.fillRoundedRectangle (bounds.reduced (14.0f), 8.0f);

    g.setColour (juce::Colour (0xfff7f2e8));
    g.setFont (juce::FontOptions (28.0f, juce::Font::bold));
    g.drawText ("My First Plugin", 30, 22, getWidth() - 60, 34, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xff9fb6c8));
    g.setFont (juce::FontOptions (14.0f));
    g.drawText ("Saturation, dynamics, modulation, synced delay, stereo width", 32, 58, getWidth() - 64, 24, juce::Justification::centredLeft);

    auto meterArea = getLocalBounds().reduced (30).removeFromBottom (54);
    g.setColour (juce::Colour (0xff9fb6c8));
    g.setFont (juce::FontOptions (13.0f, juce::Font::bold));
    g.drawText ("OUT", meterArea.removeFromLeft (42), juce::Justification::centredLeft);

    auto drawMeter = [&] (juce::Rectangle<int> area, float level, const juce::String& name)
    {
        const auto fillWidth = static_cast<int> (area.getWidth() * juce::jlimit (0.0f, 1.0f, level));

        g.setColour (juce::Colour (0xff0d1116));
        g.fillRoundedRectangle (area.toFloat(), 4.0f);
        g.setColour (juce::Colour (0xff4dd4ac));
        g.fillRoundedRectangle (area.withWidth (fillWidth).toFloat(), 4.0f);
        g.setColour (juce::Colour (0xff9fb6c8));
        g.drawText (name, area.reduced (8, 0), juce::Justification::centredLeft);
    };

    auto leftMeter = meterArea.removeFromTop (20);
    meterArea.removeFromTop (6);
    drawMeter (leftMeter, processorRef.getMeterLevel (0), "L");
    drawMeter (meterArea.removeFromTop (20), processorRef.getMeterLevel (1), "R");
}

void AudioPluginAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced (28);
    area.removeFromTop (76);

    auto topControls = area.removeFromTop (34);
    modeLabel.setBounds (topControls.removeFromLeft (54));
    modeBox.setBounds (topControls.removeFromLeft (142));
    topControls.removeFromLeft (14);
    delaySyncLabel.setBounds (topControls.removeFromLeft (54));
    delaySyncBox.setBounds (topControls.removeFromLeft (104));
    topControls.removeFromLeft (14);
    bypassButton.setBounds (topControls.removeFromLeft (110));

    topControls.removeFromLeft (18);
    const auto presetWidth = 88;
    cleanPreset.setBounds (topControls.removeFromLeft (presetWidth).reduced (4, 0));
    warmPreset.setBounds (topControls.removeFromLeft (presetWidth).reduced (4, 0));
    crunchPreset.setBounds (topControls.removeFromLeft (presetWidth).reduced (4, 0));
    destroyPreset.setBounds (topControls.removeFromLeft (presetWidth).reduced (4, 0));

    area.removeFromTop (18);

    auto firstRow = area.removeFromTop (124);
    auto secondRow = area.removeFromTop (124);
    auto thirdRow = area.removeFromTop (124);
    auto fourthRow = area.removeFromTop (124);
    const auto firstColumnWidth = firstRow.getWidth() / 5;
    const auto secondColumnWidth = secondRow.getWidth() / 5;
    const auto thirdColumnWidth = thirdRow.getWidth() / 5;
    const auto fourthColumnWidth = fourthRow.getWidth() / 4;

    auto placeControl = [] (juce::Rectangle<int>& row, int columnWidth, juce::Slider& slider, juce::Label& label)
    {
        auto column = row.removeFromLeft (columnWidth).reduced (8, 0);
        label.setBounds (column.removeFromBottom (28));
        slider.setBounds (column);
    };

    placeControl (firstRow, firstColumnWidth, inputSlider, inputLabel);
    placeControl (firstRow, firstColumnWidth, driveSlider, driveLabel);
    placeControl (firstRow, firstColumnWidth, biasSlider, biasLabel);
    placeControl (firstRow, firstColumnWidth, lowCutSlider, lowCutLabel);
    placeControl (firstRow, firstColumnWidth, toneSlider, toneLabel);

    placeControl (secondRow, secondColumnWidth, highCutSlider, highCutLabel);
    placeControl (secondRow, secondColumnWidth, deEssSlider, deEssLabel);
    placeControl (secondRow, secondColumnWidth, compSlider, compLabel);
    placeControl (secondRow, secondColumnWidth, limiterSlider, limiterLabel);
    placeControl (secondRow, secondColumnWidth, outputSlider, outputLabel);

    placeControl (thirdRow, thirdColumnWidth, chorusSlider, chorusLabel);
    placeControl (thirdRow, thirdColumnWidth, doublerSlider, doublerLabel);
    placeControl (thirdRow, thirdColumnWidth, delaySlider, delayLabel);
    placeControl (thirdRow, thirdColumnWidth, feedbackSlider, feedbackLabel);
    placeControl (thirdRow, thirdColumnWidth, dampingSlider, dampingLabel);

    placeControl (fourthRow, fourthColumnWidth, widthSlider, widthLabel);
    placeControl (fourthRow, fourthColumnWidth, mixSlider, mixLabel);
}

void AudioPluginAudioProcessorEditor::configureSlider (juce::Slider& slider,
                                                       juce::Label& label,
                                                       const juce::String& text)
{
    slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 82, 22);
    slider.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xfff2c66d));
    slider.setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour (0xff33414f));
    slider.setColour (juce::Slider::thumbColourId, juce::Colour (0xfff7f2e8));
    slider.setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xfff7f2e8));
    slider.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (slider);

    label.setText (text, juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    label.setColour (juce::Label::textColourId, juce::Colour (0xffd8e3ea));
    addAndMakeVisible (label);
}

void AudioPluginAudioProcessorEditor::configurePresetButton (juce::TextButton& button, const juce::String& text)
{
    button.setButtonText (text);
    button.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff1a222b));
    button.setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xff2f4558));
    button.setColour (juce::TextButton::textColourOffId, juce::Colour (0xfff7f2e8));
    button.setColour (juce::TextButton::textColourOnId, juce::Colour (0xfff7f2e8));
    addAndMakeVisible (button);
}

void AudioPluginAudioProcessorEditor::applyPreset (int presetIndex)
{
    setParameterValue (AudioPluginAudioProcessor::bypassId, 0.0f);

    switch (presetIndex)
    {
        case 0:
            setParameterValue (AudioPluginAudioProcessor::modeId, 0.0f);
            setParameterValue (AudioPluginAudioProcessor::inputGainId, 0.0f);
            setParameterValue (AudioPluginAudioProcessor::driveId, 1.6f);
            setParameterValue (AudioPluginAudioProcessor::biasId, 0.0f);
            setParameterValue (AudioPluginAudioProcessor::lowCutId, 30.0f);
            setParameterValue (AudioPluginAudioProcessor::toneId, 14000.0f);
            setParameterValue (AudioPluginAudioProcessor::highCutId, 19000.0f);
            setParameterValue (AudioPluginAudioProcessor::deEssId, 10.0f);
            setParameterValue (AudioPluginAudioProcessor::compId, 12.0f);
            setParameterValue (AudioPluginAudioProcessor::limiterId, 45.0f);
            setParameterValue (AudioPluginAudioProcessor::chorusId, 0.0f);
            setParameterValue (AudioPluginAudioProcessor::doublerId, 8.0f);
            setParameterValue (AudioPluginAudioProcessor::delayId, 0.0f);
            setParameterValue (AudioPluginAudioProcessor::delaySyncId, 2.0f);
            setParameterValue (AudioPluginAudioProcessor::feedbackId, 10.0f);
            setParameterValue (AudioPluginAudioProcessor::dampingId, 25.0f);
            setParameterValue (AudioPluginAudioProcessor::widthId, 100.0f);
            setParameterValue (AudioPluginAudioProcessor::mixId, 70.0f);
            setParameterValue (AudioPluginAudioProcessor::outputGainId, -3.0f);
            break;

        case 1:
            setParameterValue (AudioPluginAudioProcessor::modeId, 1.0f);
            setParameterValue (AudioPluginAudioProcessor::inputGainId, 2.0f);
            setParameterValue (AudioPluginAudioProcessor::driveId, 4.5f);
            setParameterValue (AudioPluginAudioProcessor::biasId, 14.0f);
            setParameterValue (AudioPluginAudioProcessor::lowCutId, 45.0f);
            setParameterValue (AudioPluginAudioProcessor::toneId, 8500.0f);
            setParameterValue (AudioPluginAudioProcessor::highCutId, 15500.0f);
            setParameterValue (AudioPluginAudioProcessor::deEssId, 20.0f);
            setParameterValue (AudioPluginAudioProcessor::compId, 25.0f);
            setParameterValue (AudioPluginAudioProcessor::limiterId, 60.0f);
            setParameterValue (AudioPluginAudioProcessor::chorusId, 10.0f);
            setParameterValue (AudioPluginAudioProcessor::doublerId, 18.0f);
            setParameterValue (AudioPluginAudioProcessor::delayId, 8.0f);
            setParameterValue (AudioPluginAudioProcessor::delaySyncId, 2.0f);
            setParameterValue (AudioPluginAudioProcessor::feedbackId, 18.0f);
            setParameterValue (AudioPluginAudioProcessor::dampingId, 45.0f);
            setParameterValue (AudioPluginAudioProcessor::widthId, 112.0f);
            setParameterValue (AudioPluginAudioProcessor::mixId, 100.0f);
            setParameterValue (AudioPluginAudioProcessor::outputGainId, -6.0f);
            break;

        case 2:
            setParameterValue (AudioPluginAudioProcessor::modeId, 2.0f);
            setParameterValue (AudioPluginAudioProcessor::inputGainId, 5.0f);
            setParameterValue (AudioPluginAudioProcessor::driveId, 10.0f);
            setParameterValue (AudioPluginAudioProcessor::biasId, -8.0f);
            setParameterValue (AudioPluginAudioProcessor::lowCutId, 70.0f);
            setParameterValue (AudioPluginAudioProcessor::toneId, 5200.0f);
            setParameterValue (AudioPluginAudioProcessor::highCutId, 10500.0f);
            setParameterValue (AudioPluginAudioProcessor::deEssId, 28.0f);
            setParameterValue (AudioPluginAudioProcessor::compId, 45.0f);
            setParameterValue (AudioPluginAudioProcessor::limiterId, 75.0f);
            setParameterValue (AudioPluginAudioProcessor::chorusId, 16.0f);
            setParameterValue (AudioPluginAudioProcessor::doublerId, 28.0f);
            setParameterValue (AudioPluginAudioProcessor::delayId, 18.0f);
            setParameterValue (AudioPluginAudioProcessor::delaySyncId, 1.0f);
            setParameterValue (AudioPluginAudioProcessor::feedbackId, 28.0f);
            setParameterValue (AudioPluginAudioProcessor::dampingId, 58.0f);
            setParameterValue (AudioPluginAudioProcessor::widthId, 125.0f);
            setParameterValue (AudioPluginAudioProcessor::mixId, 85.0f);
            setParameterValue (AudioPluginAudioProcessor::outputGainId, -10.0f);
            break;

        case 3:
        default:
            setParameterValue (AudioPluginAudioProcessor::modeId, 3.0f);
            setParameterValue (AudioPluginAudioProcessor::inputGainId, 8.0f);
            setParameterValue (AudioPluginAudioProcessor::driveId, 18.0f);
            setParameterValue (AudioPluginAudioProcessor::biasId, 28.0f);
            setParameterValue (AudioPluginAudioProcessor::lowCutId, 110.0f);
            setParameterValue (AudioPluginAudioProcessor::toneId, 3200.0f);
            setParameterValue (AudioPluginAudioProcessor::highCutId, 7200.0f);
            setParameterValue (AudioPluginAudioProcessor::deEssId, 35.0f);
            setParameterValue (AudioPluginAudioProcessor::compId, 62.0f);
            setParameterValue (AudioPluginAudioProcessor::limiterId, 90.0f);
            setParameterValue (AudioPluginAudioProcessor::chorusId, 34.0f);
            setParameterValue (AudioPluginAudioProcessor::doublerId, 42.0f);
            setParameterValue (AudioPluginAudioProcessor::delayId, 30.0f);
            setParameterValue (AudioPluginAudioProcessor::delaySyncId, 0.0f);
            setParameterValue (AudioPluginAudioProcessor::feedbackId, 42.0f);
            setParameterValue (AudioPluginAudioProcessor::dampingId, 72.0f);
            setParameterValue (AudioPluginAudioProcessor::widthId, 145.0f);
            setParameterValue (AudioPluginAudioProcessor::mixId, 55.0f);
            setParameterValue (AudioPluginAudioProcessor::outputGainId, -14.0f);
            break;
    }
}

void AudioPluginAudioProcessorEditor::setParameterValue (const juce::String& parameterId, float plainValue)
{
    if (auto* parameter = processorRef.parameters.getParameter (parameterId))
    {
        parameter->beginChangeGesture();
        parameter->setValueNotifyingHost (parameter->convertTo0to1 (plainValue));
        parameter->endChangeGesture();
    }
}

void AudioPluginAudioProcessorEditor::timerCallback()
{
    repaint();
}
