#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"

namespace hy
{
    // Palette: graphite chassis, smoked-glass wells, pale ink. Note colours are Franklin's rim colours.
    namespace col
    {
        const juce::Colour bg       { 0xff1b1a18 };
        const juce::Colour raisedHi { 0xff2c2b28 };
        const juce::Colour raisedLo { 0xff262522 };
        const juce::Colour well     { 0xff121211 };
        const juce::Colour ink      { 0xffdad5c9 };
        const juce::Colour text     { 0xffe4e0d6 };
        const juce::Colour label    { 0xffa49f94 };
        const juce::Colour mid      { 0xff8e897f };
        const juce::Colour faint    { 0xff4a4844 };
        const juce::Colour edge     { 0xff0d0d0c };
    }

    juce::Colour rimColour (int midiNote);
    juce::Font sans (float height, bool bold = false);
    juce::Font mono (float height);

    void drawRaised (juce::Graphics&, juce::Rectangle<float>);
    void drawWell (juce::Graphics&, juce::Rectangle<float>);

    float centsFor (int midiNote, int temperament, int homeKey);

    //==========================================================================
    class RowLook : public juce::LookAndFeel_V4
    {
    public:
        void drawLinearSlider (juce::Graphics&, int x, int y, int w, int h, float pos, float minPos, float maxPos,
                               juce::Slider::SliderStyle, juce::Slider&) override;
    };

    // One labelled horizontal slider: label | track | value.
    class Row : public juce::Component
    {
    public:
        Row (juce::AudioProcessorValueTreeState&, const juce::String& paramId, const juce::String& label);
        Row (const juce::String& label, float value01, const juce::String& valueText); // not yet wired to the engine
        ~Row() override;

        void paint (juce::Graphics&) override;
        void resized() override;
        void setColumns (int labelW, int valueW) { labelWidth = labelW; valueWidth = valueW; resized(); }

    private:
        juce::String label, staticValue, paramId;
        juce::Slider slider;
        RowLook look;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
        juce::RangedAudioParameter* param = nullptr;
        int labelWidth = 64, valueWidth = 40;
    };

    // Text field that only holds the keyboard while you are typing in it, so the host keeps musical typing
    class ArkField : public juce::TextEditor
    {
    public:
        ArkField();
        void mouseDown (const juce::MouseEvent&) override;
        void focusLost (FocusChangeType) override;
        void release();
        std::function<void()> onCommit;
    };

    // gesture helpers for parameters driven by drawings
    void beginP (juce::AudioProcessorValueTreeState&, const char* id);
    void setP (juce::AudioProcessorValueTreeState&, const char* id, float value);
    void endP (juce::AudioProcessorValueTreeState&, const char* id);

    //==========================================================================
    class Segmented : public juce::Component
    {
    public:
        Segmented (juce::StringArray items, int selected);
        void paint (juce::Graphics&) override;
        void mouseDown (const juce::MouseEvent&) override;
        std::function<void (int)> onChange;
        int selected;
    private:
        juce::StringArray items;
    };
}

class HyaloProcessor;

//==============================================================================
class GlassView : public juce::Component
{
public:
    explicit GlassView (HyaloProcessor& p) : proc (p) {}
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    float time = 0.0f;
private:
    HyaloProcessor& proc;
    int heldNote = -1;
    float pressAtDown = 0.0f;
};

//==============================================================================
class BodyPanel : public juce::Component
{
public:
    explicit BodyPanel (HyaloProcessor&);
    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
private:
    HyaloProcessor& proc;
    hy::Row material;
    std::vector<std::unique_ptr<hy::Row>> rows;
    std::vector<juce::Point<float>> sand;
    std::vector<float> sandSize;
    juce::Rectangle<float> tileArea, chladniArea;
    int dragging = 0;   // 1 tiles, 2 chladni
};

//==============================================================================
class Module : public juce::Component
{
public:
    Module (juce::AudioProcessorValueTreeState&, const juce::String& title, const char* powerParam);
    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;

    hy::Row& addRow (std::unique_ptr<hy::Row>);
    std::function<void (juce::Graphics&, juce::Rectangle<float>)> drawGlyph;
    // glyph gestures in glyph coordinates; phase 0 down, 1 drag, 2 up
    std::function<void (juce::Point<float>, int phase)> onGlyph;
    std::function<void()> onAction;      // the text button in the title bar
    juce::String actionText;
    std::unique_ptr<hy::Segmented> segmented;
    std::unique_ptr<hy::ArkField> field;
    bool isOn() const;
    int glyphH = 136, rowH = 30;

private:
    juce::AudioProcessorValueTreeState& apvts;
    juce::String title;
    const char* powerParam;
    std::vector<std::unique_ptr<hy::Row>> rows;
    juce::Rectangle<float> glyphArea, powerArea, actionArea;
    bool glyphDrag = false;
};

//==============================================================================
class HeaderBar : public juce::Component, private juce::AudioProcessorValueTreeState::Listener
{
public:
    explicit HeaderBar (HyaloProcessor&);
    ~HeaderBar() override;
    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent&) override;
    std::function<void (int)> onPage;
    int page = 0;
private:
    void parameterChanged (const juce::String&, float) override;
    HyaloProcessor& proc;
    juce::Rectangle<int> presetBox, prevArrow, nextArrow, tuningBox, abBox, meterBox, pageBox;
};

//==============================================================================
class HyaloEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit HyaloEditor (HyaloProcessor&);
    ~HyaloEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

    static constexpr int baseW = 1280, baseH = 784;
    void setPage (int pg) { header.page = pg; header.repaint(); showPage (pg); }

private:
    void timerCallback() override;

    HyaloProcessor& proc;
    juce::Component content;
    HeaderBar header;
    GlassView glass;
    BodyPanel body;
    Module rail, spindle, barrels, ark, casing;
    Module jacks, comb, pipes, noise, room;
    void showPage (int);
    float time = 0.0f;
    bool lastStrict = true;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HyaloEditor)
};
