#include "PluginEditor.h"

namespace
{
    const juce::Colour bgTop    (0xff0b1420);
    const juce::Colour bgBottom (0xff04070b);
    const juce::Colour panel    (0x1a9fd8ff);
    const juce::Colour edge     (0x337fe7ff);
    const juce::Colour ice      (0xff7fe7ff);
    const juce::Colour violet   (0xffd59cff);
    const juce::Colour textDim  (0xff8fa6b8);
    const juce::Colour textHi   (0xffe8f7ff);

    constexpr int headerH = 64;
    constexpr int keyboardH = 70;
    constexpr int cellW = 92;
    constexpr int cellH = 118;
    constexpr int sectionTitleH = 26;
    constexpr int pad = 12;
}

//==============================================================================
GlassLookAndFeel::GlassLookAndFeel()
{
    setColour (juce::Slider::textBoxTextColourId, textHi);
    setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    setColour (juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
    setColour (juce::Label::textColourId, textDim);
}

void GlassLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h,
                                         float pos, float startAngle, float endAngle, juce::Slider&)
{
    auto bounds = juce::Rectangle<float> ((float) x, (float) y, (float) w, (float) h).reduced (4.0f);
    const float radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
    const auto centre = bounds.getCentre();
    const float arcR = radius - 3.0f;
    const float angle = startAngle + pos * (endAngle - startAngle);
    const juce::PathStrokeType stroke (3.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded);

    juce::Path track;
    track.addCentredArc (centre.x, centre.y, arcR, arcR, 0.0f, startAngle, endAngle, true);
    g.setColour (juce::Colour (0xff1b2531));
    g.strokePath (track, stroke);

    juce::Path value;
    value.addCentredArc (centre.x, centre.y, arcR, arcR, 0.0f, startAngle, angle, true);
    g.setGradientFill (juce::ColourGradient (ice, centre.x - radius, centre.y, violet, centre.x + radius, centre.y, false));
    g.strokePath (value, stroke);

    const float kr = radius * 0.64f;
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff2c3a4c), centre.x, centre.y - kr,
                                             juce::Colour (0xff0c1118), centre.x, centre.y + kr, false));
    g.fillEllipse (centre.x - kr, centre.y - kr, kr * 2.0f, kr * 2.0f);

    g.setColour (juce::Colours::white.withAlpha (0.12f));
    g.drawEllipse (centre.x - kr, centre.y - kr, kr * 2.0f, kr * 2.0f, 1.0f);

    g.setColour (ice.withAlpha (0.10f));
    g.fillEllipse (centre.x - kr * 0.55f, centre.y - kr * 0.85f, kr * 1.1f, kr * 0.6f);

    const auto p1 = centre.getPointOnCircumference (kr * 0.30f, angle);
    const auto p2 = centre.getPointOnCircumference (kr * 0.88f, angle);
    g.setColour (textHi);
    g.drawLine ({ p1, p2 }, 2.2f);
}

//==============================================================================
HyaloEditor::HyaloEditor (HyaloProcessor& p)
    : AudioProcessorEditor (&p), proc (p),
      keyboard (p.keyboardState, juce::MidiKeyboardComponent::horizontalKeyboard)
{
    setLookAndFeel (&laf);

    sections = {
        { "FRICTION EXCITER",  { "pressure", "moisture", "grit", "bowspeed" }, 2, {} },
        { "MATERIAL MATRIX",   { "morph", "thickness", "stiffness" },          2, {} },
        { "COMPONIUM ENGINE",  { "drift", "driftrate" },                       1, {} },
        { "RESONANCE",         { "resonance", "revmix", "revdecay" },          2, {} },
        { "ENVELOPE",          { "attack", "release", "level" },               2, {} },
    };

    for (const auto& d : HyaloProcessor::paramDefs())
    {
        auto k = std::make_unique<Knob>();
        k->slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        k->slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 84, 16);
        k->slider.setRotaryParameters (juce::MathConstants<float>::pi * 1.25f,
                                       juce::MathConstants<float>::pi * 2.75f, true);
        k->label.setText (juce::String (d.name).toUpperCase(), juce::dontSendNotification);
        k->label.setJustificationType (juce::Justification::centred);
        k->label.setFont (juce::Font (juce::FontOptions (10.5f)));
        k->attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (p.apvts, d.id, k->slider);
        addAndMakeVisible (k->slider);
        addAndMakeVisible (k->label);
        knobIds.push_back (d.id);
        knobs.push_back (std::move (k));
    }

    keyboard.setColour (juce::MidiKeyboardComponent::whiteNoteColourId, juce::Colour (0xffdfe9f0));
    keyboard.setColour (juce::MidiKeyboardComponent::blackNoteColourId, juce::Colour (0xff121a24));
    keyboard.setColour (juce::MidiKeyboardComponent::keyDownOverlayColourId, ice.withAlpha (0.6f));
    keyboard.setColour (juce::MidiKeyboardComponent::mouseOverKeyOverlayColourId, violet.withAlpha (0.3f));
    keyboard.setAvailableRange (36, 96);
    keyboard.setLowestVisibleKey (48);
    addAndMakeVisible (keyboard);

    int cols = 0;
    for (const auto& s : sections)
        cols += s.columns;
    const int width = pad + (int) sections.size() * pad + cols * cellW;
    const int height = headerH + sectionTitleH + 2 * cellH + 2 * pad + keyboardH + pad;
    setSize (width, height);
}

