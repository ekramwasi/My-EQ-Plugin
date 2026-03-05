/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

//==============================================================================
/**
*/
class MyCustomEQAudioProcessor  : public juce::AudioProcessor
{
public:
    //==============================================================================
    MyCustomEQAudioProcessor();
    ~MyCustomEQAudioProcessor() override;

    juce::AudioProcessorValueTreeState apvts;
    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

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

private:
        // 1. Define the Memory Bank (APVTS)
        
        juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

        // 2. Define the DSP Filter Types
        using Filter = juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>>;
        
        // 3. Create the Signal Chain: [LowCut] -> [500Hz] -> [4000Hz] -> [6500Hz]
        juce::dsp::ProcessorChain<Filter, Filter, Filter, Filter> filterChain;

        // 4. Helper function to update filters
        void updateFilters();

        //==============================================================================
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MyCustomEQAudioProcessor)
};
