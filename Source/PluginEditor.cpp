#include "PluginEditor.h"
#ifndef JucePlugin_VersionString
 #define JucePlugin_VersionString "(test build)"
#endif
#include "BinaryData.h"

using namespace juce;

//==============================================================================
// shared drawing
namespace hy
{
    Colour rimColour (int midiNote)
    {
        // naturals in the glass's colour, lighter as they rise through the octave; accidentals grey,
        // as Franklin marked his semitone bowls apart from the naturals
        static const int deg[12] = { 0, -1, 1, -1, 2, 3, -1, 4, -1, 5, -1, 6 };
        const int d = deg[((midiNote % 12) + 12) % 12];
        if (d < 0) return col::label;
        return col::glass.interpolatedWith (col::accent, 0.1f * (float) d);
    }

    static Typeface::Ptr face (int which)
    {
        // Caslon (William Caslon, London, 1720s): the type Franklin printed with and the type of the
        // period's scientific plates and music title pages. Libre Caslon Text, SIL Open Font License.
        static Typeface::Ptr r = Typeface::createSystemTypefaceFor (BinaryData::LibreCaslonTextRegular_ttf, BinaryData::LibreCaslonTextRegular_ttfSize);
        static Typeface::Ptr b = Typeface::createSystemTypefaceFor (BinaryData::LibreCaslonTextBold_ttf, BinaryData::LibreCaslonTextBold_ttfSize);
        static Typeface::Ptr i = Typeface::createSystemTypefaceFor (BinaryData::LibreCaslonTextItalic_ttf, BinaryData::LibreCaslonTextItalic_ttfSize);
        return which == 1 ? b : which == 2 ? i : r;
    }

    Font sans (float h, bool bold) { return Font (FontOptions (face (bold ? 1 : 0)).withHeight (h * (bold ? 1.3f : 1.18f))); }
    Font mono (float h)            { return Font (FontOptions (face (0)).withHeight (h * 1.18f)); }
    Font ital (float h)            { return Font (FontOptions (face (0)).withHeight (h * 1.18f)); }

    static Colour accentNow = col::ink;
    static bool onColour = false;
    Colour acc() { return accentNow; }
    namespace gk
    {
        static Colour ink()   { return col::ink; }
        static Colour text()  { return col::wText; }
        static Colour mid()   { return col::wMid; }
        static Colour faint() { return col::wFaint; }
    }

    // a lacquered panel, raised from the case: shadow below, light along the top edge
    // a plate set into the case: a machined bevel (light above and left, dark below and right) and an
    // engraved inner rule, as on an instrument maker's brass or a printed plate's border
    static void bevel (Graphics& g, Rectangle<float> r, bool raised)
    {
        const auto lit = Colours::white.withAlpha (raised ? 0.55f : 0.18f), shade = Colours::black.withAlpha (raised ? 0.35f : 0.45f);
        g.setColour (raised ? lit : shade);
        g.fillRect (Rectangle<float> (r.getX(), r.getY(), r.getWidth(), 1.0f));
        g.fillRect (Rectangle<float> (r.getX(), r.getY(), 1.0f, r.getHeight()));
        g.setColour (raised ? shade : lit);
        g.fillRect (Rectangle<float> (r.getX(), r.getBottom() - 1.0f, r.getWidth(), 1.0f));
        g.fillRect (Rectangle<float> (r.getRight() - 1.0f, r.getY(), 1.0f, r.getHeight()));
    }

    void drawRaised (Graphics& g, Rectangle<float> r)
    {
        g.setColour (col::raisedLo); g.fillRect (r);
        bevel (g, r, true);
        if (r.getHeight() > 60.0f)
        {
            // the engraved rule frames the plate below its title band
            g.setColour (col::text.withAlpha (0.22f));
            g.drawRect (r.reduced (4.0f).withTrimmedTop (26.0f), 1.0f);
        }
    }

    static void glassOver (Graphics& g, Rectangle<float> r, Colour tint)
    {
        g.setColour (col::well); g.fillRect (r);
        if (! tint.isTransparent()) { g.setColour (tint); g.fillRect (r); }
        bevel (g, r.expanded (1.0f), false);
        g.setColour (col::ink.withAlpha (0.12f)); g.drawRect (r.reduced (3.0f), 1.0f);
    }

    void drawWell (Graphics& g, Rectangle<float> r) { glassOver (g, r, Colours::transparentBlack); }

    // a control field set into the panel: shadow along its top edge
    static void drawInset (Graphics& g, Rectangle<float> r)
    {
        g.setColour (col::inset); g.fillRect (r);
        bevel (g, r, false);
    }

    // a brass face: what is selected, or pressed
    static void drawSelected (Graphics& g, Rectangle<float> b)
    {
        // pressed in: sunk below the panel, marked underneath in vermilion
        g.setColour (col::raisedLo); g.fillRect (b);
        bevel (g, b, true);
        g.setColour (col::mark); g.fillRect (Rectangle<float> (b.getX() + 6.0f, b.getBottom() - 3.0f, b.getWidth() - 12.0f, 2.0f));
    }

    struct Scheme { const char* name; uint32 cse, pan, gls, lin, txt, s0, s1, s2, sel; };
    static const Scheme schemes[] = {
        { "Panharmonicon brass",            0xff423937, 0xffbebeb3, 0xff433635, 0xfff0d696, 0xff252024, 0xffd09b2c, 0xffb63e36, 0xff4f638d, 0xff711518 },
        { "Engraver's plate",               0xff5b5c61, 0xffe2ddc6, 0xff252024, 0xffe6e1c9, 0xff252024, 0xff555152, 0xff8d746f, 0xff4f638d, 0xff252024 },
        { "Holywell oak",                   0xff4d3635, 0xffcbc8b7, 0xff67765b, 0xffe6e1c9, 0xff252024, 0xff979c84, 0xffa77d35, 0xff7a4848, 0xff33431e },
        { "Componium",                      0xff241f20, 0xffb7b5ac, 0xff413f44, 0xffebdd99, 0xff252024, 0xffd09b2c, 0xff8d746f, 0xff5b5c61, 0xffa36629 },
        { "Prussian and ivory",             0xff241f20, 0xffe6e1c9, 0xff1c1949, 0xffe2ddc6, 0xff252024, 0xff4f638d, 0xffab9649, 0xff7a4848, 0xff1c1949 },
        { "Ink and paper (high contrast)",  0xff121110, 0xfff6f3ea, 0xff121110, 0xffffffff, 0xff000000, 0xff8c1c13, 0xff1c3a8c, 0xff2e5e1e, 0xff000000 } };
    static int currentScheme = 0;
    int schemeCount() { return (int) (sizeof (schemes) / sizeof (schemes[0])); }
    String schemeName (int i) { return schemes[jlimit (0, schemeCount() - 1, i)].name; }
    Colour schemeSection (int c) { const auto& k = schemes[currentScheme]; return Colour (c % 3 == 0 ? k.s0 : c % 3 == 1 ? k.s1 : k.s2); }
    void applyScheme (int i)
    {
        currentScheme = jlimit (0, schemeCount() - 1, i);
        const auto& k = schemes[currentScheme];
        const Colour pan (k.pan), gls (k.gls), lin (k.lin), txt (k.txt);
        col::bg = Colour (k.cse); col::raisedHi = col::raisedLo = pan;
        col::inset = pan.interpolatedWith (txt, 0.08f); col::slot = pan.interpolatedWith (txt, 0.22f);
        col::well = gls; col::ink = col::wText = lin; col::glass = lin;
        col::wMid = gls.interpolatedWith (lin, 0.6f); col::wFaint = gls.interpolatedWith (lin, 0.25f);
        col::text = txt; col::label = txt.interpolatedWith (pan, 0.25f); col::mid = txt.interpolatedWith (pan, 0.5f); col::faint = txt.interpolatedWith (pan, 0.75f);
        col::accent = Colour (k.s0); col::mark = Colour (k.sel); col::index = txt;
        col::brassHi = col::brass = Colour (k.sel); col::brassLo = col::label;
    }

    // one line for each setting, shown at the foot of the window while the pointer is over it
    String helpFor (const String& id)
    {
        static const std::pair<const char*, const char*> t[] = {
            { "pressure", "How hard the wet finger presses the rim; more pressure, more voice and more grit." },
            { "moisture", "How wet the finger is; wetter slips more smoothly, drier catches and squeaks." },
            { "grit", "Stick-slip roughness of the finger on the glass." },
            { "bowspeed", "How fast the rim turns under the finger." },
            { "attack", "Time for a glass to speak after the key goes down." },
            { "release", "Time for a glass to fall silent after the key comes up." },
            { "lift", "The short squeal as the finger leaves the turning rim." },
            { "warmup", "Pitch sinking slightly as a played glass warms from friction." },
            { "resonance", "How long the glass rings; feedback in the body." },
            { "drift", "Slow wandering of pitch and partials, as of an uneven spindle." },
            { "driftrate", "Speed of the drift." },
            { "swell", "Which overtone the spindle's swell brings forward." },
            { "overlvl", "Level of that overtone." },
            { "third", "The Tartini (difference) tone heard between two glasses." },
            { "treadle", "Franklin's foot treadle: each stroke speeds the glasses, the flywheel carries them." },
            { "bellows", "Pipe wind sagging as more keys speak, refilled at each treadle stroke." },
            { "irreg", "Each glass its own: a fixed offset per key in pitch and touch." },
            { "morph", "The sounding body: bell, membrane, rod or tongue, and between them." },
            { "chladni", "Chladni's plate law for the bowl's modes instead of the harmonic series (Bell only)." },
            { "chexp", "Exponent of Chladni's law." },
            { "thickness", "Wall thickness: stiffer, with partials spread wider." },
            { "stiffness", "Tension of the membrane (Membrane only)." },
            { "vowel", "Vowel colour in the body: u, o, a, e, i." },
            { "shell", "The bowl's modes from Rayleigh's thin-ring law." },
            { "water", "Water in the glass: damped, with its upper modes lowered and the pitch swaying." },
            { "case", "The case's eight resonances under the glasses." },
            { "bray", "Bray pins: the buzz of Renaissance harps against the strings." },
            { "glasslvl", "Level of the glasses." },
            { "level", "Level of the whole instrument before the room." },
            { "sympathy", "Unplayed glasses ringing with the played ones." },
            { "keyspread", "Keys laid out left to right by pitch, as the player sees them." },
            { "eqloud", "Each key raised or lowered by the ISO 226 equal-loudness curves." },
            { "excite", "Outside audio from the side chain setting the glasses ringing." },
            { "jacklvl", "Level of the harpsichord jacks." },
            { "choirs", "Strings per key: 1 x 8 ft, 2 x 8 ft, 8 ft and 4 ft, or all three." },
            { "pluckpos", "Where the quill plucks the string; near the end is thinner." },
            { "quill", "Hardness of the quill: soft leather to hard crow quill." },
            { "buff", "Buff stop: felt against the strings, muted and short." },
            { "lute", "Lute stop: plucked close to the nut, thin and nasal." },
            { "comblvl", "Level of the steel comb's tines." },
            { "combstyle", "Level of the cylinder movement's bell tines." },
            { "tinehard", "Hardness of the pin striking the tine." },
            { "tinedecay", "How long the tines ring." },
            { "pipelvl", "Level of the flue pipes." },
            { "pipereg", "Register: 16 ft, 8 ft or 4 ft." },
            { "pipeflue", "Stopped pipes (odd partials) to open pipes (all partials)." },
            { "chiff", "The edge tone's spit at the pipe's onset." },
            { "pedal", "The 16 ft added under notes below C3." },
            { "pipespeech", "How slowly the pipes start and stop speaking." },
            { "trumpet", "Level of the reed rank." },
            { "reedstop", "The reed rank: trumpet, clarinet or oboe." },
            { "janissary", "Level of the Janissary stop: drum, cymbal, triangle." },
            { "janinst", "Which Janissary instrument; or split across the keys." },
            { "janmode", "Struck by the keys, or by the barrels." },
            { "acttype", "The mechanism heard: harpsichord, organ, musical box, armonica or Componium." },
            { "actlvl", "Level of the mechanism's knocks." },
            { "actvar", "How much each knock varies in pitch." },
            { "bglvl", "The mechanism's background running." },
            { "pedalnoise", "The sustain pedal's thump and the dampers lifting." },
            { "space", "The room: open air or one of five historical rooms." },
            { "revmix", "How much of the room is heard." },
            { "revdecay", "How long the room rings." },
            { "echotype", "The echo: plain, St Paul's, Simonetta or Gol Gumbaz." },
            { "echo", "Level of the echo." },
            { "echodiv", "The echo as a note value of the host's tempo." },
            { "echotime", "Time between echoes." },
            { "echowarp", "Each key bends the echoes already sounding." },
            { "mwidth", "Width of the whole stereo image." },
            { "mdepth", "Distance of the whole instrument: further back, duller and quieter." },
            { "sand", "Level of the sand: grains of the instrument's own sound." },
            { "grainms", "Length of each grain." },
            { "density", "Grains a second." },
            { "scatter", "How freely the grains are placed in time." },
            { "gpitch", "Pitch of the grains above the played note." },
            { "freeze", "Holds the present sound as grains." },
            { "grainsync", "Grain length as a note value of the host's tempo." },
            { "pendamt", "How far the double pendulum moves the sound." },
            { "pendrate", "Speed of the pendulum." },
            { "pendsync", "The pendulum's time in bars of the host's tempo." },
            { "pendlen", "Length of the lower arm; longer is wilder." },
            { "pendswing", "How far the pendulum is drawn back at the start." },
            { "orramt", "How far the planets move the sound." },
            { "orryear", "Seconds for the Earth's year; the other planets at their true ratios." },
            { "orrsync", "The Earth's year in bars of the host's tempo." },
            { "orrmoves", "What the planets move: the sound, the finger, or the body." },
            { "dronelvl", "Level of the drone." },
            { "dronenote", "The drone's note." },
            { "dronefollow", "The drone takes the lowest key held." },
            { "droneoct", "The drone's octave." },
            { "dronefifth", "A fifth above the drone." },
            { "dronewidth", "Spread of the drone and its fifth." },
            { "dronedepth", "Distance of the drone." },
            { "roomtone", "The sound of the empty room." },
            { "idle", "Drone and background at rest: sounding, or silent until a key is played." },
            { "barrels", "The Componium's barrels running." },
            { "seqmode", "Barrels (Winkel's Componium), dice, or the Simrock Walzer table." },
            { "chance", "How often the roulette shifts the idle barrel." },
            { "every", "Bars per step." },
            { "gradus", "Euler's gradus: how simple the overtones the barrels choose." },
            { "bdepth", "How far the pins lift their settings." },
            { "figures", "The barrels play figures on the keys held." },
            { "latch", "Figures keep playing after the keys come up." },
            { "dicebias", "Weight of the dice: the middle faces or the outer ones." },
            { "tpm", "Barrel speed in turns a minute, instead of by the bar." },
            { "shift", "The wooden knock as the barrels change over." },
            { "arkon", "Kircher's ark running on the text." },
            { "strict", "Scansion: strict Latin quantity, or any language." },
            { "florid", "Simple counterpoint, or florid." },
            { "syllable", "Note value of one syllable." },
            { "arkdepth", "How far the text shapes the sound." },
            { "sing", "The ark sings: one voice or four parts." },
            { "arktable", "Kircher's tables, or plain degrees." },
            { "searchdist", "How far a throw moves from the present sound." },
            { "keeproom", "The room kept, or thrown with the rest." },
            { "keepstops", "The stops kept, or thrown." },
            { "keeptuning", "The tuning kept, or thrown." },
            { "laybell", "The bell added to the chosen body." },
            { "laymemb", "The membrane added to the chosen body." },
            { "layrod", "The rod added to the chosen body." },
            { "laytongue", "The tongue added to the chosen body." } };
        for (auto& [k, v] : t) if (id == k) return v;
        return {};
    }

    float centsFor (int note, int temperament, int homeKey)
    {
        // cents from equal temperament with A fixed; tables indexed from the home key
        static const float t[7][12] = {
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
            { 10.26f, 0.49f, 3.42f, 4.40f, -3.42f, 8.31f, 0.49f, 6.84f, 2.44f, 0.0f, 6.35f, -1.47f },
            { 11.73f, 1.96f, 3.91f, 5.87f, 1.96f, 9.78f, 0.0f, 7.82f, 3.91f, 0.0f, 7.82f, 3.91f },
            { 10.26f, -13.69f, 3.42f, -20.53f, -3.42f, -27.37f, -10.26f, 6.84f, -17.11f, 0.0f, -23.95f, -6.84f },
            { 5.87f, 0.0f, 1.96f, 3.91f, -1.96f, 7.82f, -1.96f, 3.91f, 1.96f, 0.0f, 5.87f, -3.91f },
            { 5.87f, -3.91f, 1.96f, 0.0f, -1.96f, 3.91f, -5.87f, 3.91f, -1.96f, 0.0f, 1.96f, -3.91f },
            { -5.87f, 7.82f, -1.96f, -11.73f, 1.96f, -7.82f, 5.87f, -3.91f, 9.78f, 0.0f, -9.78f, 3.91f } };
        const int pc = (((note - homeKey) % 12) + 12) % 12;
        return t[jlimit (0, 6, temperament)][pc];
    }

    static void label (Graphics& g, const String& s, Rectangle<float> r, Justification j, Colour c, Font f)
    {
        g.setColour (c); g.setFont (f); g.drawText (s, r, j, false);
    }

    static Path circle (Point<float> c, float r) { Path p; p.addEllipse (c.x - r, c.y - r, 2 * r, 2 * r); return p; }

    //==========================================================================
    void RowLook::drawLinearSlider (Graphics& g, int x, int y, int w, int h, float pos, float, float,
                                    Slider::SliderStyle, Slider& s)
    {
        // a fine slot, filled in the section's pigment up to a white index, divided in tenths
        const float cy = (float) y + (float) h * 0.5f;
        juce::ignoreUnused (x, w);
        const float x0 = 3.0f, x1 = (float) s.getWidth() - 3.0f;
        juce::ignoreUnused (pos);
        const float px = x0 + (x1 - x0) * (float) jlimit (0.0, 1.0, s.valueToProportionOfLength (s.getValue()));
        const bool hot = s.isMouseOverOrDragging();
        g.setColour (Colours::white.withAlpha (0.06f)); g.fillRect (Rectangle<float> (x0, cy + 2.0f, x1 - x0, 1.0f));
        g.setColour (col::slot); g.fillRect (Rectangle<float> (x0, cy - 1.5f, x1 - x0, 3.0f));
        g.setColour (Colours::black.withAlpha (0.35f)); g.fillRect (Rectangle<float> (x0, cy - 1.5f, x1 - x0, 1.0f));
        g.setColour (Colours::white.withAlpha (0.35f)); g.fillRect (Rectangle<float> (x0, cy + 1.5f, x1 - x0, 1.0f));
        if (s.isEnabled()) { g.setColour (accent.withAlpha (hot ? 1.0f : 0.85f)); g.fillRect (Rectangle<float> (x0, cy - 1.5f, px - x0, 3.0f)); }
        g.setColour (col::faint);
        for (int i = 0; i <= 10; ++i)
        {
            const float tx = std::round (x0 + (x1 - x0) * (float) i / 10.0f);
            g.fillRect (Rectangle<float> (tx, cy + 4.0f, 1.0f, (i % 5 == 0) ? 3.0f : 1.5f));
        }
        auto idx = Rectangle<float> (std::round (px) - 1.5f, cy - 6.0f, 3.0f, 12.0f);
        g.setColour (hot ? col::mark : col::index); g.fillRect (idx);
    }

    //==========================================================================
    Row::Row (AudioProcessorValueTreeState& apvts, const String& id, const String& l)
        : label (l), paramId (id)
    {
        param = apvts.getParameter (id);
        state = &apvts;
        slider.setSliderStyle (Slider::LinearHorizontal);
        slider.setRepaintsOnMouseActivity (true);
        slider.setTextBoxStyle (Slider::NoTextBox, false, 0, 0);
        slider.setLookAndFeel (&look);
        slider.setMouseDragSensitivity (300);
        slider.setWantsKeyboardFocus (false);
        slider.setMouseClickGrabsKeyboardFocus (false);
        slider.setVelocityBasedMode (false);
        // Shift-drag: relative and fine, a tenth of the normal travel
        slider.setVelocityModeParameters (0.1, 1, 0.0, true, ModifierKeys::shiftModifier);
        slider.onType = [this] { typeValue(); };
        slider.onMenu = [this] { showMenu(); };
        slider.onValueChange = [this] { repaint(); };
        addAndMakeVisible (slider);
        attachment = std::make_unique<AudioProcessorValueTreeState::SliderAttachment> (apvts, id, slider);
        if (param != nullptr)
            slider.setDoubleClickReturnValue (true, param->convertFrom0to1 (param->getDefaultValue()));
    }

    Row::Row (const String& l, float value01, const String& valueText)
        : label (l), staticValue (valueText)
    {
        slider.setSliderStyle (Slider::LinearHorizontal);
        slider.setRepaintsOnMouseActivity (true);
        slider.setTextBoxStyle (Slider::NoTextBox, false, 0, 0);
        slider.setLookAndFeel (&look);
        slider.setRange (0.0, 1.0);
        slider.setValue (value01, dontSendNotification);
        slider.setEnabled (false);
        addAndMakeVisible (slider);
        setAlpha (0.45f);
    }

    Row::~Row() { attachment.reset(); slider.setLookAndFeel (nullptr); }

    bool Row::isChoice() const
    {
        if (param == nullptr) return false;
        const auto& rg = param->getNormalisableRange();
        return rg.interval >= 1.0f && (rg.end - rg.start) <= 16.0f && paramId != "every" && paramId != "gradus";
    }

    void Row::mouseDoubleClick (const MouseEvent&) { if (! isChoice()) typeValue(); }

    // the mechanisms' present offset, drawn as a second index on the scale of the setting they move
    void Row::paintOverChildren (Graphics& g)
    {
        if (param == nullptr || state == nullptr || isChoice()) return;
        static const char* modIds[10] = { "pressure", "moisture", "grit", "bowspeed", "morph", "chladni", "resonance", "bray", "vowel", "swell" };
        int m = -1;
        for (int k = 0; k < 10; ++k) if (paramId == modIds[k]) m = k;
        auto* proc = dynamic_cast<HyaloProcessor*> (&state->processor);
        if (m < 0 || proc == nullptr) return;
        const float off = proc->uiMod[(size_t) m].load();
        if (std::abs (off) < 1.0e-3f) return;
        const auto& rg = param->getNormalisableRange();
        const double v = jlimit ((double) rg.start, (double) rg.end, slider.getValue() + off);
        const float x = (float) slider.getX() + (float) slider.getPositionOfValue (v);
        const float cy = (float) slider.getBounds().getCentreY();
        g.setColour (col::mark.withAlpha (0.85f));
        g.fillRect (Rectangle<float> (std::round (x) - 1.0f, cy - 4.0f, 2.0f, 8.0f));
    }