HyaloEditor::~HyaloEditor()
{
    setLookAndFeel (nullptr);
}

HyaloEditor::Knob& HyaloEditor::knobFor (const juce::String& id)
{
    for (size_t i = 0; i < knobIds.size(); ++i)
        if (knobIds[i] == id)
            return *knobs[i];
    jassertfalse;
    return *knobs.front();
}

void HyaloEditor::resized()
{
    int x = pad;
    const int top = headerH;

    for (auto& s : sections)
    {
        s.bounds = { x, top, s.columns * cellW, sectionTitleH + 2 * cellH + pad };
        for (size_t i = 0; i < s.ids.size(); ++i)
        {
            const int col = (int) i % s.columns;
            const int row = (int) i / s.columns;
            auto cell = juce::Rectangle<int> (x + col * cellW, top + sectionTitleH + row * cellH, cellW, cellH).reduced (4);
            auto& k = knobFor (s.ids[i]);
            k.label.setBounds (cell.removeFromTop (16));
            k.slider.setBounds (cell);
        }
        x += s.columns * cellW + pad;
    }

    keyboard.setBounds (getLocalBounds().removeFromBottom (keyboardH + pad).reduced (pad, 0).withTrimmedBottom (pad));
}

void HyaloEditor::paint (juce::Graphics& g)
{
    auto area = getLocalBounds().toFloat();
    g.setGradientFill (juce::ColourGradient (bgTop, 0.0f, 0.0f, bgBottom, 0.0f, area.getHeight(), false));
    g.fillAll();

    // soft glass glows
    g.setGradientFill (juce::ColourGradient (ice.withAlpha (0.10f), area.getWidth() * 0.2f, 0.0f,
                                             juce::Colours::transparentBlack, area.getWidth() * 0.2f, area.getHeight() * 0.6f, true));
    g.fillRect (area);
    g.setGradientFill (juce::ColourGradient (violet.withAlpha (0.08f), area.getWidth() * 0.85f, area.getHeight() * 0.3f,
                                             juce::Colours::transparentBlack, area.getWidth() * 0.5f, area.getHeight(), true));
    g.fillRect (area);

    // header
    g.setColour (textHi);
    g.setFont (juce::Font (juce::FontOptions (30.0f)));
    g.drawText ("H Y A L O P H O N E", pad + 4, 10, 520, 34, juce::Justification::centredLeft);
    g.setColour (textDim);
    g.setFont (juce::Font (juce::FontOptions (11.0f)));
    g.drawText ("stick-slip physical model  /  glass  -  mercury  -  spring  -  reed",
                pad + 6, 42, 600, 16, juce::Justification::centredLeft);

    // sections
    for (const auto& s : sections)
    {
        auto b = s.bounds.toFloat().expanded (2.0f, 0.0f);
        g.setColour (panel);
        g.fillRoundedRectangle (b, 10.0f);
        g.setColour (edge);
        g.drawRoundedRectangle (b, 10.0f, 1.0f);
        g.setColour (ice.withAlpha (0.85f));
        g.setFont (juce::Font (juce::FontOptions (11.0f)));
        g.drawText (s.title, s.bounds.withHeight (sectionTitleH).reduced (8, 0), juce::Justification::centredLeft);
    }
}
