#include "PlayerAudio.h"


PlayerAudio::PlayerAudio()
{
    formatManager.registerBasicFormats();
    loadLastSession();
    // Do NOT call setAudioChannels() here — the owning AudioAppComponent (MainComponent) should manage the device.
}

PlayerAudio::~PlayerAudio()
{
    saveLastSession();
    // No shutdownAudio() here — owning component manages audio device lifecycle.
}

void PlayerAudio::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    storedSamplesPerBlock = samplesPerBlockExpected;
    storedSampleRate = sampleRate;
    this->deviceSampleRate = sampleRate;
    transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
    if (resamplingSource)
        resamplingSource->prepareToPlay(samplesPerBlockExpected, sampleRate);
    if (echo)
        echo->prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void PlayerAudio::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    if (echo)
    {
        echo->getNextAudioBlock(bufferToFill);
    }
    else if (resamplingSource)
        resamplingSource->getNextAudioBlock(bufferToFill);
    else
        transportSource.getNextAudioBlock(bufferToFill);

    if (isLooping && hasStreamFinished()) {
        transportSource.setPosition(0.0);
        transportSource.start();
        
    }
    if (LoopStart >= 0.0 && LoopEnd > LoopStart && LoopPointEnabled)
    {
        if (transportSource.getCurrentPosition() >= LoopEnd)
            transportSource.setPosition(LoopStart);
    }
    else if (!isLooping && hasStreamFinished())
    {
        if (nextFileQueued)
            playNext();
        else if (playlistActive)
            playNextTrack();
    }
}

    


void PlayerAudio::releaseResources()
{
    if (echo)
        echo->releaseResources();
    if (resamplingSource)
        resamplingSource->releaseResources();
    transportSource.releaseResources();
}


void PlayerAudio::loadFile(const juce::File& file, bool playImmediately)
{
    if (playImmediately)
    {
        transportSource.stop();
        transportSource.setSource(nullptr);
    }
    else if (transportSource.isPlaying())
    {
        nextFile = file;
        nextFileQueued = true;
        return;
    }
    
    if (auto* reader = formatManager.createReaderFor(file))
    {
        currentMetadata.filename = file.getFileNameWithoutExtension();
        auto info = reader->metadataValues;
        currentMetadata.title  =  info.getValue("title","")  ;
        currentMetadata.author =  info.getValue("author", "");
        currentMetadata.album  =  info.getValue("album", "") ;
        currentMetadata.genre  =  info.getValue("genre", "") ;
        currentMetadata.year   =  info.getValue("year", "")  ;
        
        
        if (currentMetadata.title.isEmpty())
            currentMetadata.title = file.getFileNameWithoutExtension();
        if (currentMetadata.author.isEmpty())
            currentMetadata.author = "Unknown";

        double durationSecs = reader->lengthInSamples / reader->sampleRate;
        currentMetadata.duration = juce::String(durationSecs, 2) + " sec";
        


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
        lastFile = file;

        echo = std::make_unique<Echo>(resamplingSource.get());
        echo->prepareToPlay(storedSamplesPerBlock, storedSampleRate);


        transportSource.setPosition(0.0);
                               
        transportSource.start();
    }
}
void PlayerAudio::playNext()
{
    if (nextFileQueued)              
    {
        loadFile(nextFile);           
        nextFileQueued = false;    
    }
}   


void PlayerAudio::play()
{
    isPlaying = true;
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
    isPlaying = false;
    transportSource.stop();
    isPlay = true;
}

