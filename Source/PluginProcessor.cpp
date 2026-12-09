#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
const std::vector<ParamDef>& HyaloProcessor::paramDefs()
{
    static const std::vector<ParamDef> defs = {
        { "pressure",   "Pressure",           "Pressure",             0.0f,  1.0f,  0.65f, -1.0f,  "",   false },
        { "moisture",   "Moisture-Slip",      "Moisture / Slip",      0.0f,  1.0f,  0.25f, -1.0f,  "",   false },
        { "grit",       "Friction Grit-Slip", "Friction Grit / Slip", 0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "bowspeed",   "Bow Speed",          "Bow Speed",            0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "morph",      "Material Morph",     "Material Morph",       0.0f,  3.0f,  0.0f,  -1.0f,  "",   false },
        { "thickness",  "Glass Thickness",    "Glass Thickness",      0.0f,  1.0f,  0.4f,  -1.0f,  "",   false },
        { "stiffness",  "Membrane Stiffness", "Membrane Stiffness",   0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "drift",      "Clockwork Drift",    "Clockwork Drift",      0.0f,  1.0f,  0.35f, -1.0f,  "",   false },
        { "driftrate",  "Drift Rate",         "Drift Rate",           0.02f, 4.0f,  0.5f,   0.5f,  "Hz", false },
        { "resonance",  "Resonance-Feedback", "Resonance / Feedback", 0.0f,  0.98f, 0.6f,  -1.0f,  "",   false },
        { "attack",     "Attack",             "Attack",               0.001f,4.0f,  0.08f,  0.3f,  "s",  false },
        { "release",    "Release",            "Release",              0.01f, 8.0f,  1.2f,   1.0f,  "s",  false },
        { "case",       "Case Resonance",     "Case",                 0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "bray",       "Bray Buzz",          "Bray",                 0.0f,  1.0f,  0.35f, -1.0f,  "",   false },
        { "chladni",    "Chladni Modes",      "Chladni",              0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "chexp",      "Chladni Exponent",   "Chladni Exponent",     1.4f,  2.4f,  1.9f,  -1.0f,  "",   false },
        { "vowel",      "Vowel",              "Vowel",               -1.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "swell",      "Swell Ratio",        "Overtone",             2.0f, 16.0f,  5.0f,  -1.0f,  "",   false },
        { "overlvl",    "Overtone Level",     "Overtone Level",       0.0f,  4.0f,  1.0f,  -1.0f,  "",   false },
        { "dronelvl",   "",                   "Drone",                0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "dronenote",  "",                   "Drone Note",           0.0f, 11.0f,  0.0f,  -1.0f,  "",   false },
        { "droneoct",   "",                   "Drone Octave",         1.0f,  4.0f,  2.0f,  -1.0f,  "",   false },
        { "dronefifth", "",                   "Drone Fifth",          0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "glasslvl",   "Glass Level",        "Glass Level",          0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "jacklvl",    "Jack Level",         "Jacks",                0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "pluckpos",   "Pluck Position",     "Pluck Position",       0.04f, 0.5f,  0.13f, -1.0f,  "",   false },
        { "quill",      "Quill Hardness",     "Quill",                0.0f,  1.0f,  0.6f,  -1.0f,  "",   false },
        { "buff",       "Buff Stop",          "Buff Stop",            0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "comblvl",    "Comb Level",         "Comb",                 0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "tinehard",   "Tine Hardness",      "Tine Hardness",        0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "tinedecay",  "Tine Decay",         "Tine Decay",           0.3f, 10.0f,  3.0f,   2.0f,  "s",  false },
        { "pipelvl",    "Pipe Level",         "Pipes",                0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "pipereg",    "Pipe Register",      "Pipe Register",        0.0f,  2.0f,  1.0f,  -1.0f,  "",   false },
        { "pipeflue",   "Pipe Flue",          "Pipe Flue",            0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "chiff",      "Chiff",              "Chiff",                0.0f,  1.0f,  0.4f,  -1.0f,  "",   false },
        { "pedal",      "Pedal",              "Pedal 16ft",           0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "choirs",     "Choirs",             "Choirs",               0.0f,  2.0f,  1.0f,  -1.0f,  "",   false },
        { "actlvl",     "Action Level",       "Action Level",         0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "acttype",    "Action",             "Action",               0.0f,  4.0f,  0.0f,  -1.0f,  "",   false },
        { "actvar",     "Action Variation",   "Action Variation",     0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "bglvl",      "Background",         "Background",           0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "space",      "Space",              "Space",                0.0f,  5.0f,  0.0f,  -1.0f,  "",   true  },
        { "echotype",   "Echo Type",          "Echo Type",            0.0f,  3.0f,  0.0f,  -1.0f,  "",   true  },
        { "roomtone",   "Room Tone",          "Room Tone",            0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "trim",       "Output Trim",        "Output Trim",        -24.0f, 18.0f,  0.0f,  -1.0f,  "dB", true  },
        { "sand",       "Sand",               "Sand",                 0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "grainms",    "Grain Size",         "Grain Size",          10.0f,400.0f, 80.0f,  80.0f,  "ms", true  },
        { "density",    "Grain Density",      "Grain Density",        1.0f, 80.0f, 12.0f,  12.0f,  "",   true  },
        { "scatter",    "Scatter",            "Scatter",              0.0f,  1.0f,  0.5f,  -1.0f,  "",   true  },
        { "gpitch",     "Grain Pitch",        "Grain Pitch",          0.0f, 12.0f,  0.0f,  -1.0f,  "st", true  },
        { "freeze",     "Freeze",             "Freeze",               0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "figures",    "",                   "Barrels Play",         0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "sing",       "",                   "Ark Sings",            0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "janissary",  "Janissary",          "Janissary",            0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "pendamt",    "",                   "Pendulum",             0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "pendrate",   "",                   "Pendulum Rate",        0.1f,  4.0f,  1.0f,   1.0f,  "",   false },
        { "pendlen",    "",                   "Pendulum Arms",        0.3f,  2.0f,  1.0f,  -1.0f,  "",   false },
        { "pendswing",  "",                   "Pendulum Swing",       0.05f, 1.0f,  0.6f,  -1.0f,  "",   false },
        { "orramt",     "",                   "Orrery",               0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "orryear",    "",                   "Orrery Year",          2.0f,240.0f, 30.0f,  30.0f,  "s",  false },
        { "searchdist", "",                   "Search Distance",      0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "keeproom",   "",                   "Keep Room",            0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "keepstops",  "",                   "Keep Stops",           0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "keeptuning", "",                   "Keep Tuning",          0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "echo",       "Echo",               "Echo",                 0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "echotime",   "Echo Time",          "Echo Time",           40.0f,1500.0f, 380.0f, 300.0f, "ms", true  },
        { "pedalnoise", "Pedal Noise",        "Pedal Noise",          0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "barrels",    "",                   "Barrels",              0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "seqmode",    "",                   "Barrels or Dice",      0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "chance",     "",                   "Chance",               0.0f,  1.0f,  0.3f,  -1.0f,  "",   false },
        { "every",      "",                   "Every",                1.0f,  8.0f,  2.0f,  -1.0f,  "bars", false },
        { "gradus",     "",                   "Gradus",               2.0f, 12.0f,  6.0f,  -1.0f,  "",   false },
        { "bdepth",     "",                   "Barrel Depth",         0.0f,  1.0f,  0.6f,  -1.0f,  "",   false },
        { "arkon",      "",                   "Ark",                  0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "strict",     "",                   "Strict Latin",         0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "syllable",   "",                   "Syllable",             0.0f,  2.0f,  1.0f,  -1.0f,  "",   false },
        { "arkdepth",   "",                   "Ark Depth",            0.0f,  1.0f,  0.6f,  -1.0f,  "",   false },
        { "temper",     "Temperament",        "Temperament",          0.0f,  3.0f,  1.0f,  -1.0f,  "",   false },
        { "homekey",    "Home Key",           "Home Key",             0.0f, 11.0f,  0.0f,  -1.0f,  "",   false },
        { "level",      "Level",              "Level",                0.0f,  1.0f,  0.7f,  -1.0f,  "",   false },
        { "third",      "Third Sound",        "Third Sound",          0.0f,  1.0f,  0.3f,  -1.0f,  "",   true  },
        { "revmix",     "Reverb Mix",         "Reverb Mix",           0.0f,  1.0f,  0.3f,  -1.0f,  "",   true  },
        { "revdecay",   "Reverb Decay",       "Reverb Decay",         0.5f, 12.0f,  3.5f,   3.0f,  "s",  true  },
    };
    return defs;
}

static juce::String materialName (float v)
{
    static const char* names[] = { "Glass", "Mercury", "Spring", "Free reed" };
    const int i = juce::jlimit (0, 3, (int) std::round (v));
    return juce::String (names[i]) + " " + juce::String (v, 2);
}

