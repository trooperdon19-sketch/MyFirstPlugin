#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
float onePoleCoefficient (float frequency, double sampleRate)
{
    const auto safeFrequency = juce::jlimit (20.0f, 22000.0f, frequency);
    return 1.0f - std::exp (-2.0f * juce::MathConstants<float>::pi * safeFrequency
                            / static_cast<float> (sampleRate));
}

float highPassCoefficient (float frequency, double sampleRate)
{
    const auto safeFrequency = juce::jlimit (20.0f, 5000.0f, frequency);
    const auto rc = 1.0f / (2.0f * juce::MathConstants<float>::pi * safeFrequency);
    const auto dt = 1.0f / static_cast<float> (sampleRate);
    return rc / (rc + dt);
}
}

//==============================================================================
AudioPluginAudioProcessor::AudioPluginAudioProcessor()
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
       parameters (*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

AudioPluginAudioProcessor::~AudioPluginAudioProcessor()
{
}

//==============================================================================
const juce::String AudioPluginAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool AudioPluginAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool AudioPluginAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool AudioPluginAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double AudioPluginAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int AudioPluginAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int AudioPluginAudioProcessor::getCurrentProgram()
{
    return 0;
}

void AudioPluginAudioProcessor::setCurrentProgram (int index)
{
    juce::ignoreUnused (index);
}

const juce::String AudioPluginAudioProcessor::getProgramName (int index)
{
    juce::ignoreUnused (index);
    return {};
}

void AudioPluginAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
    juce::ignoreUnused (index, newName);
}

//==============================================================================
void AudioPluginAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused (samplesPerBlock);
    currentSampleRate = sampleRate;
    resizeDelayLines();

    for (auto& state : channelStates)
        state.reset();

    delayWritePosition = 0;
    chorusPhase = 0.0f;
    delayDampingLeft = 0.0f;
    delayDampingRight = 0.0f;
    meterLeft.store (0.0f);
    meterRight.store (0.0f);
}

void AudioPluginAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

bool AudioPluginAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}

void AudioPluginAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                              juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused (midiMessages);

    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // In case we have more outputs than inputs, this code clears any output
    // channels that didn't contain input data, (because these aren't
    // guaranteed to be empty - they may contain garbage).
    // This is here to avoid people getting screaming feedback
    // when they first compile a plugin, but obviously you don't need to keep
    // this code if your algorithm always overwrites all the output channels.
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    if (parameters.getRawParameterValue (bypassId)->load() > 0.5f)
    {
        updateMeters (buffer);
        return;
    }

    juce::AudioBuffer<float> dryBuffer;
    dryBuffer.makeCopyOf (buffer, true);

    const auto mode = static_cast<int> (parameters.getRawParameterValue (modeId)->load());
    const auto inputDb = parameters.getRawParameterValue (inputGainId)->load();
    const auto drive = parameters.getRawParameterValue (driveId)->load();
    const auto bias = parameters.getRawParameterValue (biasId)->load() * 0.01f;
    const auto lowCut = parameters.getRawParameterValue (lowCutId)->load();
    const auto toneHz = parameters.getRawParameterValue (toneId)->load();
    const auto highCut = parameters.getRawParameterValue (highCutId)->load();
    const auto deEss = parameters.getRawParameterValue (deEssId)->load() * 0.01f;
    const auto comp = parameters.getRawParameterValue (compId)->load() * 0.01f;
    const auto chorus = parameters.getRawParameterValue (chorusId)->load() * 0.01f;
    const auto delayLevel = parameters.getRawParameterValue (delayId)->load() * 0.01f;
    const auto delaySync = parameters.getRawParameterValue (delaySyncId)->load();
    const auto feedback = parameters.getRawParameterValue (feedbackId)->load() * 0.01f;
    const auto damping = parameters.getRawParameterValue (dampingId)->load() * 0.01f;
    const auto doubler = parameters.getRawParameterValue (doublerId)->load() * 0.01f;
    const auto width = parameters.getRawParameterValue (widthId)->load() * 0.01f;
    const auto mix = parameters.getRawParameterValue (mixId)->load() * 0.01f;
    const auto outputDb = parameters.getRawParameterValue (outputGainId)->load();
    const auto limiter = parameters.getRawParameterValue (limiterId)->load() * 0.01f;

    const auto inputGain = juce::Decibels::decibelsToGain (inputDb);
    const auto outputGain = juce::Decibels::decibelsToGain (outputDb);
    const auto highPassAlpha = highPassCoefficient (lowCut, currentSampleRate);
    const auto toneAlpha = onePoleCoefficient (toneHz, currentSampleRate);
    const auto highCutAlpha = onePoleCoefficient (highCut, currentSampleRate);
    const auto deEssAlpha = onePoleCoefficient (6500.0f, currentSampleRate);
    const auto compAttack = onePoleCoefficient (25.0f, currentSampleRate);
    const auto compRelease = onePoleCoefficient (4.0f, currentSampleRate);
    const auto dampingAlpha = onePoleCoefficient (juce::jmap (damping, 18000.0f, 1800.0f), currentSampleRate);
    const auto delayBeats = std::pow (2.0f, delaySync); // 0=1/16, 1=1/8, 2=1/4, 3=1/2, 4=1 bar
    const auto delaySamples = static_cast<float> (currentSampleRate * 0.125 * delayBeats);
    const auto chorusRate = 0.23f;
    const auto chorusBaseSamples = static_cast<float> (currentSampleRate * 0.018);
    const auto chorusDepthSamples = static_cast<float> (currentSampleRate * 0.009) * chorus;
    const auto doublerSamples = static_cast<float> (currentSampleRate * 0.026);

    if (delayLines[0].empty())
        resizeDelayLines();

    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        auto* channelData = buffer.getWritePointer (channel);
        auto& state = channelStates[static_cast<size_t> (juce::jmin (channel, 1))];
        auto& delayLine = delayLines[static_cast<size_t> (juce::jmin (channel, 1))];

        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
        {
            const auto delayWriteIndex = (delayWritePosition + sample) % static_cast<int> (delayLine.size());
            const auto dry = dryBuffer.getSample (channel, sample);
            auto x = dry * inputGain;

            const auto highPassed = highPassAlpha * (state.highPassPreviousOutput + x - state.highPassPreviousInput);
            state.highPassPreviousInput = x;
            state.highPassPreviousOutput = highPassed;

            x = processSaturation (highPassed, drive, bias, mode);

            state.deEssBand += deEssAlpha * (x - state.deEssBand);
            const auto esses = std::abs (x - state.deEssBand);
            state.deEssEnvelope += 0.08f * (esses - state.deEssEnvelope);
            const auto essGain = 1.0f - juce::jlimit (0.0f, 0.65f, (state.deEssEnvelope - 0.025f) * 8.0f * deEss);
            x *= essGain;

            const auto detector = std::abs (x);
            const auto envelopeCoeff = detector > state.compEnvelope ? compAttack : compRelease;
            state.compEnvelope += envelopeCoeff * (detector - state.compEnvelope);
            const auto threshold = juce::jmap (comp, 0.95f, 0.18f);
            const auto over = juce::jmax (0.0f, state.compEnvelope - threshold);
            const auto compGain = 1.0f / (1.0f + over * juce::jmap (comp, 2.0f, 12.0f));
            x *= compGain;

            state.toneLowPass += toneAlpha * (x - state.toneLowPass);
            x = juce::jmap (0.7f, x, state.toneLowPass);

            state.highCutLowPass += highCutAlpha * (x - state.highCutLowPass);
            x = state.highCutLowPass;

            const auto lfo = std::sin (chorusPhase + (channel == 0 ? 0.0f : juce::MathConstants<float>::pi * 0.5f));
            const auto chorusSample = readDelay (delayLine, delayWriteIndex, chorusBaseSamples + (lfo * chorusDepthSamples));
            const auto doublerSample = readDelay (delayLine, delayWriteIndex, doublerSamples + (channel == 0 ? 0.0f : static_cast<float> (currentSampleRate * 0.007)));
            const auto delaySample = readDelay (delayLine, delayWriteIndex, delaySamples + (channel == 0 ? 0.0f : 17.0f));

            auto delayedForFeedback = delaySample;
            auto& dampingState = channel == 0 ? delayDampingLeft : delayDampingRight;
            dampingState += dampingAlpha * (delayedForFeedback - dampingState);
            delayedForFeedback = dampingState;

            auto wet = x;
            wet += chorusSample * chorus * 0.45f;
            wet += doublerSample * doubler * (channel == 0 ? 0.38f : -0.38f);
            wet += delaySample * delayLevel * 0.7f;

            delayLine[static_cast<size_t> (delayWriteIndex)] = juce::jlimit (-1.5f, 1.5f, x + delayedForFeedback * feedback * 0.72f);

            auto out = ((wet * mix) + (dry * (1.0f - mix))) * outputGain;
            channelData[sample] = limiter > 0.001f ? juce::jmap (limiter, out, softLimit (out)) : out;
        }
    }

    if (totalNumInputChannels >= 2)
    {
        auto* left = buffer.getWritePointer (0);
        auto* right = buffer.getWritePointer (1);

        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
        {
            const auto mid = (left[sample] + right[sample]) * 0.5f;
            const auto side = (left[sample] - right[sample]) * 0.5f * width;

            left[sample] = mid + side;
            right[sample] = mid - side;
        }
    }

    const auto delaySize = static_cast<int> (delayLines[0].size());
    delayWritePosition = delaySize > 0 ? (delayWritePosition + buffer.getNumSamples()) % delaySize : 0;
    chorusPhase += juce::MathConstants<float>::twoPi * chorusRate * static_cast<float> (buffer.getNumSamples())
                   / static_cast<float> (currentSampleRate);
    chorusPhase = std::fmod (chorusPhase, juce::MathConstants<float>::twoPi);

    updateMeters (buffer);
}