void PlayerAudio::goToEnd() 
{ 
    if (auto length = transportSource.getLengthInSeconds())
    {
        transportSource.setPosition(length-0.1); 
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

void PlayerAudio::LoopPoint(double currentPos)
{
    LoopClick++;
    if (LoopClick == 1) {
        LoopStart = currentPos;
        LoopEnd = -1.0;
        LoopPointEnabled = false;
        
    }
    else if (LoopClick == 2) {
        LoopEnd = currentPos;
        if (LoopEnd > LoopStart) {
            LoopPointEnabled = true;
           
        }
        else 
        {
            
            clearLoop();
        }
    }
    else
    {
        clearLoop();
    }
}

void PlayerAudio::clearLoop() 
{
    LoopPointEnabled = false;
    LoopClick = 0;
    LoopStart = -1.0;
    LoopEnd = -1.0;
    
}

void PlayerAudio::checkLoop()
{
    if (LoopPointEnabled) {
        double currentPos = transportSource.getCurrentPosition();
        if (currentPos>=LoopEnd)
        {
            transportSource.setPosition(LoopStart);
        }
    }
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
    if (currentPos <= 10.0) {
        transportSource.setPosition(0.0);
    }
    else {
        transportSource.setPosition(currentPos - 10.0);
    }
}

void PlayerAudio::moveForward() {
	double currentPos = transportSource.getCurrentPosition();
	transportSource.setPosition(currentPos + 10.0);
}

void PlayerAudio::setSpeed(double newSpeedRatio)
{
    lastKnownSpeed = newSpeedRatio;
    if (resamplingSource)
    {
        resamplingSource->setResamplingRatio(newSpeedRatio);
    }
}

PlayerAudio::Metadata PlayerAudio::getMetadata() const
{
    return currentMetadata;
}
void PlayerAudio::loadPlaylist(const juce::StringArray& files)
{
    playlistFiles = files;
    currentTrackIndex = 0;
    playlistActive = !playlistFiles.isEmpty();

    if (playlistActive)
        loadFile(juce::File(playlistFiles[currentTrackIndex]));
}

void PlayerAudio::playTrackAtIndex(int index)
{
    if (index >= 0 && index < playlistFiles.size())
    {
        currentTrackIndex = index;

        transportSource.stop();
        nextFileQueued = false;

        loadFile(juce::File(playlistFiles[currentTrackIndex]));
    }
}

void PlayerAudio::playNextTrack()
{
    if (!playlistActive || playlistFiles.isEmpty())
        return;

    currentTrackIndex++;
    if (currentTrackIndex >= playlistFiles.size())
    {
        currentTrackIndex = 0; 
        return; 
    }

    loadFile(juce::File(playlistFiles[currentTrackIndex]));
}

void PlayerAudio::saveLastSession()
{
	if (!appProperties)
	{
		juce::PropertiesFile::Options options;
		options.applicationName = "MyAudioPlayer";
		options.filenameSuffix = "settings";
		options.storageFormat = juce::PropertiesFile::storeAsXML;
		appProperties = std::make_unique<juce::PropertiesFile>(options);
	}

	if (readerSource != nullptr && lastFile.existsAsFile())
	{
		appProperties->setValue("lastFilePath", lastFile.getFullPathName());
		appProperties->setValue("lastPosition", transportSource.getCurrentPosition());
		appProperties->saveIfNeeded();
	}
}



void PlayerAudio::loadLastSession()
{
	if (!appProperties)
	{
		juce::PropertiesFile::Options options;
		options.applicationName = "MyAudioPlayer";
		options.filenameSuffix = "settings";
		options.storageFormat = juce::PropertiesFile::storeAsXML;
		appProperties = std::make_unique<juce::PropertiesFile>(options);
	}

	juce::String lastPath = appProperties->getValue("lastFilePath", "");
	double lastPosition = appProperties->getDoubleValue("lastPosition", 0.0);

	if (lastPath.isNotEmpty())
	{
		juce::File file(lastPath);
		if (file.existsAsFile())
		{
			loadFile(file);
			lastFile = file;

			double length = transportSource.getLengthInSeconds();
			if (lastPosition < 0.0) lastPosition = 0.0;
			if (lastPosition > length) lastPosition = length;

			transportSource.setPosition(lastPosition);
			transportSource.stop(); 
            isPlay = true;
		}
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



void PlayerAudio::setEchoMix(float mix)
{
    if (echo)
    {
        echo->setMixLevel(mix);
    }
}

void PlayerAudio::addMarker()
{
	double currentPos = transportSource.getCurrentPosition();
	markers.push_back(currentPos);
	std::sort(markers.begin(), markers.end()); // keep them sorted by time
}

void PlayerAudio::goToMarker(int index)
{
	if (index >= 0 && index < static_cast<int>(markers.size()))
		transportSource.setPosition(markers[index]);
}

const std::vector<double>& PlayerAudio::getMarkers() const
{
	return markers;
}