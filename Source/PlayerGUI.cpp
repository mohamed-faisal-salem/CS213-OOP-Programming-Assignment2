#include "PlayerGUI.h"
PlayerGUI::PlayerGUI()
{
    
    // Add buttons
    for (auto* btn : { &loadButton, &restartButton, &stopButton, &goToStartButton, &goToEndButton, &LoopPointButton })
    {
        btn->addListener(this);
        addAndMakeVisible(btn);
        btn->setLookAndFeel(&customLookAndFeel);
    }
    //add ImageButton

    for (auto* btn : { &muteButton, &playAndPauseButton, &loopButton, &backwardButton, &forwardButton, &sound, &speedButton, &addMarkerButton })
    {
        btn->addListener(this);
        addAndMakeVisible(btn);
    }


    //position ProgressBar and Current Time Position
    addAndMakeVisible(positionSeekBar);
    positionSeekBar.setSliderStyle(juce::Slider::SliderStyle::LinearHorizontal);
    positionSeekBar.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
    positionSeekBar.addListener(this);


    addAndMakeVisible(currentTime);
    addAndMakeVisible(totalTime);
    currentTime.setText("00:00:00", juce::dontSendNotification);
    totalTime.setText("00:00:00", juce::dontSendNotification);

    startTimerHz(10);
    

    //echo
    addAndMakeVisible(echoSlider);
    echoSlider.addListener(this);
    echoSlider.setTextBoxStyle(juce::Slider::TextBoxAbove,
        false,
        40,
        20);
    echoSlider.setRange(0.0, 1.0, 0.05);
    echoSlider.setValue(0.0);
    echoSlider.setVisible(false);

    addAndMakeVisible(echoButton);
    echoImage = juce::ImageFileFormat::loadFrom(BinaryData::microphone_png, BinaryData::microphone_pngSize);
    echoButton.setImages(false, true, true,
        echoImage, 1.0f, juce::Colours::transparentBlack,
        echoImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
        echoImage, 1.0f, juce::Colours::white.withAlpha(0.6f));
    echoButton.addListener(this);


    addMarkerImage = juce::ImageFileFormat::loadFrom(BinaryData::marker_png, BinaryData::marker_pngSize);
    addMarkerButton.setImages(false, true, true,
        addMarkerImage, 1.0f, juce::Colours::transparentBlack,
        addMarkerImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
        addMarkerImage, 1.0f, juce::Colours::white.withAlpha(0.6f));
    addMarkerButton.onClick = [this]()
        {
            if (audioPlayer)
            {
                audioPlayer->addMarker();
                repaint();
            }
        };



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
        playImage, 1.0f, juce::Colours::transparentBlack,
        playImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
        pauseImage, 1.0f, juce::Colours::white.withAlpha(0.6f));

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

    addMouseListener(this, true);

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
                    audioPlayer->loadFile(selectedFile, true);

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
    loadButton.setLookAndFeel(nullptr);
    restartButton.setLookAndFeel(nullptr);
    stopButton.setLookAndFeel(nullptr);
    goToStartButton.setLookAndFeel(nullptr);
    goToEndButton.setLookAndFeel(nullptr);
}

void PlayerGUI::mouseDown(const juce::MouseEvent& e)
{
	if (audioPlayer == nullptr)
		return;

	const auto& markers = audioPlayer->getMarkers();
	double totalLength = audioPlayer->getLengthAudio();

	auto sliderBounds = positionSeekBar.getBounds();
	float width = (float)sliderBounds.getWidth();

	for (size_t i = 0; i < markers.size(); ++i)
	{
		float markerX = (float)(sliderBounds.getX() + (markers[i] / totalLength) * width);
		float clickX = e.position.x;

		if (std::abs(markerX - clickX) < 6.0f)
		{
			audioPlayer->goToMarker((int)i);
			repaint();
			return;
		}
	}
}


