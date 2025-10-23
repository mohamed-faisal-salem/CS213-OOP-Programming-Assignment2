#include "MainComponent.h"

MainComponent::MainComponent()
    : playerAudio(), playerGUI()
{
    addAndMakeVisible(playerAudio);
    
    addAndMakeVisible(playerGUI);

    playerGUI.setAudioPlayer(&playerAudio);

    setSize(500, 250);
}

MainComponent::~MainComponent()
{
   
}


void MainComponent::resized()
{
    playerGUI.setBounds(getLocalBounds());
}

