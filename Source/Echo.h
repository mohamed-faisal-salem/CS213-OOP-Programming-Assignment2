#pragma once
#include <JuceHeader.h>

class Echo: public juce::AudioSource
{
public:
    Echo(juce::AudioSource* inputSource);

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    void setMixLevel(float newMix); 

private:
    juce::AudioSource* inputSource; 

    juce::AudioBuffer<float> delayBuffer; 
    int writePosition; 

    
    const float delayTimeMs = 300.0f; 
    const float feedbackLevel = 0.4f; 

    
    float mixLevel;
    int delayTimeInSamples;
};