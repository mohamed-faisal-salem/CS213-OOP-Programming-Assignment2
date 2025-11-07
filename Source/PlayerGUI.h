#pragma once
#include <JuceHeader.h>
#include "PlayerAudio.h"
#include "CustomLookAndFeel.h"

//Playlist 
class PlaylistModel : public juce::ListBoxModel
{
public:
    PlaylistModel(juce::StringArray& files, std::function<void(int)> onDoubleClick)
        : playlistFiles(files), handleDoubleClick(onDoubleClick) {
    }

    int getNumRows() override { return playlistFiles.size(); }

    void paintListBoxItem(int rowNumber, juce::Graphics& g,
        int width, int height, bool rowIsSelected) override
    {
        if (rowIsSelected)
            g.fillAll(juce::Colours::darkgrey);
        g.setColour(juce::Colours::white);
        g.drawText(playlistFiles[rowNumber], 5, 0, width - 10, height, juce::Justification::centredLeft);
    }

    void listBoxItemDoubleClicked(int row, const juce::MouseEvent&) override
    {
        if (handleDoubleClick)
            handleDoubleClick(row);
    }

private:
    juce::StringArray& playlistFiles;
    std::function<void(int)> handleDoubleClick;
};

class PlayerGUI : public juce::Component,
    public juce::Button::Listener,
    public juce::Slider::Listener,
    public juce::MouseListener,
    public juce::Timer
{
public:
    PlayerGUI();
    ~PlayerGUI() override;


    void timerCallback() override;

    void resized() override;
    void paint(juce::Graphics& g) override;

    // Forwarding audio methods (called by owning AudioAppComponent)
    void prepareToPlay(int samplesPerBlockExpected, double sampleRate);
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill);
    void releaseResources();

    // Allow MainComponent to inject the PlayerAudio instance
    void setAudioPlayer(PlayerAudio* player);
    void mouseUp(const juce::MouseEvent& event) override;
    void mouseDown(const juce::MouseEvent& event) override;
private:
    PlayerAudio* audioPlayer = nullptr;
    CustomLookAndFeel customLookAndFeel;
    // GUI Controls
    juce::TextButton loadButton{ "Load Files" };
    juce::TextButton restartButton{ "Restart" };
    juce::TextButton stopButton{ "Stop" };
    juce::TextButton LoopPointButton{ "A-B Loop" };
    /*juce::TextButton muteButton{ "Mute" };*/
    juce::ImageButton loopButton;
    juce::Image loopOn;
    juce::Image loopOff;
	//juce::ArrowButton backwardArrow{ "-10sec" , 0.5, juce::Colours::light
    // };
	//juce::ArrowButton forwardArrow{ "+10sec" , 0.0, juce::Colours::lightblue };
    juce::ImageButton backwardButton;
    juce::ImageButton forwardButton;
    juce::Image backwardImage;
    juce::Image forwardImage;
    juce::ImageButton sound;
    juce::ImageButton playAndPauseButton;
    juce::Image playImage;
    juce::Image pauseImage;
    juce::TextButton goToStartButton{ "Go to start" };
    juce::TextButton goToEndButton{ "Go to end" };
    juce::Slider volumeSlider;
    juce::ImageButton muteButton;
    juce::Image soundOnImage;
    juce::Image soundOffImage;
    juce::Rectangle<int> volumePanelBounds;
    juce::Rectangle<int> speedPanelBounds;
    juce::Rectangle<int> echoPanelBounds;
    juce::Slider speedSlider;
    juce::Label speedLabel;
    juce::ImageButton speedButton;
    juce::Image speedImage;
    juce::Label currentTime;
    juce::Label totalTime;
    juce::Slider positionSeekBar;
    juce::Slider echoSlider;
    juce::ImageButton echoButton;
    juce::Image echoImage;
    juce::ImageButton addMarkerButton;
    juce::Image addMarkerImage;


    void addMarker(double timeInSeconds);
    std::vector<double> markerPositions;

    void hideSliders();
    
    //Metadata Labels
    juce::Label titleLabel;
    juce::Label authorLabel;
    juce::Label durationLabel;
    juce::Label albumLabel;
	juce::Label genreLabel;
	juce::Label yearLabel;

    //Playlist 
    juce::ListBox playlistBox;
	juce::StringArray playlistFiles;
    std::unique_ptr<juce::FileChooser> fileChooser;
    std::unique_ptr<juce::FileChooser> playlistFileChooser;
    std::unique_ptr<PlaylistModel> playlistModel;


    // Event handlers
    void buttonClicked(juce::Button* button) override;
    void sliderValueChanged(juce::Slider* slider) override;


  

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerGUI)
};