juce::AudioProcessorValueTreeState::ParameterLayout HyaloProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    for (const auto& d : paramDefs())
    {
        const juce::String pid (d.id);
        const bool stepped = pid == "temper" || pid == "homekey" || pid == "barrels" || pid == "seqmode" || pid == "every"
                          || pid == "gradus" || pid == "arkon" || pid == "strict" || pid == "syllable" || pid == "space"
                          || pid == "acttype" || pid == "echotype" || pid == "freeze" || pid == "keeproom" || pid == "keepstops" || pid == "keeptuning"
                          || pid == "figures" || pid == "sing" || pid == "dronenote" || pid == "droneoct" || pid == "dronefifth";
        juce::NormalisableRange<float> range (d.min, d.max, stepped ? 1.0f : 0.0f);
        if (d.skewCentre > 0.0f)
            range.setSkewForCentre (d.skewCentre);

        auto attrs = juce::AudioParameterFloatAttributes().withLabel (d.unit);

        if (pid == "temper")
            attrs = attrs.withStringFromValueFunction ([] (float v, int)
            {
                static const char* t[] = { "Equal", "Kirnberger III", "Werckmeister III", "Meantone 1/4 comma" };
                return juce::String (t[juce::jlimit (0, 3, (int) std::round (v))]);
            });
        else if (pid == "homekey")
            attrs = attrs.withStringFromValueFunction ([] (float v, int)
            {
                static const char* k[] = { "C", "C#", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B" };
                return juce::String (k[juce::jlimit (0, 11, (int) std::round (v))]);
            });
        else if (pid == "morph")
            attrs = attrs.withStringFromValueFunction ([] (float v, int) { return materialName (v); });
        else
            attrs = attrs.withStringFromValueFunction ([] (float v, int) { return juce::String (v, v < 10.0f ? 2 : 1); });

        layout.add (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { d.id, 1 }, d.name, range, d.def, attrs));
    }
    return layout;
}

//==============================================================================
HyaloProcessor::HyaloProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "HYALOPHONE", createLayout())
{
    for (auto& n : uiNote)  n.store (-1);
    for (auto& l : uiLevel) l.store (0.0f);

    for (auto& v : voices)
    {
        v.dsp.reset (createVoiceDSP());
        v.dsp->buildUserInterface (&v.ui);
        v.freq = v.ui.get ("freq");
        v.gain = v.ui.get ("gain");
        v.gate = v.ui.get ("gate");
        jassert (v.freq != nullptr && v.gain != nullptr && v.gate != nullptr);

        for (const auto& d : paramDefs())
            if (*d.faustLabel != 0)
                if (auto* z = v.ui.get (d.faustLabel))
                {
                    static const char* modIds[numMods] = { "pressure", "moisture", "grit", "bowspeed", "morph", "chladni", "resonance", "bray", "vowel", "swell" };
                    int mod = -1;
                    for (int m = 0; m < numMods; ++m) if (juce::String (d.id) == modIds[m]) mod = m;
                    v.links.push_back ({ z, apvts.getRawParameterValue (d.id), mod, d.min, d.max });
                }
    }

    for (auto& v : drones)
    {
        v.dsp.reset (createVoiceDSP());
        v.dsp->buildUserInterface (&v.ui);
        v.freq = v.ui.get ("freq"); v.gain = v.ui.get ("gain"); v.gate = v.ui.get ("gate");
        v.links = voices[0].links;   // same controls, own zones
        for (auto& l : v.links) l.zone = nullptr;
        size_t k = 0;
        for (const auto& d : paramDefs())
            if (*d.faustLabel != 0)
                if (auto* z = v.ui.get (d.faustLabel)) { if (k < v.links.size()) v.links[k++].zone = z; }
    }

    const auto dp = mech::defaultPins();
    for (size_t i = 0; i < pins.size(); ++i) pins[i].store (dp[i]);
    setArkText (getArkText());
    apvts.addParameterListener ("strict", this);

    setCurrentProgram (0);

    fx.reset (createFxDSP());
    fx->buildUserInterface (&fxUI);
    sustainZone = fxUI.get ("Sustain Pedal");
    drumZone = fxUI.get ("Drum Hit");
    cymbalZone = fxUI.get ("Cymbal Hit");
    triangleZone = fxUI.get ("Triangle Hit");
    for (const auto& d : paramDefs())
        if (*d.faustLabel != 0)
            if (auto* z = fxUI.get (d.faustLabel))
                fxLinks.push_back ({ z, apvts.getRawParameterValue (d.id) });
}

bool HyaloProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void HyaloProcessor::prepareToPlay (double sampleRate, int)
{
    sr = sampleRate;
    for (auto& v : voices)
    {
        v.dsp->init ((int) sampleRate);
        v.note = -1;
        v.held = v.sustained = v.active = false;
        if (v.gate != nullptr) *v.gate = 0.0f;
    }
    fx->init ((int) sampleRate);
    for (auto& v : drones) { v.dsp->init ((int) sampleRate); v.active = false; if (v.gate != nullptr) *v.gate = 0.0f; }

    voiceL.assign (chunk, 0.0f);
    voiceR.assign (chunk, 0.0f);
    fxInL.assign (chunk, 0.0f);
    fxInR.assign (chunk, 0.0f);
}

//==============================================================================
void HyaloProcessor::setParamFromMidi (const char* id, float value01)
{
    if (auto* p = apvts.getParameter (id))
        p->setValueNotifyingHost (juce::jlimit (0.0f, 1.0f, value01));
}

void HyaloProcessor::releaseVoice (Voice& v)
{
    v.held = false;
    v.sustained = false;
    *v.gate = 0.0f;
}

void HyaloProcessor::noteOn (int note, float velocity)
{
    Voice* target = nullptr;

    for (auto& v : voices)                       // same key: reuse
        if (v.active && v.note == note) { target = &v; break; }

    if (target == nullptr)                       // free voice
        for (auto& v : voices)
            if (! v.active) { target = &v; break; }

    if (target == nullptr)                       // steal: oldest released, then oldest held
    {
        uint64_t best = UINT64_MAX;
        for (auto& v : voices)
        {
            const uint64_t score = v.stamp + ((v.held || v.sustained) ? (uint64_t (1) << 62) : 0);
            if (score < best) { best = score; target = &v; }
        }
    }

    auto& v = *target;
    v.retrig = v.active && *v.gate > 0.5f;   // a repeated key must restart the pluck, strike or pin
    v.note = note;
    v.baseHz = (float) juce::MidiMessage::getMidiNoteInHertz (note);
    v.held = true;
    v.sustained = false;
    v.active = true;
    v.stamp = ++counter;
    v.silentSamples = 0;
    *v.freq = v.baseHz * bendRatio;
    *v.gain = velocity;
    *v.gate = 1.0f;
}

void HyaloProcessor::noteOff (int note)
{
    for (auto& v : voices)
        if (v.held && v.note == note)
        {
            if (sustainDown) { v.held = false; v.sustained = true; }
            else             releaseVoice (v);
        }
}

void HyaloProcessor::handleMidi (const juce::MidiMessage& m)
{
    if (m.isNoteOn() && param ("figures") > 0.5f)
    {
        heldKeys.addIfNotAlreadyThere (m.getNoteNumber());
        heldVel = m.getFloatVelocity();
    }
    else if (m.isNoteOff() && heldKeys.contains (m.getNoteNumber()))
        heldKeys.removeFirstMatchingValue (m.getNoteNumber());
    else if (m.isNoteOn())
        noteOn (m.getNoteNumber(), m.getFloatVelocity());
    else if (m.isNoteOff())
        noteOff (m.getNoteNumber());
    else if (m.isPitchWheel())
    {
        const float semis = 2.0f * (float) (m.getPitchWheelValue() - 8192) / 8192.0f;
        bendRatio = std::pow (2.0f, semis / 12.0f);
        for (auto& v : voices)
            if (v.active) *v.freq = v.baseHz * bendRatio;
    }
    else if (m.isChannelPressure())
        setParamFromMidi ("pressure", (float) m.getChannelPressureValue() / 127.0f);
    else if (m.isAftertouch())
        setParamFromMidi ("pressure", (float) m.getAfterTouchValue() / 127.0f);
    else if (m.isController())
    {
        const int cc = m.getControllerNumber();
        const float val = (float) m.getControllerValue() / 127.0f;
        if (cc == 1)       setParamFromMidi ("moisture", val);
        else if (cc == 2)  setParamFromMidi ("pressure", val);
        else if (cc == 64)
        {
            sustainDown = val >= 0.5f;
            if (sustainZone != nullptr) *sustainZone = sustainDown ? 1.0f : 0.0f;
            if (! sustainDown)
                for (auto& v : voices)
                    if (v.sustained) releaseVoice (v);
        }
    }
    else if (m.isAllNotesOff() || m.isAllSoundOff())
    {
        for (auto& v : voices)
            releaseVoice (v);
    }
}

