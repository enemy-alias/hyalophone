#include "PluginEditor.h"
#include "BinaryData.h"

using namespace juce;

//==============================================================================
// shared drawing
namespace hy
{
    Colour rimColour (int midiNote)
    {
        // Franklin (1762): C red, D orange, E yellow, F green, G blue, A indigo, B purple; semitones white
        static const uint32 c[12] = { 0xffc8553d, 0xffe9e6df, 0xffd08a3c, 0xffe9e6df, 0xffd9b84a, 0xff5e9c78,
                                      0xffe9e6df, 0xff5576b8, 0xffe9e6df, 0xff6a5fa8, 0xffe9e6df, 0xff9a6aa6 };
        return Colour (c[((midiNote % 12) + 12) % 12]);
    }

    static Typeface::Ptr face (int which)
    {
        static Typeface::Ptr r = Typeface::createSystemTypefaceFor (BinaryData::B612Regular_ttf, BinaryData::B612Regular_ttfSize);
        static Typeface::Ptr b = Typeface::createSystemTypefaceFor (BinaryData::B612Bold_ttf, BinaryData::B612Bold_ttfSize);
        static Typeface::Ptr m = Typeface::createSystemTypefaceFor (BinaryData::B612MonoRegular_ttf, BinaryData::B612MonoRegular_ttfSize);
        return which == 0 ? r : which == 1 ? b : m;
    }

    Font sans (float h, bool bold) { return Font (FontOptions (face (bold ? 1 : 0)).withHeight (h)); }
    Font mono (float h)            { return Font (FontOptions (face (2)).withHeight (h)); }

    void drawRaised (Graphics& g, Rectangle<float> r)
    {
        Path p; p.addRoundedRectangle (r, 6.0f);
        DropShadow (Colours::black.withAlpha (0.55f), 16, { 0, 6 }).drawForPath (g, p);
        g.setGradientFill (ColourGradient (col::raisedHi, r.getX(), r.getY(), col::raisedLo, r.getX(), r.getBottom(), false));
        g.fillPath (p);
        g.setColour (col::edge);
        g.strokePath (p, PathStrokeType (1.0f));
        g.setColour (Colours::white.withAlpha (0.07f));
        g.drawHorizontalLine ((int) r.getY() + 1, r.getX() + 5.0f, r.getRight() - 5.0f);
    }

    void drawWell (Graphics& g, Rectangle<float> r)
    {
        Path p; p.addRoundedRectangle (r, 4.0f);
        g.setColour (Colours::white.withAlpha (0.06f));
        g.drawHorizontalLine ((int) r.getBottom(), r.getX() + 4.0f, r.getRight() - 4.0f);
        g.setColour (col::well);
        g.fillPath (p);
        Graphics::ScopedSaveState s (g);
        g.reduceClipRegion (p);
        g.setGradientFill (ColourGradient (Colours::black.withAlpha (0.85f), r.getX(), r.getY(),
                                           Colours::transparentBlack, r.getX(), r.getY() + 7.0f, false));
        g.fillRect (r.withHeight (7.0f));
        g.setColour (Colours::black.withAlpha (0.6f));
        g.strokePath (p, PathStrokeType (1.0f));
    }

