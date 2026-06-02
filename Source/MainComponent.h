#pragma once

#include <JuceHeader.h>
#include "BeatEngine.h"

class MainComponent  : public juce::Component,
                      public juce::Timer,
                      public juce::AudioIODeviceCallback
{
public:
    MainComponent();
    ~MainComponent() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void timerCallback() override;
    void audioDeviceIOCallback (const float** inputChannelData,
                                int numInputChannels,
                                float** outputChannelData,
                                int numOutputChannels);
    void audioDeviceAboutToStart (juce::AudioIODevice*) override;
    void audioDeviceStopped() override;

private:
    BeatEngine engine;
    juce::TextButton pad1;
    juce::TextButton pad2;
    juce::TextButton pad3;
    juce::TextButton pad4;
    juce::Slider swingSlider;
    juce::Label baseLabel;
    juce::Label modLabel;
    juce::Label feelLabel;
    juce::TextButton settingsButton;
    std::unique_ptr<juce::AudioDeviceSelectorComponent> audioSelector;

    juce::AudioDeviceManager audioManager;
    double phaseBase = 0.0, phaseMod = 0.0;
    bool isPlaying = false;

    void buttonClicked (juce::Button*);
    void setupAudio();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};