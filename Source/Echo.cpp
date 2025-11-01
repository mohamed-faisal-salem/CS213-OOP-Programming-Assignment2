#include "Echo.h"

Echo::Echo(juce::AudioSource* input)
    : inputSource(input), writePosition(0), mixLevel(0.0f), delayTimeInSamples(0)
{

}

void Echo::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    inputSource->prepareToPlay(samplesPerBlockExpected, sampleRate);

    delayTimeInSamples = (int)(sampleRate * (delayTimeMs / 1000.0f));

    delayBuffer.setSize(2, delayTimeInSamples + 2); // 2 = stereo

    delayBuffer.clear();
}

void Echo::releaseResources()
{
    inputSource->releaseResources();
    delayBuffer.clear();
}

void Echo::setMixLevel(float newMix)
{
    mixLevel = juce::jlimit(0.0f, 1.0f, newMix);
}

void Echo::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    inputSource->getNextAudioBlock(bufferToFill);

    auto* const outputL = bufferToFill.buffer->getWritePointer(0); 
    auto* const outputR = bufferToFill.buffer->getWritePointer(1); 

    auto* const delayDataL = delayBuffer.getWritePointer(0); 
    auto* const delayDataR = delayBuffer.getWritePointer(1); 

    int numSamples = bufferToFill.numSamples;
    int delayBufferSize = delayBuffer.getNumSamples();

    for (int i = 0; i < numSamples; ++i)
    {
        int readPosition = (writePosition - delayTimeInSamples + delayBufferSize) % delayBufferSize;

        float delayedSampleL = delayDataL[readPosition];
        float delayedSampleR = delayDataR[readPosition];

        float drySampleL = outputL[i];
        float drySampleR = outputR[i];

        float sampleToWriteL = drySampleL + (delayedSampleL * feedbackLevel);
        float sampleToWriteR = drySampleR + (delayedSampleR * feedbackLevel);

        delayDataL[writePosition] = sampleToWriteL;
        delayDataR[writePosition] = sampleToWriteR;

        outputL[i] = (drySampleL * (1.0f - mixLevel)) + (delayedSampleL * mixLevel);
        outputR[i] = (drySampleR * (1.0f - mixLevel)) + (delayedSampleR * mixLevel);

        writePosition = (writePosition + 1) % delayBufferSize;
    }
}