//==============================================================================
bool AudioPluginAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* AudioPluginAudioProcessor::createEditor()
{
    return new AudioPluginAudioProcessorEditor (*this);
}

//==============================================================================
void AudioPluginAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto state = parameters.copyState().createXml())
        copyXmlToBinary (*state, destData);
}

void AudioPluginAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto state = getXmlFromBinary (data, sizeInBytes))
        if (state->hasTagName (parameters.state.getType()))
            parameters.replaceState (juce::ValueTree::fromXml (*state));
}

juce::AudioProcessorValueTreeState::ParameterLayout AudioPluginAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { bypassId, 1 }, "Bypass", false));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { modeId, 1 },
        "Mode",
        juce::StringArray { "Clean", "Warm", "Clip", "Fold" },
        1));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { inputGainId, 1 },
        "Input",
        juce::NormalisableRange<float> (-24.0f, 24.0f, 0.1f),
        0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { driveId, 1 }, "Drive", 1.0f, 24.0f, 3.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { biasId, 1 },
        "Bias",
        juce::NormalisableRange<float> (-100.0f, 100.0f, 1.0f),
        0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { lowCutId, 1 },
        "Low Cut",
        juce::NormalisableRange<float> (20.0f, 1000.0f, 1.0f, 0.35f),
        35.0f,
        juce::AudioParameterFloatAttributes().withLabel ("Hz")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { toneId, 1 },
        "Tone",
        juce::NormalisableRange<float> (400.0f, 18000.0f, 1.0f, 0.35f),
        9000.0f,
        juce::AudioParameterFloatAttributes().withLabel ("Hz")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { highCutId, 1 },
        "High Cut",
        juce::NormalisableRange<float> (1000.0f, 20000.0f, 1.0f, 0.45f),
        18000.0f,
        juce::AudioParameterFloatAttributes().withLabel ("Hz")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { deEssId, 1 },
        "De-Esser",
        juce::NormalisableRange<float> (0.0f, 100.0f, 1.0f),
        0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { compId, 1 },
        "Compression",
        juce::NormalisableRange<float> (0.0f, 100.0f, 1.0f),
        0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { chorusId, 1 },
        "Chorus",
        juce::NormalisableRange<float> (0.0f, 100.0f, 1.0f),
        0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { delayId, 1 },
        "Delay",
        juce::NormalisableRange<float> (0.0f, 100.0f, 1.0f),
        0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    params.push_back (std::make_unique<juce::AudioParameterChoice> (
        juce::ParameterID { delaySyncId, 1 },
        "Delay Sync",
        juce::StringArray { "1/16", "1/8", "1/4", "1/2", "1 Bar" },
        2));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { feedbackId, 1 },
        "Feedback",
        juce::NormalisableRange<float> (0.0f, 95.0f, 1.0f),
        20.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { dampingId, 1 },
        "Damping",
        juce::NormalisableRange<float> (0.0f, 100.0f, 1.0f),
        35.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { doublerId, 1 },
        "Doubler",
        juce::NormalisableRange<float> (0.0f, 100.0f, 1.0f),
        0.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { widthId, 1 },
        "Width",
        juce::NormalisableRange<float> (0.0f, 200.0f, 1.0f),
        100.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { mixId, 1 },
        "Mix",
        juce::NormalisableRange<float> (0.0f, 100.0f, 1.0f),
        100.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { outputGainId, 1 },
        "Output",
        juce::NormalisableRange<float> (-24.0f, 12.0f, 0.1f),
        -6.0f,
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { limiterId, 1 },
        "Limiter",
        juce::NormalisableRange<float> (0.0f, 100.0f, 1.0f),
        65.0f,
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    return { params.begin(), params.end() };
}