    // the value as text, typed over in place; Return sets it, Escape or a click elsewhere leaves it
    void Row::typeValue()
    {
        if (param == nullptr) return;
        entry = std::make_unique<TextEditor>();
        entry->setFont (sans (11.0f));
        entry->setJustification (Justification::centredRight);
        entry->setColour (TextEditor::backgroundColourId, col::well);
        entry->setColour (TextEditor::textColourId, col::text);
        entry->setColour (TextEditor::outlineColourId, col::edge);
        entry->setColour (TextEditor::focusedOutlineColourId, col::accent);
        entry->setText (param->getCurrentValueAsText(), false);
        entry->selectAll();
        auto r = getLocalBounds();
        entry->setBounds (stacked ? r.withHeight (14).removeFromRight (70) : r.removeFromRight (valueWidth + 30));
        addAndMakeVisible (*entry);
        entry->grabKeyboardFocus();
        auto done = [this] (bool apply)
        {
            if (entry == nullptr) return;
            if (apply)
            {
                const float v = param->getValueForText (entry->getText().retainCharacters ("0123456789.-+"));
                param->beginChangeGesture(); param->setValueNotifyingHost (jlimit (0.0f, 1.0f, v)); param->endChangeGesture();
            }
            MessageManager::callAsync ([sp = SafePointer<Row> (this)] { if (sp) { sp->entry.reset(); sp->repaint(); } });
        };
        entry->onReturnKey = [done] { done (true); };
        entry->onEscapeKey = [done] { done (false); };
        entry->onFocusLost = [done] { done (false); };
    }

    // right-click: tie the control to a MIDI controller, or untie it
    void Row::showMenu()
    {
        if (param == nullptr || state == nullptr) return;
        auto* proc = dynamic_cast<HyaloProcessor*> (&state->processor);
        if (proc == nullptr) return;
        int index = -1;
        for (size_t k = 0; k < HyaloProcessor::paramDefs().size(); ++k) if (paramId == HyaloProcessor::paramDefs()[k].id) index = (int) k;
        if (index < 0) return;
        const int cc = proc->ccFor (index);
        PopupMenu m;
        m.addItem (1, "Learn MIDI controller");
        m.addItem (2, cc >= 0 ? "Forget controller " + String (cc) : String ("No controller"), cc >= 0);
        m.addItem (3, "Reset to default");
        m.addItem (4, "Fixed in throws", true, proc->isLocked (paramId));
        m.showMenuAsync (PopupMenu::Options().withTargetComponent (this), [proc, index, cc, sp = SafePointer<Row> (this)] (int r)
        {
            if (! sp) return;
            if (r == 4) { proc->toggleLock (sp->paramId); sp->repaint(); }
            if (r == 1) proc->learnParam.store (index);
            if (r == 2 && cc >= 0) proc->ccMap[(size_t) cc].store (0);
            if (r == 3) { auto* p = sp->param; p->beginChangeGesture(); p->setValueNotifyingHost (p->getDefaultValue()); p->endChangeGesture(); }
        });
    }

    void Row::mouseDown (const MouseEvent& e)
    {
        if (e.mods.isPopupMenu()) { showMenu(); return; }
        if (! isChoice()) return;
        if (e.mods.isAltDown())   // Option-click: back to the default
        {
            param->beginChangeGesture(); param->setValueNotifyingHost (param->getDefaultValue()); param->endChangeGesture();
            repaint();
            return;
        }
        const auto& rg = param->getNormalisableRange();
        const int n = (int) std::round ((rg.end - rg.start) / rg.interval) + 1;
        int i = (int) std::round ((param->convertFrom0to1 (param->getValue()) - rg.start) / rg.interval);
        const float mid = stacked ? 0.5f * (choiceInset + (float) getWidth()) : 0.5f * (float) (labelWidth + getWidth());
        i = (i + (e.position.x < mid ? n - 1 : 1)) % n;
        param->beginChangeGesture();
        param->setValueNotifyingHost (param->convertTo0to1 (rg.start + (float) i * rg.interval));
        param->endChangeGesture();
        repaint();
    }

    void Row::resized()
    {
        slider.setVisible (! isChoice());
        if (stacked) slider.setBounds (getLocalBounds().withTrimmedTop (13));
        else         slider.setBounds (getLocalBounds().withTrimmedLeft (labelWidth).withTrimmedRight (valueWidth + 4));
    }

    // What a setting needs before it can be heard. Each reason names the setting that silences it.
    static String inactiveWhy (AudioProcessorValueTreeState& s, const String& id)
    {
        auto v = [&s] (const char* p) { auto* a = s.getRawParameterValue (p); return a != nullptr ? a->load() : 1.0f; };
        auto off = [&v] (const char* p) { return v (p) < 0.001f; };
        if ((id == "chladni" || id == "chexp") && v ("morph") > 0.98f && off ("laybell")) return "Bell only";
        if (id == "chexp" && off ("chladni")) return "Chladni at 0";
        if (id == "stiffness" && (v ("morph") < 0.02f || v ("morph") > 1.98f) && off ("laymemb")) return "Membrane only";
        if (id == "driftrate" && off ("drift")) return "Drift at 0";
        if (id == "swell" && off ("overlvl")) return "Level at 0";
        if ((id == "choirs" || id == "pluckpos" || id == "quill" || id == "buff") && off ("jacklvl")) return "Level at 0";
        if ((id == "tinehard" || id == "tinedecay") && off ("comblvl") && off ("combstyle")) return "Tines and Bells at 0";
        if ((id == "pipereg" || id == "pipeflue" || id == "chiff") && off ("pipelvl") && off ("trumpet")) return "Pipes at 0";
        if ((id == "janinst" || id == "janmode") && off ("janissary")) return "Janissary at 0";
        if ((id == "acttype" || id == "actvar") && off ("actlvl")) return "Level at 0";
        if ((id == "space" || id == "revdecay") && off ("revmix")) return "Mix at 0";
        if ((id == "echotype" || id == "echodiv" || id == "echotime" || id == "echowarp") && off ("echo")) return "Echo at 0";
        if (id == "echotime" && v ("echodiv") > 0.5f) return "Set by sync";
        if ((id == "grainms" || id == "density" || id == "scatter" || id == "gpitch" || id == "freeze") && off ("sand")) return "Level at 0";
        if ((id == "pendrate" || id == "pendlen" || id == "pendswing") && off ("pendamt")) return "Depth at 0";
        if (id == "orryear" && off ("orramt")) return "Depth at 0";
        if ((id == "dronenote" || id == "droneoct" || id == "dronefifth" || id == "dronewidth" || id == "dronedepth") && off ("dronelvl")) return "Level at 0";
        if (id == "idle" && off ("dronelvl") && off ("roomtone") && off ("bglvl") && off ("pedalnoise")) return "Nothing at rest";
        if (id == "dronewidth" && v ("dronefifth") < 0.5f) return "Fifth off";
        if (id == "chance" && v ("seqmode") > 0.5f) return "Barrels mode only";
        if (id == "latch" && v ("figures") < 0.5f) return "Figures off";
        if (id == "dicebias" && v ("seqmode") < 0.5f) return "Dice and Walzer only";
        if (id == "shift" && (v ("seqmode") > 0.5f || off ("barrels"))) return "Barrels mode only";
        if (id == "tpm" && v ("seqmode") > 1.5f) return "Walzer keeps the bar";
        if ((id == "pendsync") && off ("pendamt")) return "Depth at 0";
        if (id == "pendrate" && v ("pendsync") > 0.5f) return "Set by sync";
        if ((id == "orrsync" || id == "orrmoves") && off ("orramt")) return "Depth at 0";
        if (id == "orryear" && v ("orrsync") > 0.5f) return "Set by sync";
        if (id == "grainsync" && off ("sand")) return "Level at 0";
        if (id == "grainms" && v ("grainsync") > 0.5f) return "Set by sync";
        if (id == "dronefollow" && off ("dronelvl")) return "Level at 0";
        if (id == "dronenote" && v ("dronefollow") > 0.5f) return "Set by the keys";
        if ((id == "reedstop") && off ("trumpet")) return "Reed at 0";
        if ((id == "pipespeech" || id == "bellows") && off ("pipelvl") && off ("trumpet")) return "Pipes at 0";
        if (id == "lute" && off ("jacklvl")) return "Level at 0";
        if ((id == "shell" || id == "water") && v ("morph") > 0.98f && off ("laybell")) return "Bell only";
        if ((id == "strict" || id == "florid" || id == "syllable" || id == "sing") && off ("arkdepth")) return "Depth at 0";
        if ((id == "keeproom" || id == "keepstops" || id == "keeptuning") && off ("searchdist")) return "Reach at 0";
        return {};
    }

    void Row::refreshActive()
    {
        if (state == nullptr) return;
        const auto w = inactiveWhy (*state, paramId);
        if (w == why) return;
        why = w;
        applyAlpha();
        repaint();
    }

    void Row::paint (Graphics& g)
    {
        auto r = getLocalBounds().toFloat();
        auto top = stacked ? r.withHeight (14.0f) : r;
        hy::label (g, label, stacked ? top : r.withWidth ((float) labelWidth), Justification::centredLeft, col::label, sans (11.0f));
        if (state != nullptr)
            if (auto* pr = dynamic_cast<HyaloProcessor*> (&state->processor); pr != nullptr && pr->isLocked (paramId))
            {
                const float lw = (float) GlyphArrangement::getStringWidthInt (sans (11.0f), label);
                hy::label (g, "fixed", (stacked ? top : r).withTrimmedLeft (lw + 6.0f).withWidth (40.0f), Justification::centredLeft, col::faint, sans (9.0f));
            }
        String v = staticValue;
        if (param != nullptr)
        {
            const float x = (float) slider.getValue();
            if (paramId == "temper" || paramId == "homekey") v = param->getCurrentValueAsText();
            else if (paramId == "strict") v = x > 0.5f ? "Strict" : "Loose";
            else if (paramId == "syllable") { static const char* u[3] = { "1/4", "1/8", "1/16" }; v = u[jlimit (0, 2, roundToInt (x))]; }
            else if (paramId == "every") v = String (roundToInt (x)) + (roundToInt (x) == 1 ? " bar" : " bars");
            else if (paramId == "gradus") v = String (roundToInt (x));
            else if (paramId == "swell") v = std::abs (x - (float) roundToInt (x)) < 0.05f ? "Harmonic " + String (roundToInt (x)) : String (x, 2) + " " + String (CharPointer_UTF8 ("\xc3\x97"));
            else if (paramId == "dronenote") { static const char* k[12] = { "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B" }; v = k[jlimit (0, 11, roundToInt (x))]; }
            else if (paramId == "droneoct") v = "Octave " + String (roundToInt (x));
            else if (paramId == "dronefifth") v = x > 0.5f ? "On" : "Off";
            else if (paramId == "space") { static const char* sp[6] = { "Open", "Holywell", "Ambras", "Versailles", "Thomaskirche", "St Paul's" }; v = sp[jlimit (0, 5, roundToInt (x))]; }
            else if (paramId == "janmode") v = x < 0.5f ? "Keys" : "Barrels";
            else if (paramId == "echodiv") { static const char* ed[9] = { "Free", "1/32", "1/16", "1/8", "1/8 dotted", "1/4", "1/4 dotted", "1/2", "1/1" }; v = ed[jlimit (0, 8, roundToInt (x))]; }
            else if (paramId == "janinst") { static const char* ji[5] = { "Split across keys", "Bass drum", "Cymbal", "Triangle", "Cannon" }; v = ji[jlimit (0, 4, roundToInt (x))]; }
            else if (paramId == "idle") v = x < 0.5f ? "Sounding" : "Silent";
            else if (paramId == "voices") { static const char* vn[5] = { "4", "6", "8", "12", "16" }; v = vn[jlimit (0, 4, roundToInt (x))]; }
            else if (paramId == "mpe" || paramId == "latch" || paramId == "lute") v = x > 0.5f ? "On" : "Off";
            else if (paramId == "pendsync") { static const char* o[7] = { "Free", "1/4", "1/2", "1 bar", "2 bars", "4 bars", "8 bars" }; v = o[jlimit (0, 6, roundToInt (x))]; }
            else if (paramId == "orrsync") { static const char* o[7] = { "Free", "1 bar", "2 bars", "4 bars", "8 bars", "16 bars", "32 bars" }; v = o[jlimit (0, 6, roundToInt (x))]; }
            else if (paramId == "grainsync") { static const char* o[6] = { "Free", "1/32", "1/16", "1/8", "1/4", "1/2" }; v = o[jlimit (0, 5, roundToInt (x))]; }
            else if (paramId == "orrmoves") { static const char* o[3] = { "Sound", "Touch", "Body" }; v = o[jlimit (0, 2, roundToInt (x))]; }
            else if (paramId == "dronefollow") v = x > 0.5f ? "Lowest key" : "Off";
            else if (paramId == "arktable") v = x > 0.5f ? "Kircher" : "Plain";
            else if (paramId == "sing") { static const char* o[3] = { "Off", "Cantus", "Four parts" }; v = o[jlimit (0, 2, roundToInt (x))]; }
            else if (paramId == "tpm") v = x < 0.05f ? String ("By the bar") : String (x, 1) + " turns/min";
            else if (paramId == "dicebias") v = std::abs (x) < 0.01f ? String ("Even") : (x > 0 ? "Middle " : "Outer ") + String (std::abs (x), 2);
            else if (paramId == "reedstop") { static const char* rs[3] = { "Trumpet", "Clarinet", "Oboe" }; v = rs[jlimit (0, 2, roundToInt (x))]; }
            else if (paramId == "keeproom" || paramId == "keepstops" || paramId == "keeptuning") v = x > 0.5f ? "Fixed" : "Thrown";
            else if (paramId == "florid") v = x < 0.5f ? "Simple" : "Florid";
            else if (paramId == "echotype") { static const char* et[4] = { "Plain", "St Paul's", "Simonetta", "Gol Gumbaz" }; v = et[jlimit (0, 3, roundToInt (x))]; }
            else if (paramId == "acttype") { static const char* at[5] = { "Ruckers", "Silbermann", "Swiss comb", "Franklin", "Componium" }; v = at[jlimit (0, 4, roundToInt (x))]; }
            else if (paramId == "choirs") v = x < 0.5f ? "1 " + String (CharPointer_UTF8 ("\xc3\x97")) + " 8 ft" : x < 1.5f ? "2 " + String (CharPointer_UTF8 ("\xc3\x97")) + " 8 ft"
                                                : x < 2.5f ? String ("8 ft and 4 ft") : "2 " + String (CharPointer_UTF8 ("\xc3\x97")) + " 8 ft, 4 ft";
            else if (paramId == "figures" || paramId == "freeze" ) v = x > 0.5f ? "On" : "Off";
            else if (paramId == "trim") v = String (x, 1) + " dB";
            else if (paramId == "grainms") v = String (roundToInt (x)) + " ms";
            else if (paramId == "density") v = String (x, 1) + " /s";
            else if (paramId == "gpitch") v = String (x, 1) + " st";
            else if (paramId == "orryear") v = String (roundToInt (x)) + " s";
            else if (paramId == "pipereg") { v = x < 0.5f ? "16 ft" : x < 1.5f ? "8 ft" : "4 ft"; if (std::abs (x - (float) roundToInt (x)) > 0.05f) v = String (x, 2); }
            else if (paramId == "echotime") v = String (roundToInt (x)) + " ms";
            else if (paramId == "pendlen") v = String (x, 2) + " to 1";
            else if (paramId == "tinedecay") v = String (x, 1) + " s";
            else if (paramId == "morph") v = String (x, 2);
            else if (paramId == "attack") v = String (x, x < 0.1f ? 3 : 2);
            else v = String (x, x >= 10.0f ? 1 : 2);
        }
        if (why.isNotEmpty()) v = why;
        if (isChoice())
        {
            // a selection bar: previous, the option's name, next
            // stacked rows: the bar shares the name's line, the rule beneath it where a slider's track runs
            auto bar = stacked ? top.withTrimmedLeft (choiceInset) : r.withTrimmedLeft ((float) labelWidth);
            const float cy = bar.getCentreY();
            Path lt, rt;
            lt.addTriangle (bar.getX() + 1.0f, cy, bar.getX() + 7.0f, cy - 4.5f, bar.getX() + 7.0f, cy + 4.5f);
            rt.addTriangle (bar.getRight() - 1.0f, cy, bar.getRight() - 7.0f, cy - 4.5f, bar.getRight() - 7.0f, cy + 4.5f);
            g.setColour (col::text); g.fillPath (lt); g.fillPath (rt);
            g.setColour (col::slot);
            if (stacked) g.fillRect (Rectangle<float> (bar.getX(), std::round (r.getBottom() - 8.0f), bar.getWidth(), 1.0f));
            else         g.fillRect (Rectangle<float> (bar.getX() + 12.0f, cy + 5.0f, bar.getWidth() - 24.0f, 1.0f));
            hy::label (g, v, bar.reduced (12.0f, -2.0f), Justification::centred, col::text, sans (11.0f));
        }
        else
            hy::label (g, v, stacked ? top : r.removeFromRight ((float) valueWidth), Justification::centredRight, col::text, mono (11.0f));
    }

    //==========================================================================
    ArkField::ArkField()
    {
        setWantsKeyboardFocus (false);
        setMouseClickGrabsKeyboardFocus (false);
        setReturnKeyStartsNewLine (false);
        onReturnKey = [this] { release(); };
        onEscapeKey = [this] { release(); };
    }

    void ArkField::mouseDown (const MouseEvent& e)
    {
        setWantsKeyboardFocus (true);
        grabKeyboardFocus();
        TextEditor::mouseDown (e);
    }

    void ArkField::focusLost (FocusChangeType t)
    {
        TextEditor::focusLost (t);
        setWantsKeyboardFocus (false);
        if (onCommit) onCommit();
    }

    void ArkField::release()
    {
        setWantsKeyboardFocus (false);
        giveAwayKeyboardFocus();
        if (onCommit) onCommit();
    }

    void beginP (AudioProcessorValueTreeState& s, const char* id) { if (auto* p = s.getParameter (id)) p->beginChangeGesture(); }
    void endP   (AudioProcessorValueTreeState& s, const char* id) { if (auto* p = s.getParameter (id)) p->endChangeGesture(); }
    void setP   (AudioProcessorValueTreeState& s, const char* id, float v)
    {
        if (auto* p = s.getParameter (id)) p->setValueNotifyingHost (p->convertTo0to1 (p->getNormalisableRange().snapToLegalValue (v)));
    }

    //==========================================================================
    Segmented::Segmented (StringArray i, int sel) : selected (sel), items (std::move (i)) {}

    void Segmented::paint (Graphics& g)
    {
        auto r = getLocalBounds().toFloat();
        drawInset (g, r);
        const float w = (r.getWidth() - 4.0f) / (float) items.size();
        for (int i = 0; i < items.size(); ++i)
        {
            auto b = Rectangle<float> (r.getX() + 2.0f + w * (float) i, r.getY() + 2.0f, w - 2.0f, r.getHeight() - 4.0f);
            if (i == selected)
            {
                drawSelected (g, b);
            }
            hy::label (g, items[i], b, Justification::centred, i == selected ? col::text : col::mid, sans (11.0f));
        }
    }

    void Segmented::mouseDown (const MouseEvent& e)
    {
        const int i = jlimit (0, items.size() - 1, (int) (e.position.x / ((float) getWidth() / (float) items.size())));
        selected = i; repaint();
        if (onChange) onChange (i);
    }
}

using namespace hy;

//==============================================================================
// Glass: end-on view of the nested rims, the sounding notes, their partials
static float rimRadius (int note) { return jlimit (18.0f, 132.0f, 128.0f - (float) (note - 52) * 2.9f); }

// how much of each body sounds: nearness to the Class setting or its own layer, whichever is more,
// as shares of one
static void bodyShares (const HyaloProcessor& p, float* w)
{
    static const char* lay[4] = { "laybell", "laymemb", "layrod", "laytongue" };
    const float morph = p.param ("morph");
    float sum = 0.0f;
    for (int i = 0; i < 4; ++i) { w[i] = jmax (0.0f, 1.0f - std::abs (morph - (float) i), p.param (lay[i])); sum += w[i]; }
    for (int i = 0; i < 4; ++i) w[i] /= jmax (0.001f, sum);
}

static std::vector<float> partialRatios (const HyaloProcessor& p, int count)
{
    const float thick = p.param ("thickness"), pres = p.param ("pressure");
    const float chl = p.param ("chladni"), pex = p.param ("chexp");
    static const float merc[8] = { 1.0f, 1.59f, 2.14f, 2.30f, 2.65f, 2.92f, 3.16f, 3.50f };
    float w[4];
    bodyShares (p, w);
    std::vector<float> out;
    const float B = thick * (0.15f + 0.85f * pres) * 0.0012f;
    for (int k = 0; k < count; ++k)
    {
        const float n = (float) (k + 1);
        const float glassH = n * std::sqrt (1.0f + B * (n * n - 1.0f));
        const float glass = (1.0f - chl) * glassH + chl * std::pow ((n + 1.0f) / 2.0f, pex) / std::pow (1.0f, pex);
        const float spring = n * (1.0f + 0.012f * (n - 1.0f));
        out.push_back (w[0] * glass + w[1] * merc[k] + w[2] * spring + w[3] * n);
    }
    return out;
}

