/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/**
*/
class MyCustomEQAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    MyCustomEQAudioProcessorEditor (MyCustomEQAudioProcessor&);
    ~MyCustomEQAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    MyCustomEQAudioProcessor& audioProcessor;
    // 1. Declare the UI Components
    juce::ComboBox lowCutFreqBox;
    juce::TextButton lowCutBtn{"ON"};
    juce::TextButton band500Btn{"ON"};
    juce::TextButton band4000Btn{"ON"};
    juce::TextButton band6500Btn{"ON"};

    // 2. Declare the Attachments (The bridges to the APVTS)
    using ComboBoxAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<ComboBoxAttachment> lowCutFreqAttachment;
    std::unique_ptr<ButtonAttachment> lowCutBtnAttachment;
    std::unique_ptr<ButtonAttachment> band500BtnAttachment;
    std::unique_ptr<ButtonAttachment> band4000BtnAttachment;
    std::unique_ptr<ButtonAttachment> band6500BtnAttachment;

    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MyCustomEQAudioProcessorEditor)
};


