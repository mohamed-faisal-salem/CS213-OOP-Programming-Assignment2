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
    this->deviceSampleRate = sampleRate;
    transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
    if (resamplingSource)
        resamplingSource->prepareToPlay(samplesPerBlockExpected, sampleRate);

}

void PlayerAudio::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{

    if (resamplingSource)
        resamplingSource->getNextAudioBlock(bufferToFill);
    else
        transportSource.getNextAudioBlock(bufferToFill);

    if (isLooping && hasStreamFinished()) {
        transportSource.setPosition(0.0);
        transportSource.start();
        
    }
}

void PlayerAudio::releaseResources()
{
    if (resamplingSource)
        resamplingSource->releaseResources();
    transportSource.releaseResources();
}


void PlayerAudio::loadFile(const juce::File& file)
{
    if (auto* reader = formatManager.createReaderFor(file))
    {
        transportSource.stop();
        transportSource.setSource(nullptr);
        resamplingSource.reset();
        readerSource.reset();


        readerSource = std::make_unique<juce::AudioFormatReaderSource>(reader, true);
        transportSource.setSource(readerSource.get(), 0, nullptr, reader->sampleRate);
        resamplingSource = std::make_unique<juce::ResamplingAudioSource>(&transportSource, false);

        if (deviceSampleRate > 0.0)
            resamplingSource->prepareToPlay(0, deviceSampleRate);

        double initialRatio = lastKnownSpeed;
        resamplingSource->setResamplingRatio(initialRatio);

        transportSource.setPosition(0.0);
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
    isPlay = false;
}

void PlayerAudio::stop()
{
    transportSource.stop();
    isPlay = true;
}

void PlayerAudio::goToEnd() 
{ 
    if (auto length = transportSource.getLengthInSeconds())
    {
        transportSource.setPosition(length); 
    }
    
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
bool PlayerAudio::checkAudioPlay() {
    isPlay = !isPlay;
    if(isPlay) transportSource.stop();
    else transportSource.start();
    return isPlay;
}

void PlayerAudio::moveBackward() {
	double currentPos = transportSource.getCurrentPosition();
    if (currentPos <= 5) {
        transportSource.setPosition(0.0);
    }
    else {
        transportSource.setPosition(currentPos - 5.0);
    }
}

void PlayerAudio::moveForward() {
	double currentPos = transportSource.getCurrentPosition();
	transportSource.setPosition(currentPos + 5.0);
}

void PlayerAudio::setSpeed(double newSpeedRatio)
{
    lastKnownSpeed = newSpeedRatio;
    if (resamplingSource)
    {
        resamplingSource->setResamplingRatio(newSpeedRatio);
    }
}

double PlayerAudio::getCurrentTime() const {
    return transportSource.getCurrentPosition();
}
double PlayerAudio::getLengthAudio() const {
    return transportSource.getLengthInSeconds();
}

void PlayerAudio::setPosition(double newPosition) {
    transportSource.setPosition(newPosition);
}