//==============================================================================
void HyaloProcessor::renderVoices (juce::AudioBuffer<float>& buffer, int start, int end)
{
    auto* outL = buffer.getWritePointer (0);
    auto* outR = buffer.getWritePointer (1);
    const int silentLimit = (int) (sr * 0.5);

    for (int pos = start; pos < end; pos += chunk)
    {
        const int n = juce::jmin (chunk, end - pos);
        FAUSTFLOAT* outs[2] = { voiceL.data(), voiceR.data() };

        advanceMechanisms (n);
        applyLinks();

        // Drone (bourdon): one or two held notes under everything, on the same instrument settings
        {
            const float lvl = param ("dronelvl");
            const int note = juce::jlimit (12, 96, 12 * (1 + juce::roundToInt (param ("droneoct"))) + juce::roundToInt (param ("dronenote")));
            for (int d = 0; d < 2; ++d)
            {
                auto& v = drones[(size_t) d];
                const bool want = lvl > 0.001f && (d == 0 || param ("dronefifth") > 0.5f);
                const int dn = note + (d == 1 ? 7 : 0);
                if (want && (! v.active || v.note != dn)) { v.active = true; v.note = dn; *v.freq = (float) juce::MidiMessage::getMidiNoteInHertz (dn) * bendRatio; *v.gain = 0.7f; *v.gate = 1.0f; v.silentSamples = 0; }
                if (! want && v.active && *v.gate > 0.5f) *v.gate = 0.0f;
                if (! v.active) continue;
                v.dsp->compute (n, nullptr, outs);
                float peak = 0.0f; bool bad = false;
                for (int i = 0; i < n; ++i) if (! std::isfinite (voiceL[(size_t) i]) || ! std::isfinite (voiceR[(size_t) i])) bad = true;
                if (bad) { v.dsp->instanceClear(); continue; }
                for (int i = 0; i < n; ++i)
                {
                    outL[pos + i] += voiceL[(size_t) i] * lvl; outR[pos + i] += voiceR[(size_t) i] * lvl;
                    peak = juce::jmax (peak, std::abs (voiceL[(size_t) i]));
                }
                if (*v.gate < 0.5f) { v.silentSamples = peak < 1.0e-5f ? v.silentSamples + n : 0; if (v.silentSamples > silentLimit) v.active = false; }
            }
        }

        for (auto& v : voices)
        {
            if (! v.active)
                continue;

            if (v.retrig && n > 1)
            {
                *v.gate = 0.0f;
                v.dsp->compute (1, nullptr, outs);
                *v.gate = 1.0f;
                FAUSTFLOAT* rest[2] = { voiceL.data() + 1, voiceR.data() + 1 };
                v.dsp->compute (n - 1, nullptr, rest);
                v.retrig = false;
            }
            else
                v.dsp->compute (n, nullptr, outs);

            float peak = 0.0f;
            bool bad = false;
            for (int i = 0; i < n; ++i)
                if (! std::isfinite (voiceL[(size_t) i]) || ! std::isfinite (voiceR[(size_t) i])) { bad = true; break; }
            if (bad)   // never let one voice poison the mix: silence it and reset its state
            {
                v.dsp->instanceClear();
                std::fill (voiceL.begin(), voiceL.begin() + n, 0.0f);
                std::fill (voiceR.begin(), voiceR.begin() + n, 0.0f);
            }
            for (int i = 0; i < n; ++i)
            {
                outL[pos + i] += voiceL[(size_t) i];
                outR[pos + i] += voiceR[(size_t) i];
                peak = juce::jmax (peak, std::abs (voiceL[(size_t) i]), std::abs (voiceR[(size_t) i]));
            }

            const size_t vi = juce::jmin ((size_t) (&v - voices.data()), (size_t) numVoices - 1);
            uiLevel[vi].store (juce::jmax (peak, uiLevel[vi].load() * 0.97f));
            uiNote[vi].store (v.note);

            if (! v.held && ! v.sustained)
            {
                v.silentSamples = peak < 1.0e-5f ? v.silentSamples + n : 0;
                if (v.silentSamples > silentLimit)
                {
                    v.active = false;
                    v.note = -1;
                    uiNote[vi].store (-1);
                    uiLevel[vi].store (0.0f);
                }
            }
        }
    }
}

void HyaloProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    const int numSamples = buffer.getNumSamples();
    buffer.clear();

    keyboardState.processNextMidiBuffer (midi, 0, numSamples, true);

    hostPlaying = false;
    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition())
        {
            if (auto b = pos->getBpm()) hostBpm = juce::jlimit (20.0, 400.0, *b);
            if (auto ts = pos->getTimeSignature()) { tsNum = juce::jmax (1, ts->numerator); tsDen = juce::jmax (1, ts->denominator); }
            if (pos->getIsPlaying())
                if (auto p = pos->getPpqPosition()) { ppq = *p; hostPlaying = true; }
        }

    for (auto& l : fxLinks)
        *l.zone = l.value->load();

    if (buffer.getNumChannels() < 2)
        return;

    int pos = 0;
    for (const auto meta : midi)
    {
        const int t = juce::jlimit (0, numSamples, meta.samplePosition);
        if (t > pos) { renderVoices (buffer, pos, t); pos = t; }
        handleMidi (meta.getMessage());
    }
    if (pos < numSamples)
        renderVoices (buffer, pos, numSamples);

    // shared reverb
    auto* L = buffer.getWritePointer (0);
    auto* R = buffer.getWritePointer (1);
    for (int p = 0; p < numSamples; p += chunk)
    {
        const int n = juce::jmin (chunk, numSamples - p);
        std::copy (L + p, L + p + n, fxInL.begin());
        std::copy (R + p, R + p + n, fxInR.begin());
        FAUSTFLOAT* ins[2]  = { fxInL.data(), fxInR.data() };
        FAUSTFLOAT* outs[2] = { L + p, R + p };
        fx->compute (n, ins, outs);
        for (int i = 0; i < n; ++i)
            if (! std::isfinite (L[p + i]) || ! std::isfinite (R[p + i]))
            {
                fx->instanceClear();
                std::fill (L + p, L + p + n, 0.0f);
                std::fill (R + p, R + p + n, 0.0f);
                break;
            }
    }

    float pl = 0.0f, pr = 0.0f;
    for (int i = 0; i < numSamples; ++i) { pl = juce::jmax (pl, std::abs (L[i])); pr = juce::jmax (pr, std::abs (R[i])); }
    uiPeakL.store (juce::jmax (pl, uiPeakL.load() * 0.9f));
    uiPeakR.store (juce::jmax (pr, uiPeakR.load() * 0.9f));
}

//==============================================================================
// Factory presets: the sections of the tour and range recordings.
namespace
{
    struct Preset { const char* folder; const char* name; std::vector<std::pair<const char*, float>> values; };

