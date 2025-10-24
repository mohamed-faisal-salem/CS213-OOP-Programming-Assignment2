#pragma once
#include <JuceHeader.h>
#include "PlayerAudio.h"

class PlayerGUI : public juce::Component,
    public juce::Button::Listener,
    public juce::Slider::Listener
{
public:
    PlayerGUI();
    ~PlayerGUI() override;

    void resized() override;
    void paint(juce::Graphics& g) override;

    // Forwarding audio methods (called by owning AudioAppComponent)
    void prepareToPlay(int samplesPerBlockExpected, double sampleRate);
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill);
    void releaseResources();

    // Allow MainComponent to inject the PlayerAudio instance
    void setAudioPlayer(PlayerAudio* player);

private:
    PlayerAudio* audioPlayer = nullptr;
    // GUI Controls
    juce::TextButton loadButton{ "Load Files" };
    juce::TextButton restartButton{ "Restart" };
    juce::TextButton stopButton{ "Stop" };
    juce::TextButton muteButton{ "Mute" };
    juce::TextButton loopButton{ "Loop: off" };
	juce::ArrowButton backwardArrow{ "-10sec" , 0.5, juce::Colours::lightblue };
	juce::ArrowButton forwardArrow{ "+10sec" , 0.0, juce::Colours::lightblue };
    juce::TextButton playButton{ "play" };
    juce::TextButton pauseButton{ "||" };
    juce::TextButton goToStartButton{ "Go to start" };
    juce::TextButton goToEndButton{ "Go to end" };
    juce::Slider volumeSlider;

    std::unique_ptr<juce::FileChooser> fileChooser;
    // Event handlers
    void buttonClicked(juce::Button* button) override;
    void sliderValueChanged(juce::Slider* slider) override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
};




