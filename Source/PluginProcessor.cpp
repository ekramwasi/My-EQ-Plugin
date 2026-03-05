/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
MyCustomEQAudioProcessor::MyCustomEQAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
       apvts(*this, nullptr, "Parameters", createParameterLayout()) // Initialize APVTS here
#endif
{
}

MyCustomEQAudioProcessor::~MyCustomEQAudioProcessor()
{
}

juce::AudioProcessorValueTreeState::ParameterLayout MyCustomEQAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    // Low Cut Frequency Choice (0 = 30Hz, 1 = 60Hz, 2 = 100Hz)
    layout.add(std::make_unique<juce::AudioParameterChoice>("LOW_CUT_FREQ", "Low Cut Freq", juce::StringArray{"30 Hz", "60 Hz", "100 Hz"}, 0));
    
    // Toggle Buttons (True = On, False = Off)
    layout.add(std::make_unique<juce::AudioParameterBool>("LOW_CUT_ON", "Low Cut On/Off", false));
    layout.add(std::make_unique<juce::AudioParameterBool>("BAND_500_ON", "500Hz Band On/Off", false));
    layout.add(std::make_unique<juce::AudioParameterBool>("BAND_4000_ON", "4000Hz Band On/Off", false));
    layout.add(std::make_unique<juce::AudioParameterBool>("BAND_6500_ON", "6500Hz Band On/Off", false));

    return layout;
}

//==============================================================================
const juce::String MyCustomEQAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool MyCustomEQAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool MyCustomEQAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool MyCustomEQAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double MyCustomEQAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int MyCustomEQAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int MyCustomEQAudioProcessor::getCurrentProgram()
{
    return 0;
}

void MyCustomEQAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String MyCustomEQAudioProcessor::getProgramName (int index)
{
    return {};
}

void MyCustomEQAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}
void MyCustomEQAudioProcessor::updateFilters()
{
    auto sampleRate = getSampleRate();
    if (sampleRate <= 0) return;

    // Grab current button states from memory
    auto lowCutChoice = apvts.getRawParameterValue("LOW_CUT_FREQ")->load();
    bool lowCutOn = apvts.getRawParameterValue("LOW_CUT_ON")->load() > 0.5f;
    bool band500On = apvts.getRawParameterValue("BAND_500_ON")->load() > 0.5f;
    bool band4000On = apvts.getRawParameterValue("BAND_4000_ON")->load() > 0.5f;
    bool band6500On = apvts.getRawParameterValue("BAND_6500_ON")->load() > 0.5f;

    // 1. Update Low Cut (Index 0 in chain)
    if (lowCutOn) {
        float freq = (lowCutChoice == 0) ? 30.0f : ((lowCutChoice == 1) ? 60.0f : 100.0f);
        *filterChain.template get<0>().state = *juce::dsp::IIR::Coefficients<float>::makeHighPass(sampleRate, freq);
        filterChain.setBypassed<0>(false);
    } else {
        filterChain.setBypassed<0>(true);
    }

    // 2. Update 500Hz (-2dB, Q 0.7) (Index 1)
    if (band500On) {
        *filterChain.template get<1>().state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(sampleRate, 500.0f, 0.7f, juce::Decibels::decibelsToGain(-2.0f));
        filterChain.setBypassed<1>(false);
    } else {
        filterChain.setBypassed<1>(true);
    }

    // 3. Update 4000Hz (-4dB, Q 12) (Index 2)
    if (band4000On) {
        *filterChain.template get<2>().state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(sampleRate, 4000.0f, 12.0f, juce::Decibels::decibelsToGain(-4.0f));
        filterChain.setBypassed<2>(false);
    } else {
        filterChain.setBypassed<2>(true);
    }

    // 4. Update 6500Hz (-2dB, Q 12) (Index 3)
    if (band6500On) {
        *filterChain.template get<3>().state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(sampleRate, 6500.0f, 12.0f, juce::Decibels::decibelsToGain(-2.0f));
        filterChain.setBypassed<3>(false);
    } else {
        filterChain.setBypassed<3>(true);
    }
}

//==============================================================================
void MyCustomEQAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = samplesPerBlock;
    spec.numChannels = getTotalNumOutputChannels();

    filterChain.prepare(spec);
    updateFilters(); // Set initial states
}

void MyCustomEQAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool MyCustomEQAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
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
#endif

void MyCustomEQAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // Update filters in case a button was clicked
    updateFilters();

    // Pass the audio block into the DSP chain
    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    filterChain.process(context);
}

//==============================================================================
bool MyCustomEQAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* MyCustomEQAudioProcessor::createEditor()
{
    return new MyCustomEQAudioProcessorEditor (*this);
}

//==============================================================================
void MyCustomEQAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void MyCustomEQAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MyCustomEQAudioProcessor();
}
