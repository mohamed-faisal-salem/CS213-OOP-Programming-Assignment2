#pragma once 
#include <vector>
#include <JuceHeader.h>

// PlayerAudio is an AudioSource that can be used by an external AudioAppComponent
class PlayerAudio : public juce::AudioSource {

public:
    PlayerAudio();
    ~PlayerAudio() override;

    // Audio
    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    void loadFile(const juce::File& file);
    void play();
    void restart();
    void stop();
    void setGain(float newGain);
    bool toggleMute();
    bool isCurrentlyMuted() const;
    void setLooping(bool doLoop);
    void moveForward();
    void moveBackward();
    bool hasStreamFinished() const;
    void goToEnd();

private:
    // Audio
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::AudioTransportSource transportSource;
    bool isMuted = false;
    bool isLooping = false;
    float lastKnownGain = 0.5f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerAudio)

};
