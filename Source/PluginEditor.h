#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"

class GlassLookAndFeel : public juce::LookAndFeel_V4
{
public:
    GlassLookAndFeel();
    void drawRotarySlider (juce::Graphics&, int x, int y, int w, int h,
                           float pos, float startAngle, float endAngle, juce::Slider&) override;
};

class HyaloEditor : public juce::AudioProcessorEditor
{
public:
    explicit HyaloEditor (HyaloProcessor&);
    ~HyaloEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    struct Knob
    {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };

    struct Section
    {
        juce::String title;
        std::vector<juce::String> ids;
        int columns;
        juce::Rectangle<int> bounds;
    };

    Knob& knobFor (const juce::String& id);

    HyaloProcessor& proc;
    GlassLookAndFeel laf;
    std::vector<std::unique_ptr<Knob>> knobs;
    std::vector<juce::String> knobIds;
    std::vector<Section> sections;
    juce::MidiKeyboardComponent keyboard;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HyaloEditor)
};
