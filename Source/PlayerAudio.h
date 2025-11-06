#pragma once 
#include <vector>
#include <JuceHeader.h>
#include "Echo.h"

// PlayerAudio is an AudioSource that can be used by an external AudioAppComponent
class PlayerAudio : public juce::AudioSource {

public:
    PlayerAudio();
    ~PlayerAudio() override;

    // Audio
    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    void loadFile(const juce::File& file, bool playImmediately = false);
    void playNext();
    void play();
    void restart();
    void stop();
    void setGain(float newGain);
    bool toggleMute();
    bool checkAudioPlay();
    bool isCurrentlyMuted() const;
    void setLooping(bool doLoop);
    void LoopPoint(double currentPos);
    void clearLoop();
    void checkLoop();
    void moveForward();
    void moveBackward();
    bool hasStreamFinished() const;
    void goToEnd();
    void setSpeed(double newSpeedRatio);
	void saveLastSession();
	void loadLastSession();
    double getCurrentTime() const;
    double getLengthAudio() const;
    void setPosition(double newPosition);
    void setEchoMix(float mix);

    double getCurrentPosition() const {
        return transportSource.getCurrentPosition();
    }

    std::vector<double> markers;
	void addMarker();
	void goToMarker(int index);
	const std::vector<double>& getMarkers() const;

    //playlist
    void loadPlaylist(const juce::StringArray& files);
    void playTrackAtIndex(int index);
    void playNextTrack();
    
    //Metadata
    struct Metadata {
        juce::String title;
        juce::String author;
        juce::String album;
        juce::String filename;  
        juce::String genre;
        juce::String year;
        juce::String duration;
    };
    Metadata getMetadata() const;


    double getloopstart()const { return LoopStart; }
    double getloopend()const { return LoopEnd; }
private:
    // Audio
    double deviceSampleRate = 0.0;
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    std::unique_ptr<juce::ResamplingAudioSource> resamplingSource;
    juce::AudioTransportSource transportSource;
    bool isMuted = false;
    bool isPlay = false;
    bool isLooping = false;
    bool LoopPointEnabled = false;
    int LoopClick = 0;
    double LoopStart = -1.0;
    double LoopEnd = -1.0;
    
   
    float lastKnownGain = 0.5f;
    float lastKnownSpeed = 1.0f;
    juce::StringArray playlistFiles;
    int currentTrackIndex = -1;
    bool playlistActive = false;
    bool isPlaying = false;
    juce::File nextFile;
    bool nextFileQueued = false;
	juce::File lastFile;
	std::unique_ptr<juce::PropertiesFile> appProperties;

    std::unique_ptr<Echo> echo;
    int storedSamplesPerBlock = 0;
    double storedSampleRate = 0.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerAudio)

        // Metadata
        Metadata currentMetadata; 


};
