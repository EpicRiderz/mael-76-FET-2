#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

// Rotary knob that draws itself in the MAEL76 style (pink cap, knurled edge, dotted bezel).
class Knob : public juce::Slider
{
public:
    Knob (int radius, bool hotCap) : r (radius), hot (hotCap)
    {
        setSliderStyle (juce::Slider::RotaryVerticalDrag);
        setTextBoxStyle (juce::Slider::NoTextBox, true, 0, 0);
        setMouseDragSensitivity (220);
    }
    void paint (juce::Graphics& g) override;
    int r;
    bool hot;
    bool dim = false;
};

class PadButton : public juce::Button
{
public:
    explicit PadButton (const juce::String& text) : juce::Button (text) {}
    void paintButton (juce::Graphics& g, bool over, bool down) override;
    bool active = false;
};

class PowerSwitch : public juce::Button
{
public:
    PowerSwitch() : juce::Button ("Power") { setClickingTogglesState (true); }
    void paintButton (juce::Graphics& g, bool over, bool down) override;
};

class MaelEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit MaelEditor (MaelProcessor&);
    ~MaelEditor() override;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void buildBackground();
    void drawLabels (juce::Graphics&);
    void drawMeter (juce::Graphics&);
    void setChoice (const char* id, int index);

    using SA = juce::AudioProcessorValueTreeState::SliderAttachment;
    using BA = juce::AudioProcessorValueTreeState::ButtonAttachment;

    MaelProcessor& proc;
    Knob inK { 46, true }, outK { 46, true }, atK { 24, false }, reK { 24, false };
    juce::OwnedArray<PadButton> ratioB, meterB;
    PowerSwitch power;
    std::unique_ptr<SA> aIn, aOut, aAtk, aRel;
    std::unique_ptr<BA> aPow;
    juce::Image background;
    float needle = -50.0f;
    bool powerOn = true;
};