    const std::vector<Preset>& presets()
    {
        static const std::vector<Preset> list = {
            { "Vitra", "Hyalus", { { "trim", -2.1f } } },
            { "Vitra", "Crystallus", { { "resonance", 0.7f }, { "drift", 0.3f }, { "grit", 0.35f }, { "pressure", 0.6f }, { "chladni", 0.75f }, { "trim", -0.3f } } },
            { "Vitra", "Vitrum", { { "pressure", 0.22f }, { "moisture", 1.0f }, { "grit", 0.05f }, { "resonance", 0.8f }, { "drift", 0.2f }, { "attack", 1.5f }, { "release", 3.0f }, { "trim", 4.3f } } },
            { "Vitra", "Obsidianus", { { "morph", 0.2f }, { "grit", 1.0f }, { "moisture", 0.0f }, { "pressure", 0.95f }, { "bowspeed", 0.3f }, { "resonance", 0.4f }, { "drift", 0.1f }, { "trim", -1.8f } } },
            { "Vitra", "Specularis", { { "chladni", 0.6f }, { "morph", 0.5f }, { "attack", 0.001f }, { "release", 0.25f }, { "bowspeed", 1.0f }, { "pressure", 0.9f }, { "grit", 0.8f }, { "resonance", 0.85f }, { "trim", -2.6f } } },
            { "Vitra", "Selenites", { { "jacklvl", 0.7f }, { "quill", 0.7f }, { "glasslvl", 0.8f }, { "trim", -3.4f } } },
            { "Metalla", "Hydrargyrum", { { "morph", 1.0f }, { "grit", 0.85f }, { "trim", -1.6f } } },
            { "Metalla", "Chalybs", { { "morph", 1.5f }, { "resonance", 0.95f }, { "drift", 1.0f }, { "driftrate", 0.8f }, { "grit", 0.6f }, { "pressure", 0.7f }, { "trim", -1.6f } } },
            { "Metalla", "Magnes", { { "morph", 2.0f }, { "resonance", 0.98f }, { "drift", 1.0f }, { "driftrate", 2.5f }, { "grit", 0.7f }, { "pressure", 0.75f }, { "bray", 0.8f }, { "trim", -4.3f } } },
            { "Metalla", "Orichalcum", { { "morph", 3.0f }, { "drift", 0.7f }, { "driftrate", 1.2f }, { "trim", -4.9f } } },
            { "Metalla", "Cuprum", { { "temper", 3.0f }, { "morph", 3.0f }, { "drift", 0.4f }, { "driftrate", 0.6f }, { "pressure", 0.7f }, { "trim", -7.9f } } },
            { "Metalla", "Ferrum", { { "glasslvl", 0.0f }, { "comblvl", 1.0f }, { "tinehard", 0.7f }, { "tinedecay", 4.0f }, { "space", 2.0f }, { "bglvl", 0.3f }, { "acttype", 4.0f }, { "trim", 1.1f } } },
            { "Metalla", "Niccolum", { { "glasslvl", 0.0f }, { "comblvl", 1.0f }, { "tinedecay", 10.0f }, { "tinehard", 1.0f }, { "echo", 0.4f }, { "echotime", 560.0f }, { "trim", -2.8f } } },
            { "Metalla", "Stannum", { { "glasslvl", 0.0f }, { "pipelvl", 1.0f }, { "pipeflue", 0.0f }, { "chiff", 0.8f }, { "space", 1.0f }, { "revmix", 0.3f }, { "trim", 8.5f } } },
            { "Metalla", "Plumbum", { { "glasslvl", 0.0f }, { "pipelvl", 1.0f }, { "pipeflue", 0.9f }, { "chiff", 0.6f }, { "space", 3.0f }, { "revmix", 0.5f }, { "trim", 12.3f } } },
            { "Metalla", "Bismuthum", { { "glasslvl", 0.0f }, { "pipelvl", 0.9f }, { "bglvl", 0.6f }, { "acttype", 1.0f }, { "chiff", 0.7f }, { "pipeflue", 0.6f }, { "space", 3.0f }, { "actlvl", 0.3f }, { "trim", 9.1f } } },
            { "Metalla", "Argentum", { { "space", 2.0f }, { "revmix", 0.35f }, { "actlvl", 0.6f }, { "bglvl", 0.4f }, { "acttype", 4.0f }, { "comblvl", 0.3f }, { "morph", 1.2f }, { "trim", -0.9f } } },
            { "Metalla", "Electrum", { { "pressure", 0.892f }, { "moisture", 0.760f }, { "grit", 0.519f }, { "bowspeed", 0.919f }, { "morph", 0.542f }, { "thickness", 0.195f }, { "stiffness", 0.278f }, { "drift", 0.565f }, { "driftrate", 1.363f }, { "resonance", 0.881f }, { "release", 0.025f }, { "case", 0.803f }, { "bray", 0.462f }, { "chladni", 0.279f }, { "chexp", 1.567f }, { "vowel", 0.615f }, { "swell", 5.799f }, { "glasslvl", 0.587f }, { "pluckpos", 0.221f }, { "quill", 0.452f }, { "buff", 0.599f }, { "comblvl", 0.810f }, { "tinehard", 0.853f }, { "tinedecay", 0.450f }, { "pipelvl", 0.087f }, { "pipereg", 0.968f }, { "pipeflue", 0.422f }, { "chiff", 0.998f }, { "pedal", 0.229f }, { "choirs", 1.868f }, { "actlvl", 0.192f }, { "acttype", 3.000f }, { "actvar", 0.172f }, { "bglvl", 0.079f }, { "space", 4.000f }, { "echotype", 3.000f }, { "trim", -0.0f }, { "sand", 0.173f }, { "density", 7.202f }, { "scatter", 0.816f }, { "gpitch", 9.855f }, { "janissary", 0.492f }, { "pendrate", 3.869f }, { "pendlen", 0.946f }, { "pendswing", 0.278f }, { "echo", 0.664f }, { "pedalnoise", 0.455f }, { "seqmode", 1.000f }, { "chance", 0.891f }, { "every", 1.000f }, { "gradus", 5.000f }, { "bdepth", 0.366f }, { "arkdepth", 0.352f }, { "homekey", 7.000f }, { "third", 0.168f }, { "revmix", 0.730f }, { "revdecay", 0.627f } } },
            { "Metalla", "Cinnabaris", { { "pressure", 0.799f }, { "moisture", 0.603f }, { "grit", 0.941f }, { "bowspeed", 0.565f }, { "morph", 0.848f }, { "thickness", 0.659f }, { "stiffness", 0.600f }, { "drift", 0.956f }, { "driftrate", 3.429f }, { "resonance", 0.292f }, { "release", 0.799f }, { "case", 0.532f }, { "bray", 0.353f }, { "chladni", 0.894f }, { "chexp", 2.293f }, { "vowel", 0.245f }, { "swell", 4.689f }, { "glasslvl", 0.949f }, { "pluckpos", 0.425f }, { "quill", 0.416f }, { "buff", 0.340f }, { "tinehard", 0.780f }, { "tinedecay", 0.975f }, { "pipelvl", 0.075f }, { "pipereg", 1.100f }, { "pipeflue", 0.144f }, { "chiff", 0.778f }, { "pedal", 0.116f }, { "choirs", 0.709f }, { "acttype", 4.000f }, { "actvar", 0.020f }, { "space", 1.000f }, { "trim", -0.6f }, { "sand", 0.354f }, { "density", 27.066f }, { "scatter", 0.303f }, { "gpitch", 6.465f }, { "janissary", 0.510f }, { "pendrate", 2.899f }, { "pendlen", 1.131f }, { "pendswing", 0.480f }, { "pedalnoise", 0.395f }, { "chance", 0.121f }, { "gradus", 10.000f }, { "bdepth", 0.721f }, { "syllable", 0.000f }, { "arkdepth", 0.668f }, { "homekey", 3.000f }, { "third", 0.954f }, { "revmix", 0.817f }, { "revdecay", 0.534f } } },
            { "Metalla", "Aurichalcum", { { "pressure", 0.679f }, { "moisture", 0.114f }, { "grit", 0.799f }, { "bowspeed", 0.603f }, { "morph", 2.824f }, { "thickness", 0.565f }, { "stiffness", 0.283f }, { "drift", 0.659f }, { "driftrate", 0.858f }, { "resonance", 0.937f }, { "release", 0.219f }, { "case", 0.975f }, { "bray", 0.464f }, { "chladni", 0.532f }, { "chexp", 1.753f }, { "vowel", 0.789f }, { "swell", 8.254f }, { "glasslvl", 0.623f }, { "jacklvl", 0.384f }, { "pluckpos", 0.313f }, { "quill", 0.518f }, { "buff", 0.837f }, { "tinehard", 0.282f }, { "tinedecay", 0.962f }, { "pipereg", 0.150f }, { "pipeflue", 0.932f }, { "chiff", 0.550f }, { "pedal", 0.144f }, { "choirs", 1.556f }, { "acttype", 3.000f }, { "actvar", 0.311f }, { "space", 4.000f }, { "echotype", 1.000f }, { "trim", -5.1f }, { "density", 47.778f }, { "scatter", 0.055f }, { "gpitch", 8.126f }, { "janissary", 0.197f }, { "pendrate", 2.922f }, { "pendlen", 0.630f }, { "pendswing", 0.862f }, { "pedalnoise", 0.495f }, { "chance", 0.756f }, { "gradus", 3.000f }, { "bdepth", 0.171f }, { "syllable", 2.000f }, { "arkdepth", 0.333f }, { "third", 0.166f }, { "revmix", 0.668f }, { "revdecay", 2.882f } } },
            { "Ligna", "Abies", { { "glasslvl", 0.0f }, { "jacklvl", 1.0f }, { "quill", 0.8f }, { "pluckpos", 0.12f }, { "space", 1.0f }, { "revmix", 0.2f }, { "actlvl", 0.4f }, { "trim", -4.2f } } },
            { "Ligna", "Picea", { { "glasslvl", 0.0f }, { "jacklvl", 1.0f }, { "buff", 0.85f }, { "quill", 0.4f }, { "pluckpos", 0.2f }, { "space", 2.0f }, { "revmix", 0.25f }, { "trim", -0.3f } } },
            { "Ligna", "Buxus", { { "glasslvl", 0.0f }, { "jacklvl", 0.9f }, { "buff", 1.0f }, { "quill", 0.1f }, { "actlvl", 0.7f }, { "pedalnoise", 0.8f }, { "space", 1.0f }, { "trim", 5.3f } } },
            { "Lapides", "Marmor", { { "space", 4.0f }, { "revmix", 0.55f }, { "drift", 0.2f }, { "pressure", 0.6f }, { "trim", 0.7f } } },
            { "Automata", "Succinum", { { "comblvl", 0.8f }, { "glasslvl", 0.4f }, { "barrels", 1.0f }, { "chance", 0.5f }, { "every", 1.0f }, { "bdepth", 0.6f }, { "trim", 1.8f } } },
            { "Automata", "Cera", { { "arkon", 1.0f }, { "morph", 3.0f }, { "arkdepth", 0.8f }, { "syllable", 1.0f }, { "drift", 0.2f }, { "pressure", 0.6f }, { "trim", -6.1f } } },
            { "Automata", "Ebur", { { "barrels", 1.0f }, { "arkon", 1.0f }, { "every", 4.0f }, { "bdepth", 0.5f }, { "arkdepth", 0.5f }, { "morph", 0.4f }, { "resonance", 0.75f }, { "trim", -1.5f } } },
            { "Automata", "Corallium", { { "pressure", 0.352f }, { "moisture", 0.220f }, { "grit", 0.648f }, { "bowspeed", 0.168f }, { "morph", 2.190f }, { "thickness", 0.129f }, { "stiffness", 0.543f }, { "drift", 0.075f }, { "driftrate", 0.021f }, { "resonance", 0.659f }, { "release", 2.930f }, { "case", 0.523f }, { "bray", 0.515f }, { "chladni", 0.841f }, { "chexp", 1.457f }, { "vowel", -0.975f }, { "swell", 5.585f }, { "glasslvl", 0.289f }, { "pluckpos", 0.136f }, { "quill", 0.345f }, { "buff", 0.485f }, { "tinehard", 0.268f }, { "tinedecay", 7.990f }, { "pipelvl", 0.031f }, { "pipereg", 0.652f }, { "pipeflue", 0.228f }, { "chiff", 0.600f }, { "pedal", 0.263f }, { "choirs", 0.905f }, { "actlvl", 0.275f }, { "acttype", 2.000f }, { "actvar", 0.905f }, { "space", 4.000f }, { "trim", 11.2f }, { "sand", 0.571f }, { "density", 14.261f }, { "scatter", 0.036f }, { "gpitch", 7.501f }, { "janissary", 0.238f }, { "pendrate", 0.150f }, { "pendlen", 0.601f }, { "pendswing", 0.555f }, { "orramt", 0.828f }, { "echo", 0.567f }, { "pedalnoise", 0.134f }, { "chance", 0.782f }, { "every", 1.000f }, { "gradus", 11.000f }, { "bdepth", 0.672f }, { "syllable", 2.000f }, { "arkdepth", 0.486f }, { "third", 0.698f }, { "revmix", 0.838f }, { "revdecay", 0.608f } } },
            { "Automata", "Margarita", { { "pressure", 0.163f }, { "moisture", 0.093f }, { "grit", 0.301f }, { "bowspeed", 0.383f }, { "morph", 2.559f }, { "thickness", 0.888f }, { "stiffness", 0.560f }, { "drift", 0.759f }, { "driftrate", 0.217f }, { "resonance", 0.365f }, { "release", 0.010f }, { "case", 0.455f }, { "bray", 0.315f }, { "chladni", 0.458f }, { "chexp", 2.200f }, { "vowel", 0.833f }, { "swell", 3.471f }, { "glasslvl", 0.841f }, { "pluckpos", 0.068f }, { "quill", 0.812f }, { "buff", 0.442f }, { "tinehard", 0.896f }, { "tinedecay", 7.925f }, { "pipelvl", 0.514f }, { "pipereg", 0.339f }, { "pipeflue", 0.962f }, { "chiff", 0.507f }, { "pedal", 0.259f }, { "choirs", 0.113f }, { "acttype", 1.000f }, { "actvar", 0.836f }, { "space", 2.000f }, { "echotype", 2.000f }, { "trim", 2.9f }, { "sand", 0.118f }, { "density", 1.000f }, { "scatter", 0.814f }, { "gpitch", 8.372f }, { "janissary", 0.726f }, { "pendamt", 0.580f }, { "pendrate", 1.191f }, { "pendlen", 0.703f }, { "pendswing", 0.316f }, { "orramt", 0.438f }, { "echo", 0.113f }, { "pedalnoise", 0.423f }, { "chance", 0.449f }, { "every", 5.000f }, { "bdepth", 0.359f }, { "syllable", 0.000f }, { "arkdepth", 0.055f }, { "third", 0.386f }, { "revmix", 0.968f }, { "revdecay", 10.169f } } },
            { "Automata", "Ambra", { { "pressure", 0.245f }, { "moisture", 0.954f }, { "grit", 0.817f }, { "bowspeed", 0.071f }, { "morph", 2.676f }, { "thickness", 0.760f }, { "stiffness", 0.519f }, { "drift", 0.919f }, { "driftrate", 0.042f }, { "resonance", 0.191f }, { "release", 1.441f }, { "case", 0.701f }, { "bray", 0.899f }, { "chladni", 0.586f }, { "chexp", 1.525f }, { "vowel", 0.607f }, { "swell", 5.232f }, { "glasslvl", 0.279f }, { "jacklvl", 0.167f }, { "pluckpos", 0.290f }, { "quill", 0.587f }, { "buff", 0.876f }, { "tinehard", 0.452f }, { "tinedecay", 2.978f }, { "pipelvl", 0.810f }, { "pipereg", 1.706f }, { "pipeflue", 0.190f }, { "chiff", 0.087f }, { "pedal", 0.625f }, { "choirs", 0.968f }, { "actlvl", 0.422f }, { "acttype", 1.000f }, { "actvar", 0.934f }, { "bglvl", 0.192f }, { "space", 4.000f }, { "echotype", 1.000f }, { "roomtone", 0.079f }, { "trim", -3.8f }, { "sand", 0.795f }, { "density", 13.951f }, { "scatter", 0.173f }, { "gpitch", 7.963f }, { "janissary", 0.816f }, { "pendrate", 0.100f }, { "pendlen", 1.137f }, { "pendswing", 0.693f }, { "orramt", 0.184f }, { "pedalnoise", 0.660f }, { "seqmode", 1.000f }, { "chance", 0.455f }, { "every", 7.000f }, { "gradus", 9.000f }, { "bdepth", 0.870f }, { "arkon", 1.000f }, { "arkdepth", 0.366f }, { "third", 0.038f }, { "revmix", 0.436f }, { "revdecay", 4.377f } } },
            { "Automata", "Pix", { { "pressure", 0.543f }, { "moisture", 0.075f }, { "grit", 0.058f }, { "bowspeed", 0.673f }, { "morph", 1.240f }, { "thickness", 0.716f }, { "stiffness", 0.523f }, { "drift", 0.515f }, { "driftrate", 2.364f }, { "resonance", 0.056f }, { "release", 1.074f }, { "case", 0.289f }, { "bray", 0.079f }, { "chladni", 0.501f }, { "chexp", 1.609f }, { "vowel", -0.309f }, { "swell", 5.394f }, { "glasslvl", 0.624f }, { "pluckpos", 0.459f }, { "quill", 0.031f }, { "buff", 0.851f }, { "tinehard", 0.600f }, { "tinedecay", 0.638f }, { "pipereg", 1.748f }, { "pipeflue", 0.569f }, { "chiff", 0.905f }, { "pedal", 0.068f }, { "choirs", 1.171f }, { "acttype", 2.000f }, { "actvar", 0.234f }, { "bglvl", 0.571f }, { "space", 2.000f }, { "echotype", 2.000f }, { "roomtone", 0.036f }, { "trim", 1.9f }, { "sand", 0.434f }, { "density", 1.385f }, { "scatter", 0.025f }, { "gpitch", 1.530f }, { "janissary", 0.828f }, { "pendrate", 1.274f }, { "pendlen", 1.917f }, { "pendswing", 0.678f }, { "echo", 0.418f }, { "pedalnoise", 0.859f }, { "chance", 0.961f }, { "every", 4.000f }, { "gradus", 9.000f }, { "bdepth", 0.838f }, { "syllable", 2.000f }, { "arkdepth", 0.121f }, { "homekey", 1.000f }, { "third", 0.879f }, { "revmix", 0.953f }, { "revdecay", 8.138f } } },
            { "Automata", "Sal", { { "pressure", 0.163f }, { "moisture", 0.093f }, { "grit", 0.301f }, { "bowspeed", 0.383f }, { "morph", 2.559f }, { "thickness", 0.888f }, { "stiffness", 0.560f }, { "drift", 0.759f }, { "driftrate", 0.217f }, { "resonance", 0.365f }, { "release", 0.010f }, { "case", 0.455f }, { "bray", 0.315f }, { "chladni", 0.458f }, { "chexp", 2.200f }, { "vowel", 0.833f }, { "swell", 3.471f }, { "glasslvl", 0.841f }, { "pluckpos", 0.068f }, { "quill", 0.812f }, { "buff", 0.442f }, { "tinehard", 0.896f }, { "tinedecay", 7.925f }, { "pipelvl", 0.514f }, { "pipereg", 0.339f }, { "pipeflue", 0.962f }, { "chiff", 0.507f }, { "pedal", 0.259f }, { "choirs", 0.113f }, { "acttype", 1.000f }, { "actvar", 0.836f }, { "space", 2.000f }, { "echotype", 2.000f }, { "trim", 6.1f }, { "sand", 0.118f }, { "density", 1.000f }, { "scatter", 0.814f }, { "gpitch", 8.372f }, { "janissary", 0.726f }, { "pendamt", 0.580f }, { "pendrate", 1.191f }, { "pendlen", 0.703f }, { "pendswing", 0.316f }, { "orramt", 0.438f }, { "echo", 0.113f }, { "pedalnoise", 0.423f }, { "chance", 0.449f }, { "every", 5.000f }, { "bdepth", 0.359f }, { "syllable", 0.000f }, { "arkdepth", 0.055f }, { "homekey", 11.000f }, { "third", 0.924f }, { "revmix", 0.679f }, { "revdecay", 0.596f } } },
            { "Extrema", "Sulphur", { { "grit", 1.0f }, { "pressure", 1.0f }, { "moisture", 0.0f }, { "bowspeed", 1.0f }, { "resonance", 0.98f }, { "bray", 1.0f }, { "case", 1.0f }, { "drift", 1.0f }, { "driftrate", 4.0f }, { "trim", -10.0f } } },
            { "Extrema", "Arsenicum", { { "moisture", 1.0f }, { "pressure", 0.15f }, { "resonance", 0.98f }, { "revmix", 0.8f }, { "revdecay", 12.0f }, { "space", 4.0f }, { "release", 8.0f }, { "trim", 1.9f } } },
            { "Extrema", "Vitriolum", { { "morph", 1.0f }, { "grit", 1.0f }, { "drift", 1.0f }, { "driftrate", 4.0f }, { "resonance", 0.95f }, { "chladni", 1.0f }, { "trim", -0.7f } } },
            { "Extrema", "Realgar", { { "morph", 2.0f }, { "grit", 1.0f }, { "bray", 1.0f }, { "resonance", 0.98f }, { "bowspeed", 0.1f }, { "pressure", 1.0f }, { "trim", -4.4f } } },
            { "Extrema", "Auripigmentum", { { "morph", 3.0f }, { "pressure", 1.0f }, { "grit", 0.9f }, { "resonance", 0.98f }, { "vowel", 1.0f }, { "trim", -10.6f } } },
            { "Extrema", "Nitrum", { { "revmix", 0.0f }, { "case", 1.0f }, { "bray", 0.8f }, { "resonance", 0.3f }, { "grit", 0.6f }, { "trim", -12.1f } } },
            { "Extrema", "Calx", { { "grit", 1.0f }, { "pressure", 0.95f }, { "bowspeed", 0.15f }, { "morph", 0.6f }, { "resonance", 0.85f }, { "trim", -0.3f } } },
            { "Extrema", "Antimonium", { { "jacklvl", 0.6f }, { "comblvl", 0.6f }, { "pipelvl", 0.5f }, { "actlvl", 0.5f }, { "barrels", 1.0f }, { "arkon", 1.0f }, { "space", 3.0f }, { "revmix", 0.45f }, { "bglvl", 0.3f }, { "acttype", 4.0f }, { "trim", -2.7f } } },
        };
        return list;
    }