void GlassView::paint (Graphics& g)
{
    auto full = getLocalBounds().toFloat();
    drawRaised (g, full);
    auto wellR = full.reduced (10.0f).withTrimmedTop (20.0f);
    drawWell (g, wellR);
    int sounding = 0;
    for (size_t i = 0; i < HyaloProcessor::numVoices; ++i) if (proc.uiNote[i].load() >= 0) ++sounding;
    label (g, "Armonica", { 12, 2, 200, 16 }, Justification::centredLeft, col::text, sans (11.0f, true));
    label (g, "Franklin, London, 1761", { 12, 17, 200, 11 }, Justification::centredLeft, col::label, ital (8.5f));
    juce::ignoreUnused (sounding);
    Graphics::ScopedSaveState save (g);
    g.reduceClipRegion (wellR.toNearestInt());
    g.setOrigin (wellR.getTopLeft().toInt());
    auto r = wellR.withPosition (0, 0);
    const Point<float> c (190.0f, r.getCentreY());
    const int temper = roundToInt (proc.param ("temper")), home = roundToInt (proc.param ("homekey"));

    g.setColour (col::wFaint);
    for (int n = 52; n <= 88; n += 2)
        g.strokePath (circle (c, rimRadius (n)), PathStrokeType (0.75f));

    // A rose-engine figure (the ornamental lathe of the period's watch dials and snuffboxes) cut from
    // the whole setting: each line is a ring pushed out by two rosettes. Lobes of the first: the
    // overtone; of the second: the glass's mode (Chladni); their depth: drift and resonance; the twist
    // from line to line: pressure against moisture; squared toward the reed, softened toward mercury.
    // The stops cut their own rosettes over it: jacks in twelve lobes, the comb in fine teeth, the
    // pipes as a slow wave. It turns with the barrels' position when they run.
    {
        const float sw = proc.param ("swell"), chl = proc.param ("chladni"), dr = proc.param ("drift"), rs = proc.param ("resonance");
        const float pr = proc.param ("pressure"), mo = proc.param ("moisture"), mp = proc.param ("morph");
        const float jl = proc.eff ("jacklvl"), cl = proc.eff ("comblvl"), pl = proc.eff ("pipelvl");
        // the spindle turns at the bow speed (Franklin's treadle drove it at about one turn a second); with the
        // barrels running the figure also follows their position. It swells a little with the sound.
        const float dt = jlimit (0.0f, 0.1f, time - lastTime);
        lastTime = time;
        this->turn = std::fmod (this->turn + dt * (0.15f + 1.2f * proc.param ("bowspeed")), MathConstants<float>::twoPi);
        const float turn = this->turn + (proc.param ("barrels") > 0.5f ? (float) std::fmod (proc.uiPpq.load() * 0.125, 1.0) * MathConstants<float>::twoPi : 0.0f);
        const float swellK = 1.0f + 2.5f * jlimit (0.0f, 0.4f, jmax (proc.uiPeakL.load(), proc.uiPeakR.load()));
        const int k1 = jmax (2, roundToInt (sw) * 2), k2 = 3 + roundToInt (4.0f * chl);
        const float a1 = (0.025f + 0.08f * dr) * swellK, a2 = (0.015f + 0.06f * rs) * swellK, twist = 0.04f + 0.25f * (pr - mo + 1.0f) * 0.5f;
        const float squ = jlimit (0.0f, 1.0f, mp - 2.0f), soft = jmax (0.0f, 1.0f - std::abs (mp - 1.0f));
        const float rIn = rimRadius (52), rOut = rimRadius (88);
        auto rosette = [&] (int lines, float r0, float r1, std::function<float (float, int)> f, Colour cl, float width)
        {
            g.setColour (cl);
            for (int L = 0; L < lines; ++L)
            {
                const float Rb = r0 + (r1 - r0) * (float) L / (float) jmax (1, lines - 1);
                Path p;
                for (int s2 = 0; s2 <= 720; ++s2)
                {
                    const float t = (float) s2 / 720.0f * MathConstants<float>::twoPi;
                    const float rr = Rb * (1.0f + f (t, L));
                    const Point<float> q (c.x + rr * std::cos (t + turn), c.y + rr * std::sin (t + turn));
                    if (s2 == 0) p.startNewSubPath (q); else p.lineTo (q);
                }
                p.closeSubPath();
                g.strokePath (p, PathStrokeType (width));
            }
        };
        rosette (18, rIn, rOut, [&] (float t, int L)
        {
            float x = a1 * std::sin ((float) k1 * t + (float) L * twist) + a2 * std::sin ((float) k2 * t - (float) L * twist * 1.5f);
            x = x * (1.0f - 0.5f * soft) + squ * 0.6f * a1 * (std::sin ((float) k1 * t + (float) L * twist) > 0.0f ? 1.0f : -1.0f);
            return x;
        }, col::ink.withAlpha (0.2f), 0.7f);
        if (jl > 0.01f) rosette (6, rIn, rOut, [&] (float t, int L) { return 0.06f * jl * std::sin (12.0f * t + (float) L * 0.5f); }, col::accent.withAlpha (0.25f), 0.7f);
        if (cl > 0.01f) rosette (4, rIn * 1.2f, rOut * 0.9f, [&] (float t, int) { return 0.02f * cl * std::sin (48.0f * t); }, col::accent.withAlpha (0.2f), 0.7f);
        if (pl > 0.01f) rosette (5, rIn, rOut, [&] (float t, int L) { return 0.05f * pl * std::sin (3.0f * t + (float) L * 1.2f); }, col::accent.withAlpha (0.3f), 0.7f);
    }

    struct V { int note; float level; int source; };
    std::vector<V> vs;
    for (size_t i = 0; i < HyaloProcessor::numVoices; ++i)
    {
        const int n = proc.uiNote[i].load();
        if (n >= 0) vs.push_back ({ n, proc.uiLevel[i].load(), proc.uiSource[i].load() });
    }
    if (vs.size() > 8) vs.resize (8);   // the table holds eight
    std::sort (vs.begin(), vs.end(), [] (const V& a, const V& b) { return a.note < b.note; });

    // Each sounding note is drawn as its body: a glass rim bending in its mode (more nodes with the
    // Chladni setting, less bending when thicker), a mercury surface rippling at its stiffness, a spring
    // coiled round, a reed tongue swinging in its slot. Blends between materials are drawn between.
    const float grit = proc.param ("grit"), thick = proc.param ("thickness");
    const float stiff = proc.param ("stiffness"), chl = proc.param ("chladni");
    float w[4];
    bodyShares (proc, w);
    for (size_t i = 0; i < vs.size(); ++i)
    {
        const auto& v = vs[i];
        const float R = rimRadius (v.note), lv = jlimit (0.0f, 1.0f, v.level * 6.0f);
        const float a = (0.012f + 0.05f * lv) * (1.35f - 0.7f * thick), ph = -1.55f + 0.08f * std::sin (time * 0.9f + (float) i * 1.7f);
        const float modeN = 2.0f + std::round (3.0f * chl);
        const auto colour = rimColour (v.note);
        auto body = [&] (float amp, float k, float phase)
        {
            Path p;
            for (int s = 0; s <= 360; ++s)
            {
                const float t = (float) s / 360.0f * MathConstants<float>::twoPi;
                // glass: rim mode
                const float rg = R * (1.0f + amp * std::cos (k * (t - phase)));
                // mercury: travelling surface ripples, finer when stiffer
                const float ripples = 8.0f + std::round (14.0f * stiff);
                const float rm = R * (1.0f + amp * 0.45f * std::sin (ripples * t - time * 4.0f) * (0.6f + 0.4f * std::cos (2.0f * (t - phase))));
                // spring: the ring wound as a coil
                const float coil = 36.0f, rs = R + 4.0f * std::cos (coil * t + time * 2.0f);
                const float ts = t + 0.035f * std::sin (coil * t + time * 2.0f);
                // free reed: squared slot with the tongue flapping on the finger side
                const float pw = 6.0f, sq = R / std::pow (std::pow (std::abs (std::cos (t)), pw) + std::pow (std::abs (std::sin (t)), pw), 1.0f / pw) * 0.92f;
                const float rr2 = sq * (1.0f + amp * 1.6f * std::exp (-6.0f * (1.0f - std::cos (t - phase))) * std::sin (time * 14.0f));
                const float tt = w[2] * ts + (1.0f - w[2]) * t;
                const float rr = w[0] * rg + w[1] * rm + w[2] * rs + w[3] * rr2;
                const Point<float> q (c.x + rr * std::cos (tt), c.y + rr * std::sin (tt));
                if (s == 0) p.startNewSubPath (q); else p.lineTo (q);
            }
            p.closeSubPath();
            return p;
        };
        g.setColour (colour.withAlpha (0.35f));
        g.strokePath (body (a * (0.4f + grit), modeN + 1.0f, ph + 0.3f), PathStrokeType (0.9f));
        g.setColour (colour.withAlpha (0.45f + 0.55f * lv));
        g.strokePath (body (a, modeN, ph), PathStrokeType (1.5f));
    }
    g.setColour (col::wMid);
    g.strokePath (circle (c, 9.0f), PathStrokeType (1.25f));
    g.fillPath (circle (c, 2.5f));

    // the wet finger resting on the rim of each glass that sounds, where the player touches it
    for (const auto& v : vs)
    {
        const float R = rimRadius (v.note), lv = jlimit (0.0f, 1.0f, v.level * 6.0f);
        g.setColour (col::wText.withAlpha (0.4f + 0.6f * lv));
        g.fillEllipse (Rectangle<float> (9.0f, 5.0f).withCentre ({ c.x, c.y - R }));
    }

    // note table
    const float tx = 380.0f;
    auto head = sans (10.0f);
    label (g, "Note", { tx, 16, 60, 14 }, Justification::centredLeft, col::wMid, head);
    label (g, "Hz", { tx + 60, 16, 60, 14 }, Justification::centredRight, col::wMid, head);
    label (g, "Cents", { tx + 130, 16, 60, 14 }, Justification::centredRight, col::wMid, head);
    label (g, "Level", { tx + 200, 16, 60, 14 }, Justification::centredRight, col::wMid, head);
    label (g, "Played by", { tx + 270, 16, 90, 14 }, Justification::centredRight, col::wMid, head);
    static const char* by[4] = { "Keys", "Barrels", "Ark", "Walzer" };
    const bool scala = proc.scalaName().isNotEmpty();
    g.setColour (col::wFaint); g.drawHorizontalLine (36, tx, tx + 360.0f);
    static const char* names[12] = { "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B" };
    if (vs.empty())
        label (g, "No glass touched", { tx, 46, 200, 14 }, Justification::centredLeft, col::wMid, sans (11.0f));
    for (size_t i = 0; i < vs.size(); ++i)
    {
        const auto& v = vs[i];
        const float y = 40.0f + 18.0f * (float) i;
        const double et = 440.0 * std::pow (2.0, (v.note - 69) / 12.0);
        const float cents = scala ? (float) (1200.0 * std::log2 (proc.keyHz (v.note) / et)) : centsFor (v.note, temper, home);
        const double hz = scala ? proc.keyHz (v.note) : et * std::pow (2.0, cents / 1200.0);
        g.setColour (rimColour (v.note)); g.fillPath (circle ({ tx + 4, y + 7 }, 4.0f));
        label (g, String (names[v.note % 12]) + String (v.note / 12 - 1), { tx + 14, y, 50, 14 }, Justification::centredLeft, col::wText, mono (11.0f));
        label (g, String (hz, 2), { tx + 60, y, 60, 14 }, Justification::centredRight, col::wText, mono (11.0f));
        label (g, (cents >= 0 ? "+" : "") + String (cents, 1), { tx + 130, y, 60, 14 }, Justification::centredRight, col::wText, mono (11.0f));
        g.setColour (col::wFaint); g.fillRect (tx + 210.0f, y + 5.5f, 50.0f, 3.0f);
        g.setColour (col::wMid);   g.fillRect (tx + 210.0f, y + 5.5f, 50.0f * jlimit (0.0f, 1.0f, v.level * 6.0f), 3.0f);
        label (g, by[jlimit (0, 3, v.source)], { tx + 270, y, 90, 14 }, Justification::centredRight, col::wText, sans (11.0f));
    }

    // partials, log frequency 100 Hz to 8 kHz
    const float lx0 = tx, lx1 = tx + 360.0f, ly0 = r.getBottom() - 34.0f;
    auto lx = [&] (double hz) { return lx0 + (lx1 - lx0) * (float) (std::log (hz / 100.0) / std::log (80.0)); };
    label (g, "Partials", { tx, ly0 - 94, 100, 14 }, Justification::centredLeft, col::wMid, head);
    g.setColour (col::wFaint); g.drawHorizontalLine ((int) ly0, lx0, lx1);
    for (int hz : { 100, 200, 500, 1000, 2000, 5000 })
    {
        g.setColour (col::wFaint); g.drawVerticalLine ((int) lx (hz), ly0, ly0 + 4);
        label (g, hz >= 1000 ? String (hz / 1000) + "k" : String (hz), { lx (hz) - 20, ly0 + 6, 40, 12 }, Justification::centred, col::wMid, mono (9.0f));
    }
    const auto ratios = partialRatios (proc, 8);
    for (size_t vi = 0; vi < vs.size(); ++vi)
    {
        const auto& v = vs[vi];
        const double f0 = 440.0 * std::pow (2.0, (v.note - 69) / 12.0 + centsFor (v.note, temper, home) / 1200.0);
        g.setColour (rimColour (v.note).withAlpha (0.85f));
        for (size_t k = 0; k < ratios.size(); ++k)
        {
            const double hz = f0 * ratios[k];
            if (hz < 100.0 || hz > 8000.0) continue;
            const float h = 70.0f / std::pow ((float) k + 1.0f, 0.55f) * (0.4f + 0.6f * jlimit (0.0f, 1.0f, v.level * 6.0f));
            g.drawLine (lx (hz) + (float) vi * 1.5f, ly0, lx (hz) + (float) vi * 1.5f, ly0 - h, 1.25f);
        }
    }
}

void GlassView::mouseDown (const MouseEvent& e)
{
    const Point<float> c (200.0f, 30.0f + ((float) getHeight() - 40.0f) * 0.5f);
    const float r = e.position.getDistanceFrom (c);
    if (r < 16.0f || r > 136.0f) return;
    heldNote = jlimit (40, 96, roundToInt (52.0f + (128.0f - r) / 2.9f));
    pressAtDown = proc.param ("pressure");
    beginP (proc.apvts, "pressure");
    proc.keyboardState.noteOn (1, heldNote, 0.8f);
}

void GlassView::mouseDrag (const MouseEvent& e)
{
    if (heldNote < 0) return;
    setP (proc.apvts, "pressure", jlimit (0.0f, 1.0f, pressAtDown + (float) e.getDistanceFromDragStartX() / 300.0f));
}

void GlassView::mouseUp (const MouseEvent&)
{
    if (heldNote < 0) return;
    proc.keyboardState.noteOff (1, heldNote, 0.0f);
    endP (proc.apvts, "pressure");
    heldNote = -1;
}

//==============================================================================
static double besselJ (int nu, double x)
{
    double fct = 1; for (int q = 1; q <= nu; ++q) fct *= q;
    double term = std::pow (x / 2, nu) / fct, s = 0;
    for (int k = 0; k < 40; ++k) { if (k > 0) term *= -(x * x / 4) / (k * (k + nu)); s += term; }
    return s;
}

BodyPanel::BodyPanel (HyaloProcessor& p)
    : proc (p), material (p.apvts, "morph", "Class")
{
    addAndMakeVisible (material);
    material.setStacked (true);
    for (auto [id, l] : { std::pair<const char*, const char*> { "chladni", "Chladni" }, { "chexp", "Exponent" },
                          { "thickness", "Thickness" }, { "stiffness", "Stiffness" }, { "vowel", "Vowel" },
                          { "shell", "Shell" }, { "water", "Water" } })
    {
        rows.push_back (std::make_unique<Row> (p.apvts, id, l));
        rows.back()->setStacked (true);
        addAndMakeVisible (*rows.back());
    }

}

// The figure of the body's current mode, drawn the way Chladni made them visible: sand gathers on the
// lines that stay still. Glass is a bell (nodal diameters and a circle), mercury a membrane (nodal circles
// at the zeros of J0), the spring a coil (nodes along it), the free reed a tongue clamped at one end.
static double besselZero (int nu, int k)
{
    int found = 0; double prev = besselJ (nu, 0.5), x = 0.5;
    for (x = 0.55; x < 60.0; x += 0.05)
    {
        const double v = besselJ (nu, x);
        if ((v < 0) != (prev < 0) && ++found == k)
        {
            double lo = x - 0.05, hi = x;
            for (int it = 0; it < 40; ++it) { const double mid = 0.5 * (lo + hi); if ((besselJ (nu, mid) < 0) == (besselJ (nu, lo) < 0)) lo = mid; else hi = mid; }
            return 0.5 * (lo + hi);
        }
        prev = v;
    }
    return x;
}

void BodyPanel::updateFigure()
{
    const float morph = proc.param ("morph"), chl = proc.param ("chladni"), stiff = proc.param ("stiffness");
    const int mat = jlimit (0, 3, roundToInt (morph));
    const int n = 2 + roundToInt (3.0f * chl), rings = 1 + roundToInt (2.0f * stiff), coilNodes = 2 * (2 + roundToInt (3.0f * chl)), reedMode = 2 + roundToInt (chl);
    const String key = String (mat) + ":" + String (n) + ":" + String (rings) + ":" + String (reedMode);
    if (key == figureKey) return;
    figureKey = key;
    sand.clear(); sandSize.clear();
    std::function<double (double, double)> U;
    std::function<bool (double, double)> inside = [] (double x, double y) { return x * x + y * y < 0.985; };
    if (mat == 0)
    {
        const double k = besselZero (n, 2);
        U = [n, k] (double x, double y) { return besselJ (n, k * std::sqrt (x * x + y * y)) * std::cos (n * std::atan2 (y, x)); };
        figureText = "Chladni figure, " + String (n) + " nodal diameters";
    }
    else if (mat == 1)
    {
        const double k = besselZero (0, rings + 1);
        U = [k] (double x, double y) { return besselJ (0, k * std::sqrt (x * x + y * y)); };
        figureText = "Chladni figure, " + String (rings) + (rings == 1 ? " nodal circle" : " nodal circles");
    }
    else if (mat == 2)
    {
        U = [coilNodes] (double x, double y) { return std::cos (coilNodes * 0.5 * std::atan2 (y, x)); };
        inside = [] (double x, double y) { const double r = std::sqrt (x * x + y * y); return std::abs (r - 0.68) < 0.12; };
        figureText = "Rod, " + String (coilNodes) + " nodes";
    }
    else
    {
        static const double bl[3] = { 1.875, 4.694, 7.855 }, sg[3] = { 0.734, 1.0185, 0.9992 };
        const int m = jlimit (1, 3, reedMode) - 1;
        U = [m] (double x, double) { const double u = (x + 0.9) / 1.8 * bl[m]; return std::cosh (u) - std::cos (u) - sg[m] * (std::sinh (u) - std::sin (u)); };
        inside = [] (double x, double y) { return std::abs (x) < 0.9 && std::abs (y) < 0.32; };
        figureText = "Reed tongue, mode " + String (m + 1);
    }
    Random rnd (11);
    for (int i = 0; i < 60000 && sand.size() < 900; ++i)
    {
        const double x = 2 * rnd.nextDouble() - 1, y = 2 * rnd.nextDouble() - 1;
        if (! inside (x, y)) continue;
        const double e = 1e-3, u = U (x, y);
        const double gx = (U (x + e, y) - U (x - e, y)) / (2 * e), gy = (U (x, y + e) - U (x, y - e)) / (2 * e);
        if (std::abs (u) / (std::hypot (gx, gy) + 1e-9) < 0.016 * (0.4 + 0.6 * rnd.nextDouble()))
        {
            sand.push_back ({ (float) x, (float) y });
            sandSize.push_back (0.45f + 0.4f * rnd.nextFloat());
        }
    }
    figureMat = mat;
}

void BodyPanel::resized()
{
    auto r = getLocalBounds().reduced (10, 0);
    r.removeFromTop (30);
    tileArea = r.removeFromTop (102).toFloat();
    material.setBounds (r.removeFromTop (32));
    r.removeFromTop (6);
    const int rowPitch = jmin (32, (r.getHeight() - 8) / jmax (1, (int) rows.size()));
    auto lower = r.removeFromTop ((int) rows.size() * rowPitch);
    chladniArea = lower.removeFromLeft (140).withHeight (132).toFloat();
    lower.removeFromLeft (14);
    for (auto& row : rows) row->setBounds (lower.removeFromTop (rowPitch));
}

// the layer bar of body k: the level at which that body sounds whatever the Class setting
Rectangle<float> BodyPanel::layerBar (int k) const
{
    const float w = (tileArea.getWidth() - 24.0f) / 4.0f;
    return { tileArea.getX() + (w + 8.0f) * (float) k, tileArea.getY() + 88.0f, w, 12.0f };
}

static const char* layerIds[4] = { "laybell", "laymemb", "layrod", "laytongue" };

void BodyPanel::mouseDown (const MouseEvent& e)
{
    for (int k = 0; k < 4; ++k)
        if (layerBar (k).contains (e.position)) { dragging = 10 + k; beginP (proc.apvts, layerIds[k]); mouseDrag (e); return; }
    dragging = tileArea.withHeight (70.0f).contains (e.position) ? 1 : chladniArea.contains (e.position) ? 2 : 0;
    if (dragging == 1) { beginP (proc.apvts, "morph"); }
    if (dragging == 2) { beginP (proc.apvts, "chladni"); beginP (proc.apvts, "chexp"); }
    mouseDrag (e);
}

void BodyPanel::mouseDrag (const MouseEvent& e)
{
    if (dragging == 1)
    {
        // tile centres are the pure materials, between them the blends
        const float w = (tileArea.getWidth() - 24.0f) / 4.0f;
        const float u = (e.position.x - tileArea.getX() - w * 0.5f) / (w + 8.0f);
        setP (proc.apvts, "morph", jlimit (0.0f, 3.0f, u));
    }
    else if (dragging >= 10)
    {
        const auto b = layerBar (dragging - 10);
        setP (proc.apvts, layerIds[dragging - 10], jlimit (0.0f, 1.0f, (e.position.x - b.getX()) / b.getWidth()));
    }
    else if (dragging == 2)
    {
        setP (proc.apvts, "chexp", jmap (jlimit (0.0f, 1.0f, (e.position.x - chladniArea.getX()) / chladniArea.getWidth()), 1.4f, 2.4f));
        setP (proc.apvts, "chladni", jlimit (0.0f, 1.0f, 1.0f - (e.position.y - chladniArea.getY()) / chladniArea.getHeight()));
    }
    repaint();
}

void BodyPanel::mouseUp (const MouseEvent&)
{
    if (dragging == 1) endP (proc.apvts, "morph");
    if (dragging == 2) { endP (proc.apvts, "chladni"); endP (proc.apvts, "chexp"); }
    if (dragging >= 10) endP (proc.apvts, layerIds[dragging - 10]);
    dragging = 0;
}

