#include "PlayerGUI.h"
PlayerGUI::PlayerGUI()
{
    

    // Add buttons
    for (auto* btn : { &loadButton, &restartButton , &stopButton, &muteButton, &loopButton })
    {
        btn->addListener(this);
        addAndMakeVisible(btn);
    }



    volumeSlider.setRange(0.0, 1.0, 0.01);
    volumeSlider.setValue(0.5);
    volumeSlider.addListener(this);
    addAndMakeVisible(volumeSlider);

    if (audioPlayer != nullptr) 
        audioPlayer->setGain((float)volumeSlider.getValue());

    setSize(500, 250);
}

PlayerGUI::~PlayerGUI()
{
}

void PlayerGUI::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::darkgrey);
}

void PlayerGUI::resized()
{
    int y = 20;
    loadButton.setBounds(20, y, 100, 40);
    restartButton.setBounds(140, y, 80, 40);
    stopButton.setBounds(240, y, 80, 40);
    muteButton.setBounds(340, y, 80, 40);
    loopButton.setBounds(440, y, 80, 40);
    /*prevButton.setBounds(340, y, 80, 40);
    nextButton.setBounds(440, y, 80, 40);*/

    volumeSlider.setBounds(20, 100, getWidth() - 40, 30);
}

void PlayerGUI::setAudioPlayer(PlayerAudio* player)
{
    audioPlayer = player;
}

void PlayerGUI::buttonClicked(juce::Button* button)
{
if (button == &loadButton)
    {
        
        fileChooser = std::make_unique<juce::FileChooser>(
            "Select an audio file...",
            juce::File{},
            "*.wav;*.mp3");

        fileChooser->launchAsync(
            juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
            [this](const juce::FileChooser& fc)
            {
                auto file = fc.getResult();
                if (file.existsAsFile())
                {
                    
                    audioPlayer->loadFile(file); 
                }
            });
    }
    else if (button == &restartButton)
    {
        audioPlayer->play();
    }
    else if (button == &stopButton)
    {
        audioPlayer->stop();
    }

    else if (button == &muteButton) 
    {
        bool isNowMuted = audioPlayer->toggleMute(); 
        if (isNowMuted)
        {
            muteButton.setButtonText("Unmute");
        }
        else
        {
            muteButton.setButtonText("Mute");
        }
    }
    else if (button == &loopButton)
    {
        static bool isLooping = false;
        isLooping = !isLooping;
        loopButton.setButtonText(isLooping ? "Loop: on" : "Loop: off");
        if (audioPlayer) {
            audioPlayer->setLooping(isLooping);
        }
    }

}

void PlayerGUI::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &volumeSlider)
    {
        float newGain = (float)slider->getValue();
        audioPlayer->setGain(newGain);
        if (audioPlayer->isCurrentlyMuted() == false)
        {
            muteButton.setButtonText("Mute");
        }
    }
}
