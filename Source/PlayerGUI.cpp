#include "PlayerGUI.h"
PlayerGUI::PlayerGUI()
{
    
    // Add buttons
    for (auto* btn : { &loadButton, &restartButton, &stopButton, &goToStartButton, &goToEndButton })
    {
        btn->addListener(this);
        addAndMakeVisible(btn);
    }
    //add ImageButton

    for (auto* btn : { &muteButton, &playAndPauseButton, &loopButton, &backwardButton, &forwardButton, &sound, &speedButton })
    {
        btn->addListener(this);
        addAndMakeVisible(btn);
    }

    //mute button
    soundOnImage = juce::ImageFileFormat::loadFrom(BinaryData::Mute_png, BinaryData::Mute_pngSize);
    soundOffImage = juce::ImageFileFormat::loadFrom(BinaryData::muted_volume_png, BinaryData::muted_volume_pngSize);
    muteButton.setImages(false, true, true,
        soundOnImage, 1.0f, juce::Colours::transparentBlack,
        soundOnImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
        soundOffImage, 1.0f, juce::Colours::white.withAlpha(0.6f));
    sound.setImages(false, true, true,
        soundOnImage, 1.0f, juce::Colours::transparentBlack,
        soundOnImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
        soundOnImage, 1.0f, juce::Colours::white.withAlpha(0.6f));



    //play and pause
    pauseImage = juce::ImageFileFormat::loadFrom(BinaryData::paused_png, BinaryData::paused_pngSize);
    playImage = juce::ImageFileFormat::loadFrom(BinaryData::play_png, BinaryData::play_pngSize);
    playAndPauseButton.setImages(false, true, true,
        pauseImage, 1.0f, juce::Colours::transparentBlack,
        pauseImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
        playImage, 1.0f, juce::Colours::white.withAlpha(0.6f));

    //loop
    loopOff = juce::ImageFileFormat::loadFrom(BinaryData::play_once_on_png, BinaryData::play_once_on_pngSize);
    loopOn = juce::ImageFileFormat::loadFrom(BinaryData::play_once_png, BinaryData::play_once_pngSize);
    loopButton.setImages(false, true, true,
        loopOff, 1.0f, juce::Colours::transparentBlack,
        loopOff, 1.0f, juce::Colours::white.withAlpha(0.3f),
        loopOn, 1.0f, juce::Colours::white.withAlpha(0.6f));

    //back&&forward
    backwardImage = juce::ImageFileFormat::loadFrom(BinaryData::backward_png, BinaryData::backward_pngSize);
    forwardImage = juce::ImageFileFormat::loadFrom(BinaryData::forward_png, BinaryData::forward_pngSize);

    backwardButton.setImages(false, true, true,
        backwardImage, 1.0f, juce::Colours::transparentBlack,
        backwardImage, 1.0f, juce::Colours::white.withAlpha(0.3f), 
        backwardImage, 1.0f, juce::Colours::white.withAlpha(0.6f)); 

    forwardButton.setImages(false, true, true,
        forwardImage, 1.0f, juce::Colours::transparentBlack,
        forwardImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
        forwardImage, 1.0f, juce::Colours::white.withAlpha(0.6f));

    volumeSlider.setRange(0.0, 1.0, 0.01);
    volumeSlider.setValue(0.5);
    volumeSlider.addListener(this);
    addAndMakeVisible(volumeSlider);

    volumeSlider.setVisible(false);
    muteButton.setVisible(false);

    addMouseListener(this, false);

    // speed
    speedImage = juce::ImageFileFormat::loadFrom(BinaryData::speed_png, BinaryData::speed_pngSize);
    speedButton.setImages(false, true, true,
        speedImage, 1.0f, juce::Colours::transparentBlack,
        speedImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
        speedImage, 1.0f, juce::Colours::white.withAlpha(0.6f));
    addAndMakeVisible(speedSlider);
    speedSlider.setRange(0.5, 2.0, 0.01);
    speedSlider.setValue(1.0);
    speedSlider.addListener(this);
    speedSlider.setSliderStyle(juce::Slider::SliderStyle::LinearVertical);

    speedSlider.setTextBoxStyle(juce::Slider::TextBoxAbove, 
        false,
        40,     
        20);   

    speedSlider.setVisible(false);


    //Metadata labels
    addAndMakeVisible(titleLabel);
    titleLabel.setFont(juce::Font(18.0f, juce::Font::bold));
    titleLabel.setJustificationType(juce::Justification::centred);
	titleLabel.setText("Title: -", juce::dontSendNotification);

    addAndMakeVisible(authorLabel);
    authorLabel.setFont(juce::Font(16.0f));
    authorLabel.setJustificationType(juce::Justification::centred);
    authorLabel.setText("Author: -", juce::dontSendNotification);

    addAndMakeVisible(durationLabel);
    durationLabel.setFont(juce::Font(16.0f));
    durationLabel.setJustificationType(juce::Justification::centred);
    durationLabel.setText("Duration: -", juce::dontSendNotification);

	addAndMakeVisible(albumLabel);
    albumLabel.setFont(juce::Font(16.0f));
    albumLabel.setJustificationType(juce::Justification::centred);
    albumLabel.setText("Album: -", juce::dontSendNotification);

	addAndMakeVisible(genreLabel);
	genreLabel.setFont(juce::Font(16.0f));
	genreLabel.setJustificationType(juce::Justification::centred);
	genreLabel.setText("Genre: -", juce::dontSendNotification);

	addAndMakeVisible(yearLabel);
	yearLabel.setFont(juce::Font(16.0f));   
	yearLabel.setJustificationType(juce::Justification::centred);   
	yearLabel.setText("Year: -", juce::dontSendNotification);

    //Playlist setup
    addAndMakeVisible(playlistBox);

    playlistModel = std::make_unique<PlaylistModel>(
        playlistFiles,
        [this](int index)
        {
            if (audioPlayer && index >= 0 && index < playlistFiles.size())
            {
                juce::File selectedFile(playlistFiles[index]);
                if (selectedFile.existsAsFile())
                {
                    audioPlayer->loadFile(selectedFile);

                    // Update metadata
                    auto Metadata = audioPlayer->getMetadata();
                    titleLabel.setText("Title: " + Metadata.title, juce::dontSendNotification);
                    authorLabel.setText("Author: " + Metadata.author, juce::dontSendNotification);
                    durationLabel.setText("Duration: " + Metadata.duration, juce::dontSendNotification);
                    albumLabel.setText("Album: " + Metadata.album, juce::dontSendNotification);
                    genreLabel.setText("Genre: " + Metadata.genre, juce::dontSendNotification);
                    yearLabel.setText("Year: " + Metadata.year, juce::dontSendNotification);
                }
            }
        }
    );

    playlistBox.setModel(playlistModel.get());
    playlistBox.setRowHeight(25);
   
    // audioPlayer will be injected by the owner via setAudioPlayer(...)
    setSize(1000, 500);
}