void BodyPanel::paint (Graphics& g)
{
    drawRaised (g, getLocalBounds().toFloat());
    label (g, "Sounding body", { 12, 2, 200, 16 }, Justification::centredLeft, col::text, sans (11.0f, true));
    label (g, "Chladni, Entdeckungen, 1787", { 12, 17, 200, 11 }, Justification::centredLeft, col::label, ital (8.5f));

    const float morph = proc.param ("morph");
    const float w = (tileArea.getWidth() - 24.0f) / 4.0f;
    // Chladni's classes of sounding body (Die Akustik, Leipzig, 1802), each with the instrument it is taken from
    static const char* names[4] = { "Bell", "Membrane", "Rod", "Tongue" };
    static const char* kinds[4] = { "Armonica glass", "Water surface", "Coiled steel", "Free reed" };
    for (int i = 0; i < 4; ++i)
    {
        auto t = Rectangle<float> (tileArea.getX() + (w + 8.0f) * (float) i, tileArea.getY(), w, 58.0f);
        drawWell (g, t);
        const float lay = proc.param (layerIds[i]);
        const float wt = jmax (0.0f, 1.0f - std::abs (morph - (float) i), lay), op = jmax (0.22f, wt);
        const auto c = t.getCentre();
        // each body drawn in section, as in the period's treatises: one weight of line, one scale
        g.setColour (col::ink.withAlpha (op));
        const PathStrokeType line (1.2f);
        if (i == 0)
        {
            // Franklin's glass: "as near as possible in the form of hemispheres, having each an open neck
            // or socket in the middle" (1762), cut through its axis, threaded on the spindle
            Path bowl;
            bowl.startNewSubPath (c.x + 14.0f, c.y - 24.0f);
            bowl.cubicTo (c.x - 22.0f, c.y - 24.0f, c.x - 22.0f, c.y + 24.0f, c.x + 14.0f, c.y + 24.0f);
            g.strokePath (bowl, line);
            g.fillRect (Rectangle<float> (c.x - 26.0f, c.y - 4.0f, 6.0f, 8.0f));              // the neck
            g.setColour (col::ink.withAlpha (op * 0.55f));
            g.fillRect (Rectangle<float> (c.x - 40.0f, c.y - 0.5f, 80.0f, 1.0f));            // the spindle
        }
        else if (i == 1)
        {
            // a stemmed water glass, tuned by its water: the bowl, the water line, the stem and foot
            Path gl;
            gl.startNewSubPath (c.x - 16.0f, c.y - 24.0f);
            gl.quadraticTo (c.x - 16.0f, c.y + 6.0f, c.x, c.y + 8.0f);
            gl.quadraticTo (c.x + 16.0f, c.y + 6.0f, c.x + 16.0f, c.y - 24.0f);
            gl.startNewSubPath (c.x, c.y + 8.0f); gl.lineTo (c.x, c.y + 22.0f);
            gl.startNewSubPath (c.x - 12.0f, c.y + 24.0f); gl.lineTo (c.x + 12.0f, c.y + 24.0f);
            g.strokePath (gl, line);
            g.setColour (col::ink.withAlpha (op * 0.55f));
            g.fillRect (Rectangle<float> (c.x - 14.5f, c.y - 8.0f, 29.0f, 1.0f));            // the water line
        }
        else if (i == 2)
        {
            // a clock gong in plan: a steel wire wound flat, fixed at the centre, an Archimedean spiral
            Path sp;
            for (int k = 0; k <= 240; ++k)
            {
                const float th = (float) k / 240.0f * 4.0f * MathConstants<float>::twoPi, rr = 3.0f + 2.9f * th / MathConstants<float>::pi;
                const Point<float> q (c.x + rr * std::cos (th), c.y + rr * std::sin (th));
                if (k == 0) sp.startNewSubPath (q); else sp.lineTo (q);
            }
            g.strokePath (sp, line);
            g.fillRect (Rectangle<float> (c.x - 2.0f, c.y - 2.0f, 4.0f, 4.0f));              // the block
        }
        else
        {
            // a free reed in plan: the brass plate, its slot, and the tongue riveted at one end
            g.drawRect (Rectangle<float> (c.x - 36.0f, c.y - 12.0f, 72.0f, 24.0f), 1.2f);
            g.drawRect (Rectangle<float> (c.x - 26.0f, c.y - 4.0f, 52.0f, 8.0f), 1.0f);
            g.fillRect (Rectangle<float> (c.x - 25.0f, c.y - 2.5f, 49.0f, 5.0f));
            g.fillEllipse (Rectangle<float> (3.0f, 3.0f).withCentre ({ c.x - 31.0f, c.y }));
        }
        label (g, names[i], { t.getX(), t.getBottom() + 4.0f, t.getWidth(), 14.0f }, Justification::centred,
               wt > 0.3f ? col::text : col::mid, sans (11.0f));
        // the layer bar: hovered or held it names its level in place of the caption
        const auto lb = layerBar (i);
        const bool hot = lb.expanded (0.0f, 2.0f).contains (getMouseXYRelative().toFloat()) || dragging == 10 + i;
        label (g, hot ? "Layer " + String (lay, 2) : String (kinds[i]), { t.getX(), t.getBottom() + 17.0f, t.getWidth(), 11.0f },
               Justification::centred, hot ? col::text : col::label, sans (8.5f));
        const float sy = lb.getCentreY();
        g.setColour (col::slot);   g.fillRect (Rectangle<float> (lb.getX(), sy - 1.0f, lb.getWidth(), 2.0f));
        g.setColour (col::accent); g.fillRect (Rectangle<float> (lb.getX(), sy - 1.0f, lb.getWidth() * lay, 2.0f));
        g.setColour (col::index);  g.fillRect (Rectangle<float> (lb.getX() + lb.getWidth() * lay - 1.0f, sy - 4.0f, 2.0f, 8.0f));
    }

    drawWell (g, chladniArea);
    updateFigure();
    // Chladni's square plate (Entdeckungen, 1787): the nodal lines where the sand collects, the zeros of
    // cos(n pi x) cos(m pi y) - cos(m pi x) cos(n pi y), traced exactly by marching squares. The mode
    // numbers follow the Chladni and exponent settings; a thicker plate stiffens toward fewer lines.
    {
        const int n = 1 + roundToInt (proc.param ("chladni") * 5.0f);
        const int m = n + 1 + roundToInt (jlimit (0.0f, 3.0f, proc.param ("chexp") - 1.0f) * (1.0f - 0.5f * proc.param ("thickness")));
        const auto plate = chladniArea.reduced (10.0f);
        const int N = 72;
        std::vector<float> z ((size_t) (N + 1) * (N + 1));
        auto at = [&] (int i, int j) -> float& { return z[(size_t) j * (N + 1) + (size_t) i]; };
        for (int j = 0; j <= N; ++j)
            for (int i = 0; i <= N; ++i)
            {
                const float x = (float) i / (float) N, y = (float) j / (float) N, pi = MathConstants<float>::pi;
                at (i, j) = std::cos ((float) n * pi * x) * std::cos ((float) m * pi * y) - std::cos ((float) m * pi * x) * std::cos ((float) n * pi * y);
            }
        Path nodal;
        const float cw = plate.getWidth() / (float) N, ch = plate.getHeight() / (float) N;
        auto P = [&] (int i, int j, int i2, int j2) {
            const float a0 = at (i, j), a1 = at (i2, j2), t = a0 / (a0 - a1);
            return Point<float> (plate.getX() + cw * ((float) i + t * (float) (i2 - i)), plate.getY() + ch * ((float) j + t * (float) (j2 - j)));
        };
        for (int j = 0; j < N; ++j)
            for (int i = 0; i < N; ++i)
            {
                std::vector<Point<float>> pts;
                if ((at (i, j) > 0) != (at (i + 1, j) > 0))         pts.push_back (P (i, j, i + 1, j));
                if ((at (i + 1, j) > 0) != (at (i + 1, j + 1) > 0)) pts.push_back (P (i + 1, j, i + 1, j + 1));
                if ((at (i, j + 1) > 0) != (at (i + 1, j + 1) > 0)) pts.push_back (P (i, j + 1, i + 1, j + 1));
                if ((at (i, j) > 0) != (at (i, j + 1) > 0))         pts.push_back (P (i, j, i, j + 1));
                for (size_t k = 0; k + 1 < pts.size(); k += 2) { nodal.startNewSubPath (pts[k]); nodal.lineTo (pts[k + 1]); }
            }
        g.setColour (col::wFaint); g.drawRect (plate, 1.0f);
        g.setColour (col::ink); g.strokePath (nodal, PathStrokeType (1.2f, PathStrokeType::curved, PathStrokeType::rounded));
        // Sand: Chladni's grains, thrown off where the plate moves and gathered where it rests. The louder
        // the glasses sound, the closer the grains lie to the nodal lines.
        {
            float act = 0.0f;
            for (size_t i = 0; i < HyaloProcessor::numVoices; ++i) if (proc.uiNote[i].load() >= 0) act = jmax (act, proc.uiLevel[i].load());
            sandLevel += (jlimit (0.0f, 1.0f, act * 6.0f) - sandLevel) * 0.08f;
            const float keep = 1.0f - 0.92f * sandLevel;   // fraction of the plate's amplitude a grain may still sit on
            Random grains (1787);
            g.setColour (col::wText.withAlpha (0.75f));
            for (int k = 0; k < 900; ++k)
            {
                const float x = grains.nextFloat(), y = grains.nextFloat(), pi = MathConstants<float>::pi;
                const float amp = std::abs (std::cos ((float) n * pi * x) * std::cos ((float) m * pi * y) - std::cos ((float) m * pi * x) * std::cos ((float) n * pi * y)) / 2.0f;
                if (amp <= keep * 0.5f) g.fillRect (Rectangle<float> (plate.getX() + x * plate.getWidth(), plate.getY() + y * plate.getHeight(), 1.2f, 1.2f));
            }
        }
        figureText = "Chladni plate, mode " + String (n) + ", " + String (m);
    }
    label (g, figureText, { chladniArea.getX(), chladniArea.getBottom() + 4.0f, 160.0f, 14.0f }, Justification::centredLeft, col::mid, sans (9.0f));
}

//==============================================================================
Module::Module (AudioProcessorValueTreeState& s, const String& t, const char* power)
    : apvts (s), title (t), powerParam (power) { setRepaintsOnMouseActivity (true); }

StringArray Module::paramIds() const
{
    StringArray ids;
    for (auto& r : rows) if (r->getParamId().isNotEmpty()) ids.add (r->getParamId());
    return ids;
}

bool Module::isOn() const { return powerParam == nullptr || apvts.getRawParameterValue (powerParam)->load() > 0.5f; }

void Module::mouseDown (const MouseEvent& e)
{
    if (onMenu && menuArea.contains (e.position)) { onMenu(); return; }
    if (onRandom && diceArea.contains (e.position)) { onRandom(); repaint(); return; }
    if (onUndo && undoArea.contains (e.position)) { onUndo(); repaint(); return; }
    if (powerParam != nullptr && powerArea.contains (e.position))
    {
        beginP (apvts, powerParam); setP (apvts, powerParam, isOn() ? 0.0f : 1.0f); endP (apvts, powerParam);
        repaint();
        return;
    }
    if (onDragFile && actionArea.contains (e.position)) { dragArmed = true; return; }
    if (onAction && actionArea.contains (e.position)) { onAction(); repaint(); return; }
    if (onGlyph && glyphArea.contains (e.position)) { glyphDrag = true; onGlyph ((e.position - glyphArea.getTopLeft()) / glyphK(), 0); repaint(); }
}

void Module::mouseDrag (const MouseEvent& e)
{
    // the last sixteen bars the mechanisms played, dragged out as a MIDI file into the host's tracks
    if (dragArmed && e.getDistanceFromDragStart() > 4)
    {
        dragArmed = false;
        const auto f = onDragFile();
        if (f.existsAsFile()) DragAndDropContainer::performExternalDragDropOfFiles ({ f.getFullPathName() }, false, this);
        return;
    }
    if (glyphDrag && onGlyph) { onGlyph ((e.position - glyphArea.getTopLeft()) / glyphK(), 1); repaint(); }
}

void Module::mouseUp (const MouseEvent& e)
{
    dragArmed = false;
    if (glyphDrag && onGlyph) onGlyph ((e.position - glyphArea.getTopLeft()) / glyphK(), 2);
    glyphDrag = false;
}

Row& Module::addRow (std::unique_ptr<Row> row)
{
    row->setStacked (true);
    row->setAccent (accent);
    addAndMakeVisible (*row);
    rows.push_back (std::move (row));
    return *rows.back();
}

void Module::resized()
{
    // every section the same: title band, a figure of one height, then rows of one height from the top
    auto r = getLocalBounds().reduced (12, 0);
    r.removeFromTop (30);
    const int extras = (segmented ? 34 : 0) + (field ? 36 : 0) + 8 + 6;
    const int fit = r.getHeight() - extras - (int) rows.size() * 23;
    glyphArea = r.removeFromTop (jmax (60, jmin (jmin (133, roundToInt ((float) r.getWidth() / 1.618f)), fit))).toFloat();
    r.removeFromTop (8);
    if (segmented) { segmented->setBounds (r.removeFromTop (26)); r.removeFromTop (8); }
    if (field)     { field->setBounds (r.removeFromTop (28)); r.removeFromTop (8); }
    const int rh = rows.empty() ? 26 : jmin (26, (r.getHeight() - 4) / (int) rows.size());
    for (auto& row : rows) row->setBounds (r.removeFromTop (rh));
}

void Module::paint (Graphics& g)
{
    drawRaised (g, getLocalBounds().toFloat());
    const bool on = isOn();
    {
        // the section's switch: an enamel stud, lit when on, sunk when off
        auto stud = Rectangle<float> (12.0f, 5.0f, 10.0f, 10.0f);
        const bool hot = powerParam != nullptr && isMouseOver() && powerArea.contains (getMouseXYRelative().toFloat());
        if (on)
        {
            g.setColour (accent); g.fillRect (stud);
        }
        else
        {
            g.setColour (Colour (0xff050506)); g.fillRect (stud);
            g.setColour (accent.withAlpha (hot ? 0.9f : 0.5f)); g.drawRect (stud, 1.0f);
        }
    }
    {
        // every title on the same line, the maker and date (if any) beneath it
        // the maker and the date, under the name, as on an instrument's plate
        label (g, title, { 28, 2, 200, 16 }, Justification::centredLeft, on ? col::text : col::mid, sans (11.0f, true));
        label (g, caption, { 28, 17, 200, 11 }, Justification::centredLeft, col::label, ital (8.5f));
    }
    for (auto& r : rows) r->setSectionOn (on);
    powerArea = Rectangle<float> (6.0f, 2.0f, 30.0f + sans (11.0f, true).getStringWidthFloat (title), 26.0f);
    // the dice (randomise this section) and the undo arrow
    float right = (float) getWidth() - 12.0f;
    if (onRandom)
    {
        undoArea = Rectangle<float> (right - 18.0f, 6.0f, 18.0f, 18.0f); right -= 24.0f;
        diceArea = Rectangle<float> (right - 18.0f, 6.0f, 18.0f, 18.0f); right -= 26.0f;
        if (onMenu)
        {
            menuArea = Rectangle<float> (right - 18.0f, 6.0f, 18.0f, 18.0f); right -= 24.0f;
            const auto mpm = isMouseOver() ? getMouseXYRelative().toFloat() : Point<float> (-1.0f, -1.0f);
            const auto c = menuArea.getCentre();
            Path chev; chev.startNewSubPath (c.x - 4.5f, c.y - 2.0f); chev.lineTo (c.x, c.y + 2.5f); chev.lineTo (c.x + 4.5f, c.y - 2.0f);
            g.setColour (menuArea.contains (mpm) ? col::index : col::label); g.strokePath (chev, PathStrokeType (1.4f));
        }
        const auto mp = isMouseOver() ? getMouseXYRelative().toFloat() : Point<float> (-1.0f, -1.0f);
        const auto d = diceArea.reduced (2.0f);
        g.setColour (col::raisedHi.brighter (0.2f)); g.fillRoundedRectangle (d, 2.0f);
        g.setColour (diceArea.contains (mp) ? col::mark : col::label); g.drawRoundedRectangle (d, 2.0f, 1.0f);
        for (auto pt : { Point<float> (0.28f, 0.28f), Point<float> (0.5f, 0.5f), Point<float> (0.72f, 0.72f) })
            g.fillEllipse (d.getX() + d.getWidth() * pt.x - 1.3f, d.getY() + d.getHeight() * pt.y - 1.3f, 2.6f, 2.6f);
        const auto u = undoArea.reduced (3.0f);
        Path arrow; arrow.addCentredArc (u.getCentreX(), u.getCentreY() + 1.0f, 5.0f, 5.0f, 0.0f, -2.4f, 1.6f, true);
        g.setColour (! canUndo ? col::faint : undoArea.contains (mp) ? col::brassHi : col::label); g.strokePath (arrow, PathStrokeType (1.3f));
        const Point<float> tip (u.getCentreX() + 5.0f * std::sin (-2.4f), u.getCentreY() + 1.0f - 5.0f * std::cos (-2.4f));
        Path head; head.addTriangle (tip.x - 3.0f, tip.y - 2.0f, tip.x + 2.0f, tip.y - 3.0f, tip.x, tip.y + 2.5f);
        g.fillPath (head);
    }
    if (actionText.isNotEmpty())
    {
        actionArea = Rectangle<float> (right - 60.0f, 7.0f, 56.0f, 16.0f);
        label (g, actionText, actionArea, Justification::centredRight, col::label, sans (10.0f));
    }

    {
        // the figure lies under stained glass in the section's pigment
        glassOver (g, glyphArea, on ? accent.withAlpha (0.2f) : Colours::transparentBlack);
    }
    if (drawGlyph)
    {
        accentNow = accent.interpolatedWith (Colours::white, 0.35f);
        onColour = true;
        if (! on) g.setOpacity (0.5f);
        Graphics::ScopedSaveState s (g);
        g.reduceClipRegion (glyphArea.toNearestInt());
        g.setOrigin (glyphArea.getTopLeft().toInt());
        // figures are drawn on a 136-unit-high plate and scaled evenly to the figure's height
        const float k = glyphK();
        g.addTransform (AffineTransform::scale (k));
        drawGlyph (g, Rectangle<float> (0.0f, 0.0f, glyphArea.getWidth() / k, glyphArea.getHeight() / k));
        accentNow = col::ink;
        onColour = false;
    }
}

//==============================================================================
HeaderBar::HeaderBar (HyaloProcessor& p) : proc (p)
{
    setRepaintsOnMouseActivity (true);
    proc.apvts.addParameterListener ("temper", this);
    proc.apvts.addParameterListener ("homekey", this);
    proc.apvts.addParameterListener ("droneon", this);
}

HeaderBar::~HeaderBar()
{
    proc.apvts.removeParameterListener ("temper", this);
    proc.apvts.removeParameterListener ("homekey", this);
    proc.apvts.removeParameterListener ("droneon", this);
}

void HeaderBar::startNaming (bool search)
{
    searching = search;
    nameField = std::make_unique<TextEditor>();
    nameField->setFont (sans (12.0f));
    nameField->setColour (TextEditor::backgroundColourId, col::inset);
    nameField->setColour (TextEditor::textColourId, col::text);
    nameField->setColour (TextEditor::outlineColourId, col::label);
    nameField->setColour (TextEditor::focusedOutlineColourId, col::text);
    nameField->setColour (CaretComponent::caretColourId, col::text);
    nameField->setTextToShowWhenEmpty (search ? "Find, then Return" : "Name, then Return", col::mid);
    nameField->setText (search ? String() : proc.thrown > 0 ? proc.latinName() : proc.currentDisplayName(), false);
    nameField->setReturnKeyStartsNewLine (false);
    nameField->onReturnKey = [this] { endNaming (true); };
    nameField->onEscapeKey = [this] { endNaming (false); };
    nameField->onFocusLost = [this] { endNaming (false); };
    addAndMakeVisible (*nameField);
    nameField->setBounds (presetBox.reduced (2));
    nameField->setWantsKeyboardFocus (true);
    nameField->grabKeyboardFocus();
    nameField->selectAll();
}

void HeaderBar::endNaming (bool save)
{
    if (nameField == nullptr) return;
    const auto text = nameField->getText();
    // remove the field after this callback returns; the keyboard goes back to the host (musical typing)
    MessageManager::callAsync ([sp = SafePointer<HeaderBar> (this), save, text]
    {
        if (! sp || sp->nameField == nullptr) return;
        sp->nameField->setWantsKeyboardFocus (false);
        sp->nameField.reset();
        if (save && sp->searching) sp->showFound (text);
        else if (save) sp->proc.saveUserPreset (text);
        sp->repaint();
    });
}

// Scala files: the scale, then (if asked) its keyboard map
void HeaderBar::chooseScala (bool withMap)
{
    chooser = std::make_unique<FileChooser> ("Scala scale", File(), "*.scl");
    chooser->launchAsync (FileBrowserComponent::openMode | FileBrowserComponent::canSelectFiles,
        [sp = SafePointer<HeaderBar> (this), withMap] (const FileChooser& fc)
        {
            if (! sp || fc.getResult() == File()) return;
            const auto scl = fc.getResult().loadFileAsString();
            auto finish = [sp, scl] (const String& kbm)
            {
                if (! sp) return;
                String err;
                if (! sp->proc.loadScala (scl, kbm, err))
                    AlertWindow::showMessageBoxAsync (MessageBoxIconType::WarningIcon, "Scala", err);
                sp->repaint();
            };
            if (! withMap) { finish ({}); return; }
            sp->chooser = std::make_unique<FileChooser> ("Keyboard map", fc.getResult().getParentDirectory(), "*.kbm");
            sp->chooser->launchAsync (FileBrowserComponent::openMode | FileBrowserComponent::canSelectFiles,
                [finish] (const FileChooser& f2) { if (f2.getResult() != File()) finish (f2.getResult().loadFileAsString()); });
        });
}

// the presets whose name or folder holds every word of the query
void HeaderBar::showFound (const String& query)
{
    const auto words = StringArray::fromTokens (query.trim(), " ", "");
    PopupMenu m;
    for (int i = 0; i < proc.getNumPrograms(); ++i)
    {
        const auto text = HyaloProcessor::getProgramFolder (i) + " " + proc.getProgramName (i);
        bool all = true;
        for (auto& w : words) if (! text.containsIgnoreCase (w)) all = false;
        if (all) m.addItem (i + 1, HyaloProcessor::getProgramFolder (i) + " / " + proc.getProgramName (i), true, i == proc.getCurrentProgram());
    }
    if (m.getNumItems() == 0) m.addItem (-1, "None found", false);
    m.showMenuAsync (PopupMenu::Options().withTargetScreenArea (localAreaToGlobal (presetBox)),
                     [sp = SafePointer<HeaderBar> (this)] (int r) { if (sp && r > 0) { sp->proc.setCurrentProgram (r - 1); sp->repaint(); } });
}

void HeaderBar::parameterChanged (const String&, float)
{
    MessageManager::callAsync ([sp = SafePointer<HeaderBar> (this)] { if (sp) sp->repaint(); });
}