    const std::vector<std::pair<const char*, float>>& presetBase()
    {
        static const std::vector<std::pair<const char*, float>> base = []
        {
            // the values the first presets were made on, then every other parameter at its default
            std::vector<std::pair<const char*, float>> v = {
                { "pressure", 0.65f }, { "moisture", 0.25f }, { "grit", 0.4f }, { "bowspeed", 0.5f }, { "morph", 0.0f },
                { "thickness", 0.4f }, { "stiffness", 0.5f }, { "drift", 0.25f }, { "driftrate", 0.5f }, { "resonance", 0.6f },
                { "attack", 0.03f }, { "release", 1.2f }, { "level", 0.8f }, { "case", 0.5f }, { "bray", 0.35f },
                { "chladni", 0.0f }, { "chexp", 1.9f }, { "temper", 1.0f }, { "homekey", 0.0f }, { "third", 0.3f },
                { "revmix", 0.3f }, { "revdecay", 3.5f } };
            for (const auto& d : HyaloProcessor::paramDefs())
            {
                const juce::String id (d.id);
                if (id == "searchdist" || id == "keeproom" || id == "keepstops" || id == "keeptuning") continue;
                bool have = false;
                for (auto& kv : v) if (id == kv.first) have = true;
                if (! have) v.push_back ({ d.id, d.def });
            }
            return v;
        }();
        return base;
    }
}

