#pragma once 
#include <vector>
#include <JuceHeader.h>

class PlayerAudio : public juce::AudioAppComponent {

public:
    PlayerAudio();
    ~PlayerAudio() override;

    // Audio
    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    void loadFile(const juce::File& file);
    void play();
    void stop();
    void setGain(float newGain);
    bool toggleMute();
    bool isCurrentlyMuted() const;

private:
    // Audio
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::AudioTransportSource transportSource;
    bool isMuted = false;
    float lastKnownGain = 0.5f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PlayerAudio)

};