void HeaderBar::resized()
{
    // one row of keys, all 28 high, set 8 apart, the meter and A B Copy closing the row at the right
    const int cy = 10, h = 28, gap = 8;
    int x = 150;
    auto place = [&] (int w) { Rectangle<int> b (x, cy, w, h); x += w + gap; return b; };
    pageBox   = place (204);
    presetBox = place (252);
    prevArrow = presetBox.withWidth (24);
    nextArrow = presetBox.withLeft (presetBox.getRight() - 24);
    starBox   = nextArrow.translated (-24, 0);
    saveBox   = place (56);
    throwBox  = place (40);
    droneBox  = place (80);
    meterBox  = { getWidth() - 16 - 88, cy, 88, h };
    abBox     = { meterBox.getX() - 96 - 104, cy, 104, h };
    tuningBox = { x, cy, abBox.getX() - gap - x, h };
    if (nameField != nullptr) nameField->setBounds (presetBox.reduced (2));
}

void HeaderBar::setMaster (int x)
{
    const float u = jlimit (0.0f, 1.0f, (float) (x - meterBox.getX()) / (float) meterBox.getWidth());
    if (auto* p = proc.apvts.getParameter ("master")) p->setValueNotifyingHost (p->convertTo0to1 (-48.0f + 54.0f * u));
    repaint();
}

void HeaderBar::mouseDrag (const MouseEvent& e)
{
    if (meterBox.contains (e.getMouseDownPosition())) setMaster (e.getPosition().x);
    // drag across A and B: every setting between the two slots
    const float w = (float) (abBox.getWidth() - 4) / 3.0f;
    if (abBox.contains (e.getMouseDownPosition()) && e.getMouseDownX() < abBox.getX() + (int) (2.0f * w) && e.getDistanceFromDragStartX() != 0)
    {
        const float xa = (float) abBox.getX() + 2.0f + 0.5f * w, xb = xa + w;
        proc.morphAB (jlimit (0.0f, 1.0f, ((float) e.x - xa) / (xb - xa)));
        repaint();
    }
}

void HeaderBar::mouseDoubleClick (const MouseEvent&) {}

void HeaderBar::paint (Graphics& g)
{
    g.setColour (col::edge); g.drawHorizontalLine (getHeight() - 1, 0, (float) getWidth());
    label (g, "Hyalophone", { 16, 0, 180, (float) getHeight() }, Justification::centredLeft, col::raisedLo, sans (15.0f, true));

    {
        drawInset (g, pageBox.toFloat());
        static const char* pages[3] = { "Glasses", "Stops", "Works" };   // an instrument by its parts: what sounds, its registers, its clockwork
        const float pw = (float) (pageBox.getWidth() - 4) / 3.0f;
        for (int i = 0; i < 3; ++i)
        {
            auto b = Rectangle<float> ((float) pageBox.getX() + 2.0f + pw * (float) i, (float) pageBox.getY() + 2.0f, pw - 2.0f, (float) pageBox.getHeight() - 4.0f);
            if (i == page)
            {
                drawSelected (g, b);
            }
            label (g, pages[i], b, Justification::centred, i == page ? col::text : col::mid, sans (11.0f));
        }
    }
    drawInset (g, presetBox.toFloat());
    {
        const auto mpa = isMouseOver() ? getMouseXYRelative() : Point<int> (-1, -1);
        for (int side = 0; side < 2; ++side)
        {
            const auto b = (side == 0 ? prevArrow : nextArrow);
            const auto c = b.toFloat().getCentre();
            const float d = side == 0 ? -1.0f : 1.0f;
            Path tri; tri.addTriangle (c.x + 3.0f * d, c.y, c.x - 2.5f * d, c.y - 4.5f, c.x - 2.5f * d, c.y + 4.5f);
            g.setColour (b.contains (mpa) ? col::index : col::label); g.fillPath (tri);
        }
    }
    const int prog = proc.getCurrentProgram();
    label (g, proc.thrown > 0 ? String ("--") : String (prog + 1).paddedLeft ('0', 2), presetBox.toFloat().withTrimmedLeft (28).withWidth (24), Justification::centredLeft, col::mid, mono (11.0f));
    label (g, proc.currentDisplayName(), presetBox.toFloat().withTrimmedLeft (56).withTrimmedRight (52), Justification::centredLeft, col::text, sans (12.0f));
    {
        // favourite: a five-pointed star, filled when marked
        const bool fav = proc.thrown == 0 && proc.isFavourite (prog);
        const auto c = starBox.toFloat().getCentre();
        Path star; star.addStar (c, 5, 2.8f, 6.5f, 0.0f);
        const bool hot = starBox.contains (isMouseOver() ? getMouseXYRelative() : Point<int> (-1, -1));
        if (fav) { g.setColour (col::index); g.fillPath (star); }
        else     { g.setColour (proc.thrown > 0 ? col::faint : hot ? col::index : col::label); g.strokePath (star, PathStrokeType (1.1f)); }
    }

    const auto mp = isMouseOver() ? getMouseXYRelative() : Point<int> (-1, -1);
    auto key = [&] (Rectangle<int> b, const String& text)
    {
        drawRaised (g, b.toFloat());
        if (b.contains (mp)) { g.setColour (col::brass); g.drawRoundedRectangle (b.toFloat().reduced (0.5f), 3.0f, 1.0f); }
        label (g, text, b.toFloat(), Justification::centred, b.contains (mp) ? col::brassHi : col::text, sans (11.0f));
    };
    key (saveBox, "Save");
    {
        drawRaised (g, throwBox.toFloat());
        const auto d = Rectangle<float> (18.0f, 18.0f).withCentre (throwBox.toFloat().getCentre());
        const bool hot = throwBox.contains (mp);
        g.setColour (col::raisedHi.brighter (0.2f)); g.fillRoundedRectangle (d, 3.0f);
        g.setColour (hot ? col::mark : col::text); g.drawRoundedRectangle (d, 3.0f, 1.2f);
        for (auto pt : { Point<float> (0.27f, 0.27f), Point<float> (0.73f, 0.27f), Point<float> (0.5f, 0.5f), Point<float> (0.27f, 0.73f), Point<float> (0.73f, 0.73f) })
            g.fillEllipse (d.getX() + d.getWidth() * pt.x - 1.5f, d.getY() + d.getHeight() * pt.y - 1.5f, 3.0f, 3.0f);
    }
    {
        const bool dOn = proc.param ("droneon") > 0.5f;
        drawRaised (g, droneBox.toFloat());
        if (droneBox.contains (mp)) { g.setColour (col::brass); g.drawRoundedRectangle (droneBox.toFloat().reduced (0.5f), 3.0f, 1.0f); }
        auto lamp = Rectangle<float> (8.0f, 8.0f).withCentre ({ (float) droneBox.getX() + 11.0f, (float) droneBox.getCentreY() });
        if (dOn) { g.setColour (col::brassHi); g.fillRect (lamp); }
        else     { g.setColour (Colour (0xff050506)); g.fillRect (lamp); g.setColour (col::mid); g.drawRect (lamp, 1.0f); }
        label (g, "Drone", droneBox.toFloat().withTrimmedLeft (16), Justification::centred, dOn ? col::text : col::mid, sans (11.0f));
    }
    drawInset (g, tuningBox.toFloat());
    static const char* keys[12] = { "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B" };
    static const char* temps[7] = { "Equal", "Kirnberger III", "Werckmeister III", "Meantone 1/4", "Vallotti", "Young", "Pythagorean" };
    const int t = roundToInt (proc.param ("temper")), k = roundToInt (proc.param ("homekey"));
    const auto scala = proc.scalaName();
    label (g, scala.isNotEmpty() ? scala : String (temps[jlimit (0, 6, t)]) + (t == 0 ? String() : ", on " + String (keys[jlimit (0, 11, k)])),
           tuningBox.toFloat().reduced (10, 0), Justification::centredLeft, col::text, sans (11.0f));

    drawInset (g, abBox.toFloat());
    const float w = (float) (abBox.getWidth() - 4) / 3.0f;
    static const char* ab[3] = { "A", "B", "Copy" };
    for (int i = 0; i < 3; ++i)
    {
        auto b = Rectangle<float> ((float) abBox.getX() + 2.0f + w * (float) i, (float) abBox.getY() + 2.0f, w - 2.0f, (float) abBox.getHeight() - 4.0f);
        const bool sel = i == proc.abSlot;
        if (sel)
        {
            drawSelected (g, b);
        }
        label (g, ab[i], b, Justification::centred, sel && proc.morphPos < 0.0f ? col::text : col::mid, sans (11.0f));
    }
    if (proc.morphPos >= 0.0f)   // the morph's place between A and B
    {
        const float xa = (float) abBox.getX() + 2.0f + 0.5f * w, xb = xa + w, x = xa + (xb - xa) * proc.morphPos;
        g.setColour (col::mark); g.fillRect (Rectangle<float> (x - 1.0f, (float) abBox.getY() + 4.0f, 2.0f, (float) abBox.getHeight() - 8.0f));
    }

    const float pl = jlimit (0.0f, 1.0f, proc.uiPeakL.load()), pr = jlimit (0.0f, 1.0f, proc.uiPeakR.load());
    {
        // master volume: an index above the meter, dB beside it
        const float mv = proc.param ("master"), ux = (float) meterBox.getX() + (float) meterBox.getWidth() * (mv + 48.0f) / 54.0f;
        g.setColour (col::raisedLo); g.fillRect (Rectangle<float> (ux - 1.5f, (float) meterBox.getY() - 1.0f, 3.0f, (float) meterBox.getHeight() + 2.0f));
        const auto lab = Rectangle<float> ((float) meterBox.getX() - 92.0f, (float) meterBox.getY(), 86.0f, (float) meterBox.getHeight());
        label (g, (mv > 0 ? "+" : "") + String (mv, 1) + " dB", lab.withTrimmedBottom (lab.getHeight() * 0.5f), Justification::centredRight, col::raisedLo, sans (10.0f));
        const float lufs = proc.uiLufs.load();
        label (g, "CPU " + String (roundToInt (100.0f * proc.uiCpu.load())) + "%  " + (lufs > -69.0f ? String (roundToInt (lufs)) : String ("-inf")) + " LUFS",
               lab.withTrimmedTop (lab.getHeight() * 0.5f), Justification::centredRight, col::raisedLo.withAlpha (0.7f), sans (8.5f));
    }
    auto toW = [] (float pk) { return jlimit (0.0f, 1.0f, (Decibels::gainToDecibels (pk, -60.0f) + 60.0f) / 60.0f); };
    auto m = meterBox.toFloat();
    for (int i = 0; i < 2; ++i)
    {
        auto bar = Rectangle<float> (m.getX(), m.getCentreY() - 6.0f + 8.0f * (float) i, m.getWidth(), 4.0f);
        g.setColour (Colour (0xff050506)); g.fillRoundedRectangle (bar, 1.5f);
        g.setGradientFill (ColourGradient (col::brassLo, bar.getX(), 0, col::brassHi, bar.getRight(), 0, false));
        g.fillRoundedRectangle (bar.withWidth (bar.getWidth() * toW (i ? pr : pl)), 1.5f);
    }
}

void HeaderBar::mouseDown (const MouseEvent& e)
{
    const auto pos = e.getPosition();
    const int n = proc.getNumPrograms();
    if (pos.x < pageBox.getX() - 8)
    {
        // the player's own settings: colours, how many voices, MPE, oversampling
        PopupMenu m, colours, voicesMenu;
        for (int i = 0; i < schemeCount(); ++i) colours.addItem (i + 1, schemeName (i));
        static const int vn[5] = { 4, 6, 8, 12, 16 };
        const int vNow = roundToInt (proc.param ("voices"));
        for (int i = 0; i < 5; ++i) voicesMenu.addItem (101 + i, String (vn[i]), true, i == vNow);
        m.addSubMenu ("Colours", colours);
        m.addSubMenu ("Voices", voicesMenu);
        m.addItem (201, "MPE", true, proc.param ("mpe") > 0.5f);
        m.addItem (301, "Oversampling 2" + String (CharPointer_UTF8 ("\xc3\x97")), true, proc.param ("oversample") > 0.5f);
        m.addItem (401, "Repeatable throws", true, proc.param ("seedlock") > 0.5f);
        PopupMenu within;
        within.addItem (500, "Any", true, proc.throwFolder == 0);
        for (int i = 0; i < 6; ++i) within.addItem (501 + i, HyaloProcessor::folderNames()[i], true, proc.throwFolder == i + 1);
        m.addSubMenu ("Throw within", within);
        m.addItem (601, "Compact view", true, compact);
        m.addSeparator();
        m.addItem (-1, "Hyalophone " + String (JucePlugin_VersionString), false);
        m.showMenuAsync (PopupMenu::Options().withTargetScreenArea (localAreaToGlobal (Rectangle<int> (16, 10, 120, 28))),
            [sp = SafePointer<HeaderBar> (this)] (int r)
            {
                if (! sp || r <= 0) return;
                auto toggle = [sp] (const char* id) { if (auto* p = sp->proc.apvts.getParameter (id)) { p->beginChangeGesture(); p->setValueNotifyingHost (p->getValue() > 0.5f ? 0.0f : 1.0f); p->endChangeGesture(); } };
                if (r >= 101 && r <= 105) { if (auto* p = sp->proc.apvts.getParameter ("voices")) { p->beginChangeGesture(); p->setValueNotifyingHost (p->convertTo0to1 ((float) (r - 101))); p->endChangeGesture(); } return; }
                if (r == 201) { toggle ("mpe"); return; }
                if (r == 301) { toggle ("oversample"); return; }
                if (r == 401) { toggle ("seedlock"); return; }
                if (r >= 500 && r <= 506) { sp->proc.throwFolder = r - 500; return; }
                if (r == 601) { sp->compact = ! sp->compact; if (sp->onCompact) sp->onCompact (sp->compact); return; }
                applyScheme (r - 1);
                if (HyaloProcessor::userPresetDir().createDirectory())
                    HyaloProcessor::userPresetDir().getChildFile ("Scheme.txt").replaceWithText (String (r - 1));
                if (auto* ed = sp->findParentComponentOfClass<HyaloEditor>()) ed->applySectionColours();
            });
        return;
    }
    if (throwBox.contains (pos)) { proc.throwState(); repaint(); }
    else if (saveBox.contains (pos)) startNaming();
    else if (starBox.contains (pos)) { if (proc.thrown == 0) proc.toggleFavourite (proc.getCurrentProgram()); repaint(); }
    else if (droneBox.contains (pos))
    {
        const char* id = "droneon";
        beginP (proc.apvts, id); setP (proc.apvts, id, proc.param (id) > 0.5f ? 0.0f : 1.0f); endP (proc.apvts, id);
        repaint();
    }
    else if (pageBox.contains (pos))
    {
        page = jlimit (0, 2, (pos.x - pageBox.getX()) * 3 / pageBox.getWidth());
        if (onPage) onPage (page);
        repaint();
    }
    else if (prevArrow.contains (pos)) { proc.setCurrentProgram ((proc.getCurrentProgram() + n - 1) % n); repaint(); }
    else if (nextArrow.contains (pos)) { proc.setCurrentProgram ((proc.getCurrentProgram() + 1) % n); repaint(); }
    else if (presetBox.contains (pos))
    {
        PopupMenu m, sub, favs;
        m.addItem (900001, "Find");
        m.addItem (900002, "Undo", canUndo && canUndo());
        m.addItem (900003, "Redo", canRedo && canRedo());
        m.addSeparator();
        for (int i = 0; i < n; ++i)
            if (proc.isFavourite (i)) favs.addItem (i + 1, proc.getProgramName (i), true, i == proc.getCurrentProgram());
        m.addSubMenu ("Favourites", favs, favs.getNumItems() > 0);
        m.addSeparator();
        String folder;
        for (int i = 0; i < n; ++i)
        {
            const auto f = HyaloProcessor::getProgramFolder (i);
            if (f != folder)
            {
                if (folder.isNotEmpty()) m.addSubMenu (folder, sub);
                sub = PopupMenu(); folder = f;
            }
            sub.addItem (i + 1, proc.getProgramName (i), true, i == proc.getCurrentProgram());
        }
        if (folder.isNotEmpty()) m.addSubMenu (folder, sub);
        m.showMenuAsync (PopupMenu::Options().withTargetScreenArea (localAreaToGlobal (presetBox)),
                         [sp = SafePointer<HeaderBar> (this)] (int r)
                         {
                             if (! sp || r <= 0) return;
                             if (r == 900001) sp->startNaming (true);
                             else if (r == 900002) { if (sp->onUndo) sp->onUndo(); }
                             else if (r == 900003) { if (sp->onRedo) sp->onRedo(); }
                             else sp->proc.setCurrentProgram (r - 1);
                             sp->repaint();
                         });
    }
    else if (tuningBox.contains (pos))
    {
        PopupMenu m, keys;
        static const char* temps[7] = { "Equal", "Kirnberger III", "Werckmeister III", "Quarter-comma meantone", "Vallotti", "Young", "Pythagorean" };
        static const char* kn[12] = { "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B" };
        const int t = roundToInt (proc.param ("temper")), k = roundToInt (proc.param ("homekey"));
        const bool scala = proc.scalaName().isNotEmpty();
        for (int i = 0; i < 7; ++i) m.addItem (1 + i, temps[i], true, ! scala && i == t);
        for (int i = 0; i < 12; ++i) keys.addItem (100 + i, kn[i], true, i == k);
        m.addSeparator();
        m.addSubMenu ("Home key", keys, ! scala);
        m.addSeparator();
        PopupMenu dev;   // cents from equal temperament for each key, as tuned now
        for (int kk = 0; kk < 12; ++kk)
        {
            const int note = 60 + kk;
            const float cents = scala ? (float) (1200.0 * std::log2 (proc.keyHz (note) / (440.0 * std::pow (2.0, (note - 69) / 12.0)))) : centsFor (note, t, k);
            dev.addItem (300 + kk, String (kn[kk]) + "   " + (cents >= 0 ? "+" : "") + String (cents, 2) + " cents", false);
        }
        m.addSubMenu ("Deviations", dev);
        m.addSeparator();
        m.addItem (200, "Load Scala scale");
        m.addItem (201, "Load Scala scale and keyboard map");
        m.addItem (202, "Clear Scala tuning", scala);
        m.showMenuAsync (PopupMenu::Options().withTargetScreenArea (localAreaToGlobal (tuningBox)),
            [sp = SafePointer<HeaderBar> (this)] (int r)
            {
                if (! sp || r <= 0) return;
                auto set = [&] (const char* id, float v) { if (auto* p = sp->proc.apvts.getParameter (id)) p->setValueNotifyingHost (p->convertTo0to1 (v)); };
                if (r == 200 || r == 201) { sp->chooseScala (r == 201); return; }
                if (r == 202) { sp->proc.clearScala(); sp->repaint(); return; }
                if (r >= 100) set ("homekey", (float) (r - 100));
                else { sp->proc.clearScala(); set ("temper", (float) (r - 1)); }
                sp->repaint();
            });
    }
    else if (meterBox.contains (pos))
    {
        if (e.mods.isAltDown()) { if (auto* p = proc.apvts.getParameter ("master")) { p->beginChangeGesture(); p->setValueNotifyingHost (p->convertTo0to1 (0.0f)); p->endChangeGesture(); repaint(); } }
        else setMaster (pos.x);
    }
    else if (abBox.contains (pos))
    {
        const int i = jlimit (0, 2, (pos.x - abBox.getX()) * 3 / abBox.getWidth());
        if (i < 2) proc.selectSlot (i); else proc.copyAtoB();
        repaint();
    }
}