int HyaloProcessor::getNumPrograms() { return (int) presets().size(); }

juce::String HyaloProcessor::getProgramFolder (int i)
{
    return juce::isPositiveAndBelow (i, (int) presets().size()) ? juce::String (presets()[(size_t) i].folder) : juce::String();
}

const juce::String HyaloProcessor::getProgramName (int i)
{
    return juce::isPositiveAndBelow (i, (int) presets().size()) ? juce::String (presets()[(size_t) i].name) : juce::String();
}

void HyaloProcessor::setCurrentProgram (int i)
{
    if (! juce::isPositiveAndBelow (i, (int) presets().size()))
        return;
    // Hosts (Logic among them) re-select the saved program number right after restoring a session.
    // Applying the preset then would overwrite the restored settings, so that one call is skipped.
    if (restoringState && i == currentProgram) { restoringState = false; return; }
    restoringState = false;
    currentProgram = i;
    auto set = [this] (const char* id, float v)
    {
        if (auto* p = apvts.getParameter (id))
            p->setValueNotifyingHost (p->convertTo0to1 (v));
    };
    for (const auto& kv : presetBase()) set (kv.first, kv.second);
    for (const auto& kv : presets()[(size_t) i].values) set (kv.first, kv.second);
}

void HyaloProcessor::selectSlot (int slot)
{
    if (slot == abSlot) return;
    abStore[abSlot] = apvts.copyState();
    abSlot = slot;
    if (abStore[slot].isValid())
        apvts.replaceState (abStore[slot].createCopy());
}

void HyaloProcessor::copyAtoB()
{
    // copy the slot you are on into the other one and move there, so the copy is what you now hear and edit
    const int other = 1 - abSlot;
    abStore[other] = apvts.copyState();
    abStore[abSlot] = apvts.copyState();
    abSlot = other;
}

//==============================================================================
// Search
float HyaloProcessor::measureLoudness()
{
    const int rate = 48000, len = rate * 6 / 10;
    std::vector<std::unique_ptr<FaustBase>> vs;
    std::vector<ZoneUI> uis (3);
    const int notes[3] = { 48, 55, 64 };
    for (int i = 0; i < 3; ++i)
    {
        vs.emplace_back (createVoiceDSP());
        vs.back()->buildUserInterface (&uis[(size_t) i]);
        vs.back()->init (rate);
        for (const auto& d : paramDefs())
            if (*d.faustLabel != 0)
                if (auto* z = uis[(size_t) i].get (d.faustLabel)) *z = param (d.id);
        if (auto* z = uis[(size_t) i].get ("freq")) *z = (float) juce::MidiMessage::getMidiNoteInHertz (notes[i]);
        if (auto* z = uis[(size_t) i].get ("gain")) *z = 0.75f;
        if (auto* z = uis[(size_t) i].get ("gate")) *z = 1.0f;
    }
    std::unique_ptr<FaustBase> f (createFxDSP());
    ZoneUI fu; f->buildUserInterface (&fu); f->init (rate);
    for (const auto& d : paramDefs())
        if (*d.faustLabel != 0)
            if (auto* z = fu.get (d.faustLabel)) *z = param (d.id);
    if (auto* z = fu.get ("Output Trim")) *z = 0.0f;
    std::vector<float> l (256), r (256), ol (256), orr (256), al (256), ar (256);
    double sum = 0.0; long count = 0;
    for (int pos = 0; pos < len; pos += 256)
    {
        std::fill (al.begin(), al.end(), 0.0f); std::fill (ar.begin(), ar.end(), 0.0f);
        for (auto& v : vs)
        {
            float* o[2] = { l.data(), r.data() };
            v->compute (256, nullptr, o);
            for (int i = 0; i < 256; ++i) { al[(size_t) i] += l[(size_t) i]; ar[(size_t) i] += r[(size_t) i]; }
        }
        float* in[2] = { al.data(), ar.data() }; float* out[2] = { ol.data(), orr.data() };
        f->compute (256, in, out);
        if (pos > rate / 10)
            for (int i = 0; i < 256; ++i)
                if (std::isfinite (ol[(size_t) i])) { sum += 0.5 * ((double) ol[(size_t) i] * ol[(size_t) i] + (double) orr[(size_t) i] * orr[(size_t) i]); ++count; }
    }
    return (float) std::sqrt (sum / (double) juce::jmax (1L, count));
}

void HyaloProcessor::balanceLoudness()
{
    const float rms = measureLoudness();
    const float reference = 0.05f;   // about -26 dBFS RMS for the test chord
    const float trimDb = rms > 1.0e-6f ? juce::jlimit (-24.0f, 18.0f, juce::Decibels::gainToDecibels (reference / rms)) : 0.0f;
    if (auto* p = apvts.getParameter ("trim")) p->setValueNotifyingHost (p->convertTo0to1 (trimDb));
}

void HyaloProcessor::throwState()
{
    // Move every sound parameter part of the way (Search distance) towards a fresh random value,
    // within limits that keep the loops stable, then even out the loudness.
    const float dist = param ("searchdist");
    const bool keepRoom = param ("keeproom") > 0.5f, keepStops = param ("keepstops") > 0.5f, keepTuning = param ("keeptuning") > 0.5f;
    if (history.empty()) history.push_back ({ apvts.copyState(), param ("morph") / 3.0f, juce::jlimit (0.0f, 1.0f, 0.5f * (param ("grit") + param ("pressure"))) });

    static const juce::StringArray fixed { "level", "trim", "searchdist", "keeproom", "keepstops", "keeptuning", "freeze", "strict", "figures", "sing" };
    static const juce::StringArray room  { "space", "revmix", "revdecay", "echo", "echotype", "echotime", "roomtone" };
    static const juce::StringArray stops { "glasslvl", "jacklvl", "pluckpos", "quill", "buff", "choirs", "comblvl", "tinehard", "tinedecay",
                                           "pipelvl", "pipereg", "pipeflue", "chiff", "pedal", "actlvl", "acttype", "actvar", "bglvl", "pedalnoise" };
    static const juce::StringArray tuning { "temper", "homekey" };
    static const juce::StringArray layerLevels { "jacklvl", "comblvl", "pipelvl", "sand", "pendamt", "orramt", "echo", "bglvl", "roomtone", "actlvl" };
    for (const auto& d : paramDefs())
    {
        const juce::String id (d.id);
        if (fixed.contains (id) || (keepRoom && room.contains (id)) || (keepStops && stops.contains (id)) || (keepTuning && tuning.contains (id)))
            continue;
        auto* p = apvts.getParameter (id);
        if (p == nullptr) continue;
        float target = rng.nextFloat();
        if (layerLevels.contains (id) && rng.nextFloat() < 0.6f) target = 0.0f;   // most layers stay off in any one throw
        if (id == "barrels" || id == "arkon") target = rng.nextFloat() < 0.25f ? 1.0f : 0.0f;
        const float now = p->getValue();
        p->setValueNotifyingHost (now + dist * (target - now));
    }
    // stability: never full pressure, grit and resonance together; keep some glass or a layer sounding
    auto clampP = [this] (const char* id, float hi) { if (param (id) > hi) if (auto* p = apvts.getParameter (id)) p->setValueNotifyingHost (p->convertTo0to1 (hi)); };
    if (param ("pressure") > 0.85f && param ("grit") > 0.8f) clampP ("resonance", 0.9f);
    clampP ("resonance", 0.96f);
    if (param ("glasslvl") < 0.2f && param ("jacklvl") < 0.2f && param ("comblvl") < 0.2f && param ("pipelvl") < 0.2f)
        if (auto* p = apvts.getParameter ("glasslvl")) p->setValueNotifyingHost (0.8f);
    balanceLoudness();

    history.push_back ({ apvts.copyState(), param ("morph") / 3.0f, juce::jlimit (0.0f, 1.0f, 0.5f * (param ("grit") + param ("pressure"))) });
    if (history.size() > 16) history.erase (history.begin());
    historyPos = (int) history.size() - 1;
}