void PlayerGUI::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour::fromString("FF00002F"));
    if (volumeSlider.isVisible())
    {
        g.setColour(juce::Colours::black.withAlpha(1.00f));
        
        g.fillRoundedRectangle(volumePanelBounds.toFloat(), 6.0f); 
    }
    if (speedSlider.isVisible())
    {
        g.setColour(juce::Colours::black.withAlpha(1.00f));

        g.fillRoundedRectangle(speedPanelBounds.toFloat(), 6.0f);
    }
    if (echoSlider.isVisible())
    {
        g.setColour(juce::Colours::black.withAlpha(1.00f));

        g.fillRoundedRectangle(echoPanelBounds.toFloat(), 6.0f);
    }

	if (audioPlayer != nullptr)
	{
		double start = audioPlayer->getloopstart();
		double end = audioPlayer->getloopend();
		double totalLength = audioPlayer->getLengthAudio();

		if (totalLength > 0.0 && (start >= 0.0 || end >= 0.0))
		{
			g.setColour(juce::Colours::yellow);
			auto sliderBounds = positionSeekBar.getBounds().toFloat();

			const float DotSize = 12.0f;
			const float y = sliderBounds.getCentreY() - DotSize / 2.0f;

			auto drawMarker = [&](double t)
				{
					float x = (float)(sliderBounds.getX() + (t / totalLength) * sliderBounds.getWidth());
					g.fillEllipse(x - DotSize / 2.0f, y, DotSize, DotSize);
				};

			if (start >= 0.0) drawMarker(start);
			if (end >= 0.0) drawMarker(end);
		}
	}

	

	if (audioPlayer != nullptr)
	{
		const auto& markers = audioPlayer->getMarkers();
		double totalLength = audioPlayer->getLengthAudio();

		if (totalLength > 0.0 && !markers.empty())
		{
			g.setColour(juce::Colours::orange);
			auto sliderBounds = positionSeekBar.getBounds().toFloat();
			float barY = sliderBounds.getY();
			float barHeight = sliderBounds.getHeight();

			for (size_t i = 0; i < markers.size(); ++i)
			{
				double time = markers[i];
				float x = (float)(sliderBounds.getX() + (time / totalLength) * sliderBounds.getWidth());

				// Draw a small triangle marker
				juce::Path triangle;
				triangle.addTriangle(x - 4, barY - 6, x + 4, barY - 6, x, barY - 1);
				g.fillPath(triangle);

				// Optional: label (M1, M2, etc.)
				g.setFont(10.0f);
				g.drawFittedText("M" + juce::String(i + 1),
					(int)x - 10, (int)(barY - 20), 20, 10,
					juce::Justification::centred, 1);
			}
		}
	}

}

void PlayerGUI::resized()
{
    int y = 280;
    int x = getWidth() / 2-30-50;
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
    LoopPointButton.setBounds(x + 300, y, 80, 40);
    stopButton.setBounds(x, y, 80, 40);
	int y2 = getHeight() - 80; //2nd row of buttons y
    currentTime.setBounds(30, y2 - 50, 90, 30);
    totalTime.setBounds(getWidth() - 75, y2 - 50, 90, 30);
    positionSeekBar.setBounds(80, y2 - 50, getWidth() - 160, 30);
    int muteButtonPos = getWidth() - 115;
    int speedButtonPos = getWidth() - 70;
    int echoButtonPos = 50;
    addMarkerButton.setBounds(getWidth() / 2 - 68 - 44, y2+16, 24, 24);
	backwardButton.setBounds(getWidth()/2-68, y2+14, 28, 28); // centerH -> 14
	forwardButton.setBounds(getWidth()/2+36, y2+14, 28, 28); 
    playAndPauseButton.setBounds(getWidth()/2-30, y2, 56, 56); //centerH -> 28
    loopButton.setBounds(getWidth()/2+80, y2+16, 24, 24); //centerH -> 12
    volumeSlider.setBounds(muteButtonPos-120,y2-20 , 220, 24);
    muteButton.setBounds(muteButtonPos-152, y2-20, 24, 24); //centerH -> 12
    sound.setBounds(muteButtonPos, y2 + 16, 24, 24);
    volumePanelBounds.setBounds(muteButtonPos-164, y2-26, 270, 35);
    echoButton.setBounds(echoButtonPos, y2 + 16, 24, 24);
    echoPanelBounds.setBounds(echoButtonPos- 15+20+30, y2+3, 150, 50);
    echoSlider.setBounds(echoButtonPos - 10+20+30, y2+7, 135, 40);
    speedButton.setBounds(speedButtonPos, y2 + 16, 24, 24);
    speedPanelBounds.setBounds(speedButtonPos-15, y2 - 32-145+30, 50, 150);
    speedSlider.setBounds(speedButtonPos - 10, y2 - 28-145+30, 40, 130);
}


