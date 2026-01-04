#include "PluginEditor.h"

PluginEditor::PluginEditor (WaveshaperProcessor& p)
    : AudioProcessorEditor (&p),
      processorRef (p)
{
    juce::ignoreUnused (processorRef);
    // juce::LookAndFeel::setDefaultLookAndFeel(&myCustomLnF);
    
    // --- LAYOUT ---
    header.setColour (juce::TextButton::buttonColourId, UIConstants::background.brighter(0.5f)
                                                                               .withAlpha(0.25f)
                      );
    header.setEnabled(false);
    header.setButtonText ("Punk DSP - Waveshaper");
    addAndMakeVisible (header);
    
    params.setColour (juce::TextButton::buttonColourId, UIConstants::background.brighter(0.5f)
                                                                               .withAlpha(0.25f)
                      );
    params.setEnabled(false);
    addAndMakeVisible (params);
    
    // Ratio knob
    inGainSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    inGainSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    inGainSlider.setRange(Parameters::inGainMin, Parameters::inGainMax, 0.1);
    inGainSlider.setValue(Parameters::inGainDefault);
    inGainSlider.setName("In");
    addAndMakeVisible(inGainSlider);
    
    inGainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.apvts, Parameters::inGainId, inGainSlider);
    
    // Thres knob
    outGainSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    outGainSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    outGainSlider.setRange(Parameters::outGainMin, Parameters::outGainMax, 0.1);
    outGainSlider.setValue(Parameters::outGainDefault);
    outGainSlider.setName("Out");
    addAndMakeVisible(outGainSlider);
    
    outGainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.apvts, Parameters::outGainId, outGainSlider);
    
    // Knee knob
    biasPreSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    biasPreSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    biasPreSlider.setRange(Parameters::biasPreMin, Parameters::biasPreMax, 0.01);
    biasPreSlider.setValue(Parameters::biasPreDefault);
    biasPreSlider.setName("Bias (pre)");
    addAndMakeVisible(biasPreSlider);
    
    biasPreAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.apvts, Parameters::biasPreId, biasPreSlider);

    // Attack knob
    biasPostSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    biasPostSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    biasPostSlider.setRange(Parameters::biasPostMin, Parameters::biasPostMax, 0.01);
    biasPostSlider.setValue(Parameters::biasPostDefault);
    biasPostSlider.setName("Bias (post)");
    addAndMakeVisible(biasPostSlider);
    
    biasPostAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.apvts, Parameters::biasPostId, biasPostSlider);
    
    setSize (380, 400);
}

PluginEditor::~PluginEditor()
{
    juce::LookAndFeel::setDefaultLookAndFeel(nullptr);
}

void PluginEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (UIConstants::background);
}

void PluginEditor::resized()
{
    // layout the positions of your child components here
    auto area = getLocalBounds();
    
    // --- LAYOUT SETUP ---
    auto headerArea = area.removeFromTop( 30 );
    auto paramsArea = area.reduced( 10 );
    
    header.setBounds(headerArea);
    params.setBounds(paramsArea);
    
    // --- PARAMS LAYOUT ---
    auto paramsBounds = params.getBounds().reduced(UIConstants::margin);
    
    // First row: 3 sliders
    auto row1 = paramsBounds.removeFromTop(UIConstants::knobSize + UIConstants::margin);
    inGainSlider.setBounds(row1.removeFromLeft(UIConstants::knobSize));
    row1.removeFromLeft(UIConstants::margin);
    outGainSlider.setBounds(row1.removeFromLeft(UIConstants::knobSize));
    
    paramsBounds.removeFromTop(UIConstants::margin);
    
    // Second row: 3 sliders
    auto row2 = paramsBounds.removeFromTop(UIConstants::knobSize + UIConstants::margin);
    biasPreSlider.setBounds(row2.removeFromLeft(UIConstants::knobSize));
    row2.removeFromLeft(UIConstants::margin);
    biasPostSlider.setBounds(row2.removeFromLeft(UIConstants::knobSize));
    
    paramsBounds.removeFromTop(UIConstants::margin);
}