void HyaloProcessor::recallThrow (int index)
{
    if (! juce::isPositiveAndBelow (index, (int) history.size())) return;
    const float dist = param ("searchdist");
    const bool kr = param ("keeproom") > 0.5f, ks = param ("keepstops") > 0.5f, kt = param ("keeptuning") > 0.5f;
    apvts.replaceState (history[(size_t) index].state.createCopy());
    // the search settings are yours, not part of any throw
    auto set = [this] (const char* id, float v) { if (auto* p = apvts.getParameter (id)) p->setValueNotifyingHost (p->convertTo0to1 (v)); };
    set ("searchdist", dist); set ("keeproom", kr ? 1.0f : 0.0f); set ("keepstops", ks ? 1.0f : 0.0f); set ("keeptuning", kt ? 1.0f : 0.0f);
    historyPos = index;
}

//==============================================================================
// Mechanisms: barrels, dice, ark
mech::Pins HyaloProcessor::getPins() const
{
    mech::Pins p {};
    for (size_t i = 0; i < p.size(); ++i) p[i] = pins[i].load();
    return p;
}

static juce::String pinsToString (const mech::Pins& p)
{
    juce::String s;
    for (auto b : p) s += juce::String::toHexString ((int) b).paddedLeft ('0', 2);
    return s;
}

void HyaloProcessor::togglePin (int state, int row)
{
    if (! juce::isPositiveAndBelow (state, 16) || ! juce::isPositiveAndBelow (row, (int) mech::numRows)) return;
    pins[(size_t) state].store ((uint8_t) (pins[(size_t) state].load() ^ (1u << row)));
    apvts.state.setProperty ("pins", pinsToString (getPins()), nullptr);
}

void HyaloProcessor::repinInterior()
{
    auto p = getPins();
    juce::Random r;
    mech::repin (p, r);
    for (size_t i = 0; i < p.size(); ++i) pins[i].store (p[i]);
    apvts.state.setProperty ("pins", pinsToString (p), nullptr);
}

void HyaloProcessor::setArkText (const juce::String& t)
{
    apvts.state.setProperty ("arktext", t, nullptr);
    auto syl = mech::scan (t, param ("strict") > 0.5f);
    {
        const juce::SpinLock::ScopedLockType lock (arkLock);
        arkSyl = std::move (syl);
    }
    arkVersion.fetch_add (1);
}

void HyaloProcessor::loadMechanismState()
{
    const auto hex = apvts.state.getProperty ("pins").toString();
    if (hex.length() == 32)
        for (int i = 0; i < 16; ++i)
            pins[(size_t) i].store ((uint8_t) hex.substring (i * 2, i * 2 + 2).getHexValue32());
    setArkText (getArkText());
}

void HyaloProcessor::stepBarrels (long step)
{
    const bool dice = param ("seqmode") > 0.5f;
    const bool cadence = (step % 8) == 7;   // fixed cadence slot, as in the dice games
    if (dice)
    {
        const int sum = 2 + rng.nextInt (6) + rng.nextInt (6);
        uiDice.store (sum);
        curState = cadence ? 15 : mech::diceState (sum);
    }
    else
    {
        const int b = (int) (step % 2);   // the two barrels alternate, as on Winkel's Componium
        if (cadence) varIdx[b] = 7;
        else if (rng.nextFloat() < param ("chance")) varIdx[b] = rng.nextInt (7);   // the roulette shifts the idle barrel
        else varIdx[b] = (varIdx[b] + 1) % 7;
        curState = b * 8 + varIdx[b];
    }
    uiState.store (curState);
}

void HyaloProcessor::advanceMechanisms (int n)
{
    const double dppq = (double) n / sr * hostBpm / 60.0;
    if (! hostPlaying) ppq += dppq;
    const double barLen = (double) tsNum * 4.0 / (double) tsDen;
    const long bar = (long) std::floor (ppq / barLen);
    uiBarPhase.store ((float) (ppq / barLen - (double) bar));
    uiPpq.store (ppq);

    for (auto& t : modTarget) t = 0.0f;

    if (param ("barrels") > 0.5f)
    {
        const int every = juce::jmax (1, juce::roundToInt (param ("every")));
        const long step = bar >= 0 ? bar / every : 0;
        if (step != lastStep) { lastStep = step; stepBarrels (step); }

        const float depth = param ("bdepth");
        const uint8_t mask = pins[(size_t) curState].load();
        for (int r = 0; r < mech::numRows; ++r)
            if (mask & (1u << r)) modTarget[(size_t) r] = depth * mech::rowLift (r);

        const auto partials = mech::swellPartials (juce::roundToInt (param ("gradus")));
        const int ratio = partials[(size_t) curState % partials.size()];
        uiSwell.store (ratio);
        modTarget[mSwell] = (float) ratio - param ("swell");
    }
    else
        lastStep = -1;

    // Double pendulum (Daniel Bernoulli, 1730s): two arms, the lower one chaotic. Integrated with RK4
    // at control rate; its angles steer pressure, grit, material and moisture.
    if (param ("pendamt") > 0.001f)
    {
        const float swing = param ("pendswing");
        if (std::abs (swing - lastSwing) > 0.02f) { pend[0] = swing * 2.6; pend[1] = swing * 3.0; pend[2] = pend[3] = 0.0; lastSwing = swing; }
        const double l2 = param ("pendlen"), g = 9.81, dtTotal = (double) n / sr * param ("pendrate") * 2.0;
        auto deriv = [l2, g] (const double* y, double* d)
        {
            const double t1 = y[0], t2 = y[1], w1 = y[2], w2 = y[3], del = t1 - t2;
            const double den = 3.0 - std::cos (2.0 * del);   // equal masses, l1 = 1
            d[0] = w1; d[1] = w2;
            d[2] = (-g * 3.0 * std::sin (t1) - g * std::sin (t1 - 2.0 * t2) - 2.0 * std::sin (del) * (w2 * w2 * l2 + w1 * w1 * std::cos (del))) / den;
            d[3] = 2.0 * std::sin (del) * (w1 * w1 * 2.0 + g * 2.0 * std::cos (t1) + w2 * w2 * l2 * std::cos (del)) / (l2 * den);
        };
        const int steps = 4;
        const double h = dtTotal / steps;
        for (int st = 0; st < steps; ++st)
        {
            double k1[4], k2[4], k3[4], k4[4], tmp[4];
            deriv (pend, k1);
            for (int i = 0; i < 4; ++i) tmp[i] = pend[i] + 0.5 * h * k1[i];
            deriv (tmp, k2);
            for (int i = 0; i < 4; ++i) tmp[i] = pend[i] + 0.5 * h * k2[i];
            deriv (tmp, k3);
            for (int i = 0; i < 4; ++i) tmp[i] = pend[i] + h * k3[i];
            deriv (tmp, k4);
            for (int i = 0; i < 4; ++i) pend[i] += h / 6.0 * (k1[i] + 2 * k2[i] + 2 * k3[i] + k4[i]);
        }
        for (int i = 2; i < 4; ++i) pend[i] = juce::jlimit (-40.0, 40.0, pend[i]);
        const float a = param ("pendamt");
        modTarget[mech::rPressure] += a * 0.25f * (float) std::sin (pend[0]);
        modTarget[mech::rGrit]     += a * 0.3f * (float) (0.5 - 0.5 * std::cos (pend[1]));
        modTarget[mech::rMorph]    += a * 0.9f * (float) std::sin (pend[1]);
        modTarget[mech::rMoisture] += a * 0.3f * (float) std::sin (pend[0] - pend[1]);
        uiPend[0].store ((float) pend[0]); uiPend[1].store ((float) pend[1]);
    }

    // Orrery: Mercury, Venus, Earth and Mars at their sidereal periods (0.2408, 0.6152, 1, 1.8809 years)
    if (param ("orramt") > 0.001f)
    {
        static const double periods[4] = { 0.2408, 0.6152, 1.0, 1.8809 };
        const double dYear = (double) n / sr / juce::jmax (0.5f, param ("orryear"));
        for (int i = 0; i < 4; ++i) { orbit[i] = std::fmod (orbit[i] + dYear / periods[i], 1.0); uiOrbit[i].store ((float) orbit[i]); }
        const float a = param ("orramt"), tp = juce::MathConstants<float>::twoPi;
        modTarget[mech::rChladni]    += a * 0.4f * (0.5f + 0.5f * std::sin (tp * (float) orbit[0]));
        modTarget[mVowel]            += a * 0.8f * std::sin (tp * (float) orbit[1]);
        modTarget[mech::rResonance]  += a * 0.12f * std::sin (tp * (float) orbit[2]);
        modTarget[mSwell]            += a * 1.5f * std::sin (tp * (float) orbit[3]);
    }

    playFigures();
    singArk();
    janissary();

    // per-chunk glide towards the barrel state
    const float k = 1.0f - std::exp (-(float) n / (float) (sr * 0.12));
    for (int m = 0; m < numMods; ++m) modNow[(size_t) m] += (modTarget[(size_t) m] - modNow[(size_t) m]) * k;

    // the ark adds the syllable rhythm on top, without the glide
    uiSyllable.store (-1);
    if (param ("arkon") > 0.5f)
    {
        if (arkVersionAudio != arkVersion.load())
        {
            const juce::SpinLock::ScopedTryLockType lock (arkLock);
            if (lock.isLocked()) { arkSylAudio = arkSyl; arkVersionAudio = arkVersion.load(); }
        }
        if (! arkSylAudio.empty())
        {
            static const double units[3] = { 1.0, 0.5, 0.25 };
            const double u = units[juce::jlimit (0, 2, juce::roundToInt (param ("syllable")))];
            double total = 0.0;
            for (auto& sy : arkSylAudio) total += sy.longQ ? 2.0 * u : u;
            double t = std::fmod (juce::jmax (0.0, ppq), total), acc = 0.0;
            for (size_t i = 0; i < arkSylAudio.size(); ++i)
            {
                const double d = arkSylAudio[i].longQ ? 2.0 * u : u;
                if (t < acc + d)
                {
                    const float ph = (float) ((t - acc) / d), depth = param ("arkdepth");
                    const float press = arkSylAudio[i].longQ ? 0.22f * (1.0f - 0.25f * ph) : 0.18f * std::exp (-5.0f * ph) - 0.08f;
                    modNow[mech::rPressure] += depth * (press + (ph < 0.08f ? 0.1f : 0.0f));
                    modNow[mVowel] = depth * arkSylAudio[i].vowel;
                    uiSyllable.store ((int) i);
                    break;
                }
                acc += d;
            }
        }
    }
}