void PlayerGUI::buttonClicked(juce::Button* button)
{
    if (button == &loadButton)
    {
        hideSliders();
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

                        playAndPauseButton.setImages(false, true, true,
                            pauseImage, 1.0f, juce::Colours::transparentBlack,
                            pauseImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
                            playImage, 1.0f, juce::Colours::white.withAlpha(0.6f));
                }
            });
    }
    else if (button == &restartButton)
    {
        hideSliders();
        if (audioPlayer) audioPlayer->restart();

        playAndPauseButton.setImages(false, true, true,
            pauseImage, 1.0f, juce::Colours::transparentBlack,
            pauseImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
            playImage, 1.0f, juce::Colours::white.withAlpha(0.6f));

    }
    else if (button == &stopButton)
    {
        hideSliders();

        if (audioPlayer) audioPlayer->stop();

        playAndPauseButton.setImages(false, true, true,
            playImage, 1.0f, juce::Colours::transparentBlack,
            playImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
            pauseImage, 1.0f, juce::Colours::white.withAlpha(0.6f));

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
        hideSliders();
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
    else if (button == &LoopPointButton) {
        
        
        
        
        if (audioPlayer) {
            double Pos = audioPlayer->getCurrentPosition();
            audioPlayer->LoopPoint(Pos);
            
           repaint(positionSeekBar.getBounds());
        }

    }
    else if (button == &backwardButton) {
        hideSliders();
        audioPlayer->moveBackward();
    }

    else if (button == &forwardButton) {
        hideSliders();
        audioPlayer->moveForward();
    }

    else if (button == &sound)
    {
        bool volumeVisible = !volumeSlider.isVisible();

        hideSliders();

        volumeSlider.setVisible(volumeVisible);
        muteButton.setVisible(volumeVisible);
        repaint(volumePanelBounds);
    }
    else if (button == &speedButton)
    {
        bool speedVisible = !speedSlider.isVisible();

        hideSliders();

        speedSlider.setVisible(speedVisible);
        repaint(speedPanelBounds);


    }
    else if (button == &echoButton)
    {
        bool echoVisible = !echoSlider.isVisible();
        hideSliders();

        echoSlider.setVisible(echoVisible);
        repaint(echoPanelBounds);
        

    }

    else if (button == &playAndPauseButton)
    {
        hideSliders();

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
        hideSliders();
        if (audioPlayer) audioPlayer->restart(); 
        playAndPauseButton.setImages(false, true, true,
            pauseImage, 1.0f, juce::Colours::transparentBlack,
            pauseImage, 1.0f, juce::Colours::white.withAlpha(0.3f),
            playImage, 1.0f, juce::Colours::white.withAlpha(0.6f));
    }
    else if (button == &goToEndButton)
    {
        hideSliders();
        if (audioPlayer)
        {
            audioPlayer->goToEnd();

        }
    }

	else if (button == &addMarkerButton)
	{
		if (audioPlayer)
		{
			double time = audioPlayer->getCurrentTime();
			addMarker(time);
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
                    soundOnImage, 1.0f, juce::Colours::white.withAlpha(0.6f));
            }
        }
    }
    else if (slider == &speedSlider)
    {
        if (audioPlayer)
        {
            audioPlayer->setSpeed(speedSlider.getValue());

            juce::String speedString = "Speed: " + juce::String(speedSlider.getValue(), 2) + "x";
            speedLabel.setText(speedString, juce::dontSendNotification);
        }
    }
    else if (slider == &positionSeekBar) {
        hideSliders();
        if (slider->isMouseOverOrDragging() && audioPlayer) {
            audioPlayer->setPosition(slider->getValue());
        }
    }
    else if (slider == &echoSlider)
    {
        if (audioPlayer)
        {
            audioPlayer->setEchoMix((float)echoSlider.getValue());
        }
    }
}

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
        hideSliders();
    }
}
void PlayerGUI::timerCallback() {

    if (audioPlayer == nullptr) {
        return;
    }
    double currentT = audioPlayer->getCurrentTime();
    double totalT = audioPlayer->getLengthAudio();

    positionSeekBar.setRange(0.0, totalT, juce::dontSendNotification);

    positionSeekBar.setValue(currentT, juce::dontSendNotification);

    auto formatTime = [](double timeInSeconds) {
        int minutes = (int)timeInSeconds % 3600 / 60;
        int seconds = (int)timeInSeconds % 60;
        if (timeInSeconds / 60.0 >= 60.0) {
            int hours = (int)timeInSeconds / 3600;
            return juce::String(hours) + ":" + juce::String(minutes).paddedLeft('0', 2) + ":" + juce::String(seconds).paddedLeft('0', 2);
        }
        else {
            return juce::String(minutes).paddedLeft('0', 2) + ":" + juce::String(seconds).paddedLeft('0', 2);
        }

        };

    currentTime.setText(formatTime(currentT), juce::dontSendNotification);
    totalTime.setText(formatTime(totalT), juce::dontSendNotification);


}
void PlayerGUI::hideSliders() {

    volumeSlider.setVisible(false);
    echoSlider.setVisible(false);
    muteButton.setVisible(false);
    speedSlider.setVisible(false);
    repaint(echoPanelBounds);
    repaint(speedPanelBounds);
    repaint(volumePanelBounds);

}
void PlayerGUI::addMarker(double timeInSeconds)
{
	if (audioPlayer)
	{
		for (auto m : markerPositions)
		{
			if (std::abs(m - timeInSeconds) < 0.2) 
				return;
		}

		markerPositions.push_back(timeInSeconds);
		repaint(positionSeekBar.getBounds());
	}
}