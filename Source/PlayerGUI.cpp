#include "PlayerGUI.h"
PlayerGUI::PlayerGUI()
{
    // Add buttons
    for (auto* btn : { &loadButton, &restartButton, &stopButton, &muteButton, &loopButton, &playButton, &pauseButton, &goToStartButton, &goToEndButton })
    {
        btn->addListener(this);
        addAndMakeVisible(btn);
    }

	// Add Arrows
	for (auto* arrow : { &backwardArrow, &forwardArrow }) {
		arrow->addListener(this);
		addAndMakeVisible(arrow);
	}

    volumeSlider.setRange(0.0, 1.0, 0.01);
    volumeSlider.setValue(0.5);
    volumeSlider.addListener(this);
    addAndMakeVisible(volumeSlider);

    // audioPlayer will be injected by the owner via setAudioPlayer(...)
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
    playButton.setBounds(540, y, 60, 40);
    pauseButton.setBounds(640, y, 60, 40);
    goToStartButton.setBounds(740, y, 60, 40);
    goToEndButton.setBounds(840, y, 60, 40);

	int y2 = 130; //2nd row of buttons y
	backwardArrow.setBounds(240, y2, 40, 40);
	forwardArrow.setBounds(300, y2, 40, 40);

    volumeSlider.setBounds(20, 80, getWidth() - 40, 30);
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
                    if (audioPlayer)
                        audioPlayer->loadFile(file);
                }
            });
    }
    else if (button == &restartButton)
    {
        if (audioPlayer) audioPlayer->restart();
    }
    else if (button == &stopButton)
    {
        if (audioPlayer) audioPlayer->stop();
    }
    else if (button == &muteButton)
    {
        if (audioPlayer) {
            bool isNowMuted = audioPlayer->toggleMute();
            muteButton.setButtonText(isNowMuted ? "Unmute" : "Mute");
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
    else if (button == &backwardArrow) {
        audioPlayer->moveBackward();
    }

    else if (button == &forwardArrow) {
        audioPlayer->moveForward();
    }

    else if (button == &playButton)
    {
        if (audioPlayer) audioPlayer->play();
    }
    else if (button == &pauseButton)
    {
        if (audioPlayer) audioPlayer->stop(); 
    }
    else if (button == &goToStartButton)
    {
        if (audioPlayer) audioPlayer->restart(); 
    }
    else if (button == &goToEndButton)
    {
        if (audioPlayer)
        {
            audioPlayer->goToEnd();
        }
    }
}

void PlayerGUI::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &volumeSlider)
    {
        float newGain = (float)slider->getValue();
        if (audioPlayer) {
            audioPlayer->setGain(newGain);
            if (!audioPlayer->isCurrentlyMuted())
            {
                muteButton.setButtonText("Mute");
            }
        }
    }
}

// New: forward audio calls to the injected PlayerAudio instance
void PlayerGUI::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    if (audioPlayer) audioPlayer->prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void PlayerGUI::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    if (audioPlayer) audioPlayer->getNextAudioBlock(bufferToFill);
}

void PlayerGUI::releaseResources()
{
    if (audioPlayer) audioPlayer->releaseResources();
}

void PlayerGUI::setAudioPlayer(PlayerAudio* player)
{
    audioPlayer = player;
    if (audioPlayer)
        audioPlayer->setGain((float)volumeSlider.getValue());
}
