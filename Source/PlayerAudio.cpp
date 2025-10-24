#include "PlayerAudio.h"


PlayerAudio::PlayerAudio()
{
    formatManager.registerBasicFormats();
    // Do NOT call setAudioChannels() here — the owning AudioAppComponent (MainComponent) should manage the device.
}

PlayerAudio::~PlayerAudio()
{
    // No shutdownAudio() here — owning component manages audio device lifecycle.
}

void PlayerAudio::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void PlayerAudio::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    transportSource.getNextAudioBlock(bufferToFill);

    if (isLooping && hasStreamFinished()) {
        transportSource.setPosition(0.0);
        transportSource.start();
    }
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

void PlayerAudio::restart()
{   
    transportSource.setPosition(0.0);
    transportSource.start();
}

void PlayerAudio::stop()
{
    transportSource.stop();
}

void PlayerAudio::goToEnd() 
{ 
    if (auto length = transportSource.getLengthInSeconds())
    {
        transportSource.setPosition(length - 0.01); 
    }
    transportSource.stop();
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
void PlayerAudio::setLooping(bool doLoop)
{
    isLooping = doLoop;
}

bool PlayerAudio::hasStreamFinished() const
{
    return transportSource.hasStreamFinished();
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

void PlayerAudio::moveBackward() {
	double currentPos = transportSource.getCurrentPosition();
	transportSource.setPosition(currentPos - 10.0);
}

void PlayerAudio::moveForward() {
	double currentPos = transportSource.getCurrentPosition();
	transportSource.setPosition(currentPos + 10.0);
}