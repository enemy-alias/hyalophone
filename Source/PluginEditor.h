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
    juce::Colour schemeSection (int column, bool mechanism);

    juce::Colour rimColour (int midiNote);
    juce::Colour acc();   // the accent of the module being drawn
    juce::Font sans (float height, bool bold = false);
    juce::Font mono (float height);
    juce::Font ital (float height);

    void drawRaised (juce::Graphics&, juce::Rectangle<float>);
    void castShadow (juce::Graphics&, juce::Rectangle<float>);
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

    // A slider that follows the host's conventions: Option-click resets,
    // double-click opens the value for typing, right-click offers MIDI learn
    class RowSlider : public juce::Slider
    {
    public:
        std::function<void()> onType, onMenu, onReset;
        void mouseDown (const juce::MouseEvent& e) override
        {
            if (e.mods.isPopupMenu()) { if (onMenu) onMenu(); return; }
            if (e.mods.isAltDown()) { if (onReset) onReset(); return; }
            juce::Slider::mouseDown (e);
        }
        void mouseDoubleClick (const juce::MouseEvent&) override { if (onType) onType(); }
    };

    // One setting: its name and value on the first line; below, a scale of 0 to 10 for a continuous
    // setting, or the steps with an arrow at each end for a setting with set positions.
    class Row : public juce::Component
    {
    public:
        Row (juce::AudioProcessorValueTreeState&, const juce::String& paramId, const juce::String& label);
        ~Row() override;

        void paint (juce::Graphics&) override;
        void resized() override;
        void setAccent (juce::Colour c) { look.accent = c; repaint(); }
        void setStacked (bool) {}
        void setColumns (int, int) {}
        bool isChoice() const;
        void mouseDown (const juce::MouseEvent&) override;
        void mouseDrag (const juce::MouseEvent&) override;
        void mouseUp (const juce::MouseEvent&) override;
        void mouseDoubleClick (const juce::MouseEvent&) override;
        const juce::String& getParamId() const { return paramId; }
        const juce::String& getLabel() const { return label; }
        void showMenu();
        void typeValue();
        // a setting with no effect in the present configuration is drawn faint; the help line says why
        void refreshActive();
        void setSectionOn (bool on) { if (on != sectionOn) { sectionOn = on; applyAlpha(); } }
        juce::String movedByText() const;
        juce::String inactiveText() const { return why; }
        void limitSteps (int n) { steps = juce::jmin (steps, n); repaint(); }

    private:
        juce::AudioProcessorValueTreeState* state = nullptr;
        juce::String label, paramId, why;
        RowLook look;
        std::unique_ptr<juce::TextEditor> entry;
        std::unique_ptr<juce::ParameterAttachment> attachment;
        juce::RangedAudioParameter* param = nullptr;
        int steps = 0, stepLo = 0;
        int movedBy = 0;
        juce::uint32 movedSeen = 0;
        int pressedSide = 0;
        bool dragging = false, gesture = false;
        juce::uint32 pressedAt = 0;
        bool sectionOn = true;
        int positions() const;
        int stepNow() const;
        void setStep (int);
        int positionAt (float x) const;
        juce::Rectangle<float> trackArea() const;
        juce::String valueText() const;
        void applyAlpha() { setAlpha (sectionOn && why.isEmpty() ? 1.0f : 0.45f); }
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
    std::function<bool()> isOnFn;          // when the module's on state is more than one switch
    // A module counts as on only when its switch is on and one of its levels is above 0. Switching it on
    // with every level at 0 brings the first level up to levelOn, so the module is heard at once.
    juce::StringArray levelIds;
    float levelOn = 0.5f;
    std::function<void (bool)> setOnFn;
    std::function<bool()> inUse;           // on and acting on the sound now: the stud blinks with the tempo
    std::function<float()> beatPhase;      // 0 to 1 over two beats of the host's tempo
    juce::String help;                     // what the module does, for the help line
    bool overTitle (juce::Point<float> p) const { return powerArea.contains (p); }
    void paintOverChildren (juce::Graphics&) override;
    int diceFace = 5, pressed = 0;         // pressed: 1 dice, 2 undo, 3 title, shown for a moment after the click
    juce::uint32 pressedAt = 0;
    int glyphH = 136, rowH = 30, glyphFixed = 98;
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
// Calls back on any click outside one component, so a field closes when the player clicks elsewhere
struct ClickAway : juce::MouseListener
{
    juce::Component* keep = nullptr;
    std::function<void()> onAway;
    void mouseDown (const juce::MouseEvent& e) override
    {
        if (keep != nullptr && (e.eventComponent == keep || keep->isParentOf (e.eventComponent))) return;
        if (onAway) onAway();
    }
};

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
    void mouseUp (const juce::MouseEvent&) override;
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
    juce::Rectangle<int> presetBox, prevArrow, nextArrow, tuningBox, abBox, aBox, bBox, blendBox, widthBox, depthBox, meterBox, pageBox, throwBox, saveBox, starBox;
    juce::Rectangle<int> pressedBox;   // the key last pressed, drawn sunk for a moment
    juce::uint32 pressedAt = 0;
    int diceFace = 5;
    void press (juce::Rectangle<int> b) { pressedBox = b; pressedAt = juce::Time::getMillisecondCounter(); }
    void dragMini (const char* id, juce::Rectangle<int> box, int x);
    std::unique_ptr<juce::TextEditor> nameField;   // shown only while naming a preset to save
    void startNaming (bool search = false);
    ClickAway clickAway;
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
    struct Pane : juce::Component { std::function<void (juce::Graphics&)> onPaint; void paint (juce::Graphics& g) override { if (onPaint) onPaint (g); } };
    Pane content;
    void paintContent (juce::Graphics&);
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