float AudioPluginAudioProcessor::processSaturation (float input, float drive, float bias, int mode)
{
    const auto driven = (input * drive) + (bias * 0.8f);

    switch (mode)
    {
        case 0:
        {
            const auto normaliser = std::atan (drive);
            return std::atan (driven) / juce::jmax (0.001f, normaliser);
        }
        case 2:
            return juce::jlimit (-0.92f, 0.92f, driven) / 0.92f;
        case 3:
            return std::sin (juce::jlimit (-juce::MathConstants<float>::pi,
                                           juce::MathConstants<float>::pi,
                                           driven * 0.7f));
        case 1:
        default:
        {
            const auto offset = std::tanh (bias * 0.8f);
            return (std::tanh (driven) - offset) * 1.15f;
        }
    }
}

float AudioPluginAudioProcessor::softLimit (float input)
{
    return std::tanh (input * 1.35f) / std::tanh (1.35f);
}

float AudioPluginAudioProcessor::readDelay (const std::vector<float>& delayLine, int writePosition, float delaySamples)
{
    if (delayLine.empty())
        return 0.0f;

    const auto size = static_cast<int> (delayLine.size());
    auto readPosition = static_cast<float> (writePosition) - delaySamples;

    while (readPosition < 0.0f)
        readPosition += static_cast<float> (size);

    const auto indexA = static_cast<int> (readPosition) % size;
    const auto indexB = (indexA + 1) % size;
    const auto fraction = readPosition - static_cast<float> (indexA);

    return juce::jmap (fraction, delayLine[static_cast<size_t> (indexA)], delayLine[static_cast<size_t> (indexB)]);
}

void AudioPluginAudioProcessor::updateMeters (const juce::AudioBuffer<float>& buffer)
{
    auto findPeak = [&] (int channel)
    {
        if (channel >= buffer.getNumChannels())
            return 0.0f;

        return buffer.getMagnitude (channel, 0, buffer.getNumSamples());
    };

    meterLeft.store (juce::jlimit (0.0f, 1.0f, findPeak (0)));
    meterRight.store (juce::jlimit (0.0f, 1.0f, findPeak (buffer.getNumChannels() > 1 ? 1 : 0)));
}

float AudioPluginAudioProcessor::getMeterLevel (int channel) const
{
    return channel == 0 ? meterLeft.load() : meterRight.load();
}

void AudioPluginAudioProcessor::resizeDelayLines()
{
    const auto maxDelaySeconds = 3.0;
    const auto delaySize = static_cast<size_t> (currentSampleRate * maxDelaySeconds);

    for (auto& delayLine : delayLines)
    {
        delayLine.assign (delaySize, 0.0f);
    }
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AudioPluginAudioProcessor();
}
