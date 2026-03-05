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
    // 1. Dropdown setup
    lowCutFreqBox.addItemList({"30 Hz", "60 Hz", "100 Hz"}, 1);
    
    // 2. Remove default text and set the Cyan tick color
    // --- FUTURISTIC BUTTON SETUP ---
    auto setupFuturisticButton = [](juce::TextButton& btn) {
        btn.setClickingTogglesState(true); // This is the magic line that makes it a toggle switch
    
        // OFF State Colors (Stealthy dark grey)
        btn.setColour(juce::TextButton::buttonColourId, juce::Colour(0xFF222222));
        btn.setColour(juce::TextButton::textColourOffId, juce::Colour(0xFF777777));
        
        // ON State Colors (Glowing Electric Cyan with Black Text)
        btn.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xFF00D1FF));
        btn.setColour(juce::TextButton::textColourOnId, juce::Colour(0xFF0A0A0A));
    };

        setupFuturisticButton(lowCutBtn);
        setupFuturisticButton(band500Btn);
        setupFuturisticButton(band4000Btn);
        setupFuturisticButton(band6500Btn);
    // 3. Dropdown styling (Dark theme)
    lowCutFreqBox.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xFF151515));
    lowCutFreqBox.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xFF333333));
    lowCutFreqBox.setColour(juce::ComboBox::textColourId, juce::Colours::white);
    lowCutFreqBox.setColour(juce::ComboBox::arrowColourId, juce::Colour(0xFF00D1FF));

    // 4. Make visible
    addAndMakeVisible(lowCutFreqBox);
    addAndMakeVisible(lowCutBtn);
    addAndMakeVisible(band500Btn);
    addAndMakeVisible(band4000Btn);
    addAndMakeVisible(band6500Btn);

    // 5. Attachments
    lowCutFreqAttachment = std::make_unique<ComboBoxAttachment>(audioProcessor.apvts, "LOW_CUT_FREQ", lowCutFreqBox);
    lowCutBtnAttachment = std::make_unique<ButtonAttachment>(audioProcessor.apvts, "LOW_CUT_ON", lowCutBtn);
    band500BtnAttachment = std::make_unique<ButtonAttachment>(audioProcessor.apvts, "BAND_500_ON", band500Btn);
    band4000BtnAttachment = std::make_unique<ButtonAttachment>(audioProcessor.apvts, "BAND_4000_ON", band4000Btn);
    band6500BtnAttachment = std::make_unique<ButtonAttachment>(audioProcessor.apvts, "BAND_6500_ON", band6500Btn);

    // 6. Set Window Size
    setSize (450, 310);
}

MyCustomEQAudioProcessorEditor::~MyCustomEQAudioProcessorEditor()
{
}

//==============================================================================
void MyCustomEQAudioProcessorEditor::paint (juce::Graphics& g)
{
    // The main plugin background
    g.fillAll(juce::Colour(0xFF355872));

    // Updated helper function for your custom layout
    auto drawPanel = [&](int y, const juce::String& title)
    {
        // Draw the rounded dark grey chassis
        juce::Rectangle<float> panel(20, y, getWidth() - 40, 50);
        g.setColour(juce::Colour(0xFF7AAACE));
        g.fillRoundedRectangle(panel, 6.0f);
        g.setColour(juce::Colour(0x7AAACE)); // Subtle border
        g.drawRoundedRectangle(panel, 6.0f, 1.0f);

        // Draw the Title (Moved X from 65 to 100 to clear the buttons)
        g.setColour(juce::Colours::white);
        g.setFont(juce::FontOptions(16.0f, juce::Font::bold));
        g.drawText(title, 100, y, 150, 50, juce::Justification::centredLeft);
    };

    // Draw your custom producer-focused panels
    drawPanel(20,  "Tighten");
    drawPanel(90,  "De-mud");
    drawPanel(160, "De-harsh");
    drawPanel(230, "Smoothener");
}
void MyCustomEQAudioProcessorEditor::resized()
{
    // Make them 50px wide and 24px tall, centered in the 50px tall drawn panels
    lowCutBtn.setBounds(30, 33, 50, 24);
    band500Btn.setBounds(30, 103, 50, 24);
    band4000Btn.setBounds(30, 173, 50, 24);
    band6500Btn.setBounds(30, 243, 50, 24);

    // Keep the dropdown box where it is
    lowCutFreqBox.setBounds(300, 30, 100, 30);
}
