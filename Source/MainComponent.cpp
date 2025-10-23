#include "MainComponent.h"

MainComponent::MainComponent()
{
    // Inject audioPlayer into GUI so GUI can control/play audio
    player1.setAudioPlayer(&audioPlayer);

    addAndMakeVisible(player1);
    setSize(500, 250);

    // MainComponent (the single AudioAppComponent) manages the audio device
    setAudioChannels(0, 2);
}

MainComponent::~MainComponent()
{
    shutdownAudio();
}

void MainComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    player1.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    player1.getNextAudioBlock(bufferToFill);
}

void MainComponent::releaseResources()
{
    player1.releaseResources();
}

void MainComponent::resized()
{
    player1.setBounds(getLocalBounds());
}