PlayerGUI::~PlayerGUI()
{
}

void PlayerGUI::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::darkslategrey);

    if (volumeSlider.isVisible())
    {
        g.setColour(juce::Colours::black.withAlpha(0.4f));
        
        g.fillRoundedRectangle(volumePanelBounds.toFloat(), 6.0f); 
    }
    if (speedSlider.isVisible())
    {
        g.setColour(juce::Colours::black.withAlpha(0.4f));

        g.fillRoundedRectangle(speedPanelBounds.toFloat(), 6.0f);
    }
}

void PlayerGUI::resized()
{
    int y = 280;
    int x = getWidth() / 2-30;
    int labelHeight = 25;
    playlistBox.setBounds(20, 140, getWidth() - 40, 100);   
    titleLabel.setBounds(20, 20, getWidth() - 40, labelHeight);
    authorLabel.setBounds(20, 40, getWidth() - 40, labelHeight);
    durationLabel.setBounds(20, 60, getWidth() - 40, labelHeight);
	albumLabel.setBounds(20, 80, getWidth() - 40, labelHeight);
	genreLabel.setBounds(20, 100, getWidth() - 40, labelHeight);
	yearLabel.setBounds(20, 120, getWidth() - 40, labelHeight);
    loadButton.setBounds(x-220, y, 100, 40);
    restartButton.setBounds(x-100, y, 80, 40);
    goToStartButton.setBounds(x+100, y, 80, 40);
    goToEndButton.setBounds(x+200, y, 80, 40);
    stopButton.setBounds(x, y, 80, 40);

	int y2 = getHeight() - 70; //2nd row of buttons y
    int muteButtonPos = getWidth() - 115;
    int speedButtonPos = getWidth() - 70;
	backwardButton.setBounds(getWidth()/2-68, y2+14, 28, 28); // centerH -> 14
	forwardButton.setBounds(getWidth()/2+36, y2+14, 28, 28); 
    playAndPauseButton.setBounds(getWidth()/2-30, y2, 56, 56); //centerH -> 28
    loopButton.setBounds(getWidth()/2+80, y2+14, 28, 28); //centerH -> 14
    volumeSlider.setBounds(muteButtonPos-120,y2-26 , 220, 24);
    muteButton.setBounds(muteButtonPos-152, y2-26, 24, 24); //centerH -> 12
    sound.setBounds(muteButtonPos, y2 + 16, 24, 24);
    volumePanelBounds.setBounds(muteButtonPos-164, y2-32, 270, 35);


    speedButton.setBounds(speedButtonPos, y2 + 16, 24, 24);
    speedPanelBounds.setBounds(speedButtonPos-15, y2 - 32-145+30, 50, 150);
    speedSlider.setBounds(speedButtonPos - 10, y2 - 28-145+30, 40, 130);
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

					// Update playlist
                    playlistFiles.add(file.getFullPathName());
                    playlistBox.updateContent();

                    //Metadata 
                    auto Metadata = audioPlayer->getMetadata();
                    titleLabel.setText("Title: " + Metadata.title, juce::dontSendNotification);
                    authorLabel.setText("Author: " + Metadata.author, juce::dontSendNotification);
                    durationLabel.setText("Duration: " + Metadata.duration, juce::dontSendNotification);
					albumLabel.setText("Album: " + Metadata.album, juce::dontSendNotification);
					genreLabel.setText("Genre: " + Metadata.genre, juce::dontSendNotification);
					yearLabel.setText("Year: " + Metadata.year, juce::dontSendNotification);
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
            if (isNowMuted)
            {
                muteButton.setImages(false, true, true,
                    soundOffImage, 1.0f, juce::Colours::transparentBlack,
                    soundOffImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
                    soundOnImage, 1.0f, juce::Colours::white.withAlpha(0.6f));
                sound.setImages(false, true, true,
                    soundOffImage, 1.0f, juce::Colours::transparentBlack,
                    soundOffImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
                    soundOnImage, 1.0f, juce::Colours::white.withAlpha(0.6f));
            }
            else
            {
                muteButton.setImages(false, true, true,
                    soundOnImage, 1.0f, juce::Colours::transparentBlack,
                    soundOnImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
                    soundOffImage, 1.0f, juce::Colours::white.withAlpha(0.6f));
                sound.setImages(false, true, true,
                    soundOnImage, 1.0f, juce::Colours::transparentBlack,
                    soundOnImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
                    soundOffImage, 1.0f, juce::Colours::white.withAlpha(0.6f));
            }
        }
    }
    else if (button == &loopButton)
    {
        static bool isLooping = false;
        isLooping = !isLooping;
        if (isLooping) {
            loopButton.setImages(false, true, true,
                loopOn, 1.0f, juce::Colours::transparentBlack,
                loopOn, 1.0f, juce::Colours::white.withAlpha(0.3f),
                loopOff, 1.0f, juce::Colours::white.withAlpha(0.6f));
        }
        else {
            loopButton.setImages(false, true, true,
                loopOff, 1.0f, juce::Colours::transparentBlack,
                loopOff, 1.0f, juce::Colours::white.withAlpha(0.3f),
                loopOn, 1.0f, juce::Colours::white.withAlpha(0.6f));
        }
        if (audioPlayer) {
            audioPlayer->setLooping(isLooping);
        }
    }
    else if (button == &backwardButton) {
        audioPlayer->moveBackward();
    }

    else if (button == &forwardButton) {
        audioPlayer->moveForward();
    }

    else if (button == &sound)
    {
        bool volumeVisible = !volumeSlider.isVisible();

        speedSlider.setVisible(false);
        repaint(speedPanelBounds);

        volumeSlider.setVisible(volumeVisible);
        muteButton.setVisible(volumeVisible);
        repaint(volumePanelBounds);
    }
    else if (button == &speedButton)
    {
        bool speedVisible = !speedSlider.isVisible();

        volumeSlider.setVisible(false);
        muteButton.setVisible(false);
        repaint(volumePanelBounds);

        speedSlider.setVisible(speedVisible);
        repaint(speedPanelBounds);


    }

    else if (button == &playAndPauseButton)
    {

        bool isPlay = audioPlayer->checkAudioPlay();
        if (isPlay)
        {
            playAndPauseButton.setImages(false, true, true,
                playImage, 1.0f, juce::Colours::transparentBlack,
                playImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
                pauseImage, 1.0f, juce::Colours::white.withAlpha(0.6f));
            
        }
        else
        {
            playAndPauseButton.setImages(false, true, true,
                pauseImage, 1.0f, juce::Colours::transparentBlack,
                pauseImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
                playImage, 1.0f, juce::Colours::white.withAlpha(0.6f));
            
        }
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
                muteButton.setImages(false, true, true,
                    soundOnImage, 1.0f, juce::Colours::transparentBlack,
                    soundOnImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
                    soundOffImage, 1.0f, juce::Colours::white.withAlpha(0.6f));

                sound.setImages(false, true, true,
                    soundOnImage, 1.0f, juce::Colours::transparentBlack,
                    soundOnImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
                    soundOffImage, 1.0f, juce::Colours::white.withAlpha(0.6f));
            }
        }
    }
    else if (slider == &speedSlider)
        {
            if (audioPlayer)
            {
                // 1. ابعت القيمة الجديدة لموديول الصوت
                audioPlayer->setSpeed(speedSlider.getValue());

                // 2. حدّث الـ Label
                juce::String speedString = "Speed: " + juce::String(speedSlider.getValue(), 2) + "x";
                speedLabel.setText(speedString, juce::dontSendNotification);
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

void PlayerGUI::mouseUp(const juce::MouseEvent& event)
{
    if (event.originalComponent == this)
    {
        if (volumeSlider.isVisible())
        {
            volumeSlider.setVisible(false);
            muteButton.setVisible(false);
            repaint(volumePanelBounds);
        }
        if (speedSlider.isVisible())
        {
            speedSlider.setVisible(false);
            repaint(speedPanelBounds);
        }
    }
}