//==============================================================================
// Componium and dice game as music: each barrel state (or dice throw) carries a figure that the barrels
// play on the keys you hold, sixteenth by sixteenth. Characters: '.' rest, '-' hold, 0-3 chord tone,
// a-d chord tone an octave up, A-D an octave down. State 7 and 15 are the cadences.
static const char* figureTable[16] = {
    "0---1---2---1---", "0.2.1.2.0.2.1.2.", "01210121a-2-1-0-", "0-a-2-a-1-a-2-a-",
    "A-0-1-2-3-2-1-0-", "0..1..2..a..2.1.", "aa22110022110022", "0-2-b-2-0-2-b-2-",
    "a2a1a0a2b2b1b0b2", "0.0.2.2.1.1.a.a.", "D-C-B-A-0-1-2-3-", "0--2--1--a--2--1",
    "02a202a2b1b1b1b1", "0-------a-------", "3210321032103210", "0---------------" };
// cadence figures for states 7 and 15 are the plainest: the chord, then a held bass
static const int figureFor[16] = { 0, 1, 2, 3, 4, 5, 6, 13, 8, 9, 10, 11, 12, 14, 7, 15 };

const char* HyaloProcessor::figureForState (int state) { return figureTable[figureFor[juce::jlimit (0, 15, state)]]; }

void HyaloProcessor::playFigures()
{
    const bool on = param ("figures") > 0.5f;
    const long step = (long) std::floor (ppq * 4.0);
    if (! on || heldKeys.isEmpty())
    {
        if (figNote >= 0) { noteOff (figNote); figNote = -1; }
        lastFigStep = step;
        return;
    }
    if (step == lastFigStep) return;
    lastFigStep = step;
    const int state = param ("barrels") > 0.5f ? curState : 0;
    const juce::String fig (figureTable[figureFor[juce::jlimit (0, 15, state)]]);
    const auto c = fig[(int) (step % 16)];
    if (c == '-') return;
    if (figNote >= 0) { noteOff (figNote); figNote = -1; }
    if (c == '.') return;
    auto keys = heldKeys; keys.sort();
    int idx = 0, oct = 0;
    if (c >= '0' && c <= '3') idx = c - '0';
    else if (c >= 'a' && c <= 'd') { idx = c - 'a'; oct = 12; }
    else if (c >= 'A' && c <= 'D') { idx = c - 'A'; oct = -12; }
    const int note = juce::jlimit (0, 127, keys[idx % keys.size()] + oct + 12 * (idx / keys.size()));
    noteOn (note, heldVel * ((step % 4) == 0 ? 1.0f : 0.8f));
    figNote = note;
}

// The Ark sings: each syllable of the text becomes a note. Pitches walk number columns in the manner of
// Kircher's pinakes (scale degrees 1-8, not transcriptions of his tables) in the home key; long syllables
// get long notes. Held keys keep sounding underneath.
void HyaloProcessor::singArk()
{
    const int syl = uiSyllable.load();
    if (param ("sing") < 0.5f || param ("arkon") < 0.5f || syl < 0)
    {
        if (sungNote >= 0) { noteOff (sungNote); sungNote = -1; }
        lastSyl = -1;
        return;
    }
    if (syl == lastSyl) return;
    lastSyl = syl;
    static const int columns[6][8] = { { 5, 5, 6, 5, 4, 3, 2, 1 }, { 3, 4, 5, 5, 6, 5, 4, 3 }, { 1, 3, 5, 8, 7, 5, 6, 5 },
                                       { 8, 7, 6, 5, 4, 5, 3, 2 }, { 5, 6, 7, 8, 6, 5, 4, 5 }, { 3, 2, 1, 2, 3, 4, 2, 1 } };
    static const int major[8] = { 0, 2, 4, 5, 7, 9, 11, 12 };
    const int line = (syl / 8) % 6, deg = columns[line][syl % 8] - 1;
    const int tonic = 60 + juce::roundToInt (param ("homekey"));
    if (sungNote >= 0) noteOff (sungNote);
    bool longQ = false;
    if (juce::isPositiveAndBelow (syl, (int) arkSylAudio.size())) longQ = arkSylAudio[(size_t) syl].longQ;
    sungNote = tonic + major[deg];
    noteOn (sungNote, longQ ? 0.85f : 0.65f);
}

// Janissary stop (fortepianos and Maelzel's Panharmonicon, c. 1800): bass drum, cymbal and triangle.
// With the barrels running they follow the barrels: drum on each step and on the bar, cymbal on the
// back beats when the state lifts the bray row, triangle on the off-beats when it lifts speed. Without
// the barrels the sustain pedal works the drum and cymbal, as the Janissary pedal did.
void HyaloProcessor::janissary()
{
    if (param ("janissary") < 0.001f) return;
    const long beat = (long) std::floor (ppq), eighth = (long) std::floor (ppq * 2.0);
    if (param ("barrels") > 0.5f)
    {
        const uint8_t mask = pins[(size_t) curState].load();
        if (beat != lastBeat)
        {
            const int inBar = (int) (((beat % tsNum) + tsNum) % tsNum);
            if (inBar == 0) hit (drumZone);
            if ((inBar % 2) == 1 && (mask & (1u << mech::rBray))) hit (cymbalZone);
        }
        if (eighth != lastEighth && (eighth % 2) == 1 && (mask & (1u << mech::rSpeed))) hit (triangleZone);
    }
    else if (sustainDown && ! lastSustainHit) { hit (drumZone); hit (cymbalZone); }
    lastSustainHit = sustainDown;
    lastBeat = beat; lastEighth = eighth;
}

void HyaloProcessor::hit (FAUSTFLOAT* zone)
{
    if (zone != nullptr) *zone = (FAUSTFLOAT) (((int) *zone + 1) % 1000);
}

void HyaloProcessor::applyLinks()
{
    for (auto* vp : { &voices[0], &voices[1], &voices[2], &voices[3], &voices[4], &voices[5], &drones[0], &drones[1] })
        for (auto& l : vp->links)
        {
            float x = l.value->load();
            if (l.mod >= 0) x = juce::jlimit (l.lo, l.hi, x + modNow[(size_t) l.mod]);
            *l.zone = x;
        }
}

//==============================================================================
juce::AudioProcessorEditor* HyaloProcessor::createEditor()
{
    return new HyaloEditor (*this);
}

void HyaloProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    apvts.state.setProperty ("program", currentProgram, nullptr);
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void HyaloProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
        {
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
            currentProgram = (int) apvts.state.getProperty ("program", 0);
            restoringState = true;
            loadMechanismState();
        }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new HyaloProcessor();
}
