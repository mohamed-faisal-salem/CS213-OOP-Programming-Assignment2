#include "PlayerAudio.h"


PlayerAudio::PlayerAudio()
{
    formatManager.registerBasicFormats();

    setAudioChannels(0, 2);
}

PlayerAudio::~PlayerAudio()
{
    shutdownAudio();
}

void PlayerAudio::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void PlayerAudio::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    transportSource.getNextAudioBlock(bufferToFill);
}

void PlayerAudio::releaseResources()
{
    transportSource.releaseResources();
}


void PlayerAudio::loadFile(const juce::File& file)
{
    if (auto* reader = formatManager.createReaderFor(file))
    {
        
        transportSource.stop();
        transportSource.setSource(nullptr);
        readerSource.reset();

        
        readerSource = std::make_unique<juce::AudioFormatReaderSource>(reader, true);
        transportSource.setSource(readerSource.get(), 0, nullptr, reader->sampleRate);
        transportSource.start();
    }
}


void PlayerAudio::play()
{
    transportSource.start();
}


void PlayerAudio::stop()
{
    transportSource.stop();
    transportSource.setPosition(0.0);
}

void PlayerAudio::setGain(float newGain)
{
    lastKnownGain = newGain;

    if (isMuted)
    {
        isMuted = false;
    }
    transportSource.setGain(newGain);
}

bool PlayerAudio::isCurrentlyMuted() const
{
    return isMuted;
}

bool PlayerAudio::toggleMute()
{
    isMuted = !isMuted; 

    if (isMuted)
    {
        transportSource.setGain(0.0f); 
    }
    else
    {
        transportSource.setGain(lastKnownGain);
    }

    return isMuted;
}
