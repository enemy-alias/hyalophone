#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"

namespace hy
{
    // Werner's Nomenclature of Colours (Syme, 1814): a Pitch or Brownish Black (20) case, the dark wood of the period's cases, French Grey (11)
    // panels, the figures under Olive Green (59) glass drawn in Greenish White (6), lettering in Ink
    // Black (22). Sections in Cochineal Red (95), Brownish Orange (79) and Scarlet Red (84); what is
    // selected in Arterial Blood Red (87).
    namespace col
    {
        inline juce::Colour bg       { 0xff3b3330 };   // Pitch or Brownish Black (20), deepened: dark wood
        inline juce::Colour raisedHi { 0xffbebeb3 };
        inline juce::Colour raisedLo { 0xffbebeb3 };   // French Grey (11)
        inline juce::Colour inset    { 0xffb1b0a5 };
        inline juce::Colour slot     { 0xff9c9b91 };
        inline juce::Colour well     { 0xff67765b };   // Olive Green (59)
        inline juce::Colour ink      { 0xfff2ebcd };   // Greenish White (6)
        inline juce::Colour wText    { 0xfff2ebcd };
        inline juce::Colour wMid     { 0xffbabc9f };
        inline juce::Colour wFaint   { 0xff8a9378 };
        inline juce::Colour text     { 0xff252024 };   // Ink Black (22)
        inline juce::Colour label    { 0xff544f4c };
        inline juce::Colour mid      { 0xff847e75 };
        inline juce::Colour faint    { 0xffa3a298 };
        inline juce::Colour edge     { 0xff2a2120 };
        inline juce::Colour accent   { 0xff7a4848 };   // Cochineal Red (95)
        inline juce::Colour glass    { 0xfff2ebcd };
        inline juce::Colour mark     { 0xff711518 };   // Arterial Blood Red (87)
        inline juce::Colour index    { 0xff252024 };
        inline juce::Colour brassHi  { 0xff711518 };
        inline juce::Colour brass    { 0xff711518 };
        inline juce::Colour brassLo  { 0xff544f4c };
    }

    // the colour schemes, each from Werner's Nomenclature and named for its source
    int schemeCount();
    juce::String schemeName (int);
    void applyScheme (int);
    juce::Colour schemeSection (int column);

    juce::Colour rimColour (int midiNote);
    juce::Colour acc();   // the accent of the module being drawn
    juce::Font sans (float height, bool bold = false);
    juce::Font mono (float height);
    juce::Font ital (float height);

    void drawRaised (juce::Graphics&, juce::Rectangle<float>);
    void drawWell (juce::Graphics&, juce::Rectangle<float>);

    float centsFor (int midiNote, int temperament, int homeKey);

    //==========================================================================
    class RowLook : public juce::LookAndFeel_V4
    {
    public:
        juce::Colour accent { 0xff8e897f };
        void drawLinearSlider (juce::Graphics&, int x, int y, int w, int h, float pos, float minPos, float maxPos,
                               juce::Slider::SliderStyle, juce::Slider&) override;
    };

    // A slider that follows the host's conventions: Option-click resets, Shift-drag moves in fine steps,
    // double-click opens the value for typing, right-click offers MIDI learn
    class RowSlider : public juce::Slider
    {
    public:
        std::function<void()> onType, onMenu;
        void mouseDown (const juce::MouseEvent& e) override
        {
            if (e.mods.isPopupMenu()) { if (onMenu) onMenu(); return; }
            juce::Slider::mouseDown (e);
        }
        void mouseDoubleClick (const juce::MouseEvent&) override { if (onType) onType(); }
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
        void setAccent (juce::Colour c) { look.accent = c; repaint(); }
        void setStacked (bool s) { stacked = s; resized(); repaint(); }
        bool isChoice() const;
        void mouseDown (const juce::MouseEvent&) override;
        void mouseDoubleClick (const juce::MouseEvent&) override;
        void paintOverChildren (juce::Graphics&) override;
        const juce::String& getParamId() const { return paramId; }
        void showMenu();
        void typeValue();
        // a setting that cannot be heard in the present configuration is shown faint, with the reason in place of its value
        void refreshActive();
        void setSectionOn (bool on) { if (on != sectionOn) { sectionOn = on; applyAlpha(); } }