//==============================================================================
HyaloEditor::HyaloEditor (HyaloProcessor& p)
    : AudioProcessorEditor (&p), proc (p), header (p), glass (p), body (p),
      rail (p.apvts, "Finger", "railon"), spindle (p.apvts, "Spindle", "spinon"), barrels (p.apvts, "Barrels", "barrels"),
      ark (p.apvts, "Ark", "arkon"), casing (p.apvts, "Case", "caseon"),
      jacks (p.apvts, "Jacks", "jackon"), comb (p.apvts, "Comb", "combon"), pipes (p.apvts, "Panharmonicon", "panon"),
      noise (p.apvts, "Action", "acton"), room (p.apvts, "Room", "roomon"),
      sand (p.apvts, "Sand", "sandon"), pendulum (p.apvts, "Pendulum", "pendon"), orrery (p.apvts, "Orrery", "orron"),
      search (p.apvts, "W" + String (CharPointer_UTF8 ("\xc3\xbc")) + "rfelspiel", nullptr), drone (p.apvts, "Drone", "droneon")
{
    addAndMakeVisible (content);
    for (Component* c : allModules())
        content.addAndMakeVisible (c);
    content.addAndMakeVisible (header);
    content.addAndMakeVisible (body);

    {
        File f = HyaloProcessor::userPresetDir().getChildFile ("Scheme.txt");
        applyScheme (f.loadFileAsString().getIntValue());
    }
    applySectionColours();

    header.onPage = [this] (int pg) { showPage (pg); };
    content.addAndMakeVisible (glass);

    auto& apvts = p.apvts;
    for (auto [id, l] : { std::pair<const char*, const char*> { "pressure", "Pressure" }, { "moisture", "Moisture" }, { "grit", "Grit" },
                          { "bowspeed", "Speed" }, { "attack", "Attack" }, { "release", "Release" },
                          { "lift", "Lift" }, { "warmup", "Warm-up" } })
        rail.addRow (std::make_unique<Row> (apvts, id, l));
    for (auto [id, l] : { std::pair<const char*, const char*> { "resonance", "Resonance" }, { "drift", "Drift" }, { "driftrate", "Rate" },
                          { "swell", "Overtone" }, { "overlvl", "Overtone level" }, { "third", "Tartini tone" }, { "treadle", "Treadle" },
                          { "bellows", "Bellows" }, { "irreg", "Irregularity" } })
        spindle.addRow (std::make_unique<Row> (apvts, id, l));
    for (auto [id, l] : { std::pair<const char*, const char*> { "case", "Case" }, { "bray", "Bray" }, { "glasslvl", "Glass" }, { "level", "Level" }, { "sympathy", "Sympathy" }, { "keyspread", "Spread" }, { "eqloud", "Equal loudness" }, { "excite", "Excite" } })
        casing.addRow (std::make_unique<Row> (apvts, id, l));

    using RowSpec = std::pair<const char*, const char*>;
    auto fill = [&apvts] (Module& m, std::initializer_list<RowSpec> specs)
    {
        for (auto [id, l] : specs) m.addRow (std::make_unique<Row> (apvts, id, l));
    };
    fill (jacks, { { "jacklvl", "Level" }, { "choirs", "Choirs" }, { "pluckpos", "Position" }, { "quill", "Quill" }, { "buff", "Buff stop" }, { "lute", "Lute stop" } });
    fill (comb,  { { "comblvl", "Tines" }, { "combstyle", "Bells" }, { "tinehard", "Hardness" }, { "tinedecay", "Decay" } });
    fill (pipes, { { "pipelvl", "Pipes" }, { "pipereg", "Register" }, { "pipeflue", "Flue" }, { "chiff", "Chiff" }, { "pedal", "Pedal 16ft" }, { "pipespeech", "Speech" }, { "trumpet", "Reed" }, { "reedstop", "Reed stop" }, { "janissary", "Janissary" }, { "janinst", "Instrument" }, { "janmode", "Struck by" } });
    fill (noise, { { "acttype", "Action" }, { "actlvl", "Level" }, { "actvar", "Variation" }, { "bglvl", "Background" }, { "pedalnoise", "Pedal" } });
    fill (room,  { { "mwidth", "Width" }, { "mdepth", "Depth" }, { "space", "Space" }, { "revmix", "Mix" }, { "revdecay", "Decay" }, { "echotype", "Echo" }, { "echo", "Echo level" }, { "echodiv", "Echo sync" }, { "echotime", "Echo time" }, { "echowarp", "Echo warp" } });
    fill (sand,  { { "sand", "Level" }, { "grainms", "Grain size" }, { "density", "Density" }, { "scatter", "Scatter" }, { "gpitch", "Pitch" }, { "freeze", "Freeze" }, { "grainsync", "Grain sync" } });
    fill (pendulum, { { "pendamt", "Depth" }, { "pendrate", "Rate" }, { "pendsync", "Sync" }, { "pendlen", "Lower arm" }, { "pendswing", "Swing" } });
    fill (orrery, { { "orramt", "Depth" }, { "orryear", "Year" }, { "orrsync", "Year sync" }, { "orrmoves", "Moves" } });
    fill (drone, { { "dronelvl", "Level" }, { "dronenote", "Note" }, { "dronefollow", "Follows" }, { "droneoct", "Octave" }, { "dronefifth", "Fifth" }, { "dronewidth", "Width" }, { "dronedepth", "Depth" }, { "roomtone", "Room tone" }, { "idle", "At rest" } });
    fill (search, { { "searchdist", "Reach" }, { "keeproom", "Room" }, { "keepstops", "Stops" }, { "keeptuning", "Temperament" } });

    // the dice and the undo arrow on each section
    auto snapshot = [this] (Module& m)
    {
        auto ids = m.paramIds(); ids.addArray (m.extraIds);
        m.undoValues.clear();
        for (auto& id : ids) m.undoValues.push_back ({ id, proc.param (id.toRawUTF8()) });
        m.undoValues.push_back ({ "trim", proc.param ("trim") });
        if (m.powerParam != nullptr) m.undoValues.push_back ({ m.powerParam, proc.param (m.powerParam) });
        return ids;
    };
    auto refresh = [this] { for (auto* c : allModules()) c->repaint(); header.repaint(); };
    auto wire = [this, snapshot, refresh] (Module& m, StringArray extra, std::vector<std::pair<String, std::pair<const char*, float>>> named)
    {
        m.extraIds = extra;
        m.onRandom = [this, &m, snapshot, refresh]
        {
            auto ids = snapshot (m);
            proc.randomiseSection (ids, m.powerParam);
            m.canUndo = true; refresh();
        };
        m.onUndo = [this, &m, refresh]
        {
            if (! m.canUndo) return;
            for (auto& [id, v] : m.undoValues)
                if (auto* prm = proc.apvts.getParameter (id)) prm->setValueNotifyingHost (prm->convertTo0to1 (v));
            m.canUndo = false; refresh();
        };
        // the section's own named settings, and its settings taken from any preset
        m.onMenu = [this, &m, named, snapshot, refresh]
        {
            PopupMenu menu, from, sub;
            for (size_t k = 0; k < named.size(); ++k)
                menu.addItem ((int) k + 1, named[k].first, true, named[k].second.first[0] != '!' && std::abs (proc.param (named[k].second.first) - named[k].second.second) < 0.01f);
            if (! named.empty()) menu.addSeparator();

            menu.showMenuAsync (PopupMenu::Options().withTargetScreenArea (m.localAreaToGlobal (m.menuArea.toNearestInt())),
                [this, &m, named, snapshot, refresh] (int r)
                {
                    if (r <= 0) return;
                    auto ids = snapshot (m);
                    if (r < 1000 && named[(size_t) r - 1].second.first[0] == '!') { proc.repinInterior(); refresh(); return; }
                    if (r < 1000) setP (proc.apvts, named[(size_t) r - 1].second.first, named[(size_t) r - 1].second.second);
                    else proc.loadSectionFrom (r - 1000, ids);
                    if (m.powerParam != nullptr) setP (proc.apvts, m.powerParam, 1.0f);
                    m.canUndo = true; refresh();
                });
        };
    };
    using N = std::vector<std::pair<String, std::pair<const char*, float>>>;
    rail.caption = "Friction, Franklin, 1762";
    spindle.caption = "Franklin, 1761";
    barrels.caption = "Automaton, Winkel, 1821";
    ark.caption = "Kircher, 1650";
    casing.caption = "Eight modes, 190 to 3420 Hz";
    jacks.caption = "Ruckers, Antwerp";
    comb.caption = "Favre, Geneva, 1796";
    pipes.caption = "Stops, Maelzel, Vienna, 1805";
    noise.caption = "";
    room.caption = "";
    sand.caption = "";
    pendulum.caption = "Winkel, 1814";
    orrery.caption = "Rowley, 1712";
    drone.caption = "";
    search.caption = "Simrock, Bonn, 1792";
    wire (rail, {}, {}); wire (spindle, {}, {}); wire (casing, { "thickness", "chladni", "chexp" }, {});
    wire (barrels, { "seqmode" }, N { { "Barrels, as in the Componium", { "seqmode", 0.0f } }, { "Dice, as in the Musikalisches W" + String (CharPointer_UTF8 ("\xc3\xbc")) + "rfelspiel", { "seqmode", 1.0f } },
                                    { "Repin the inner steps", { "!repin", 0.0f } } });
    wire (ark, {}, {});
    wire (jacks, {}, N { { "One 8 ft choir", { "choirs", 0.0f } }, { "Two 8 ft choirs", { "choirs", 1.0f } }, { "8 ft and 4 ft", { "choirs", 2.0f } } });
    wire (comb, {}, {});
    wire (pipes, {}, N { { "Register 16 ft", { "pipereg", 0.0f } }, { "Register 8 ft", { "pipereg", 1.0f } }, { "Register 4 ft", { "pipereg", 2.0f } },
                         { "Janissary struck by keys", { "janmode", 0.0f } }, { "Janissary on the barrels", { "janmode", 1.0f } } });
    wire (noise, {}, N { { "Ruckers harpsichord, Antwerp", { "acttype", 0.0f } }, { "Silbermann tracker organ, Freiberg", { "acttype", 1.0f } },
                         { "Swiss cylinder movement", { "acttype", 2.0f } }, { "Franklin's armonica, 1762", { "acttype", 3.0f } }, { "Componium, Winkel, 1821", { "acttype", 4.0f } } });
    wire (room, {}, N { { "Open field", { "space", 0.0f } }, { "Holywell Music Room, Oxford, 1748", { "space", 1.0f } }, { "Kunstkammer, Schloss Ambras", { "space", 2.0f } },
                        { "Galerie des Glaces, Versailles, 1684", { "space", 3.0f } }, { "Thomaskirche, Leipzig", { "space", 4.0f } }, { "St Paul's Cathedral, London", { "space", 5.0f } },
                        { "Echo, plain", { "echotype", 0.0f } }, { "Echo, St Paul's whispering gallery", { "echotype", 1.0f } },
                        { "Echo, Villa Simonetta", { "echotype", 2.0f } }, { "Echo, Gol Gumbaz", { "echotype", 3.0f } } });
    wire (sand, {}, {}); wire (pendulum, {}, {}); wire (orrery, {}, {}); wire (drone, {}, {});
    // Search: its dice is the Throw, and its undo goes back to the sound before
    search.onRandom = [this, refresh] { searchUndo = proc.apvts.copyState(); proc.throwState(); search.canUndo = true; refresh(); };
    search.onUndo = [this, refresh] { if (searchUndo.isValid()) { proc.apvts.replaceState (searchUndo.createCopy()); proc.thrown = 0; } search.canUndo = false; refresh(); };
    for (Module* m : { &jacks, &comb, &pipes, &noise, &room, &sand, &pendulum, &orrery, &search, &drone }) { m->glyphH = 136; m->rowH = 26; }
    spindle.rowH = 26;
    room.glyphH = 112;
    room.actualSize = true;
    barrels.rowH = 27; ark.rowH = 28;

    barrels.segmented = std::make_unique<Segmented> (StringArray { "Barrels", "Dice", "Walzer" }, roundToInt (p.param ("seqmode")));
    barrels.segmented->onChange = [this] (int i) { beginP (proc.apvts, "seqmode"); setP (proc.apvts, "seqmode", (float) i); endP (proc.apvts, "seqmode"); };
    barrels.addAndMakeVisible (*barrels.segmented);
    for (auto [id, l] : { std::pair<const char*, const char*> { "chance", "Chance" }, { "every", "Interval" }, { "gradus", "Gradus" }, { "bdepth", "Depth" }, { "figures", "Figures" }, { "latch", "Latch" },
                          { "dicebias", "Dice weight" }, { "tpm", "Speed" }, { "shift", "Shift" } })
        barrels.addRow (std::make_unique<Row> (apvts, id, l));
    barrels.actionText = "MIDI";
    barrels.onDragFile = [this] { return proc.writeCapturedMidi (16.0); };

    ark.field = std::make_unique<ArkField>();
    ark.field->setText (p.getArkText(), false);
    ark.field->applyColourToAllText (col::text, true);
    ark.field->setFont (sans (12.0f));
    ark.field->applyFontToAllText (sans (12.0f), true);
    ark.field->applyFontToAllText (sans (11.0f));
    ark.field->setColour (TextEditor::backgroundColourId, col::inset);
    ark.field->setColour (TextEditor::textColourId, col::text);
    ark.field->setColour (TextEditor::outlineColourId, col::faint);
    ark.field->setColour (TextEditor::focusedOutlineColourId, col::mid);
    ark.field->setColour (TextEditor::highlightColourId, col::faint);
    ark.field->setColour (CaretComponent::caretColourId, col::text);
    ark.field->setIndents (8, 7);
    ark.field->onTextChange = [this] { proc.setArkText (ark.field->getText()); ark.repaint(); };
    ark.field->onCommit = [this] { proc.setArkText (ark.field->getText()); };
    ark.addAndMakeVisible (*ark.field);
    for (auto [id, l] : { std::pair<const char*, const char*> { "strict", "Scansion" }, { "florid", "Style" }, { "syllable", "Note value" }, { "arkdepth", "Depth" }, { "sing", "Voice" }, { "arktable", "Tables" } })
        ark.addRow (std::make_unique<Row> (apvts, id, l));

    // glyphs (220 x 136 wells)
    rail.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        const float moist = proc.param ("moisture"), vb = 0.12f + 0.55f * proc.param ("bowspeed"), grit = proc.param ("grit");
        const float cx = r.getCentreX(), cy = r.getCentreY() - 6.0f, sx = r.getWidth() * 0.44f, sy = 40.0f;
        g.setColour (gk::faint ());
        g.drawHorizontalLine ((int) cy, 10, r.getRight() - 10);
        g.drawVerticalLine ((int) cx, 10, r.getBottom() - 10);
        auto curve = [&] (float k)
        {
            Path p;
            for (int i = 0; i <= 160; ++i)
            {
                const float x = -0.5f + (float) i / 160.0f, y = x * k * std::exp (0.5f - 0.5f * k * k * x * x);
                const Point<float> q (cx + sx * 2.0f * x, cy - sy * y);
                if (i == 0) p.startNewSubPath (q); else p.lineTo (q);
            }
            return p;
        };
        const float kDry = 2.8f / vb, k = (1.6f + 1.2f * (1.0f - moist)) / vb;
        Path dashed; const float dl[] = { 2.0f, 3.0f };
        PathStrokeType (1.0f).createDashedStroke (dashed, curve (kDry), dl, 2);
        g.setColour (gk::mid ().withAlpha (0.7f)); g.fillPath (dashed);
        g.setColour (gk::ink ()); g.strokePath (curve (k), PathStrokeType (1.5f));
        const float xo = 1.3f / k;
        g.fillPath (circle ({ cx + sx * 2.0f * xo, cy - sy * xo * k * std::exp (0.5f - 0.5f * 1.69f) }, 3.2f));
        Random rnd (3);
        g.setColour (gk::mid ());
        const int n = 4 + (int) (40.0f * grit);
        for (int i = 0; i < n; ++i)
        {
            const float x = 12.0f + rnd.nextFloat() * (r.getWidth() - 24.0f), h = 2.0f + rnd.nextFloat() * 5.0f;
            g.drawVerticalLine ((int) x, r.getBottom() - 10.0f - h, r.getBottom() - 10.0f);
        }
        // the friction law the model uses, phi(x) = x k e^(1/2 - (kx)^2 / 2), k set by moisture and speed:
        // its peak is the static limit where the wet finger lets go of the glass
        label (g, "Slip velocity", { r.getRight() - 90.0f, r.getBottom() - 34.0f, 80.0f, 10.0f }, Justification::centredRight, gk::mid (), sans (8.5f));
        label (g, "Friction", { r.getCentreX() + 4.0f, 8.0f, 80.0f, 10.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
    };

    spindle.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // Franklin's arrangement in elevation: graduated bowls nested on an iron spindle, turned by the
        // flywheel at the left. The flywheel's spokes turn at the bowing speed; the bowls' rims lean with
        // drift; the bowl at the overtone's position is marked.
        const float drift = proc.param ("drift"), speed = proc.param ("bowspeed"), tr = proc.param ("treadle");
        const int ot = jlimit (2, 16, roundToInt (proc.param ("swell")));
        const float cy = 64.0f, x0 = 62.0f, x1 = r.getRight() - 12.0f;
        // spindle
        g.setColour (gk::mid ()); g.fillRect (Rectangle<float> (x0 - 34.0f, cy - 1.0f, x1 - x0 + 34.0f, 2.0f));
        // flywheel with six spokes
        const Point<float> fc (x0 - 30.0f, cy);
        spinAngle += 0.05f + 0.25f * speed * (1.0f + 0.5f * tr * std::sin (time * 5.3f));
        g.setColour (gk::ink ()); g.strokePath (circle (fc, 22.0f), PathStrokeType (1.4f));
        for (int k = 0; k < 6; ++k)
        {
            const float a2 = spinAngle + (float) k * MathConstants<float>::pi / 3.0f;
            g.drawLine (fc.x, fc.y, fc.x + 22.0f * std::cos (a2), fc.y + 22.0f * std::sin (a2), 1.0f);
        }
        // nested bowls, largest at the left, each a half-ellipse opening to the right
        const int n = 9;
        for (int k = 0; k < n; ++k)
        {
            const float bx = x0 + (x1 - x0 - 10.0f) * (float) k / (float) (n - 1);
            const float hgt = 46.0f - 3.6f * (float) k;
            const float lean = drift * 3.0f * std::sin (time * 0.8f + (float) k);
            Path bowl;
            bowl.startNewSubPath (bx + 8.0f + lean, cy - hgt);
            bowl.quadraticTo (bx - 6.0f, cy - hgt, bx - 6.0f, cy);
            bowl.quadraticTo (bx - 6.0f, cy + hgt, bx + 8.0f - lean, cy + hgt);
            const bool mark = (k + 2) == ot;
            g.setColour (mark ? acc() : gk::ink ().withAlpha (0.75f));
            g.strokePath (bowl, PathStrokeType (mark ? 1.8f : 1.1f));
        }
        label (g, "Overtone " + String (ot), { x0 - 54.0f, 116.0f, 120.0f, 12.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
    };
    // Barrels, unrolled into one long strip, read left to right like a barrel turning:
    // top, the figure the barrels play on your held keys (Play keys on), sixteen steps, with the playhead;
    // below, the pins: sixteen columns (barrel A variations 1-8, then B 1-8), eight rows of what a pin
    // lifts. The column playing is lit. Click a square to set or pull a pin.
    static constexpr float pinTop = 62.0f, pinCell = 6.0f, pinX = 14.0f;
    barrels.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        const bool on = proc.param ("barrels") > 0.5f, playing = proc.param ("figures") > 0.5f, dice = proc.param ("seqmode") > 0.5f;
        const int state = on ? proc.uiState.load() : 0;
        const float x0 = pinX, x1 = r.getRight() - 14.0f, w = x1 - x0;
        if (on && roundToInt (proc.param ("seqmode")) == 2)
        {
            // Walzer: the sixteen bars of this piece, each the measure the dice chose from the table
            const float sw = w / 16.0f, fy = 12.0f, fh = 36.0f;
            const int now = proc.uiWurfelBar.load();
            for (int b = 0; b < 16; ++b)
            {
                const auto cell = Rectangle<float> (x0 + sw * (float) b, fy, sw, fh);
                if (b == now && playing) { g.setColour (acc().withAlpha (0.25f)); g.fillRect (cell); }
                g.setColour (gk::faint ()); g.drawRect (cell, 0.5f);
                const int meas = proc.uiWurfel[(size_t) b].load();
                if (meas > 0)
                    label (g, String (meas), cell.withTrimmedTop (fh * 0.5f - 6.0f).withHeight (12.0f), Justification::centred,
                           b == now && playing ? gk::text () : gk::mid (), sans (8.0f));
            }
            label (g, playing ? "Walzer: measure " + String (proc.uiMeasure.load()) + " of 176, dice " + String (proc.uiDice.load()) : String ("Walzer, keys off"),
                   { x0, 0.0f, w, 11.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
            return;
        }
        // figure strip
        const juce::String fig (HyaloProcessor::figureForState (state));
        const float sw = w / 16.0f, fy = 12.0f, fh = 36.0f;
        g.setColour (gk::faint ());
        for (int k = 0; k <= 16; ++k) g.drawVerticalLine ((int) (x0 + sw * (float) k), fy, fy + fh);
        g.drawHorizontalLine ((int) (fy + fh), x0, x1);
        const int step = (int) (std::floor (proc.uiPpq.load() * 4.0)) % 16;
        for (int k = 0; k < 16; ++k)
        {
            const auto c = fig[k];
            int tone = -1, oct = 0;
            if (c >= '0' && c <= '3') tone = c - '0';
            else if (c >= 'a' && c <= 'd') { tone = c - 'a'; oct = 1; }
            else if (c >= 'A' && c <= 'D') { tone = c - 'A'; oct = -1; }
            const float x = x0 + sw * (float) k;
            if (c == '-') { g.setColour (acc().withAlpha (0.5f)); g.drawHorizontalLine ((int) (fy + fh - 6.0f), x, x + sw); }
            if (tone >= 0)
            {
                const float y = fy + fh - 6.0f - (float) tone * 6.0f - (float) oct * 8.0f + 8.0f;
                g.setColour (k == step && playing ? gk::text () : acc());
                g.fillRect (x + 1.5f, jlimit (fy, fy + fh - 3.0f, y - 3.0f), sw - 3.0f, 3.0f);
            }
        }
        if (playing) { g.setColour (gk::text ().withAlpha (0.25f)); g.fillRect (x0 + sw * (float) step, fy, sw, fh); }
        label (g, playing ? "Figure, played on held keys" : "Figure, keys off", { x0, 0.0f, w, 11.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
        // pins: sixteen columns, eight rows
        const auto pins = proc.getPins();
        const float cw = w / 16.0f;
        for (int col16 = 0; col16 < 16; ++col16)
        {
            const bool lit = on && state == col16;
            if (lit) { g.setColour (acc().withAlpha (0.18f)); g.fillRect (x0 + cw * (float) col16, pinTop - 2.0f, cw, pinCell * 8.0f + 4.0f); }
            for (int row = 0; row < mech::numRows; ++row)
            {
                const bool pinned = (pins[(size_t) col16] >> row) & 1;
                const float cx = x0 + cw * ((float) col16 + 0.5f), cy = pinTop + pinCell * ((float) row + 0.5f);
                if (pinned) { g.setColour (lit ? gk::text () : acc()); g.fillRect (cx - 2.0f, cy - 2.0f, 4.0f, 4.0f); }
                else { g.setColour (gk::faint ()); g.fillRect (cx - 0.5f, cy - 0.5f, 1.0f, 1.0f); }
            }
        }
        g.setColour (gk::mid ()); g.drawVerticalLine ((int) (x0 + cw * 8.0f), pinTop - 4.0f, pinTop + pinCell * 8.0f + 4.0f);
        label (g, dice ? ("Dice " + String (proc.uiDice.load())) : String ("Barrel A"), { x0, pinTop + pinCell * 8.0f + 4.0f, 80.0f, 11.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
        label (g, "Barrel B", { x0 + cw * 8.0f + 4.0f, pinTop + pinCell * 8.0f + 4.0f, 60.0f, 11.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
        if (dice)
        {
            // two dice: the chance of each sum 2 to 12 is (6 - |s - 7|) / 36, the Wuerfelspiel's table
            // read most often at its middle column; the last throw is lit
            const float bx1 = x1, bx0 = x1 - 66.0f, by = pinTop + pinCell * 8.0f + 15.0f;
            for (int sum = 2; sum <= 12; ++sum)
            {
                const float hgt = 12.0f * (float) (6 - std::abs (sum - 7)) / 6.0f, x = bx0 + (bx1 - bx0) * (float) (sum - 2) / 10.0f;
                g.setColour (sum == proc.uiDice.load() ? acc() : gk::ink ().withAlpha (0.6f));
                g.fillRect (Rectangle<float> (x - 1.5f, by - hgt, 3.0f, hgt));
            }
        }
        if (on) label (g, "Step " + String::charToString ((juce_wchar) (state < 8 ? 'A' : 'B')) + String (state % 8 + 1) + ", overtone " + String (proc.uiSwell.load()),
                       { x1 - 120.0f, 0.0f, 120.0f, 11.0f }, Justification::centredRight, gk::mid (), sans (8.5f));
    };
    barrels.onGlyph = [this] (Point<float> q, int phase)
    {
        if (phase != 0) return;
        const float w = 220.0f - 14.0f - pinX, cw = w / 16.0f;
        const int c16 = (int) std::floor ((q.x - pinX) / cw), row = (int) std::floor ((q.y - pinTop) / pinCell);
        if (c16 >= 0 && c16 < 16 && row >= 0 && row < mech::numRows) proc.togglePin (c16, row);
    };

    // Ark: the text scanned into long and short syllables; the one sounding is drawn in ink
    ark.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        const auto syl = mech::scan (ark.field->getText(), proc.param ("strict") > 0.5f);
        if (syl.empty()) { label (g, "Type a line of verse below", r, Justification::centred, gk::mid (), sans (11.0f)); return; }
        const int cur = proc.uiSyllable.load();
        const int first = cur < 0 ? 0 : jmax (0, jmin ((int) syl.size() - 6, cur - 2));
        if (proc.param ("arktable") > 0.5f && cur >= 0 && cur < (int) syl.size())
        {
            auto tabled = syl;
            Random tr ((int64) ark.field->getText().hashCode64());
            mech::setFromTables (tabled, tr);
            const auto& s = tabled[(size_t) cur];
            if (s.pinax >= 0)
                label (g, String ("Syntagma I, Pinax ") + (s.pinax == 0 ? "I" : "II") + ", " + String (s.column) + " syllables, degrees "
                          + String (s.degree[0]) + " " + String (s.degree[1]) + " " + String (s.degree[2]) + " " + String (s.degree[3]),
                       { 10.0f, 2.0f, r.getWidth() - 20.0f, 12.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
        }
        const float w = (r.getWidth() - 20.0f) / 6.0f;
        for (int k = 0; k < 6 && first + k < (int) syl.size(); ++k)
        {
            const auto& sy = syl[(size_t) (first + k)];
            const bool now = first + k == cur;
            const float mx = 10.0f + w * (float) k + w / 2.0f;
            label (g, sy.text, { mx - w / 2, 50, w, 16 }, Justification::centred, now ? gk::text () : gk::mid (), sans (13.0f, now));
            g.setColour (now ? gk::text () : gk::ink ().withAlpha (0.7f));
            if (sy.longQ) g.drawLine (mx - 7, 36, mx + 7, 36, 1.5f);
            else { Path br; br.startNewSubPath (mx - 6, 32); br.quadraticTo (mx, 41, mx + 6, 32); g.strokePath (br, PathStrokeType (1.4f)); }
            if (now) g.fillRect (mx - 9.0f, 70.0f, 18.0f, 2.0f);
        }
        // the rhythm of the whole line, long = two units
        float total = 0.0f;
        for (auto& sy : syl) total += sy.longQ ? 2.0f : 1.0f;
        const float u = (r.getWidth() - 28.0f) / jmax (8.0f, total);
        float rx = 14.0f;
        for (size_t i = 0; i < syl.size(); ++i)
        {
            const float len = (syl[i].longQ ? 2.0f : 1.0f) * u;
            g.setColour ((int) i == cur ? gk::text () : (syl[i].longQ ? gk::ink ().withAlpha (0.75f) : gk::mid ()));
            g.fillRect (rx, 92.0f, jmax (1.0f, len - 2.0f), 4.0f);
            rx += len;
        }
        g.setColour (gk::faint ()); g.drawHorizontalLine (104, 14, r.getRight() - 14);
    };

    casing.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        static const float cf[8] = { 190, 320, 480, 730, 1060, 1540, 2290, 3420 };
        const float thick = proc.param ("thickness"), amt = proc.param ("case"), bray = proc.param ("bray");
        auto xf = [&] (float hz) { return 10.0f + (r.getWidth() - 20.0f) * std::log (hz / 100.0f) / std::log (60.0f); };
        const float base = r.getBottom() - 30.0f;
        Path p;
        for (int i = 0; i <= 200; ++i)
        {
            const float hz = 100.0f * std::pow (60.0f, (float) i / 200.0f);
            float m = 0;
            for (int j = 0; j < 8; ++j) { const float fc = cf[j] * (0.85f + 0.3f * thick), q = 5.0f + (float) j, x = hz / fc - fc / hz; m += 1.0f / std::sqrt (1.0f + q * q * x * x); }
            const Point<float> pt (xf (hz), base - (6.0f + 20.0f * amt) * m);
            if (i == 0) p.startNewSubPath (pt); else p.lineTo (pt);
        }
        g.setColour (gk::faint ()); g.drawHorizontalLine ((int) base, 10, r.getRight() - 10);
        Path dashed; const float dl[] = { 2.0f, 3.0f };
        Path v; v.startNewSubPath (xf (1200), 14); v.lineTo (xf (1200), base);
        PathStrokeType (1.0f).createDashedStroke (dashed, v, dl, 2);
        g.setColour (gk::mid ().withAlpha (0.4f + 0.6f * bray)); g.fillPath (dashed);
        label (g, "Bray", { xf (1200) + 4, 12, 40, 12 }, Justification::centredLeft, gk::mid (), sans (8.5f));
        g.setColour (gk::ink ()); g.strokePath (p, PathStrokeType (1.4f));
        label (g, "100", { 10, base + 6, 40, 12 }, Justification::centredLeft, gk::mid (), sans (8.5f));
        label (g, "1k", { xf (1000) - 20, base + 6, 40, 12 }, Justification::centred, gk::mid (), sans (8.5f));
        label (g, "6k", { r.getRight() - 50, base + 6, 40, 12 }, Justification::centredRight, gk::mid (), sans (8.5f));
    };

    // ---- Stops page drawings ----
    jacks.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // string from nut to bridge, pulled aside by the quill at the pluck point; felt pad when the buff stop is on
        const float pos = proc.param ("pluckpos"), quillH = proc.param ("quill"), buff = proc.param ("buff"), lvl = proc.param ("jacklvl");
        float act = 0.0f;
        for (size_t i = 0; i < HyaloProcessor::numVoices; ++i) if (proc.uiNote[i].load() >= 0) act = jmax (act, proc.uiLevel[i].load());
        const float x0 = 16.0f, x1 = r.getRight() - 16.0f, y = 52.0f, px = x0 + (x1 - x0) * pos;
        const float amp = (6.0f + 10.0f * jlimit (0.0f, 1.0f, act * 6.0f)) * std::sin (time * 9.0f) * (lvl > 0.01f ? 1.0f : 0.0f);
        Path str; str.startNewSubPath (x0, y); str.lineTo (px, y - amp); str.lineTo (x1, y);
        g.setColour (gk::ink ().withAlpha (0.35f + 0.65f * lvl)); g.strokePath (str, PathStrokeType (1.4f));
        g.setColour (gk::mid ()); g.fillRect (x0 - 4.0f, y - 10.0f, 3.0f, 20.0f); g.fillRect (x1 + 1.0f, y - 10.0f, 3.0f, 20.0f);
        // the jack: a slip of wood with the quill (tongue) under the string; it rises when a key is down
        const float lift = 9.0f * jlimit (0.0f, 1.0f, act * 6.0f) * (lvl > 0.01f ? 1.0f : 0.0f);
        g.setColour (gk::ink ().withAlpha (0.8f));
        g.drawRect (Rectangle<float> (px - 5.0f, y + 6.0f - lift, 10.0f, 20.0f), 1.1f);
        g.drawLine (px, y + 14.0f - lift, px - 4.0f - 6.0f * quillH, y + 4.0f - lift, 1.0f + 1.2f * quillH);
        if (buff > 0.02f)
        {
            auto pad = Rectangle<float> (x0 + 8.0f, y - 16.0f, 22.0f, 12.0f + 4.0f * buff);
            g.setColour (gk::ink ().withAlpha (0.15f + 0.5f * buff)); g.fillRect (pad);
            g.setColour (gk::ink ()); g.drawRect (pad, 1.0f);
        }
        // the string's modes as plucked at this point: amplitude of mode n is |sin(n pi p)| / n^2
        // (Bernoulli, Euler); a pluck at a node of mode n leaves it silent
        {
            const float base = 110.0f, top = 84.0f, bx0 = x0 + 30.0f, bx1 = x1 - 30.0f;
            g.setColour (gk::faint ()); g.fillRect (Rectangle<float> (bx0 - 4.0f, base, bx1 - bx0 + 8.0f, 1.0f));
            for (int n = 1; n <= 12; ++n)
            {
                const float amp = std::abs (std::sin ((float) n * MathConstants<float>::pi * pos)) / (float) (n * n);
                const float bx = bx0 + (bx1 - bx0) * (float) (n - 1) / 11.0f;
                const float hgt = (base - top) * std::sqrt (amp / 1.0f);
                g.setColour (n == 1 ? gk::text () : gk::ink ().withAlpha (0.75f));
                g.fillRect (Rectangle<float> (bx - 1.0f, base - hgt, 2.0f, hgt));
            }
        }
        label (g, "Nut", { x0 - 6.0f, 112.0f, 40.0f, 12.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
        label (g, "Bridge", { x1 - 40.0f, 112.0f, 46.0f, 12.0f }, Justification::centredRight, gk::mid (), sans (8.5f));
    };
    comb.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // The comb as a maker cuts it: a steel tine's pitch goes as 1 / length^2 (a clamped-free bar),
        // so each tine of a chromatic comb from C4 is the C4 tine's length times 2^(-k/24). Tines now
        // sounding are lit. Below, the tine's partials 1 : 6.27 : 17.55 : 34.39 on a log scale.
        const float x0 = 14.0f, x1 = r.getRight() - 14.0f, top = 12.0f, maxL = 78.0f;
        const int n = 25;
        g.setColour (gk::text ()); g.fillRect (Rectangle<float> (x0 - 4.0f, top - 6.0f, x1 - x0 + 8.0f, 6.0f));   // the bed
        bool lit[25] = {};
        float lev[25] = {};
        for (size_t i = 0; i < HyaloProcessor::numVoices; ++i)
        {
            const int nn = proc.uiNote[i].load() - 60;
            if (nn >= 0 && nn < n) { lit[nn] = true; lev[nn] = jmax (lev[nn], proc.uiLevel[i].load()); }
        }
        const float live = (proc.param ("comblvl") + proc.param ("combstyle")) > 0.01f ? 1.0f : 0.0f;
        for (int k = 0; k < n; ++k)
        {
            const float x = x0 + (x1 - x0) * (float) k / (float) (n - 1);
            const float len = maxL * std::pow (2.0f, -(float) k / 24.0f);
            // a sounding tine swings, its tip moving most (the clamped-free bar's first mode)
            const float tip = live * (lit[k] ? 3.5f * jlimit (0.0f, 1.0f, lev[k] * 6.0f) * std::sin (time * (14.0f + (float) k)) : 0.0f);
            Path tine;
            tine.startNewSubPath (x, top);
            tine.quadraticTo (x, top + len * 0.6f, x + tip, top + len);
            g.setColour (lit[k] ? acc() : gk::ink ().withAlpha (0.8f));
            g.strokePath (tine, PathStrokeType (3.0f, PathStrokeType::mitered, PathStrokeType::butt));
        }
        static const float ratio[4] = { 1.0f, 6.267f, 17.547f, 34.386f };
        const float base = 124.0f;
        g.setColour (gk::faint ()); g.fillRect (Rectangle<float> (x0, base, x1 - x0, 1.0f));
        for (int m = 0; m < 4; ++m)
        {
            const float x = x0 + (x1 - x0) * std::log (ratio[m]) / std::log (40.0f);
            const float h = 18.0f / std::sqrt ((float) (m + 1)) * (m == 0 ? 1.0f : 0.4f + 0.6f * proc.param ("tinehard"));
            g.setColour (gk::ink ()); g.fillRect (Rectangle<float> (x - 1.0f, base - h, 2.0f, h));
            label (g, String (ratio[m], m == 0 ? 0 : 2), { x - 20.0f, base + 2.0f, 40.0f, 10.0f }, Justification::centred, gk::mid (), sans (8.5f));
        }
    };
    pipes.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // 16, 8 and 4 foot pipes, lengths 4:2:1; a cap marks stopped pipes; weight shows the register
        const float reg = proc.param ("pipereg"), flue = proc.param ("pipeflue"), lvl = proc.param ("pipelvl"), ped = proc.param ("pedal");
        static const char* feet[3] = { "16", "8", "4" };
        for (int i = 0; i < 3; ++i)
        {
            float wt = jmax (0.0f, 1.0f - std::abs (reg - (float) i));
            if (i == 0) wt = jmax (wt, ped);
            const float len = 96.0f / std::pow (2.0f, (float) i) * 0.95f + 8.0f, pw = 16.0f - 3.0f * (float) i;
            const float x = 30.0f + 62.0f * (float) i, base = 118.0f, top = base - len;
            g.setColour (gk::ink ().withAlpha (0.2f + 0.8f * wt * jmax (lvl, ped)));
            g.drawRect (Rectangle<float> (x, top, pw, len - 12.0f), 1.2f);
            Path foot; foot.startNewSubPath (x, base - 12.0f); foot.lineTo (x + pw * 0.5f, base); foot.lineTo (x + pw, base - 12.0f);
            g.strokePath (foot, PathStrokeType (1.2f));
            g.drawLine (x, base - 22.0f, x + pw, base - 22.0f, 1.0f);   // the mouth
            if (flue < 0.5f) g.fillRect (x - 2.0f, top - 4.0f, pw + 4.0f, 4.0f);
            label (g, feet[i], { x + pw + 4.0f, base - 12.0f, 20.0f, 12.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
        }
    };
    noise.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // The mechanism's own sounds as you play. Up: pitch, 100 Hz to 8 kHz on a log scale. Across: the
        // last two seconds, now at the right. Each key leaves the knocks of its action at their pitches:
        // filled when the key goes down, open when it comes up, wider when louder, scattered in pitch
        // by Variation exactly as the model scatters them. The column at the right is one key's set.
        struct Ev { float ms, hz, lvl, spread; bool up; };
        static const std::vector<Ev> acts[5] = {
            { { 0, 4800, .25f, .3f, false }, { 4, 1150, .35f, .25f, false }, { 20, 210, .5f, .2f, false }, { 15, 420, .45f, .25f, true } },
            { { 0, 760, .4f, .3f, false }, { 6, 640, .3f, .3f, false }, { 12, 115, .6f, .15f, false }, { 0, 260, .5f, .2f, true }, { 10, 1900, .15f, .3f, true } },
            { { 0, 5200, .2f, .35f, false }, { 0, 7300, .12f, .3f, false }, { 9, 2300, .18f, .3f, false }, { 0, 6100, .1f, .3f, true } },
            { { 0, 1200, .25f, .3f, false }, { 320, 2600, .25f, 0, false }, { 0, 85, .4f, .2f, true } },
            { { 0, 2400, .3f, .3f, false }, { 7, 3100, .15f, .25f, false }, { 14, 3100, .15f, .25f, false }, { 21, 3100, .15f, .25f, false },
              { 0, 1700, .35f, .3f, true }, { 12, 240, .3f, .2f, true } } };
        static const char* names[5] = { "Ruckers harpsichord, Antwerp", "Silbermann tracker organ, Freiberg", "Swiss cylinder movement", "Franklin's armonica", "Componium, Winkel" };
        const int t = jlimit (0, 4, roundToInt (proc.param ("acttype")));
        const float lvl = proc.eff ("actlvl"), var = proc.param ("actvar");
        const float x0 = 30.0f, legendW = 54.0f, x1 = r.getRight() - 10.0f - legendW, y0 = 10.0f, y1 = r.getBottom() - 30.0f;
        auto Y = [&] (float hz) { return y1 - (y1 - y0) * std::log (jlimit (100.0f, 8000.0f, hz) / 100.0f) / std::log (80.0f); };
        const double now = proc.uiClock.load(), window = 2.0;
        auto X = [&] (double tt) { return x1 - (x1 - x0) * (float) ((now - tt) / window); };
        for (float hz : { 100.0f, 1000.0f, 5000.0f })
        {
            g.setColour (gk::faint ()); g.fillRect (Rectangle<float> (x0, std::round (Y (hz)), x1 - x0, 1.0f));
            label (g, hz >= 1000.0f ? String ((int) hz / 1000) + "k" : String ((int) hz), { 2.0f, Y (hz) - 6.0f, 24.0f, 12.0f }, Justification::centredRight, gk::mid (), sans (8.5f));
        }
        g.setColour (gk::faint ()); g.fillRect (Rectangle<float> (x1 + 6.0f, y0, 1.0f, y1 - y0));
        // the played keys
        auto mark = [&] (float x, float hz, float w, bool up, Colour c)
        {
            const auto m = Rectangle<float> (w, up ? 4.0f : 3.0f).withCentre ({ x, Y (hz) });
            g.setColour (c);
            if (up) g.drawRect (m, 1.0f); else g.fillRect (m);
        };
        for (int k = 0; k < HyaloProcessor::keyRing; ++k)
        {
            const auto e = proc.keyEvent (k);
            if (e.note < 0 || now - e.t > window) break;
            const float fade = 1.0f - (float) ((now - e.t) / window);
            Random jr ((int64) (e.t * 48000.0) + e.note);   // each key its own scatter, held while it is drawn
            const float vel = e.up ? 0.7f : jmax (0.3f, e.vel);
            for (const auto& ev : acts[t])
            {
                if (ev.up != e.up) continue;
                const float hz = ev.hz * (1.0f + var * ev.spread * (2.0f * jr.nextFloat() - 1.0f));
                const double tt = e.t + ev.ms * 0.001;
                if (tt > now) continue;
                mark (X (tt), hz, 3.0f + 14.0f * ev.lvl * vel * jmax (0.15f, lvl), e.up, (lvl > 0.001f ? acc() : gk::mid ()).withAlpha (0.25f + 0.75f * fade));
            }
        }
        // one key's set: down and up
        label (g, "Down", { x1 + 8.0f, y1 + 2.0f, 26.0f, 11.0f }, Justification::centred, gk::mid (), sans (8.5f));
        label (g, "Up", { x1 + 34.0f, y1 + 2.0f, 26.0f, 11.0f }, Justification::centred, gk::mid (), sans (8.5f));
        for (const auto& ev : acts[t])
            mark (x1 + (ev.up ? 47.0f : 21.0f), ev.hz, 4.0f + 10.0f * ev.lvl, ev.up, gk::ink ());
        label (g, "2 s", { x0, y1 + 2.0f, 30.0f, 11.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
        label (g, "Now", { x1 - 30.0f, y1 + 2.0f, 30.0f, 11.0f }, Justification::centredRight, gk::mid (), sans (8.5f));
        label (g, names[t], { x0, r.getBottom() - 15.0f, r.getWidth() - x0 - 10.0f, 12.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
    };
    room.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // The space's answer to the last key, as it happens: the direct sound, the room's first
        // reflections (the taps the model uses), the reverberant decay at Sabine's RT60 and the echo's
        // repeats, on a square-root time axis to 2 s. A cursor runs from the key; what it has passed is lit.
        static const float ms[5][6] = { { 6, 9, 14, 19, 27, 36 }, { 3, 5, 8, 11, 15, 20 }, { 11, 22, 33, 44, 55, 66 }, { 15, 24, 33, 47, 61, 78 }, { 25, 41, 58, 79, 104, 135 } };
        static const float gn[5][6] = { { .5f, .42f, .36f, .3f, .22f, .16f }, { .55f, .48f, .4f, .32f, .26f, .2f }, { .5f, .45f, .4f, .35f, .3f, .26f },
                                        { .45f, .38f, .33f, .28f, .22f, .18f }, { .4f, .34f, .3f, .26f, .21f, .17f } };
        static const float t60s[6] = { 3.5f, 1.4f, 0.7f, 2.2f, 3.0f, 7.0f };
        static const char* full[6] = { "Open field", "Holywell Music Room, Oxford, 1748", "Kunstkammer, Schloss Ambras", "Galerie des Glaces, Versailles, 1684",
                                       "Thomaskirche, Leipzig", "St Paul's Cathedral, London, 1710" };
        static const float eT[4] = { 1.0f, 0.31f, 0.17f, 0.26f }, eFb[4] = { 0.38f, 0.62f, 0.86f, 0.66f };
        const int sp = jlimit (0, 5, roundToInt (proc.param ("space"))), et = jlimit (0, 3, roundToInt (proc.param ("echotype")));
        const float mix = proc.eff ("revmix"), decay = proc.param ("revdecay"), echo = proc.eff ("echo"), etime = proc.param ("echotime");
        const float t60 = sp == 0 ? decay : t60s[sp] * decay / 3.5f, span = 2000.0f;
        // the cursor: time since the last key went down
        float age = 1.0e9f, vel = 0.0f;
        for (int k = 0; k < HyaloProcessor::keyRing; ++k)
        {
            const auto e = proc.keyEvent (k);
            if (e.note < 0) break;
            if (! e.up) { age = (float) ((proc.uiClock.load() - e.t) * 1000.0); vel = e.vel; break; }
        }
        const bool live = age < span;
        auto lit = [&] (float tms) { return live && tms <= age; };
        label (g, "RT60 " + String (t60, 1) + " s", { r.getRight() - 90.0f, 3.0f, 80.0f, 11.0f }, Justification::centredRight, gk::text (), sans (8.5f));
        const float x0 = 12.0f, x1 = r.getRight() - 12.0f, base = r.getBottom() - 15.0f, hMax = base - 20.0f;
        auto X = [&] (float tms) { return x0 + (x1 - x0) * std::sqrt (jmax (0.0f, tms) / span); };
        g.setColour (gk::faint ()); g.fillRect (Rectangle<float> (x0, base, x1 - x0, 1.0f));
        // reverberant decay: -60 dB in RT60 seconds, the area lit up to the cursor
        const float scale = live ? 0.4f + 0.6f * vel : 1.0f;
        Path env, area;
        area.startNewSubPath (x0, base);
        for (int i = 0; i <= 160; ++i)
        {
            const float tms = span * (float) i / 160.0f, a = hMax * 0.85f * mix * scale * std::pow (10.0f, -3.0f * tms / (t60 * 1000.0f));
            if (i == 0) env.startNewSubPath (X (tms), base - a); else env.lineTo (X (tms), base - a);
            if (lit (tms)) area.lineTo (X (tms), base - a);
            else if (live && i > 0) { area.lineTo (X (tms), base); break; }
        }
        if (live) { area.closeSubPath(); g.setColour (acc().withAlpha (0.18f)); g.fillPath (area); }
        g.setColour (acc().withAlpha (0.8f)); g.strokePath (env, PathStrokeType (1.2f));
        // the direct sound and the reflections
        g.setColour (live ? gk::text () : gk::ink ()); g.fillRect (Rectangle<float> (x0 - 0.75f, base - hMax, 1.5f, hMax));
        if (sp > 0)
            for (int k = 0; k < 6; ++k)
            {
                const float tms = ms[sp - 1][k], h = hMax * gn[sp - 1][k] * scale;
                g.setColour (lit (tms) ? gk::text () : gk::ink ().withAlpha (0.6f));
                g.fillRect (Rectangle<float> (X (tms) - 0.6f, base - h, 1.2f, h));
            }
        // the echo's repeats
        const float period = et == 0 ? etime : eT[et] * 1000.0f * etime / 380.0f;
        for (int k = 1; k <= 24 && echo > 0.01f; ++k)
        {
            const float tms = period * (float) k, a = hMax * 0.75f * echo * scale * std::pow (eFb[et], (float) (k - 1));
            if (tms > span || a < 1.0f) break;
            g.setColour (lit (tms) ? acc() : gk::mid ());
            g.fillRect (Rectangle<float> (X (tms) - 1.0f, base - a, 2.0f, a));
        }
        if (live) { g.setColour (gk::text ()); g.fillRect (Rectangle<float> (X (age) - 0.5f, base - hMax - 2.0f, 1.0f, hMax + 6.0f)); }
        for (auto [tms, txt] : { std::pair<float, const char*> { 0.0f, "0" }, { 100.0f, "0.1" }, { 500.0f, "0.5" }, { 1000.0f, "1" }, { 2000.0f, "2 s" } })
            label (g, txt, { X (tms) - (tms == 0.0f ? 0.0f : tms == 2000.0f ? 30.0f : 15.0f), base + 2.0f, 30.0f, 11.0f },
                   tms == 0.0f ? Justification::centredLeft : tms == 2000.0f ? Justification::centredRight : Justification::centred, gk::mid (), sans (8.5f));
        // the key to the marks, each word in the colour of what it names
        float lx = x0;
        auto key = [&] (Colour c, const String& txt)
        {
            const float tw = (float) GlyphArrangement::getStringWidthInt (sans (8.5f), txt);
            label (g, txt, { lx, 3.0f, tw + 2.0f, 11.0f }, Justification::centredLeft, c, sans (8.5f));
            lx += tw + 10.0f;
        };
        key (gk::text (), "Reflections");
        key (acc(), "Decay");
        key (gk::mid (), "Echo");
    };
    sand.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // A chart of the grains. Across: where in the last 1.5 s each grain is taken from (now at the
        // right). Up: its transposition, on lines at the octaves, fifths and unison. Each grain is
        // drawn as long as it lasts.
        const float amt = proc.param ("sand"), gms = proc.param ("grainms"), dens = proc.param ("density"), sc = proc.param ("scatter");
        const float gp = proc.param ("gpitch"), frz = proc.param ("freeze");
        const float x0 = 30.0f, x1 = r.getRight() - 10.0f, y0 = 12.0f, y1 = r.getBottom() - 20.0f;
        auto Y = [&] (float st) { return (y0 + y1) * 0.5f - st / 24.0f * (y1 - y0); };
        for (int st : { -12, -7, 0, 7, 12 })
        {
            g.setColour (st == 0 ? gk::mid () : gk::faint ()); g.fillRect (Rectangle<float> (x0, std::round (Y ((float) st)), x1 - x0, 1.0f));
            label (g, (st > 0 ? "+" : "") + String (st), { 4.0f, Y ((float) st) - 6.0f, 22.0f, 12.0f }, Justification::centredRight, gk::mid (), sans (8.5f));
        }
        for (int k = 0; k <= 3; ++k)
        {
            const float tx = std::round (x0 + (x1 - x0) * (float) k / 3.0f);
            g.setColour (gk::faint ()); g.fillRect (Rectangle<float> (tx, y1 + 2.0f, 1.0f, 3.0f));
            label (g, String (1.5f - 0.5f * (float) k, 1) + " s", { tx - 18.0f - (k == 3 ? 14.0f : 0.0f), y1 + 5.0f, 36.0f, 11.0f }, k == 3 ? Justification::centredRight : Justification::centred, gk::mid (), sans (8.5f));
        }
        Random rr ((int64) (time * jmax (1.0f, dens) * 0.5f));
        const int n = jlimit (1, 40, roundToInt (dens * 0.6f));
        const float wpx = jmax (2.0f, (x1 - x0) * gms / 1500.0f);
        static const int steps[5] = { 0, 12, -12, 7, -7 };
        for (int k = 0; k < n; ++k)
        {
            const float back = sc * rr.nextFloat();
            const float pos = x1 - wpx - (x1 - x0 - wpx) * back;
            const int st = steps[rr.nextInt (5)];
            const float stv = std::abs ((float) st) <= gp + 0.01f ? (float) st : 0.0f;
            auto grain = Rectangle<float> (pos, Y (stv) - 3.0f, wpx, 6.0f);
            g.setColour (acc().withAlpha (0.35f + 0.6f * amt)); g.fillRect (grain);
        }
        label (g, frz > 0.5f ? "Held" : "Last 1.5 s", { x0, y0 - 10.0f, 100.0f, 11.0f }, Justification::centredLeft, gk::mid (), ital (8.5f));
    };
    pendulum.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // Winkel's double pendulum (Amsterdam, 1814, the principle of the metronome): two arms and two
        // bobs from one pivot, read against a divided arc in degrees.
        const float t1 = proc.uiPend[0].load(), t2 = proc.uiPend[1].load(), l2 = proc.param ("pendlen");
        const Point<float> pivot (r.getCentreX(), 16.0f);
        const float scale = (r.getHeight() - 56.0f) / (1.0f + l2);
        const float arcR = scale * (1.0f + l2) + 4.0f;
        g.setColour (gk::faint ());
        Path arc; arc.addCentredArc (pivot.x, pivot.y, arcR, arcR, 0.0f, MathConstants<float>::pi - 1.05f, MathConstants<float>::pi + 1.05f, true);
        g.strokePath (arc, PathStrokeType (1.0f));
        for (int d = -60; d <= 60; d += 10)
        {
            const float a = (float) d * MathConstants<float>::pi / 180.0f, len = d % 30 == 0 ? 6.0f : 3.0f;
            const Point<float> u (std::sin (a), std::cos (a));
            g.drawLine (pivot.x + u.x * arcR, pivot.y + u.y * arcR, pivot.x + u.x * (arcR - len), pivot.y + u.y * (arcR - len), 1.0f);
            if (d % 30 == 0)
                label (g, String (std::abs (d)), { pivot.x + u.x * (arcR + 9.0f) - 10.0f, pivot.y + u.y * (arcR + 9.0f) - 6.0f, 20.0f, 12.0f },
                       Justification::centred, gk::mid (), sans (8.5f));
        }
        const Point<float> b1 (pivot.x + scale * std::sin (t1), pivot.y + scale * std::cos (t1));
        const Point<float> b2 (b1.x + scale * l2 * std::sin (t2), b1.y + scale * l2 * std::cos (t2));
        g.setColour (gk::text ()); g.drawLine ({ pivot, b1 }, 1.5f); g.drawLine ({ b1, b2 }, 1.5f);
        g.fillPath (circle (b1, 4.0f)); g.setColour (acc()); g.fillPath (circle (b2, 5.0f));
        g.setColour (gk::text ()); g.fillRect (pivot.x - 16.0f, pivot.y - 4.0f, 32.0f, 2.0f); g.fillPath (circle (pivot, 2.0f));
        const auto deg = [] (float a) { return String (roundToInt (std::remainder (a, MathConstants<float>::twoPi) * 180.0f / MathConstants<float>::pi)) + String (CharPointer_UTF8 ("\xc2\xb0")); };
        label (g, "Upper " + deg (t1) + ", lower " + deg (t2), { 8.0f, 6.0f, 120.0f, 12.0f }, Justification::centredLeft, gk::mid (), ital (8.5f));
    };
    orrery.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // Sun, Mercury, Venus, Earth, Mars on their orbits (radii by the cube root of their periods squared, compressed)
        static const float rad[4] = { 52.0f * 0.387f / 1.524f, 52.0f * 0.723f / 1.524f, 52.0f * 1.0f / 1.524f, 52.0f };   // Kepler: a = T^(2/3), in AU
        static const char* nm[4] = { "Mercury, Chladni", "Venus, vowel", "Earth, resonance", "Mars, overtone" };
        const Point<float> c (r.getX() + 62.0f, r.getCentreY());
        g.setColour (gk::text ()); g.fillPath (circle (c, 4.0f));
        for (int i = 0; i < 4; ++i)
        {
            g.setColour (gk::faint ()); g.strokePath (circle (c, rad[i]), PathStrokeType (0.8f));
            const float a = proc.uiOrbit[i].load() * MathConstants<float>::twoPi - MathConstants<float>::halfPi;
            g.setColour (acc()); g.fillPath (circle ({ c.x + rad[i] * std::cos (a), c.y + rad[i] * std::sin (a) }, i == 2 ? 3.2f : 2.6f));
            label (g, nm[i], { 128.0f, 30.0f + 18.0f * (float) i, r.getWidth() - 132.0f, 12.0f }, Justification::centredLeft, gk::mid (), sans (8.5f));
        }
    };
    drone.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // the drone's harmonic series on a log scale; the chosen overtone drawn tall
        static const char* k[12] = { "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B" };
        const float lvl = proc.param ("dronelvl"), ot = proc.param ("swell"), otl = proc.param ("overlvl");
        const int nn = roundToInt (proc.param ("dronenote")), oc = roundToInt (proc.param ("droneoct"));
        const bool fifth = proc.param ("dronefifth") > 0.5f;
        const float x0 = 14.0f, x1 = r.getRight() - 14.0f, base = 104.0f;
        auto X = [&] (float h) { return x0 + (x1 - x0) * std::log2 (h) / 4.0f; };
        g.setColour (gk::faint ()); g.drawHorizontalLine ((int) base, x0, x1);
        for (int h = 1; h <= 16; ++h)
        {
            const float tall = (std::abs ((float) h - ot) < 0.5f ? 0.5f + 0.5f * otl / 4.0f : 0.25f / std::sqrt ((float) h)) * 80.0f * (0.3f + 0.7f * lvl);
            g.setColour (std::abs ((float) h - ot) < 0.5f ? acc() : gk::ink ().withAlpha (0.5f));
            g.drawLine (X ((float) h), base, X ((float) h), base - tall, 1.4f);
            if (fifth) { g.setColour (gk::mid ().withAlpha (0.6f)); g.drawLine (X ((float) h * 1.5f), base, X ((float) h * 1.5f), base - tall * 0.5f, 1.0f); }
        }
        label (g, String (k[jlimit (0, 11, nn)]) + String (oc) + (fifth ? " and " + String (k[(nn + 7) % 12]) : String()), { x0, 6.0f, 120.0f, 16.0f }, Justification::centredLeft, gk::text (), sans (12.0f));
        // the series named as intervals above the bourdon: the ratios of harmonics 2 to 8 to their octave
        static const char* iv[8] = { "1/1", "2/1", "3/2", "2/1", "5/4", "3/2", "7/4", "2/1" };
        for (int h = 1; h <= 4; ++h)
            label (g, iv[h - 1], { X ((float) h) - 14.0f, base + 3.0f, 28.0f, 10.0f }, Justification::centred, h == 1 ? gk::text () : gk::mid (), sans (8.0f));
    };
    search.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // every throw kept, placed by material (across) and by how hard it is rubbed (up); click one to go back
        const float x0 = 14.0f, x1 = r.getRight() - 14.0f, y0 = 16.0f, y1 = r.getBottom() - 22.0f;
        g.setColour (gk::faint ()); g.drawRect (Rectangle<float> (x0, y0, x1 - x0, y1 - y0), 0.8f);
        static const char* mats[4] = { "Bell", "Membrane", "Rod", "Tongue" };
        for (int m = 0; m < 4; ++m) label (g, mats[m], { m == 0 ? x0 : m == 3 ? x1 - 44.0f : x0 + (x1 - x0) * (float) m / 3.0f - 22.0f, y1 + 4.0f, 44.0f, 12.0f }, m == 0 ? Justification::centredLeft : m == 3 ? Justification::centredRight : Justification::centred, gk::mid (), sans (8.5f));
        Path line;
        for (size_t i = 0; i < proc.history.size(); ++i)
        {
            const auto& h = proc.history[i];
            const Point<float> q (x0 + (x1 - x0) * h.x, y1 - (y1 - y0) * h.y);
            if (i == 0) line.startNewSubPath (q); else line.lineTo (q);
        }

        for (size_t i = 0; i < proc.history.size(); ++i)
        {
            const auto& h = proc.history[i];
            const Point<float> q (x0 + (x1 - x0) * h.x, y1 - (y1 - y0) * h.y);
            const bool cur = (int) i == proc.historyPos;
            g.setColour (cur ? acc() : gk::ink ().withAlpha (0.6f)); g.fillPath (circle (q, cur ? 4.5f : 3.0f));
        }
        if (proc.history.empty()) label (g, "Throw the dice to begin", { x0, y0, x1 - x0, y1 - y0 }, Justification::centred, gk::mid (), sans (10.0f));
    };
    search.onGlyph = [this] (Point<float> q, int phase)
    {
        if (phase != 0) return;
        const float x0 = 14.0f, x1 = 206.0f, y0 = 16.0f, y1 = 114.0f;
        int best = -1; float bd = 12.0f;
        for (size_t i = 0; i < proc.history.size(); ++i)
        {
            const auto& h = proc.history[i];
            const float d = q.getDistanceFrom ({ x0 + (x1 - x0) * h.x, y1 - (y1 - y0) * h.y });
            if (d < bd) { bd = d; best = (int) i; }
        }
        if (best >= 0) proc.recallThrow (best);
    };

    // drawings respond to dragging
    auto xy = [this] (const char* xId, const char* yId, float x0, float x1, Rectangle<float> area)
    {
        return [this, xId, yId, x0, x1, area] (Point<float> q, int phase)
        {
            if (phase == 0) { beginP (proc.apvts, xId); beginP (proc.apvts, yId); }
            const float u = jlimit (0.0f, 1.0f, (q.x - area.getX()) / area.getWidth()), v = jlimit (0.0f, 1.0f, 1.0f - (q.y - area.getY()) / area.getHeight());
            auto* py = proc.apvts.getParameter (yId);
            setP (proc.apvts, xId, jmap (u, x0, x1));
            if (py != nullptr) py->setValueNotifyingHost (v);
            if (phase == 2) { endP (proc.apvts, xId); endP (proc.apvts, yId); }
        };
    };
    const Rectangle<float> glyphBox (10.0f, 10.0f, 200.0f, 116.0f);
    rail.onGlyph    = xy ("moisture", "pressure", 0.0f, 1.0f, glyphBox);
    spindle.onGlyph = xy ("driftrate", "drift", 0.02f, 4.0f, glyphBox);
    casing.onGlyph  = xy ("thickness", "case", 0.0f, 1.0f, glyphBox);
    jacks.onGlyph   = xy ("pluckpos", "quill", 0.04f, 0.5f, glyphBox);
    comb.onGlyph    = xy ("tinehard", "comblvl", 0.0f, 1.0f, glyphBox);
    pipes.onGlyph   = xy ("pipereg", "pipeflue", 0.0f, 2.0f, glyphBox);
    noise.onGlyph   = xy ("actvar", "actlvl", 0.0f, 1.0f, glyphBox);
    room.onGlyph    = xy ("echotime", "echo", 40.0f, 1500.0f, { 10.0f, 6.0f, 200.0f, 70.0f });
    sand.onGlyph    = xy ("scatter", "sand", 0.0f, 1.0f, glyphBox);
    pendulum.onGlyph = xy ("pendrate", "pendamt", 0.1f, 4.0f, glyphBox);
    orrery.onGlyph  = xy ("orryear", "orramt", 2.0f, 240.0f, glyphBox);
    drone.onGlyph   = xy ("dronenote", "dronelvl", 0.0f, 11.0f, glyphBox);

    setWantsKeyboardFocus (false);
    std::vector<Component*> focusless { &content, &header, &glass, &body };
    for (auto* m : allModules()) focusless.push_back (m);
    for (Component* c : focusless)
    {
        c->setWantsKeyboardFocus (false);
        c->setMouseClickGrabsKeyboardFocus (false);
    }
    lastStrict = p.param ("strict") > 0.5f;

    setResizable (true, true);
    setResizeLimits (baseW * 3 / 4, baseH * 3 / 4, baseW * 2, baseH * 2);
    if (auto* c = getConstrainer()) c->setFixedAspectRatio ((double) baseW / baseH);
    setSize (baseW, baseH);
    helpLine.setFont (sans (10.5f));
    helpLine.setColour (Label::textColourId, col::raisedLo);
    helpLine.setJustificationType (Justification::centredLeft);
    helpLine.setInterceptsMouseClicks (false, false);
    content.addAndMakeVisible (helpLine);
    // Compact view: the header and the Armonica alone
    header.onCompact = [this] (bool c)
    {
        const int h = c ? 408 : baseH;
        setResizeLimits (baseW * 3 / 4, h * 3 / 4, baseW * 2, h * 2);
        if (auto* k = getConstrainer()) k->setFixedAspectRatio ((double) baseW / h);
        setSize (getWidth(), getWidth() * h / baseW);
    };
    header.onUndo = [this] { undo(); };
    header.onRedo = [this] { redo(); };
    header.canUndo = [this] { return histPos > 0; };
    header.canRedo = [this] { return histPos + 1 < (int) history.size(); };
    history.push_back (settingsNow());
    histPos = 0;
    addMouseListener (this, true);   // every click anywhere marks a possible change to record
    startTimerHz (30);
}

void HyaloEditor::mouseDown (const MouseEvent&) { touched = true; touchedAt = time; }

std::vector<float> HyaloEditor::settingsNow() const
{
    std::vector<float> v;
    for (auto* p : proc.getParameters()) v.push_back (p->getValue());
    return v;
}

void HyaloEditor::recordIfChanged()
{
    auto now = settingsNow();
    const auto& last = history[(size_t) histPos];
    bool differs = now.size() != last.size();
    for (size_t i = 0; ! differs && i < now.size(); ++i) differs = std::abs (now[i] - last[i]) > 1.0e-5f;
    if (differs)
    {
        history.resize ((size_t) histPos + 1);
        history.push_back (std::move (now));
        if (history.size() > 200) history.erase (history.begin());
        histPos = (int) history.size() - 1;
        touched = false;
    }
    else if (time - touchedAt > 10.0f) touched = false;   // a click that changed nothing
}

void HyaloEditor::restoreSettings (const std::vector<float>& v)
{
    auto params = proc.getParameters();
    for (size_t i = 0; i < v.size() && i < (size_t) params.size(); ++i)
        if (std::abs (params[(int) i]->getValue() - v[i]) > 1.0e-6f)
        {
            params[(int) i]->beginChangeGesture();
            params[(int) i]->setValueNotifyingHost (v[i]);
            params[(int) i]->endChangeGesture();
        }
    touched = false;
}

HyaloEditor::~HyaloEditor() { stopTimer(); }

void HyaloEditor::paint (Graphics& g) { g.fillAll (col::bg); }

void HyaloEditor::applySectionColours()
{
    Module* pages[3][5] = { { &rail, &spindle, &barrels, &ark, &casing }, { &jacks, &comb, &pipes, &noise, &room }, { &sand, &pendulum, &orrery, &drone, &search } };
    for (auto& pg : pages) for (int c = 0; c < 5; ++c) { pg[c]->accent = schemeSection (c); for (auto& r : pg[c]->rows) r->setAccent (pg[c]->accent); }
    for (auto* c : allModules()) c->repaint();
    header.repaint(); glass.repaint(); body.repaint(); repaint();
}

void HyaloEditor::resized()
{
    content.setBounds (0, 0, baseW, baseH);
    content.setTransform (AffineTransform::scale ((float) getWidth() / (float) baseW));

    auto r = Rectangle<int> (0, 0, baseW, baseH);
    header.setBounds (r.removeFromTop (48));
    r = r.reduced (16, 0).withTrimmedBottom (16);
    r.removeFromTop (12);
    auto top = r.removeFromTop (336);
    auto glassPanel = top.removeFromLeft (780);
    glass.setBounds (glassPanel);
    top.removeFromLeft (12);
    body.setBounds (top);
    r.removeFromTop (12);
    auto place = [r] (std::initializer_list<Module*> row)
    {
        auto area = r;
        const int n = (int) row.size(), w = (area.getWidth() - 12 * (n - 1)) / n;
        for (Module* m : row) { m->setBounds (area.removeFromLeft (w)); area.removeFromLeft (12); }
    };
    place ({ &rail, &spindle, &barrels, &ark, &casing });
    place ({ &jacks, &comb, &pipes, &noise, &room });
    place ({ &sand, &pendulum, &orrery, &drone, &search });
    helpLine.setBounds (16, baseH - 17, baseW - 32, 16);
    showPage (header.page);
}

std::vector<Module*> HyaloEditor::allModules()
{
    return { &rail, &spindle, &barrels, &ark, &casing, &jacks, &comb, &pipes, &noise, &room, &sand, &pendulum, &orrery, &drone, &search };
}

void HyaloEditor::showPage (int pg)
{
    for (Module* m : { &rail, &spindle, &barrels, &ark, &casing })  m->setVisible (pg == 0);
    for (Module* m : { &jacks, &comb, &pipes, &noise, &room })      m->setVisible (pg == 1);
    for (Module* m : { &sand, &pendulum, &orrery, &drone, &search }) m->setVisible (pg == 2);
}

void HyaloEditor::timerCallback()
{
    time += 1.0f / 30.0f;
    {
        String help;
        for (auto* comp = Desktop::getInstance().getMainMouseSource().getComponentUnderMouse(); comp != nullptr; comp = comp->getParentComponent())
            if (auto* row = dynamic_cast<Row*> (comp)) { help = helpFor (row->getParamId()); break; }
        if (help != helpLine.getText()) helpLine.setText (help, dontSendNotification);
    }
    if (touched && ! ModifierKeys::currentModifiers.isAnyMouseButtonDown() && time - touchedAt > 0.25f
        && std::fmod (time, 0.25f) < 1.0f / 30.0f)
        recordIfChanged();
    glass.time = time;
    glass.repaint();
    spindle.repaint();
    barrels.repaint();
    ark.repaint();
    rail.repaint();
    body.repaint();
    casing.repaint();
    for (Module* m : { &sand, &pendulum, &orrery, &drone, &search }) if (m->isVisible()) m->repaint();
    jacks.repaint();
    comb.repaint();
    pipes.repaint();
    noise.repaint();
    room.repaint();
    for (Module* m : { &rail, &spindle, &casing, &jacks, &comb, &pipes, &noise, &room, &sand, &pendulum, &orrery, &drone, &search, &barrels, &ark })
        for (auto& r : m->rows) r->refreshActive();
    for (auto& r : body.rows) r->refreshActive();
    if (barrels.segmented != nullptr && barrels.segmented->selected != roundToInt (proc.param ("seqmode")))
        barrels.segmented->selected = roundToInt (proc.param ("seqmode"));
    const bool strict = proc.param ("strict") > 0.5f;
    if (strict != lastStrict) { lastStrict = strict; proc.setArkText (ark.field->getText()); }
    header.repaint (header.getWidth() - 120, 0, 120, header.getHeight());
}