    float centsFor (int note, int temperament, int homeKey)
    {
        // cents from equal temperament with A fixed; tables indexed from the home key
        static const float t[4][12] = {
            { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
            { 10.26f, 0.49f, 3.42f, 4.40f, -3.42f, 8.31f, 0.49f, 6.84f, 2.44f, 0.0f, 6.35f, -1.47f },
            { 11.73f, 1.96f, 3.91f, 5.87f, 1.96f, 9.78f, 0.0f, 7.82f, 3.91f, 0.0f, 7.82f, 3.91f },
            { 10.26f, -13.69f, 3.42f, -20.53f, -3.42f, -27.37f, -10.26f, 6.84f, -17.11f, 0.0f, -23.95f, -6.84f } };
        const int pc = (((note - homeKey) % 12) + 12) % 12;
        return t[jlimit (0, 3, temperament)][pc];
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
        const float cy = (float) y + (float) h * 0.5f;
        const float x0 = (float) x + 5.0f, x1 = (float) (x + w) - 5.0f;
        auto track = Rectangle<float> (x0, cy - 2.0f, x1 - x0, 4.0f);
        g.setColour (Colours::white.withAlpha (0.06f));
        g.fillRoundedRectangle (track.translated (0, 1.0f), 2.0f);
        g.setColour (Colour (0xff0b0b0a));
        g.fillRoundedRectangle (track, 2.0f);
        const float px = jlimit (x0, x1, pos);
        g.setColour (s.isEnabled() ? col::mid : col::faint);
        g.fillRoundedRectangle (track.withRight (px), 2.0f);

        auto thumb = Rectangle<float> (px - 5.0f, cy - 9.0f, 10.0f, 18.0f);
        Path tp; tp.addRoundedRectangle (thumb, 2.0f);
        DropShadow (Colours::black.withAlpha (0.6f), 4, { 0, 3 }).drawForPath (g, tp);
        g.setGradientFill (ColourGradient (Colour (0xffece8de), thumb.getX(), thumb.getY(),
                                           Colour (0xffb7b1a4), thumb.getX(), thumb.getBottom(), false));
        g.fillPath (tp);
        g.setColour (col::edge); g.strokePath (tp, PathStrokeType (1.0f));
        g.setColour (Colours::white); g.drawHorizontalLine ((int) thumb.getY() + 1, thumb.getX() + 2, thumb.getRight() - 2);
        g.setColour (col::mid); g.fillRoundedRectangle (px - 1.0f, cy - 4.0f, 2.0f, 8.0f, 1.0f);
    }

    //==========================================================================
    Row::Row (AudioProcessorValueTreeState& apvts, const String& id, const String& l)
        : label (l), paramId (id)
    {
        param = apvts.getParameter (id);
        slider.setSliderStyle (Slider::LinearHorizontal);
        slider.setTextBoxStyle (Slider::NoTextBox, false, 0, 0);
        slider.setLookAndFeel (&look);
        slider.setMouseDragSensitivity (300);
        slider.setVelocityBasedMode (false);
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
        slider.setTextBoxStyle (Slider::NoTextBox, false, 0, 0);
        slider.setLookAndFeel (&look);
        slider.setRange (0.0, 1.0);
        slider.setValue (value01, dontSendNotification);
        slider.setEnabled (false);
        addAndMakeVisible (slider);
        setAlpha (0.45f);
    }

    Row::~Row() { attachment.reset(); slider.setLookAndFeel (nullptr); }

    void Row::resized()
    {
        slider.setBounds (getLocalBounds().withTrimmedLeft (labelWidth).withTrimmedRight (valueWidth + 4));
    }

    void Row::paint (Graphics& g)
    {
        auto r = getLocalBounds().toFloat();
        hy::label (g, label, r.withWidth ((float) labelWidth), Justification::centredLeft, col::label, sans (11.0f));
        String v = staticValue;
        if (param != nullptr)
        {
            const float x = (float) slider.getValue();
            if (paramId == "temper" || paramId == "homekey") v = param->getCurrentValueAsText();
            else if (paramId == "morph") v = String (x, 2);
            else if (paramId == "attack") v = String (x, x < 0.1f ? 3 : 2);
            else v = String (x, x >= 10.0f ? 1 : 2);
        }
        hy::label (g, v, r.removeFromRight ((float) valueWidth), Justification::centredRight, col::text, mono (11.0f));
    }

    //==========================================================================
    Segmented::Segmented (StringArray i, int sel) : selected (sel), items (std::move (i)) {}

    void Segmented::paint (Graphics& g)
    {
        auto r = getLocalBounds().toFloat();
        drawWell (g, r);
        const float w = (r.getWidth() - 4.0f) / (float) items.size();
        for (int i = 0; i < items.size(); ++i)
        {
            auto b = Rectangle<float> (r.getX() + 2.0f + w * (float) i, r.getY() + 2.0f, w - 2.0f, r.getHeight() - 4.0f);
            if (i == selected)
            {
                g.setGradientFill (ColourGradient (Colour (0xffece8de), b.getX(), b.getY(), Colour (0xffc9c3b7), b.getX(), b.getBottom(), false));
                g.fillRoundedRectangle (b, 3.0f);
            }
            hy::label (g, items[i], b, Justification::centred, i == selected ? Colour (0xff16161a) : col::mid, sans (11.0f));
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

static std::vector<float> partialRatios (const HyaloProcessor& p, int count)
{
    const float morph = p.param ("morph"), thick = p.param ("thickness"), pres = p.param ("pressure");
    const float chl = p.param ("chladni"), pex = p.param ("chexp");
    static const float merc[8] = { 1.0f, 1.59f, 2.14f, 2.30f, 2.65f, 2.92f, 3.16f, 3.50f };
    float w[4];
    for (int i = 0; i < 4; ++i) w[i] = jmax (0.0f, 1.0f - std::abs (morph - (float) i));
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
    label (g, "GLASS", { 12, 0, 80, 30 }, Justification::centredLeft, col::text, sans (11.0f, true).withExtraKerningFactor (0.14f));
    label (g, String (sounding) + " of 6 voices", { 76, 0, 160, 30 }, Justification::centredLeft, col::mid, sans (11.0f));
    Graphics::ScopedSaveState save (g);
    g.reduceClipRegion (wellR.toNearestInt());
    g.setOrigin (wellR.getTopLeft().toInt());
    auto r = wellR.withPosition (0, 0);
    const Point<float> c (190.0f, r.getCentreY());
    const int temper = roundToInt (proc.param ("temper")), home = roundToInt (proc.param ("homekey"));

    g.setColour (col::faint);
    for (int n = 52; n <= 88; n += 2)
        g.strokePath (circle (c, rimRadius (n)), PathStrokeType (0.75f));

    struct V { int note; float level; };
    std::vector<V> vs;
    for (size_t i = 0; i < HyaloProcessor::numVoices; ++i)
    {
        const int n = proc.uiNote[i].load();
        if (n >= 0) vs.push_back ({ n, proc.uiLevel[i].load() });
    }
    std::sort (vs.begin(), vs.end(), [] (const V& a, const V& b) { return a.note < b.note; });

    const float grit = proc.param ("grit");
    for (size_t i = 0; i < vs.size(); ++i)
    {
        const auto& v = vs[i];
        const float R = rimRadius (v.note), lv = jlimit (0.0f, 1.0f, v.level * 6.0f);
        const float a = 0.012f + 0.05f * lv, ph = -1.55f + 0.08f * std::sin (time * 0.9f + (float) i * 1.7f);
        const auto colour = rimColour (v.note);
        auto rim = [&] (float amp, float k, float phase)
        {
            Path p;
            for (int s = 0; s <= 180; ++s)
            {
                const float t = (float) s / 180.0f * MathConstants<float>::twoPi;
                const float rr = R * (1.0f + amp * std::cos (k * (t - phase)));
                const Point<float> q (c.x + rr * std::cos (t), c.y + rr * std::sin (t));
                if (s == 0) p.startNewSubPath (q); else p.lineTo (q);
            }
            p.closeSubPath();
            return p;
        };
        g.setColour (colour.withAlpha (0.35f));
        g.strokePath (rim (a * (0.4f + grit), 3.0f, ph + 0.3f), PathStrokeType (0.9f));
        g.setColour (colour.withAlpha (0.45f + 0.55f * lv));
        g.strokePath (rim (a, 2.0f, ph), PathStrokeType (1.5f));
        const float rr = R * (1.0f + a);
        g.setColour (colour);
        g.fillPath (circle ({ c.x + rr * std::cos (ph), c.y + rr * std::sin (ph) }, 3.2f));
    }
    g.setColour (col::mid);
    g.strokePath (circle (c, 9.0f), PathStrokeType (1.25f));
    g.fillPath (circle (c, 2.5f));

    // note table
    const float tx = 380.0f;
    auto head = sans (9.0f).withExtraKerningFactor (0.12f);
    label (g, "NOTE", { tx, 18, 60, 12 }, Justification::centredLeft, col::mid, head);
    label (g, "HZ", { tx + 60, 18, 60, 12 }, Justification::centredRight, col::mid, head);
    label (g, "CENTS", { tx + 130, 18, 60, 12 }, Justification::centredRight, col::mid, head);
    label (g, "LEVEL", { tx + 200, 18, 60, 12 }, Justification::centredRight, col::mid, head);
    g.setColour (col::faint); g.drawHorizontalLine (36, tx, tx + 360.0f);
    static const char* names[12] = { "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B" };
    if (vs.empty())
        label (g, "Play a note.", { tx, 46, 200, 14 }, Justification::centredLeft, col::mid, sans (11.0f));
    for (size_t i = 0; i < vs.size(); ++i)
    {
        const auto& v = vs[i];
        const float y = 44.0f + 22.0f * (float) i, cents = centsFor (v.note, temper, home);
        const double hz = 440.0 * std::pow (2.0, (v.note - 69) / 12.0 + cents / 1200.0);
        g.setColour (rimColour (v.note)); g.fillPath (circle ({ tx + 4, y + 7 }, 4.0f));
        label (g, String (names[v.note % 12]) + String (v.note / 12 - 1), { tx + 14, y, 50, 14 }, Justification::centredLeft, col::text, mono (11.0f));
        label (g, String (hz, 2), { tx + 60, y, 60, 14 }, Justification::centredRight, col::text, mono (11.0f));
        label (g, (cents >= 0 ? "+" : "") + String (cents, 1), { tx + 130, y, 60, 14 }, Justification::centredRight, col::text, mono (11.0f));
        g.setColour (col::faint); g.fillRect (tx + 210.0f, y + 5.5f, 50.0f, 3.0f);
        g.setColour (col::mid);   g.fillRect (tx + 210.0f, y + 5.5f, 50.0f * jlimit (0.0f, 1.0f, v.level * 6.0f), 3.0f);
    }

    // partials, log frequency 100 Hz to 8 kHz
    const float lx0 = tx, lx1 = tx + 360.0f, ly0 = r.getBottom() - 34.0f;
    auto lx = [&] (double hz) { return lx0 + (lx1 - lx0) * (float) (std::log (hz / 100.0) / std::log (80.0)); };
    label (g, "PARTIALS", { tx, ly0 - 92, 100, 12 }, Justification::centredLeft, col::mid, head);
    g.setColour (col::faint); g.drawHorizontalLine ((int) ly0, lx0, lx1);
    for (int hz : { 100, 200, 500, 1000, 2000, 5000 })
    {
        g.setColour (col::faint); g.drawVerticalLine ((int) lx (hz), ly0, ly0 + 4);
        label (g, hz >= 1000 ? String (hz / 1000) + "k" : String (hz), { lx (hz) - 20, ly0 + 6, 40, 12 }, Justification::centred, col::mid, mono (9.0f));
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

//==============================================================================
static double besselJ (int nu, double x)
{
    double fct = 1; for (int q = 1; q <= nu; ++q) fct *= q;
    double term = std::pow (x / 2, nu) / fct, s = 0;
    for (int k = 0; k < 40; ++k) { if (k > 0) term *= -(x * x / 4) / (k * (k + nu)); s += term; }
    return s;
}

BodyPanel::BodyPanel (HyaloProcessor& p)
    : proc (p), material (p.apvts, "morph", "Material")
{
    addAndMakeVisible (material);
    material.setColumns (70, 40);
    for (auto [id, l] : { std::pair<const char*, const char*> { "chladni", "Chladni" }, { "chexp", "Exponent" },
                          { "thickness", "Thickness" }, { "stiffness", "Stiffness" } })
    {
        rows.push_back (std::make_unique<Row> (p.apvts, id, l));
        rows.back()->setColumns (66, 38);
        addAndMakeVisible (*rows.back());
    }

    // Chladni sand figure: three nodal diameters, one nodal circle; sand settles where the plate is still
    Random rnd (11);
    const double kz = 9.761;
    auto U = [kz] (double a, double b) { return besselJ (3, kz * std::sqrt (a * a + b * b)) * std::cos (3 * std::atan2 (b, a)); };
    for (int i = 0; i < 40000 && sand.size() < 900; ++i)
    {
        const double x = 2 * rnd.nextDouble() - 1, y = 2 * rnd.nextDouble() - 1;
        if (x * x + y * y > 0.985) continue;
        const double e = 1e-3, u = U (x, y);
        const double gx = (U (x + e, y) - U (x - e, y)) / (2 * e), gy = (U (x, y + e) - U (x, y - e)) / (2 * e);
        if (std::abs (u) / (std::hypot (gx, gy) + 1e-9) < 0.016 * (0.4 + 0.6 * rnd.nextDouble()))
        {
            sand.push_back ({ (float) x, (float) y });
            sandSize.push_back (0.45f + 0.4f * rnd.nextFloat());
        }
    }
}

void BodyPanel::resized()
{
    auto r = getLocalBounds().reduced (10, 0);
    r.removeFromTop (30);
    tileArea = r.removeFromTop (92).toFloat();
    material.setBounds (r.removeFromTop (30).reduced (2, 0));
    r.removeFromTop (4);
    auto lower = r.removeFromTop (150);
    chladniArea = lower.removeFromLeft (132).withHeight (132).toFloat();
    lower.removeFromLeft (12);
    for (auto& row : rows) row->setBounds (lower.removeFromTop (30));
}

void BodyPanel::paint (Graphics& g)
{
    drawRaised (g, getLocalBounds().toFloat());
    label (g, "BODY", { 12, 0, 200, 30 }, Justification::centredLeft, col::text, sans (11.0f, true).withExtraKerningFactor (0.14f));

    const float morph = proc.param ("morph");
    const float w = (tileArea.getWidth() - 24.0f) / 4.0f;
    static const char* names[4] = { "Glass", "Mercury", "Spring", "Free reed" };
    for (int i = 0; i < 4; ++i)
    {
        auto t = Rectangle<float> (tileArea.getX() + (w + 8.0f) * (float) i, tileArea.getY(), w, 70.0f);
        drawWell (g, t);
        const float wt = jmax (0.0f, 1.0f - std::abs (morph - (float) i)), op = jmax (0.22f, wt);
        const auto c = t.getCentre();
        g.setColour (col::ink.withAlpha (op));
        if (i == 0)
        {
            g.setColour (col::faint); g.strokePath (circle (c, 24.0f), PathStrokeType (1.0f));
            Path p;
            for (int s = 0; s <= 120; ++s)
            {
                const float th = (float) s / 120.0f * MathConstants<float>::twoPi, rr = 24.0f * (1.0f + 0.14f * std::cos (2.0f * (th + 0.5f)));
                const Point<float> q (c.x + rr * std::cos (th), c.y + rr * std::sin (th));
                if (s == 0) p.startNewSubPath (q); else p.lineTo (q);
            }
            g.setColour (col::ink.withAlpha (op)); g.strokePath (p, PathStrokeType (1.25f));
        }
        else if (i == 1)
        {
            for (float z : { 2.405f, 5.520f, 8.654f }) g.strokePath (circle (c, 24.0f * z / 8.654f), PathStrokeType (1.25f));
        }
        else if (i == 2)
        {
            Path front, back;
            for (int k = 0; k < 7; ++k)
                for (int h = 0; h < 2; ++h)
                {
                    Path& p = h ? back : front;
                    for (int s = 0; s <= 24; ++s)
                    {
                        const float u = (float) k + (float) h * 0.5f + (float) s / 48.0f, th = u * MathConstants<float>::twoPi;
                        const Point<float> q (c.x - 32.0f + u * 9.0f + 3.0f * std::sin (th), c.y - 16.0f * std::cos (th));
                        if (s == 0) p.startNewSubPath (q); else p.lineTo (q);
                    }
                }
            g.setColour (col::ink.withAlpha (op * 0.45f)); g.strokePath (back, PathStrokeType (0.9f));
            g.setColour (col::ink.withAlpha (op));         g.strokePath (front, PathStrokeType (1.25f));
        }
        else
        {
            g.drawRect (Rectangle<float> (c.x - 32.0f, c.y - 7.0f, 64.0f, 14.0f), 1.1f);
            Path tongue; tongue.startNewSubPath (c.x - 28.0f, c.y); tongue.lineTo (c.x + 12.0f, c.y);
            tongue.quadraticTo (c.x + 22.0f, c.y, c.x + 28.0f, c.y - 6.0f);
            g.strokePath (tongue, PathStrokeType (1.25f));
        }
        label (g, names[i], { t.getX(), t.getBottom() + 4.0f, t.getWidth(), 14.0f }, Justification::centred,
               wt > 0.3f ? col::text : col::mid, sans (11.0f));
    }

    drawWell (g, chladniArea);
    const auto cc = chladniArea.getCentre();
    g.setColour (col::faint); g.strokePath (circle (cc, 60.0f), PathStrokeType (1.0f));
    const float chl = proc.param ("chladni");
    g.setColour (col::ink.withAlpha (0.45f + 0.55f * chl));
    for (size_t i = 0; i < sand.size(); ++i)
        g.fillEllipse (cc.x + 58.0f * sand[i].x - sandSize[i], cc.y + 58.0f * sand[i].y - sandSize[i], 2 * sandSize[i], 2 * sandSize[i]);
    label (g, "n 3, m 1", { chladniArea.getX(), chladniArea.getBottom() + 4.0f, 132.0f, 14.0f }, Justification::centredLeft, col::mid, mono (10.0f));
}

//==============================================================================
Module::Module (const String& t, bool isOn) : on (isOn), title (t) {}

Row& Module::addRow (std::unique_ptr<Row> row)
{
    row->setColumns (64, 40);
    addAndMakeVisible (*row);
    rows.push_back (std::move (row));
    return *rows.back();
}

void Module::resized()
{
    auto r = getLocalBounds().reduced (10, 0);
    r.removeFromTop (30);
    glyphArea = r.removeFromTop (136).toFloat();
    if (segmented) { r.removeFromTop (10); segmented->setBounds (r.removeFromTop (26)); }
    if (field)     { r.removeFromTop (10); field->setBounds (r.removeFromTop (28)); }
    r.removeFromTop (6);
    r.reduce (2, 0);
    for (auto& row : rows) row->setBounds (r.removeFromTop (30));
}

void Module::paint (Graphics& g)
{
    drawRaised (g, getLocalBounds().toFloat());
    label (g, title.toUpperCase(), { 12, 0, 200, 30 }, Justification::centredLeft, col::text, sans (11.0f, true).withExtraKerningFactor (0.14f));
    const Point<float> pc ((float) getWidth() - 19.0f, 15.0f);
    g.setColour (on ? col::text : col::mid);
    g.strokePath (circle (pc, 6.25f), PathStrokeType (1.5f));
    if (on) { g.setColour (col::text.withAlpha (0.18f)); g.fillPath (circle (pc, 9.0f)); }

    drawWell (g, glyphArea);
    if (drawGlyph)
    {
        Graphics::ScopedSaveState s (g);
        g.reduceClipRegion (glyphArea.toNearestInt());
        g.setOrigin (glyphArea.getTopLeft().toInt());
        drawGlyph (g, glyphArea.withPosition (0, 0));
    }
}

//==============================================================================
HeaderBar::HeaderBar (HyaloProcessor& p) : proc (p)
{
    proc.apvts.addParameterListener ("temper", this);
    proc.apvts.addParameterListener ("homekey", this);
}

HeaderBar::~HeaderBar()
{
    proc.apvts.removeParameterListener ("temper", this);
    proc.apvts.removeParameterListener ("homekey", this);
}

void HeaderBar::parameterChanged (const String&, float)
{
    MessageManager::callAsync ([sp = SafePointer<HeaderBar> (this)] { if (sp) sp->repaint(); });
}

void HeaderBar::resized()
{
    const int cy = 10, h = 28;
    presetBox = { getWidth() / 2 - 230, cy, 330, h };
    prevArrow = presetBox.withWidth (24);
    nextArrow = presetBox.withLeft (presetBox.getRight() - 24);
    meterBox  = { getWidth() - 16 - 96, cy, 96, h };
    abBox     = { meterBox.getX() - 14 - 112, cy, 112, h };
    tuningBox = { abBox.getX() - 14 - 200, cy, 200, h };
}

void HeaderBar::paint (Graphics& g)
{
    g.setColour (col::edge); g.drawHorizontalLine (getHeight() - 1, 0, (float) getWidth());
    label (g, "HYALOPHONE", { 16, 0, 260, (float) getHeight() }, Justification::centredLeft, col::text, sans (14.0f, true).withExtraKerningFactor (0.32f));

    drawWell (g, presetBox.toFloat());
    label (g, "<", prevArrow.toFloat(), Justification::centred, col::mid, mono (12.0f));
    label (g, ">", nextArrow.toFloat(), Justification::centred, col::mid, mono (12.0f));
    const int prog = proc.getCurrentProgram();
    label (g, String (prog + 1).paddedLeft ('0', 2), presetBox.toFloat().withTrimmedLeft (28).withWidth (24), Justification::centredLeft, col::mid, mono (11.0f));
    label (g, proc.getProgramName (prog), presetBox.toFloat().withTrimmedLeft (56).withTrimmedRight (28), Justification::centredLeft, col::text, sans (12.0f));

    drawWell (g, tuningBox.toFloat());
    static const char* keys[12] = { "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B" };
    static const char* temps[4] = { "Equal", "Kirnberger III", "Werckmeister III", "Meantone 1/4" };
    const int t = roundToInt (proc.param ("temper")), k = roundToInt (proc.param ("homekey"));
    label (g, "Tuning  " + String (temps[jlimit (0, 3, t)]) + (t == 0 ? String() : "  on " + String (keys[jlimit (0, 11, k)])),
           tuningBox.toFloat().reduced (10, 0), Justification::centredLeft, col::text, sans (11.0f));

    drawWell (g, abBox.toFloat());
    const float w = (float) (abBox.getWidth() - 4) / 3.0f;
    static const char* ab[3] = { "A", "B", "A>B" };
    for (int i = 0; i < 3; ++i)
    {
        auto b = Rectangle<float> ((float) abBox.getX() + 2.0f + w * (float) i, (float) abBox.getY() + 2.0f, w - 2.0f, (float) abBox.getHeight() - 4.0f);
        const bool sel = i == proc.abSlot;
        if (sel)
        {
            g.setGradientFill (ColourGradient (Colour (0xffece8de), b.getX(), b.getY(), Colour (0xffc9c3b7), b.getX(), b.getBottom(), false));
            g.fillRoundedRectangle (b, 3.0f);
        }
        label (g, ab[i], b, Justification::centred, sel ? Colour (0xff16161a) : col::mid, sans (11.0f));
    }

    const float pl = jlimit (0.0f, 1.0f, proc.uiPeakL.load()), pr = jlimit (0.0f, 1.0f, proc.uiPeakR.load());
    auto toW = [] (float pk) { return jlimit (0.0f, 1.0f, (Decibels::gainToDecibels (pk, -60.0f) + 60.0f) / 60.0f); };
    auto m = meterBox.toFloat();
    for (int i = 0; i < 2; ++i)
    {
        auto bar = Rectangle<float> (m.getX(), m.getCentreY() - 6.0f + 8.0f * (float) i, m.getWidth(), 4.0f);
        g.setColour (Colour (0xff0b0b0a)); g.fillRoundedRectangle (bar, 2.0f);
        g.setColour (col::text); g.fillRoundedRectangle (bar.withWidth (bar.getWidth() * toW (i ? pr : pl)), 2.0f);
    }
}

void HeaderBar::mouseDown (const MouseEvent& e)
{
    const auto pos = e.getPosition();
    const int n = proc.getNumPrograms();
    if (prevArrow.contains (pos)) { proc.setCurrentProgram ((proc.getCurrentProgram() + n - 1) % n); repaint(); }
    else if (nextArrow.contains (pos)) { proc.setCurrentProgram ((proc.getCurrentProgram() + 1) % n); repaint(); }
    else if (presetBox.contains (pos))
    {
        PopupMenu m;
        for (int i = 0; i < n; ++i) m.addItem (i + 1, String (i + 1).paddedLeft ('0', 2) + "  " + proc.getProgramName (i), true, i == proc.getCurrentProgram());
        m.showMenuAsync (PopupMenu::Options().withTargetScreenArea (localAreaToGlobal (presetBox)),
                         [sp = SafePointer<HeaderBar> (this)] (int r) { if (sp && r > 0) { sp->proc.setCurrentProgram (r - 1); sp->repaint(); } });
    }
    else if (tuningBox.contains (pos))
    {
        PopupMenu m, keys;
        static const char* temps[4] = { "Equal", "Kirnberger III (1779)", "Werckmeister III (1691)", "Quarter-comma meantone" };
        static const char* kn[12] = { "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B" };
        const int t = roundToInt (proc.param ("temper")), k = roundToInt (proc.param ("homekey"));
        for (int i = 0; i < 4; ++i) m.addItem (1 + i, temps[i], true, i == t);
        for (int i = 0; i < 12; ++i) keys.addItem (100 + i, kn[i], true, i == k);
        m.addSeparator();
        m.addSubMenu ("Home key", keys);
        m.showMenuAsync (PopupMenu::Options().withTargetScreenArea (localAreaToGlobal (tuningBox)),
            [sp = SafePointer<HeaderBar> (this)] (int r)
            {
                if (! sp || r <= 0) return;
                auto set = [&] (const char* id, float v) { if (auto* p = sp->proc.apvts.getParameter (id)) p->setValueNotifyingHost (p->convertTo0to1 (v)); };
                if (r >= 100) set ("homekey", (float) (r - 100)); else set ("temper", (float) (r - 1));
                sp->repaint();
            });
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
      rail ("Rail", true), spindle ("Spindle", true), barrels ("Barrels", false), ark ("Ark", false), casing ("Case", true)
{
    addAndMakeVisible (content);
    for (Component* c : { (Component*) &header, (Component*) &body, (Component*) &rail, (Component*) &spindle,
                          (Component*) &barrels, (Component*) &ark, (Component*) &casing })
        content.addAndMakeVisible (c);
    content.addAndMakeVisible (glass);

    auto& apvts = p.apvts;
    for (auto [id, l] : { std::pair<const char*, const char*> { "pressure", "Pressure" }, { "moisture", "Moisture" }, { "grit", "Grit" },
                          { "bowspeed", "Speed" }, { "attack", "Attack" }, { "release", "Release" } })
        rail.addRow (std::make_unique<Row> (apvts, id, l));
    for (auto [id, l] : { std::pair<const char*, const char*> { "resonance", "Resonance" }, { "drift", "Drift" }, { "driftrate", "Rate" }, { "third", "Third sound" } })
        spindle.addRow (std::make_unique<Row> (apvts, id, l));
    for (auto [id, l] : { std::pair<const char*, const char*> { "case", "Case" }, { "bray", "Bray" }, { "revmix", "Room" }, { "revdecay", "Decay" }, { "level", "Level" } })
        casing.addRow (std::make_unique<Row> (apvts, id, l));

    // not yet in the engine: shown, switched off
    barrels.segmented = std::make_unique<Segmented> (StringArray { "Barrels", "Dice" }, 0);
    barrels.addAndMakeVisible (*barrels.segmented);
    barrels.segmented->setAlpha (0.45f);
    barrels.addRow (std::make_unique<Row> ("Chance", 0.3f, "0.30"));
    barrels.addRow (std::make_unique<Row> ("Every", 0.14f, "2 bars"));
    barrels.addRow (std::make_unique<Row> ("Gradus", 0.5f, "10"));

    ark.field = std::make_unique<TextEditor>();
    ark.field->setFont (sans (11.0f));
    ark.field->setText ("Ave maris stella, Dei mater alma", false);
    ark.field->applyFontToAllText (sans (11.0f));
    ark.field->setColour (TextEditor::backgroundColourId, col::well);
    ark.field->setColour (TextEditor::textColourId, col::text);
    ark.field->setColour (TextEditor::outlineColourId, Colours::black.withAlpha (0.6f));
    ark.field->setColour (TextEditor::focusedOutlineColourId, col::mid);
    ark.field->setColour (TextEditor::highlightColourId, col::faint);
    ark.field->setColour (CaretComponent::caretColourId, col::text);
    ark.field->setIndents (8, 7);
    ark.field->onTextChange = [this] { ark.repaint(); };
    ark.addAndMakeVisible (*ark.field);
    ark.addRow (std::make_unique<Row> ("Strict Latin", 1.0f, "on"));
    ark.addRow (std::make_unique<Row> ("Syllable", 0.33f, "1/8"));
    ark.addRow (std::make_unique<Row> ("Depth", 0.5f, "0.50"));

    // glyphs (220 x 136 wells)
    rail.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        const float moist = proc.param ("moisture"), vb = 0.12f + 0.55f * proc.param ("bowspeed"), grit = proc.param ("grit");
        const float cx = r.getCentreX(), cy = r.getCentreY() - 6.0f, sx = r.getWidth() * 0.44f, sy = 40.0f;
        g.setColour (col::faint);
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
        g.setColour (col::mid.withAlpha (0.7f)); g.fillPath (dashed);
        g.setColour (col::ink); g.strokePath (curve (k), PathStrokeType (1.5f));
        const float xo = 1.3f / k;
        g.fillPath (circle ({ cx + sx * 2.0f * xo, cy - sy * xo * k * std::exp (0.5f - 0.5f * 1.69f) }, 3.2f));
        Random rnd (3);
        g.setColour (col::mid);
        const int n = 4 + (int) (40.0f * grit);
        for (int i = 0; i < n; ++i)
        {
            const float x = 12.0f + rnd.nextFloat() * (r.getWidth() - 24.0f), h = 2.0f + rnd.nextFloat() * 5.0f;
            g.drawVerticalLine ((int) x, r.getBottom() - 10.0f - h, r.getBottom() - 10.0f);
        }
    };

    spindle.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        const float drift = proc.param ("drift"), rate = proc.param ("driftrate");
        static const char* names[3] = { "morph", "fm", "swell" };
        for (int L = 0; L < 3; ++L)
        {
            const float y0 = 30.0f + 36.0f * (float) L;
            Path p;
            for (int x = 10; x <= 180; ++x)
            {
                const float u = (float) x / 22.0f + time * rate * 1.5f;
                const int i0 = (int) std::floor (u);
                auto rv = [L] (int i) { Random q ((int64) (i * 7919 + L * 104729)); return q.nextFloat(); };
                const float f = u - (float) i0, s = f * f * (3.0f - 2.0f * f);
                const float v = rv (i0) + (rv (i0 + 1) - rv (i0)) * s;
                const Point<float> q ((float) x, y0 + 10.0f - 20.0f * (0.5f + (v - 0.5f) * (0.15f + 0.85f * drift)));
                if (x == 10) p.startNewSubPath (q); else p.lineTo (q);
            }
            g.setColour (L == 0 ? col::ink : col::mid);
            g.strokePath (p, PathStrokeType (1.25f));
            label (g, names[L], { r.getRight() - 60, y0 - 4, 50, 12 }, Justification::centredRight, col::mid, mono (9.0f));
        }
    };

    barrels.drawGlyph = [] (Graphics& g, Rectangle<float>)
    {
        static const int figs[8][4] = { { 0, 2, 4, 2 }, { 4, 3, 2, 1 }, { 1, 3, 5, 7 }, { 7, 5, 4, 2 }, { 2, 4, 3, 5 }, { 5, 4, 2, 0 }, { 3, 1, 2, 4 }, { 0, 4, 7, 4 } };
        for (int b = 0; b < 2; ++b)
        {
            const float x0 = 10.0f + 104.0f * (float) b, w = 96.0f, op = b == 0 ? 1.0f : 0.55f, top = 20.0f, bot = 104.0f;
            Path body;
            body.startNewSubPath (x0 + 6, top); body.lineTo (x0 + w - 6, top);
            body.quadraticTo (x0 + w + 2, (top + bot) / 2, x0 + w - 6, bot);
            body.lineTo (x0 + 6, bot);
            body.quadraticTo (x0 - 2, (top + bot) / 2, x0 + 6, top);
            g.setColour (col::ink.withAlpha (op)); g.strokePath (body, PathStrokeType (1.1f));
            const float bw = (w - 12.0f) / 8.0f;
            g.setColour (col::faint);
            for (int k = 1; k < 8; ++k) g.drawVerticalLine ((int) (x0 + 6 + bw * (float) k), top + 2, bot - 2);
            if (b == 0) { g.setColour (col::ink.withAlpha (0.14f)); g.fillRect (x0 + 6 + 3 * bw, top + 1, bw, bot - top - 2); }
            g.setColour (col::ink.withAlpha (op));
            for (int v = 0; v < 8; ++v)
                for (int q = 0; q < 4; ++q)
                {
                    const int row = (figs[v][q] + (b ? 2 : 0)) % 8;
                    const float bx = x0 + 6 + (float) v * bw + 2 + (float) q * (bw - 4) / 4, by = top + 8 + (float) row * 9.5f;
                    g.drawLine (bx, by, bx + (q == 3 ? 4.5f : 2.0f), by, 1.4f);
                }
            label (g, b ? "B" : "A", { x0, bot + 8, w, 12 }, Justification::centred, b ? col::mid : col::text, sans (9.0f));
        }
    };

    ark.drawGlyph = [this] (Graphics& g, Rectangle<float> r)
    {
        // naive Latin scansion: diphthongs and vowels before two consonants are long, others short
        const String text = ark.field->getText().toLowerCase();
        struct Syl { String s; bool longQ; };
        std::vector<Syl> syl;
        auto isV = [] (juce_wchar c) { return String ("aeiouy").containsChar (c); };
        auto isL = [] (juce_wchar c) { return CharacterFunctions::isLetter (c); };
        String letters;
        for (auto c : text) letters += (isL (c) ? String::charToString (c) : String (" "));
        const int n = letters.length();
        int i = 0, prevEnd = 0;
        while (i < n && (int) syl.size() < 6)
        {
            while (i < n && ! isV (letters[i])) ++i;
            if (i >= n) break;
            int start = i; while (start > prevEnd && isL (letters[start - 1]) && ! isV (letters[start - 1])) --start;
            String nuc = String::charToString (letters[i]);
            bool diph = false;
            if (i + 1 < n) { const String two = letters.substring (i, i + 2); diph = two == "ae" || two == "au" || two == "oe" || two == "ei" || two == "eu"; }
            int j = i + (diph ? 2 : 1);
            int cons = 0, k = j;
            while (k < n && ! isV (letters[k])) { if (letters[k] != ' ') ++cons; ++k; }
            const bool lng = diph || cons >= 2 || (letters[j - 1] == 'x');
            int end = j; if (cons >= 2 && end < n && letters[end] != ' ') ++end;
            syl.push_back ({ letters.substring (start, end).trim(), lng });
            prevEnd = end;
            i = j;
        }
        const float w = (r.getWidth() - 20.0f) / 6.0f;
        float rx = 14.0f;
        for (size_t s = 0; s < syl.size(); ++s)
        {
            const float mx = 10.0f + w * (float) s + w / 2.0f;
            label (g, syl[s].s, { mx - w / 2, 56, w, 16 }, Justification::centred, col::text, sans (13.0f));
            g.setColour (col::ink);
            if (syl[s].longQ) g.drawLine (mx - 7, 40, mx + 7, 40, 1.5f);
            else { Path b; b.startNewSubPath (mx - 6, 36); b.quadraticTo (mx, 45, mx + 6, 36); g.strokePath (b, PathStrokeType (1.4f)); }
            const float len = syl[s].longQ ? 28.0f : 14.0f;
            g.setColour (syl[s].longQ ? col::ink : col::mid);
            g.fillRect (rx, 96.0f, len - 3.0f, 4.0f);
            rx += len;
        }
        g.setColour (col::faint); g.drawHorizontalLine (108, 14, r.getRight() - 14);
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
        g.setColour (col::faint); g.drawHorizontalLine ((int) base, 10, r.getRight() - 10);
        Path dashed; const float dl[] = { 2.0f, 3.0f };
        Path v; v.startNewSubPath (xf (1200), 14); v.lineTo (xf (1200), base);
        PathStrokeType (1.0f).createDashedStroke (dashed, v, dl, 2);
        g.setColour (col::mid.withAlpha (0.4f + 0.6f * bray)); g.fillPath (dashed);
        label (g, "bray", { xf (1200) + 4, 12, 40, 12 }, Justification::centredLeft, col::mid, mono (9.0f));
        g.setColour (col::ink); g.strokePath (p, PathStrokeType (1.4f));
        label (g, "100", { 10, base + 6, 40, 12 }, Justification::centredLeft, col::mid, mono (9.0f));
        label (g, "1k", { xf (1000) - 20, base + 6, 40, 12 }, Justification::centred, col::mid, mono (9.0f));
        label (g, "6k", { r.getRight() - 50, base + 6, 40, 12 }, Justification::centredRight, col::mid, mono (9.0f));
    };

    setResizable (true, true);
    setResizeLimits (baseW * 2 / 3, baseH * 2 / 3, baseW * 3 / 2, baseH * 3 / 2);
    if (auto* c = getConstrainer()) c->setFixedAspectRatio ((double) baseW / baseH);
    setSize (baseW, baseH);
    startTimerHz (30);
}

HyaloEditor::~HyaloEditor() { stopTimer(); }

void HyaloEditor::paint (Graphics& g) { g.fillAll (col::bg); }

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
    const int w = (r.getWidth() - 48) / 5;
    for (Module* m : { &rail, &spindle, &barrels, &ark, &casing })
    {
        m->setBounds (r.removeFromLeft (w));
        r.removeFromLeft (12);
    }
}

void HyaloEditor::timerCallback()
{
    time += 1.0f / 30.0f;
    glass.time = time;
    glass.repaint();
    spindle.repaint();
    header.repaint (header.getWidth() - 120, 0, 120, header.getHeight());
}