    private:
        juce::AudioProcessorValueTreeState* state = nullptr;
        juce::String label, staticValue, paramId, why;
        RowSlider slider;
        RowLook look;
        std::unique_ptr<juce::TextEditor> entry;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
        juce::RangedAudioParameter* param = nullptr;
        int labelWidth = 64, valueWidth = 40;
        bool stacked = false;   // name and value on one line, the full-width scale below
        bool sectionOn = true;
        static constexpr float choiceInset = 80.0f;   // where a stacked selection bar begins, the same in every section
        void applyAlpha() { setAlpha ((sectionOn ? 1.0f : 0.4f) * (why.isEmpty() ? 1.0f : 0.45f)); }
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
    float turn = 0.0f, lastTime = 0.0f;   // the spindle's angle: the glasses turn as the treadle drives them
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
    std::vector<std::unique_ptr<hy::Row>> rows;
private:
    HyaloProcessor& proc;
    hy::Row material;
    std::vector<juce::Point<float>> sand;
    std::vector<float> sandSize;
    juce::Rectangle<float> tileArea, chladniArea;
    int dragging = 0;   // 1 tiles, 2 chladni, 10 + k the layer bar under body k
    juce::Rectangle<float> layerBar (int k) const;
    float sandLevel = 0.0f;
    void updateFigure();
    juce::String figureKey, figureText;
    int figureMat = 0;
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
    juce::StringArray paramIds() const;
    std::function<void (juce::Graphics&, juce::Rectangle<float>)> drawGlyph;
    // glyph gestures in glyph coordinates; phase 0 down, 1 drag, 2 up
    std::function<void (juce::Point<float>, int phase)> onGlyph;
    std::function<void()> onAction;      // the text button in the title bar
    std::function<void()> onRandom, onUndo, onMenu;
    std::function<juce::File()> onDragFile;   // the title button drags this file out of the plugin
    bool dragArmed = false;
    juce::StringArray extraIds;
    juce::String caption;   // maker and date, under the title
    bool canUndo = false;
    std::vector<std::pair<juce::String, float>> undoValues;
    juce::String actionText;
    std::unique_ptr<hy::Segmented> segmented;
    std::unique_ptr<hy::ArkField> field;
    bool isOn() const;
    int glyphH = 136, rowH = 30;
    bool actualSize = false;   // the figure drawn at its own size, not scaled from the 136-unit plate
    float glyphK() const { return actualSize ? 1.0f : glyphArea.getHeight() / 136.0f; }
    juce::Colour accent { 0xffdad5c9 };

private:
    juce::AudioProcessorValueTreeState& apvts;
    juce::String title;
public:
    const char* powerParam;
    std::vector<std::unique_ptr<hy::Row>> rows;
    juce::Rectangle<float> glyphArea, powerArea, actionArea, diceArea, undoArea, menuArea;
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
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseDoubleClick (const juce::MouseEvent&) override;
    void setMaster (int x);
    std::function<void (int)> onPage;
    std::function<void()> onUndo, onRedo;
    std::function<void (bool)> onCompact;
    bool compact = false;
    std::function<bool()> canUndo, canRedo;
    int page = 0;
private:
    void parameterChanged (const juce::String&, float) override;
    HyaloProcessor& proc;
    juce::Rectangle<int> presetBox, prevArrow, nextArrow, tuningBox, abBox, meterBox, pageBox, throwBox, saveBox, droneBox, starBox;
    std::unique_ptr<juce::TextEditor> nameField;   // shown only while naming a preset to save
    void startNaming (bool search = false);
    void endNaming (bool save);
    bool searching = false;   // the field is finding a preset, not naming one
    std::unique_ptr<juce::FileChooser> chooser;
public:
    void chooseScala (bool withMap);
private:
    void showFound (const juce::String& query);
};

//==============================================================================
class HyaloEditor : public juce::AudioProcessorEditor, public juce::Timer
{
public:
    explicit HyaloEditor (HyaloProcessor&);
    ~HyaloEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

    static constexpr int baseW = 1280, baseH = 784;
    void setPage (int pg) { header.page = pg; header.repaint(); showPage (pg); }
    void applySectionColours();

private:
    void timerCallback() override;

    HyaloProcessor& proc;
    juce::Component content;
    HeaderBar header;
    juce::ValueTree searchUndo;
    GlassView glass;
    BodyPanel body;
    Module rail, spindle, barrels, ark, casing;
    Module jacks, comb, pipes, noise, room;
    Module sand, pendulum, orrery, search, drone;
    void showPage (int);
    std::vector<Module*> allModules();
    float time = 0.0f;
    // Undo and redo: the whole set of settings as it stood after each thing you did
    juce::Label helpLine;   // what the setting under the pointer does
    std::vector<std::vector<float>> history;
    int histPos = -1;
    bool touched = false;
    float touchedAt = 0.0f;
    std::vector<float> settingsNow() const;
    void recordIfChanged();
    void restoreSettings (const std::vector<float>&);
public:
    void mouseDown (const juce::MouseEvent&) override;
    void undo() { if (histPos > 0) restoreSettings (history[(size_t) --histPos]); }
    void redo() { if (histPos + 1 < (int) history.size()) restoreSettings (history[(size_t) ++histPos]); }
private:
    bool lastStrict = true;
    std::vector<juce::Point<float>> trace;
    float spinAngle = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HyaloEditor)
};
