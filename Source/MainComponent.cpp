#include "MainComponent.h"

void MainComponent::timerCallback()
{
    repaint();
}

void MainComponent::audioDeviceIOCallback (const float** /*inputChannelData*/,
                                           int /*numInputChannels*/,
                                           float** outputChannelData,
                                           int numSamples)
{
    static double sampleRate = 44100.0;
    
    for (int sample = 0; sample < numSamples; ++sample)
    {
        outputChannelData[0][sample] = outputChannelData[1][sample] = 0.0f;
        
        if (!isPlaying) continue;
        
        double basePeriod = sampleRate / engine.base.bpm * 4.0;
        double modPeriod = sampleRate / engine.modulated.bpm * 4.0;
        
        phaseBase += 1.0 / basePeriod;
        phaseMod += 1.0 / modPeriod;
        
        if (phaseBase > 1.0) phaseBase -= 1.0;
        if (phaseMod > 1.0) phaseMod -= 1.0;
        
        float baseClick = (phaseBase < 0.01f) ? 0.4f * (1.0f - phaseBase * 100) : 0.0f;
        float modClick = (phaseMod < 0.01f) ? 0.3f * (1.0f - phaseMod * 100) : 0.0f;
        
        outputChannelData[0][sample] += baseClick;
        outputChannelData[1][sample] += modClick;
    }
}

void MainComponent::audioDeviceAboutToStart (juce::AudioIODevice*)
{
}

void MainComponent::audioDeviceStopped()
{
}

void MainComponent::setupAudio()
{
    audioManager.initialise (0, 2, nullptr, true);  // 0 ins, 2 outs
    audioManager.addAudioCallback (this);
}

//==============================================================================
MainComponent::MainComponent()
{
    setSize (800, 600);

    // Button texts
    pad1.setButtonText ("3:2");
    pad2.setButtonText ("4:3");
    pad3.setButtonText ("5:4");
    pad4.setButtonText ("7:4");
    
    addAndMakeVisible(pad1);
    pad1.onClick = [this] { buttonClicked(&pad1); };
    addAndMakeVisible(pad2);
    pad2.onClick = [this] { buttonClicked(&pad2); };
    addAndMakeVisible(pad3);
    pad3.onClick = [this] { buttonClicked(&pad3); };
    addAndMakeVisible(pad4);
    pad4.onClick = [this] { buttonClicked(&pad4); };
    
    addAndMakeVisible(swingSlider);
    swingSlider.setRange(0.0, 0.5);
    swingSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 50, 20);
    swingSlider.onValueChange = [this] {
        engine.base.swing = swingSlider.getValue();
    };
    
    baseLabel.setText("Base: 4/4 @ 120", juce::dontSendNotification);
    modLabel.setText("Mod: --", juce::dontSendNotification);
    feelLabel.setText("Feel: --", juce::dontSendNotification);
    addAndMakeVisible(baseLabel);
    addAndMakeVisible(modLabel);
    addAndMakeVisible(feelLabel);

    // Audio settings button
    addAndMakeVisible (settingsButton);
    settingsButton.setButtonText ("Audio");
    settingsButton.onClick = [this]
    {
        audioSelector.reset (new juce::AudioDeviceSelectorComponent (
            audioManager,
            0, 2,   // min/max inputs
            0, 0,   // min/max MIDI
            false, false, false, false));

        auto* dialog = new juce::DialogWindow ("Audio Devices", juce::Colours::black, true);
        dialog->setContentOwned (audioSelector.get(), false);
        dialog->centreWithSize (400, 300);
        dialog->setVisible (true);
    };
    
    startTimerHz(30);
    setupAudio();
}

MainComponent::~MainComponent()
{
    audioManager.removeAudioCallback (this);
    audioManager.closeAudioDevice();
}

void MainComponent::paint (juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xFF1a1a1a));
    
    // Rainbow glow if playing
    if (isPlaying)
    {
        juce::Colour glow { juce::Colour::fromHSV ((float)(engine.ratio * 0.3), 1.0f, 1.0f, 0.6f) };
        g.setColour (glow);
        g.fillRect (getLocalBounds().removeFromBottom (80).reduced (10));
    }
    
    g.setColour(juce::Colours::white);
    g.setFont (juce::FontOptions (24.0f));
    g.drawText (isPlaying ? "BeatFreak - Playing!" : "BeatFreak - Click to toggle beats", getLocalBounds().removeFromTop (40), juce::Justification::centred);
    
    g.setFont (juce::FontOptions (16.0f));
    g.drawText ("Status: " + juce::String (isPlaying ? "ON" : "OFF"), 10, 70, 300, 20, juce::Justification::left);
}

void MainComponent::resized()
{
    auto bounds = getLocalBounds();
    auto top = bounds.removeFromTop(80);

    // reserve right corner for settings button
    auto topRight = top.removeFromRight (80);
    settingsButton.setBounds (topRight.reduced (10));

    baseLabel.setBounds(top.removeFromTop(20));
    modLabel.setBounds(top.removeFromTop(20));
    feelLabel.setBounds(top.removeFromTop(20));
    
    auto bottom = bounds.removeFromBottom(80);
    auto padArea = bottom.reduced(20);
    pad1.setBounds(padArea.removeFromLeft(140));
    pad2.setBounds(padArea.removeFromLeft(140));
    pad3.setBounds(padArea.removeFromLeft(140));
    pad4.setBounds(padArea);
    
    swingSlider.setBounds(bounds.removeFromBottom(40).reduced(20));
}

void MainComponent::buttonClicked (juce::Button* b)
{
    if (b == &pad1) engine.setModulationRatio(1.5);
    else if (b == &pad2) engine.setModulationRatio(4.0/3.0);
    else if (b == &pad3) engine.setModulationRatio(1.25);
    else if (b == &pad4) engine.setModulationRatio(1.75);
    
    baseLabel.setText("Base: 4/4 @ " + juce::String((int)engine.base.bpm), juce::dontSendNotification);
    modLabel.setText("Mod: 4/4 @ " + juce::String(engine.modulated.bpm, 0), juce::dontSendNotification);
    feelLabel.setText("Feel: " + engine.describeFeel(), juce::dontSendNotification);
    
    isPlaying = !isPlaying;
    
    DBG("Play toggled: " + juce::String(isPlaying ? "ON" : "OFF") + " ratio " + juce::String(engine.ratio));
}