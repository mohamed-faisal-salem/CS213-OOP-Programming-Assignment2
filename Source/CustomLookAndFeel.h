#pragma once
#include <JuceHeader.h>

class CustomLookAndFeel : public juce::LookAndFeel_V4
{
public:

    CustomLookAndFeel()
    {
        auto customPurple = juce::Colour::fromString("FF00002F").darker(0.3f);

        setColour(juce::TextButton::buttonColourId, customPurple);
        setColour(juce::TextButton::textColourOffId, juce::Colours::white);
        setColour(juce::TextButton::textColourOnId, juce::Colours::black);
    }

    void drawButtonBackground(juce::Graphics& g,
        juce::Button& button,
        const juce::Colour& backgroundColour,
        bool shouldDrawButtonAsHighlighted,
        bool shouldDrawButtonAsDown) override
    {
        auto bounds = button.getLocalBounds().toFloat();

        float cornerSize = 6.0f;

        auto baseColour = backgroundColour;

        if (shouldDrawButtonAsDown)
            baseColour = baseColour.darker(0.3f);
        else if (shouldDrawButtonAsHighlighted)
            baseColour = baseColour.brighter(0.3f);

        g.setColour(baseColour);
        g.fillRoundedRectangle(bounds, cornerSize); 
        g.setColour(juce::Colour::fromString("FF8C1AF6").withAlpha(0.5f));
        g.setColour(juce::Colours::yellowgreen);
        g.drawRoundedRectangle(bounds.reduced(1.5f), cornerSize, 1.5f);
    }
};