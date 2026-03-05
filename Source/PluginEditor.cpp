/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
MyCustomEQAudioProcessorEditor::MyCustomEQAudioProcessorEditor (MyCustomEQAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    // 1. Populate the ComboBox (JUCE uses 1-based indexing for dropdowns)
    lowCutFreqBox.addItemList({"30 Hz", "60 Hz", "100 Hz"}, 1);
    
    // 2. Make components visible on screen
    addAndMakeVisible(lowCutFreqBox);
    addAndMakeVisible(lowCutBtn);
    addAndMakeVisible(band500Btn);
    addAndMakeVisible(band4000Btn);
    addAndMakeVisible(band6500Btn);

    // 3. Build the Attachments.
    // Format: (Processor's APVTS, "PARAMETER_ID", UI_Component)
    // Make sure audioProcessor.apvts is public in PluginProcessor.h!
    lowCutFreqAttachment = std::make_unique<ComboBoxAttachment>(audioProcessor.apvts, "LOW_CUT_FREQ", lowCutFreqBox);
    lowCutBtnAttachment = std::make_unique<ButtonAttachment>(audioProcessor.apvts, "LOW_CUT_ON", lowCutBtn);
    band500BtnAttachment = std::make_unique<ButtonAttachment>(audioProcessor.apvts, "BAND_500_ON", band500Btn);
    band4000BtnAttachment = std::make_unique<ButtonAttachment>(audioProcessor.apvts, "BAND_4000_ON", band4000Btn);
    band6500BtnAttachment = std::make_unique<ButtonAttachment>(audioProcessor.apvts, "BAND_6500_ON", band6500Btn);

    // 4. Set the initial window size
    setSize (400, 300);
}

MyCustomEQAudioProcessorEditor::~MyCustomEQAudioProcessorEditor()
{
}

//==============================================================================
void MyCustomEQAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (15.0f));
    g.drawFittedText ("Hello World!", getLocalBounds(), juce::Justification::centred, 1);
}

void MyCustomEQAudioProcessorEditor::resized()
{
    // We grab the total area of the window and shrink it by 20 pixels for a nice margin
    auto bounds = getLocalBounds().reduced(20);

    // We carve out rectangles from the top down to place our controls
    lowCutBtn.setBounds(bounds.removeFromTop(40));
    
    // Put the dropdown slightly indented below the Low Cut button
    auto dropdownArea = bounds.removeFromTop(40);
    dropdownArea.removeFromLeft(20); // indent 20 pixels
    lowCutFreqBox.setBounds(dropdownArea.withWidth(100)); // make it 100 pixels wide
    
    bounds.removeFromTop(10); // add a little vertical spacing

    band500Btn.setBounds(bounds.removeFromTop(40));
    band4000Btn.setBounds(bounds.removeFromTop(40));
    band6500Btn.setBounds(bounds.removeFromTop(40));
}
