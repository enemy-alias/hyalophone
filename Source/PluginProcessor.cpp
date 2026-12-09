#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <juce_dsp/juce_dsp.h>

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
        { "dronewidth", "",                   "Drone Width",          0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "dronedepth", "",                   "Drone Depth",          0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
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
        { "janmode",    "",                   "Janissary Strike",     0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "combstyle",  "Comb Style",         "Comb Style",           0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "master",     "",                   "Master Volume",      -48.0f,  6.0f,  0.0f,  -1.0f,  "dB", false },
        { "janinst",    "",                   "Janissary Instrument", 0.0f,  4.0f,  0.0f,  -1.0f,  "",   false },
        { "echodiv",    "",                   "Echo Sync",            0.0f,  8.0f,  0.0f,  -1.0f,  "",   false },
        { "echowarp",   "",                   "Echo Warp",            0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "glassw", "Glass Width", "Glass Width", 0.0f, 1.0f, 0.5f, -1.0f, "", true },
        { "glassd", "Glass Depth", "Glass Depth", 0.0f, 1.0f, 0.0f, -1.0f, "", true },
        { "jackw", "Jacks Width", "Jacks Width", 0.0f, 1.0f, 0.5f, -1.0f, "", true },
        { "jackd", "Jacks Depth", "Jacks Depth", 0.0f, 1.0f, 0.0f, -1.0f, "", true },
        { "combw", "Comb Width", "Comb Width", 0.0f, 1.0f, 0.5f, -1.0f, "", true },
        { "combd", "Comb Depth", "Comb Depth", 0.0f, 1.0f, 0.0f, -1.0f, "", true },
        { "pipew", "Pipes Width", "Pipes Width", 0.0f, 1.0f, 0.5f, -1.0f, "", true },
        { "piped", "Pipes Depth", "Pipes Depth", 0.0f, 1.0f, 0.0f, -1.0f, "", true },
        { "mwidth",     "",                   "Width",                0.0f,  1.0f,  0.5f,  -1.0f,  "",   false },
        { "mdepth",     "",                   "Depth",                0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "trumpet",    "Trumpet",            "Trumpet",              0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "treadle",    "",                   "Treadle",              0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "florid",     "",                   "Ark Style",            0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "pendamt",    "",                   "Pendulum",             0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "pendrate",   "",                   "Pendulum Rate",        0.1f,  4.0f,  1.0f,   1.0f,  "",   false },
        { "pendlen",    "",                   "Pendulum Arms",        0.3f,  2.0f,  1.0f,  -1.0f,  "",   false },
        { "pendswing",  "",                   "Pendulum Swing",       0.05f, 1.0f,  0.6f,  -1.0f,  "",   false },
        { "orramt",     "",                   "Orrery",               0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "orryear",    "",                   "Orrery Year",          2.0f,240.0f, 30.0f,  30.0f,  "s",  false },
        { "railon",     "",                   "Rail On",              0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "spinon",     "",                   "Spindle On",           0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "caseon",     "",                   "Case On",              0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "jackon",     "",                   "Jacks On",             0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "combon",     "",                   "Comb On",              0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "panon",      "",                   "Panharmonicon On",     0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "acton",      "",                   "Action On",            0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "roomon",     "",                   "Room On",              0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "sandon",     "",                   "Sand On",              0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "pendon",     "",                   "Pendulum On",          0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "orron",      "",                   "Orrery On",            0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "droneon",    "",                   "Drone On",             0.0f,  1.0f,  1.0f,  -1.0f,  "",   false },
        { "idle",       "",                   "When Idle",            0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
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
        const bool stepped = pid == "echodiv" || pid == "dronefifth" || pid == "figures" || pid == "sing" || pid == "freeze" || pid == "keeproom" || pid == "keepstops"
                          || pid == "keeptuning" || pid == "idle" || pid == "strict" || pid == "florid" || pid == "janmode" || pid == "syllable" || pid == "droneoct" || pid == "dronenote"
                          || pid == "pipereg" || pid == "choirs" || pid == "janinst" || pid == "temper" || pid == "homekey" || pid == "barrels" || pid == "seqmode" || pid == "every"
                          || pid == "gradus" || pid == "arkon" || pid == "strict" || pid == "syllable" || pid == "space"
                          || pid == "acttype" || pid == "echotype" || pid == "janmode" || pid == "idle" || pid == "florid" || pid == "freeze" || pid == "keeproom" || pid == "keepstops" || pid == "keeptuning"
                          || pid == "figures" || pid == "sing" || pid == "dronenote" || pid == "droneoct" || pid == "dronefifth"
                          || (pid.endsWith ("on") && pid != "arkon" && d.max == 1.0f && d.def == 1.0f);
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
                    auto* sw = switchFor (d.id);
                    v.links.push_back ({ z, apvts.getRawParameterValue (d.id), mod, d.min, d.max, sw != nullptr ? apvts.getRawParameterValue (sw) : nullptr });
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

    rescanUserPresets();
    setCurrentProgram (0);

    fx.reset (createFxDSP());
    fx->buildUserInterface (&fxUI);
    sustainZone = fxUI.get ("Sustain Pedal");
    drumZone = fxUI.get ("Drum Hit");
    cymbalZone = fxUI.get ("Cymbal Hit");
    triangleZone = fxUI.get ("Triangle Hit");
    hitVelZone = fxUI.get ("Hit Velocity");
    cannonZone = fxUI.get ("Cannon Hit");
    echoZone = fxUI.get ("Echo Time");
    for (const auto& d : paramDefs())
        if (*d.faustLabel != 0)
            if (auto* z = fxUI.get (d.faustLabel))
            {
                auto* sw = switchFor (d.id);
                const juce::String pid (d.id);
                fxLinks.push_back ({ z, apvts.getRawParameterValue (d.id), -1, d.min, d.max, sw != nullptr ? apvts.getRawParameterValue (sw) : nullptr,
                                     pid == "roomtone" || pid == "bglvl" || pid == "pedalnoise" });
            }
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
    if (m.isNoteOn()) strikePercussion (m.getNoteNumber(), m.getFloatVelocity());
    if (m.isNoteOn() && param ("echowarp") > 0.001f)
        warpRatio = std::pow (2.0f, (2.0f * throwRng.nextFloat() - 1.0f) * 1.5f * param ("echowarp"));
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
            const float lvl = eff ("dronelvl") * idleGain;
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
                // Width: the stereo spread of each drone, and the fifth set apart from the root.
                // Depth: further back, with the highs and some level lost to distance.
                const float width = param ("dronewidth"), depth = param ("dronedepth");
                const float pan = (d == 0 ? -0.35f : 0.35f) * width * (param ("dronefifth") > 0.5f ? 1.0f : 0.0f);
                const float gL = std::sqrt (0.5f * (1.0f - pan)) * 1.4142f, gR = std::sqrt (0.5f * (1.0f + pan)) * 1.4142f;
                const float fc = 16000.0f * std::pow (0.08f, depth);
                const float a = std::exp (-2.0f * juce::MathConstants<float>::pi * fc / (float) sr);
                const float dl = lvl * (1.0f - 0.45f * depth);
                for (int i = 0; i < n; ++i)
                {
                    const float l = voiceL[(size_t) i], r = voiceR[(size_t) i];
                    const float m = 0.5f * (l + r), sd = 0.5f * (l - r) * 2.0f * width;
                    droneLp[d][0] = (1.0f - a) * (m + sd) + a * droneLp[d][0];
                    droneLp[d][1] = (1.0f - a) * (m - sd) + a * droneLp[d][1];
                    outL[pos + i] += droneLp[d][0] * gL * dl; outR[pos + i] += droneLp[d][1] * gR * dl;
                    peak = juce::jmax (peak, std::abs (l));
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

    // When Idle = Silence: drones and the background sounds (room tone, mechanism, pedal) sound only
    // while keys are held, the pedal is down or the host is playing, and fade out 1.5 s after.
    {
        bool busy = hostPlaying || sustainDown;
        for (auto& v : voices) if (v.active && v.gate != nullptr && *v.gate > 0.5f) busy = true;
        const float target = (param ("idle") < 0.5f || busy) ? 1.0f : 0.0f;
        const float secs = (float) numSamples / (float) sr;
        idleGain = target > idleGain ? juce::jmin (1.0f, idleGain + secs / 0.05f) : juce::jmax (0.0f, idleGain - secs / 1.5f);
    }
    // Echo Sync: the echo set to a note value at the host's tempo (a whole note is four beats)
    if (const int ed = juce::roundToInt (param ("echodiv")); ed > 0 && echoZone != nullptr)
    {
        static const double frac[9] = { 0, 1.0 / 32, 1.0 / 16, 1.0 / 8, 3.0 / 16, 1.0 / 4, 3.0 / 8, 1.0 / 2, 1.0 };
        echoSyncMs = (float) juce::jlimit (40.0, 1500.0, 60000.0 / hostBpm * 4.0 * frac[ed]);
    }
    for (auto& l : fxLinks)
    {
        float x = (l.onFlag != nullptr && l.onFlag->load() < 0.5f) ? 0.0f : l.value->load();
        if (l.idleFollows) x *= idleGain;
        if (l.zone == echoZone && param ("echodiv") > 0.5f) x = echoSyncMs;
        if (l.zone == echoZone && param ("echowarp") > 0.001f) x = juce::jlimit (40.0f, 1500.0f, x * warpRatio);
        *l.zone = x;
    }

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

    // master width and depth for the whole instrument: width scales the side of the stereo image (0.5 as
    // played, 0 mono, 1 twice as wide); depth sets it further back, losing highs and level to distance
    {
        const float w = 2.0f * param ("mwidth"), d = param ("mdepth");
        const float fc = 18000.0f * std::pow (0.08f, d), a = std::exp (-2.0f * juce::MathConstants<float>::pi * fc / (float) sr), gd = 1.0f - 0.45f * d;
        for (int i = 0; i < numSamples; ++i)
        {
            const float m = 0.5f * (L[i] + R[i]), sd = 0.5f * (L[i] - R[i]) * w;
            if (d > 0.001f) { depthLp[0] = (1.0f - a) * (m + sd) + a * depthLp[0]; depthLp[1] = (1.0f - a) * (m - sd) + a * depthLp[1]; L[i] = depthLp[0] * gd; R[i] = depthLp[1] * gd; }
            else { L[i] = m + sd; R[i] = m - sd; }
        }
    }
    // master volume: set by the player, never by a preset
    {
        const float mg = juce::Decibels::decibelsToGain (param ("master"), -48.0f);
        masterGain += (mg - masterGain) * 0.5f;
        buffer.applyGain (masterGain);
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
            { "Vitra", "Crystallus", { { "resonance", 0.7f }, { "drift", 0.3f }, { "grit", 0.35f }, { "pressure", 0.6f }, { "chladni", 0.75f }, { "trim", -0.2f } } },
            { "Vitra", "Vitrum", { { "pressure", 0.22f }, { "moisture", 1.0f }, { "grit", 0.05f }, { "resonance", 0.8f }, { "drift", 0.2f }, { "attack", 1.5f }, { "release", 3.0f }, { "trim", 4.2f } } },
            { "Vitra", "Obsidianus", { { "morph", 0.2f }, { "grit", 1.0f }, { "moisture", 0.0f }, { "pressure", 0.95f }, { "bowspeed", 0.3f }, { "resonance", 0.4f }, { "drift", 0.1f }, { "trim", -3.2f } } },
            { "Vitra", "Specularis", { { "chladni", 0.6f }, { "morph", 0.5f }, { "attack", 0.001f }, { "release", 0.25f }, { "bowspeed", 1.0f }, { "pressure", 0.9f }, { "grit", 0.8f }, { "resonance", 0.85f }, { "trim", -3.1f } } },
            { "Vitra", "Selenites", { { "jacklvl", 0.7f }, { "quill", 0.7f }, { "glasslvl", 0.8f }, { "trim", -4.3f } } },
            { "Vitra", "Phiala", { { "pressure", 0.096f }, { "moisture", 0.506f }, { "grit", 0.089f }, { "bowspeed", 0.876f }, { "morph", 0.707f }, { "thickness", 0.479f }, { "stiffness", 0.579f }, { "drift", 0.571f }, { "driftrate", 0.022f }, { "resonance", 0.488f }, { "attack", 0.138f }, { "release", 1.896f }, { "case", 0.474f }, { "bray", 0.828f }, { "chladni", 0.328f }, { "chexp", 2.089f }, { "vowel", 0.377f }, { "swell", 13.002f }, { "overlvl", 0.841f }, { "dronelvl", 0.000f }, { "dronenote", 7.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.943f }, { "dronedepth", 0.489f }, { "glasslvl", 0.414f }, { "jacklvl", 0.000f }, { "pluckpos", 0.160f }, { "quill", 0.130f }, { "buff", 0.912f }, { "comblvl", 0.000f }, { "tinehard", 0.631f }, { "tinedecay", 0.602f }, { "pipelvl", 0.000f }, { "pipereg", 0.675f }, { "pipeflue", 0.200f }, { "chiff", 0.939f }, { "pedal", 0.000f }, { "choirs", 1.306f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.831f }, { "bglvl", 0.110f }, { "space", 0.000f }, { "echotype", 3.000f }, { "roomtone", 0.198f }, { "trim", 10.8f }, { "sand", 0.158f }, { "grainms", 275.422f }, { "density", 4.921f }, { "scatter", 0.969f }, { "gpitch", 0.450f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.100f }, { "pendlen", 0.962f }, { "pendswing", 0.573f }, { "orramt", 0.366f }, { "orryear", 51.761f }, { "echo", 0.015f }, { "echotime", 1354.673f }, { "pedalnoise", 0.052f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.848f }, { "every", 2.000f }, { "gradus", 11.000f }, { "bdepth", 0.429f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.366f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.985f }, { "revmix", 0.663f }, { "revdecay", 2.689f } } },
            { "Vitra", "Calix", { { "pressure", 0.907f }, { "moisture", 0.493f }, { "grit", 0.029f }, { "bowspeed", 0.897f }, { "morph", 2.665f }, { "thickness", 0.406f }, { "stiffness", 0.740f }, { "drift", 0.261f }, { "driftrate", 1.676f }, { "resonance", 0.175f }, { "attack", 0.001f }, { "release", 1.104f }, { "case", 0.103f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 2.324f }, { "vowel", 0.154f }, { "swell", 3.000f }, { "overlvl", 0.197f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 1.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.446f }, { "dronedepth", 0.103f }, { "glasslvl", 0.463f }, { "jacklvl", 0.226f }, { "pluckpos", 0.164f }, { "quill", 0.369f }, { "buff", 0.897f }, { "comblvl", 0.998f }, { "tinehard", 0.237f }, { "tinedecay", 6.531f }, { "pipelvl", 0.000f }, { "pipereg", 1.614f }, { "pipeflue", 0.761f }, { "chiff", 0.769f }, { "pedal", 0.000f }, { "choirs", 0.036f }, { "actlvl", 0.839f }, { "acttype", 0.000f }, { "actvar", 0.544f }, { "bglvl", 0.497f }, { "space", 4.000f }, { "echotype", 0.000f }, { "roomtone", 0.000f }, { "trim", -5.2f }, { "sand", 0.000f }, { "grainms", 109.838f }, { "density", 13.699f }, { "scatter", 0.082f }, { "gpitch", 2.704f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.348f }, { "pendlen", 0.984f }, { "pendswing", 0.101f }, { "orramt", 0.757f }, { "orryear", 211.653f }, { "echo", 0.713f }, { "echotime", 45.364f }, { "pedalnoise", 0.101f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.974f }, { "every", 5.000f }, { "gradus", 3.000f }, { "bdepth", 0.097f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.047f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.350f }, { "revmix", 0.578f }, { "revdecay", 0.554f } } },
            { "Vitra", "Ampulla", { { "pressure", 0.083f }, { "moisture", 0.866f }, { "grit", 0.484f }, { "bowspeed", 0.868f }, { "morph", 0.063f }, { "thickness", 0.803f }, { "stiffness", 0.536f }, { "drift", 0.330f }, { "driftrate", 0.162f }, { "resonance", 0.683f }, { "attack", 1.435f }, { "release", 3.162f }, { "case", 0.517f }, { "bray", 0.246f }, { "chladni", 0.250f }, { "chexp", 2.196f }, { "vowel", -0.605f }, { "swell", 8.000f }, { "overlvl", 2.155f }, { "dronelvl", 0.991f }, { "dronenote", 8.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.564f }, { "dronedepth", 0.239f }, { "glasslvl", 0.496f }, { "jacklvl", 0.052f }, { "pluckpos", 0.195f }, { "quill", 0.069f }, { "buff", 0.381f }, { "comblvl", 0.000f }, { "tinehard", 0.008f }, { "tinedecay", 1.709f }, { "pipelvl", 0.243f }, { "pipereg", 0.474f }, { "pipeflue", 0.673f }, { "chiff", 0.412f }, { "pedal", 0.000f }, { "choirs", 0.240f }, { "actlvl", 0.000f }, { "acttype", 4.000f }, { "actvar", 0.692f }, { "bglvl", 0.494f }, { "space", 1.000f }, { "echotype", 3.000f }, { "roomtone", 0.064f }, { "trim", 7.8f }, { "sand", 0.051f }, { "grainms", 356.361f }, { "density", 21.669f }, { "scatter", 0.364f }, { "gpitch", 10.602f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.300f }, { "pendrate", 0.423f }, { "pendlen", 1.956f }, { "pendswing", 0.810f }, { "orramt", 0.000f }, { "orryear", 24.599f }, { "echo", 0.000f }, { "echotime", 46.672f }, { "pedalnoise", 0.650f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.002f }, { "every", 6.000f }, { "gradus", 8.000f }, { "bdepth", 0.684f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.935f }, { "temper", 1.000f }, { "homekey", 8.000f }, { "third", 0.350f }, { "revmix", 0.901f }, { "revdecay", 9.592f } } },
            { "Vitra", "Lagena", { { "pressure", 0.544f }, { "moisture", 0.770f }, { "grit", 0.500f }, { "bowspeed", 0.402f }, { "morph", 0.038f }, { "thickness", 0.323f }, { "stiffness", 0.280f }, { "drift", 0.709f }, { "driftrate", 0.024f }, { "resonance", 0.138f }, { "attack", 3.802f }, { "release", 0.341f }, { "case", 0.030f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 2.126f }, { "vowel", -0.956f }, { "swell", 8.000f }, { "overlvl", 2.052f }, { "dronelvl", 0.959f }, { "dronenote", 2.000f }, { "droneoct", 4.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.579f }, { "dronedepth", 0.224f }, { "glasslvl", 0.719f }, { "jacklvl", 0.243f }, { "pluckpos", 0.258f }, { "quill", 0.876f }, { "buff", 0.652f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 0.355f }, { "pipelvl", 0.000f }, { "pipereg", 0.988f }, { "pipeflue", 0.307f }, { "chiff", 0.792f }, { "pedal", 0.000f }, { "choirs", 0.551f }, { "actlvl", 0.856f }, { "acttype", 0.000f }, { "actvar", 0.394f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 2.000f }, { "roomtone", 0.271f }, { "trim", 1.2f }, { "sand", 0.000f }, { "grainms", 294.912f }, { "density", 56.659f }, { "scatter", 0.606f }, { "gpitch", 10.135f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.300f }, { "pendrate", 3.607f }, { "pendlen", 0.508f }, { "pendswing", 0.929f }, { "orramt", 0.000f }, { "orryear", 2.422f }, { "echo", 0.000f }, { "echotime", 1461.738f }, { "pedalnoise", 0.706f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.843f }, { "every", 2.000f }, { "gradus", 7.000f }, { "bdepth", 0.571f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.667f }, { "temper", 2.000f }, { "homekey", 2.000f }, { "third", 0.047f }, { "revmix", 0.214f }, { "revdecay", 2.553f } } },
            { "Vitra", "Scyphus", { { "pressure", 0.433f }, { "moisture", 0.342f }, { "grit", 0.838f }, { "bowspeed", 0.094f }, { "morph", 0.615f }, { "thickness", 0.189f }, { "stiffness", 0.214f }, { "drift", 0.920f }, { "driftrate", 0.040f }, { "resonance", 0.012f }, { "attack", 0.004f }, { "release", 1.229f }, { "case", 0.399f }, { "bray", 0.682f }, { "chladni", 0.168f }, { "chexp", 2.218f }, { "vowel", -0.263f }, { "swell", 6.016f }, { "overlvl", 1.181f }, { "dronelvl", 0.000f }, { "dronenote", 2.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.675f }, { "dronedepth", 0.348f }, { "glasslvl", 0.832f }, { "jacklvl", 0.000f }, { "pluckpos", 0.359f }, { "quill", 0.790f }, { "buff", 0.740f }, { "comblvl", 0.000f }, { "tinehard", 0.419f }, { "tinedecay", 3.984f }, { "pipelvl", 0.000f }, { "pipereg", 0.922f }, { "pipeflue", 0.268f }, { "chiff", 0.365f }, { "pedal", 0.000f }, { "choirs", 0.517f }, { "actlvl", 0.000f }, { "acttype", 1.000f }, { "actvar", 0.528f }, { "bglvl", 0.208f }, { "space", 1.000f }, { "echotype", 3.000f }, { "roomtone", 0.180f }, { "trim", -2.6f }, { "sand", 0.000f }, { "grainms", 10.710f }, { "density", 4.812f }, { "scatter", 0.472f }, { "gpitch", 6.492f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.800f }, { "pendlen", 0.713f }, { "pendswing", 0.239f }, { "orramt", 0.000f }, { "orryear", 2.823f }, { "echo", 0.942f }, { "echotime", 100.465f }, { "pedalnoise", 0.539f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.238f }, { "every", 7.000f }, { "gradus", 3.000f }, { "bdepth", 0.323f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.048f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.091f }, { "revmix", 0.915f }, { "revdecay", 9.700f } } },
            { "Vitra", "Patera", { { "pressure", 0.916f }, { "moisture", 0.750f }, { "grit", 0.431f }, { "bowspeed", 0.879f }, { "morph", 0.281f }, { "thickness", 0.194f }, { "stiffness", 0.766f }, { "drift", 0.489f }, { "driftrate", 0.240f }, { "resonance", 0.123f }, { "attack", 0.010f }, { "release", 7.131f }, { "case", 0.287f }, { "bray", 0.224f }, { "chladni", 0.095f }, { "chexp", 1.928f }, { "vowel", 0.624f }, { "swell", 4.000f }, { "overlvl", 1.211f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.412f }, { "dronedepth", 0.757f }, { "glasslvl", 0.671f }, { "jacklvl", 0.000f }, { "pluckpos", 0.120f }, { "quill", 0.363f }, { "buff", 0.572f }, { "comblvl", 0.000f }, { "tinehard", 0.469f }, { "tinedecay", 3.862f }, { "pipelvl", 0.812f }, { "pipereg", 0.432f }, { "pipeflue", 0.514f }, { "chiff", 0.947f }, { "pedal", 0.000f }, { "choirs", 0.130f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.023f }, { "bglvl", 0.656f }, { "space", 1.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -3.2f }, { "sand", 0.000f }, { "grainms", 11.560f }, { "density", 24.351f }, { "scatter", 0.642f }, { "gpitch", 3.920f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.300f }, { "pendrate", 0.341f }, { "pendlen", 1.324f }, { "pendswing", 0.992f }, { "orramt", 0.766f }, { "orryear", 2.012f }, { "echo", 0.000f }, { "echotime", 304.658f }, { "pedalnoise", 0.150f }, { "barrels", 1.000f }, { "seqmode", 1.000f }, { "chance", 0.467f }, { "every", 7.000f }, { "gradus", 5.000f }, { "bdepth", 0.723f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.483f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.350f }, { "revmix", 0.581f }, { "revdecay", 9.084f } } },
            { "Vitra", "Pocillum", { { "pressure", 0.588f }, { "moisture", 0.289f }, { "grit", 0.131f }, { "bowspeed", 0.706f }, { "morph", 0.086f }, { "thickness", 0.105f }, { "stiffness", 0.243f }, { "drift", 0.882f }, { "driftrate", 1.334f }, { "resonance", 0.155f }, { "attack", 0.756f }, { "release", 0.012f }, { "case", 0.197f }, { "bray", 0.161f }, { "chladni", 0.019f }, { "chexp", 2.378f }, { "vowel", -0.804f }, { "swell", 3.000f }, { "overlvl", 1.497f }, { "dronelvl", 0.651f }, { "dronenote", 0.000f }, { "droneoct", 1.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.689f }, { "dronedepth", 0.560f }, { "glasslvl", 0.909f }, { "jacklvl", 0.000f }, { "pluckpos", 0.240f }, { "quill", 0.990f }, { "buff", 0.527f }, { "comblvl", 0.000f }, { "tinehard", 0.232f }, { "tinedecay", 0.662f }, { "pipelvl", 0.457f }, { "pipereg", 1.812f }, { "pipeflue", 0.735f }, { "chiff", 0.908f }, { "pedal", 0.000f }, { "choirs", 1.530f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.079f }, { "bglvl", 0.076f }, { "space", 3.000f }, { "echotype", 0.000f }, { "roomtone", 0.392f }, { "trim", -4.8f }, { "sand", 0.525f }, { "grainms", 59.885f }, { "density", 34.486f }, { "scatter", 0.659f }, { "gpitch", 0.156f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.300f }, { "pendrate", 0.187f }, { "pendlen", 0.301f }, { "pendswing", 0.712f }, { "orramt", 0.000f }, { "orryear", 126.701f }, { "echo", 0.000f }, { "echotime", 1301.395f }, { "pedalnoise", 0.931f }, { "barrels", 1.000f }, { "seqmode", 0.000f }, { "chance", 0.878f }, { "every", 2.000f }, { "gradus", 9.000f }, { "bdepth", 0.504f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.431f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.350f }, { "revmix", 0.328f }, { "revdecay", 1.061f } } },
            { "Vitra", "Lenticula", { { "pressure", 0.641f }, { "moisture", 0.170f }, { "grit", 0.747f }, { "bowspeed", 0.714f }, { "morph", 0.946f }, { "thickness", 0.890f }, { "stiffness", 0.888f }, { "drift", 0.007f }, { "driftrate", 0.020f }, { "resonance", 0.156f }, { "attack", 1.873f }, { "release", 0.095f }, { "case", 0.407f }, { "bray", 0.127f }, { "chladni", 0.115f }, { "chexp", 1.517f }, { "vowel", -0.353f }, { "swell", 10.980f }, { "overlvl", 1.275f }, { "dronelvl", 0.000f }, { "dronenote", 8.000f }, { "droneoct", 1.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.567f }, { "dronedepth", 0.694f }, { "glasslvl", 0.348f }, { "jacklvl", 0.000f }, { "pluckpos", 0.050f }, { "quill", 0.822f }, { "buff", 0.259f }, { "comblvl", 0.000f }, { "tinehard", 0.295f }, { "tinedecay", 1.058f }, { "pipelvl", 0.000f }, { "pipereg", 0.170f }, { "pipeflue", 0.852f }, { "chiff", 0.669f }, { "pedal", 0.000f }, { "choirs", 1.864f }, { "actlvl", 0.976f }, { "acttype", 3.000f }, { "actvar", 0.652f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 3.000f }, { "roomtone", 0.000f }, { "trim", 5.5f }, { "sand", 0.533f }, { "grainms", 22.072f }, { "density", 1.043f }, { "scatter", 0.571f }, { "gpitch", 11.578f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 3.200f }, { "pendlen", 0.454f }, { "pendswing", 0.775f }, { "orramt", 0.000f }, { "orryear", 118.065f }, { "echo", 0.000f }, { "echotime", 637.654f }, { "pedalnoise", 0.377f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.861f }, { "every", 2.000f }, { "gradus", 5.000f }, { "bdepth", 0.582f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.567f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.344f }, { "revmix", 0.345f }, { "revdecay", 3.434f } } },
            { "Vitra", "Bulla", { { "pressure", 0.574f }, { "moisture", 0.353f }, { "grit", 0.852f }, { "bowspeed", 0.155f }, { "morph", 0.282f }, { "thickness", 0.090f }, { "stiffness", 0.050f }, { "drift", 0.193f }, { "driftrate", 0.100f }, { "resonance", 0.152f }, { "attack", 1.263f }, { "release", 1.396f }, { "case", 0.810f }, { "bray", 0.823f }, { "chladni", 0.006f }, { "chexp", 1.970f }, { "vowel", -0.813f }, { "swell", 3.229f }, { "overlvl", 1.323f }, { "dronelvl", 0.000f }, { "dronenote", 5.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.537f }, { "dronedepth", 0.263f }, { "glasslvl", 0.939f }, { "jacklvl", 0.000f }, { "pluckpos", 0.117f }, { "quill", 0.747f }, { "buff", 0.672f }, { "comblvl", 0.000f }, { "tinehard", 0.710f }, { "tinedecay", 2.678f }, { "pipelvl", 0.000f }, { "pipereg", 0.397f }, { "pipeflue", 0.141f }, { "chiff", 0.695f }, { "pedal", 0.000f }, { "choirs", 1.286f }, { "actlvl", 0.689f }, { "acttype", 4.000f }, { "actvar", 0.638f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 3.000f }, { "roomtone", 0.365f }, { "trim", -9.8f }, { "sand", 0.487f }, { "grainms", 328.268f }, { "density", 49.908f }, { "scatter", 0.132f }, { "gpitch", 2.782f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.525f }, { "pendrate", 0.657f }, { "pendlen", 1.678f }, { "pendswing", 0.899f }, { "orramt", 0.000f }, { "orryear", 134.842f }, { "echo", 0.000f }, { "echotime", 45.095f }, { "pedalnoise", 0.176f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.268f }, { "every", 8.000f }, { "gradus", 10.000f }, { "bdepth", 0.303f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.947f }, { "temper", 0.000f }, { "homekey", 3.000f }, { "third", 0.494f }, { "revmix", 0.325f }, { "revdecay", 6.642f } } },
            { "Vitra", "Gutta", { { "pressure", 0.244f }, { "moisture", 0.566f }, { "grit", 0.500f }, { "bowspeed", 0.329f }, { "morph", 0.351f }, { "thickness", 0.908f }, { "stiffness", 0.156f }, { "drift", 0.520f }, { "driftrate", 2.154f }, { "resonance", 0.723f }, { "attack", 2.590f }, { "release", 0.011f }, { "case", 0.960f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 1.904f }, { "vowel", -0.744f }, { "swell", 5.000f }, { "overlvl", 1.105f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.523f }, { "dronedepth", 0.764f }, { "glasslvl", 0.800f }, { "jacklvl", 0.000f }, { "pluckpos", 0.145f }, { "quill", 0.124f }, { "buff", 0.181f }, { "comblvl", 0.000f }, { "tinehard", 0.623f }, { "tinedecay", 2.606f }, { "pipelvl", 0.173f }, { "pipereg", 1.081f }, { "pipeflue", 0.109f }, { "chiff", 0.353f }, { "pedal", 0.000f }, { "choirs", 0.403f }, { "actlvl", 0.145f }, { "acttype", 2.000f }, { "actvar", 0.542f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -0.8f }, { "sand", 0.014f }, { "grainms", 114.560f }, { "density", 29.471f }, { "scatter", 0.186f }, { "gpitch", 6.681f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 1.061f }, { "pendlen", 1.959f }, { "pendswing", 0.162f }, { "orramt", 0.427f }, { "orryear", 2.315f }, { "echo", 0.269f }, { "echotime", 1168.389f }, { "pedalnoise", 0.220f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.717f }, { "every", 5.000f }, { "gradus", 7.000f }, { "bdepth", 0.756f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.565f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.273f }, { "revmix", 0.794f }, { "revdecay", 4.540f } } },
            { "Vitra", "Glacies", { { "pressure", 0.812f }, { "moisture", 0.723f }, { "grit", 0.500f }, { "bowspeed", 0.880f }, { "morph", 0.356f }, { "thickness", 0.607f }, { "stiffness", 0.678f }, { "drift", 0.419f }, { "driftrate", 1.531f }, { "resonance", 0.438f }, { "attack", 0.118f }, { "release", 4.005f }, { "case", 0.741f }, { "bray", 0.350f }, { "chladni", 0.095f }, { "chexp", 2.036f }, { "vowel", -0.192f }, { "swell", 5.000f }, { "overlvl", 1.880f }, { "dronelvl", 0.410f }, { "dronenote", 2.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.537f }, { "dronedepth", 0.444f }, { "glasslvl", 0.931f }, { "jacklvl", 0.000f }, { "pluckpos", 0.367f }, { "quill", 0.028f }, { "buff", 0.314f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 0.430f }, { "pipelvl", 0.000f }, { "pipereg", 1.503f }, { "pipeflue", 0.398f }, { "chiff", 0.301f }, { "pedal", 0.000f }, { "choirs", 1.704f }, { "actlvl", 0.604f }, { "acttype", 3.000f }, { "actvar", 0.569f }, { "bglvl", 0.000f }, { "space", 5.000f }, { "echotype", 1.000f }, { "roomtone", 0.711f }, { "trim", -9.5f }, { "sand", 0.000f }, { "grainms", 32.755f }, { "density", 25.460f }, { "scatter", 0.450f }, { "gpitch", 10.106f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.402f }, { "pendlen", 1.952f }, { "pendswing", 0.181f }, { "orramt", 0.017f }, { "orryear", 2.093f }, { "echo", 0.261f }, { "echotime", 268.062f }, { "pedalnoise", 0.053f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.676f }, { "every", 6.000f }, { "gradus", 7.000f }, { "bdepth", 0.520f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.438f }, { "temper", 2.000f }, { "homekey", 2.000f }, { "third", 0.350f }, { "revmix", 0.468f }, { "revdecay", 9.336f } } },
            { "Metalla", "Hydrargyrum", { { "morph", 1.0f }, { "grit", 0.85f }, { "trim", -1.9f } } },
            { "Metalla", "Chalybs", { { "morph", 1.5f }, { "resonance", 0.95f }, { "drift", 1.0f }, { "driftrate", 0.8f }, { "grit", 0.6f }, { "pressure", 0.7f }, { "trim", -2.2f } } },
            { "Metalla", "Magnes", { { "morph", 2.0f }, { "resonance", 0.98f }, { "drift", 1.0f }, { "driftrate", 2.5f }, { "grit", 0.7f }, { "pressure", 0.75f }, { "bray", 0.8f }, { "trim", -6.6f } } },
            { "Metalla", "Orichalcum", { { "morph", 3.0f }, { "drift", 0.7f }, { "driftrate", 1.2f }, { "trim", -6.0f } } },
            { "Metalla", "Cuprum", { { "temper", 3.0f }, { "morph", 3.0f }, { "drift", 0.4f }, { "driftrate", 0.6f }, { "pressure", 0.7f }, { "trim", -9.4f } } },
            { "Metalla", "Ferrum", { { "glasslvl", 0.0f }, { "comblvl", 1.0f }, { "tinehard", 0.7f }, { "tinedecay", 4.0f }, { "space", 2.0f }, { "bglvl", 0.3f }, { "acttype", 4.0f }, { "trim", -1.9f } } },
            { "Metalla", "Niccolum", { { "glasslvl", 0.0f }, { "comblvl", 1.0f }, { "tinedecay", 10.0f }, { "tinehard", 1.0f }, { "echo", 0.4f }, { "echotime", 560.0f }, { "trim", -3.6f } } },
            { "Metalla", "Stannum", { { "glasslvl", 0.0f }, { "pipelvl", 1.0f }, { "pipeflue", 0.0f }, { "chiff", 0.8f }, { "space", 1.0f }, { "revmix", 0.3f }, { "trim", 7.6f } } },
            { "Metalla", "Plumbum", { { "glasslvl", 0.0f }, { "pipelvl", 1.0f }, { "pipeflue", 0.9f }, { "chiff", 0.6f }, { "space", 3.0f }, { "revmix", 0.5f }, { "trim", 11.7f } } },
            { "Metalla", "Bismuthum", { { "glasslvl", 0.0f }, { "pipelvl", 0.9f }, { "bglvl", 0.6f }, { "acttype", 1.0f }, { "chiff", 0.7f }, { "pipeflue", 0.6f }, { "space", 3.0f }, { "actlvl", 0.3f }, { "trim", 9.0f } } },
            { "Metalla", "Argentum", { { "space", 2.0f }, { "revmix", 0.35f }, { "actlvl", 0.6f }, { "bglvl", 0.4f }, { "acttype", 4.0f }, { "comblvl", 0.3f }, { "morph", 1.2f }, { "trim", -2.1f } } },
            { "Metalla", "Electrum", { { "pressure", 0.892f }, { "moisture", 0.760f }, { "grit", 0.519f }, { "bowspeed", 0.919f }, { "morph", 0.542f }, { "thickness", 0.195f }, { "stiffness", 0.278f }, { "drift", 0.565f }, { "driftrate", 1.363f }, { "resonance", 0.881f }, { "release", 0.025f }, { "case", 0.803f }, { "bray", 0.462f }, { "chladni", 0.279f }, { "chexp", 1.567f }, { "vowel", 0.615f }, { "swell", 5.799f }, { "glasslvl", 0.587f }, { "pluckpos", 0.221f }, { "quill", 0.452f }, { "buff", 0.599f }, { "comblvl", 0.810f }, { "tinehard", 0.853f }, { "tinedecay", 0.450f }, { "pipelvl", 0.087f }, { "pipereg", 0.968f }, { "pipeflue", 0.422f }, { "chiff", 0.998f }, { "pedal", 0.229f }, { "choirs", 1.868f }, { "actlvl", 0.192f }, { "acttype", 3.000f }, { "actvar", 0.172f }, { "bglvl", 0.079f }, { "space", 4.000f }, { "echotype", 3.000f }, { "trim", -1.3f }, { "sand", 0.173f }, { "density", 7.202f }, { "scatter", 0.816f }, { "gpitch", 9.855f }, { "janissary", 0.492f }, { "pendrate", 3.869f }, { "pendlen", 0.946f }, { "pendswing", 0.278f }, { "echo", 0.664f }, { "pedalnoise", 0.455f }, { "seqmode", 1.000f }, { "chance", 0.891f }, { "every", 1.000f }, { "gradus", 5.000f }, { "bdepth", 0.366f }, { "arkdepth", 0.352f }, { "homekey", 7.000f }, { "third", 0.168f }, { "revmix", 0.730f }, { "revdecay", 0.627f } } },
            { "Metalla", "Cinnabaris", { { "pressure", 0.799f }, { "moisture", 0.603f }, { "grit", 0.941f }, { "bowspeed", 0.565f }, { "morph", 0.848f }, { "thickness", 0.659f }, { "stiffness", 0.600f }, { "drift", 0.956f }, { "driftrate", 3.429f }, { "resonance", 0.292f }, { "release", 0.799f }, { "case", 0.532f }, { "bray", 0.353f }, { "chladni", 0.894f }, { "chexp", 2.293f }, { "vowel", 0.245f }, { "swell", 4.689f }, { "glasslvl", 0.949f }, { "pluckpos", 0.425f }, { "quill", 0.416f }, { "buff", 0.340f }, { "tinehard", 0.780f }, { "tinedecay", 0.975f }, { "pipelvl", 0.075f }, { "pipereg", 1.100f }, { "pipeflue", 0.144f }, { "chiff", 0.778f }, { "pedal", 0.116f }, { "choirs", 0.709f }, { "acttype", 4.000f }, { "actvar", 0.020f }, { "space", 1.000f }, { "trim", -1.9f }, { "sand", 0.354f }, { "density", 27.066f }, { "scatter", 0.303f }, { "gpitch", 6.465f }, { "janissary", 0.510f }, { "pendrate", 2.899f }, { "pendlen", 1.131f }, { "pendswing", 0.480f }, { "pedalnoise", 0.395f }, { "chance", 0.121f }, { "gradus", 10.000f }, { "bdepth", 0.721f }, { "syllable", 0.000f }, { "arkdepth", 0.668f }, { "homekey", 3.000f }, { "third", 0.954f }, { "revmix", 0.817f }, { "revdecay", 0.534f } } },
            { "Metalla", "Aurichalcum", { { "pressure", 0.679f }, { "moisture", 0.114f }, { "grit", 0.799f }, { "bowspeed", 0.603f }, { "morph", 2.824f }, { "thickness", 0.565f }, { "stiffness", 0.283f }, { "drift", 0.659f }, { "driftrate", 0.858f }, { "resonance", 0.937f }, { "release", 0.219f }, { "case", 0.975f }, { "bray", 0.464f }, { "chladni", 0.532f }, { "chexp", 1.753f }, { "vowel", 0.789f }, { "swell", 8.254f }, { "glasslvl", 0.623f }, { "jacklvl", 0.384f }, { "pluckpos", 0.313f }, { "quill", 0.518f }, { "buff", 0.837f }, { "tinehard", 0.282f }, { "tinedecay", 0.962f }, { "pipereg", 0.150f }, { "pipeflue", 0.932f }, { "chiff", 0.550f }, { "pedal", 0.144f }, { "choirs", 1.556f }, { "acttype", 3.000f }, { "actvar", 0.311f }, { "space", 4.000f }, { "echotype", 1.000f }, { "trim", -8.1f }, { "density", 47.778f }, { "scatter", 0.055f }, { "gpitch", 8.126f }, { "janissary", 0.197f }, { "pendrate", 2.922f }, { "pendlen", 0.630f }, { "pendswing", 0.862f }, { "pedalnoise", 0.495f }, { "chance", 0.756f }, { "gradus", 3.000f }, { "bdepth", 0.171f }, { "syllable", 2.000f }, { "arkdepth", 0.333f }, { "third", 0.166f }, { "revmix", 0.668f }, { "revdecay", 2.882f } } },
            { "Metalla", "Aurum", { { "pressure", 0.204f }, { "moisture", 0.571f }, { "grit", 0.351f }, { "bowspeed", 0.765f }, { "morph", 2.539f }, { "thickness", 0.041f }, { "stiffness", 0.437f }, { "drift", 0.154f }, { "driftrate", 1.331f }, { "resonance", 0.850f }, { "attack", 0.001f }, { "release", 0.073f }, { "case", 0.932f }, { "bray", 0.323f }, { "chladni", 0.250f }, { "chexp", 1.415f }, { "vowel", -0.675f }, { "swell", 4.000f }, { "overlvl", 1.532f }, { "dronelvl", 0.350f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.184f }, { "dronedepth", 0.087f }, { "glasslvl", 0.002f }, { "jacklvl", 0.000f }, { "pluckpos", 0.383f }, { "quill", 0.830f }, { "buff", 0.481f }, { "comblvl", 0.649f }, { "tinehard", 0.199f }, { "tinedecay", 5.633f }, { "pipelvl", 0.000f }, { "pipereg", 0.894f }, { "pipeflue", 0.587f }, { "chiff", 0.895f }, { "pedal", 0.000f }, { "choirs", 0.199f }, { "actlvl", 0.952f }, { "acttype", 2.000f }, { "actvar", 0.554f }, { "bglvl", 0.360f }, { "space", 0.000f }, { "echotype", 3.000f }, { "roomtone", 0.000f }, { "trim", 3.4f }, { "sand", 0.000f }, { "grainms", 380.490f }, { "density", 34.775f }, { "scatter", 0.714f }, { "gpitch", 4.662f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.077f }, { "pendrate", 0.552f }, { "pendlen", 0.913f }, { "pendswing", 0.529f }, { "orramt", 0.000f }, { "orryear", 11.405f }, { "echo", 0.000f }, { "echotime", 538.042f }, { "pedalnoise", 0.733f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.354f }, { "every", 2.000f }, { "gradus", 6.000f }, { "bdepth", 0.092f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.036f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.350f }, { "revmix", 0.877f }, { "revdecay", 9.746f } } },
            { "Metalla", "Cobaltum", { { "pressure", 0.468f }, { "moisture", 0.859f }, { "grit", 0.413f }, { "bowspeed", 0.203f }, { "morph", 0.066f }, { "thickness", 0.766f }, { "stiffness", 0.204f }, { "drift", 0.228f }, { "driftrate", 0.773f }, { "resonance", 0.756f }, { "attack", 0.910f }, { "release", 0.226f }, { "case", 0.142f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 1.752f }, { "vowel", 0.192f }, { "swell", 2.000f }, { "overlvl", 0.990f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.089f }, { "dronedepth", 0.325f }, { "glasslvl", 0.174f }, { "jacklvl", 0.000f }, { "pluckpos", 0.106f }, { "quill", 0.495f }, { "buff", 0.369f }, { "comblvl", 0.994f }, { "tinehard", 0.657f }, { "tinedecay", 1.050f }, { "pipelvl", 0.282f }, { "pipereg", 1.268f }, { "pipeflue", 0.911f }, { "chiff", 0.258f }, { "pedal", 0.000f }, { "choirs", 0.750f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.932f }, { "bglvl", 0.033f }, { "space", 4.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", 8.5f }, { "sand", 0.000f }, { "grainms", 344.524f }, { "density", 21.742f }, { "scatter", 0.225f }, { "gpitch", 1.001f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.300f }, { "pendrate", 0.425f }, { "pendlen", 1.576f }, { "pendswing", 0.401f }, { "orramt", 0.212f }, { "orryear", 2.000f }, { "echo", 0.000f }, { "echotime", 523.041f }, { "pedalnoise", 0.408f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.817f }, { "every", 4.000f }, { "gradus", 9.000f }, { "bdepth", 0.749f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.314f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.350f }, { "revmix", 0.940f }, { "revdecay", 0.574f } } },
            { "Metalla", "Zincum", { { "pressure", 0.608f }, { "moisture", 0.608f }, { "grit", 0.022f }, { "bowspeed", 0.575f }, { "morph", 0.240f }, { "thickness", 0.114f }, { "stiffness", 0.854f }, { "drift", 0.305f }, { "driftrate", 0.118f }, { "resonance", 0.141f }, { "attack", 1.990f }, { "release", 2.435f }, { "case", 0.036f }, { "bray", 0.127f }, { "chladni", 0.250f }, { "chexp", 2.177f }, { "vowel", -0.349f }, { "swell", 5.000f }, { "overlvl", 1.316f }, { "dronelvl", 0.829f }, { "dronenote", 3.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.981f }, { "dronedepth", 0.596f }, { "glasslvl", 0.637f }, { "jacklvl", 0.000f }, { "pluckpos", 0.326f }, { "quill", 0.620f }, { "buff", 0.859f }, { "comblvl", 0.757f }, { "tinehard", 0.533f }, { "tinedecay", 1.046f }, { "pipelvl", 0.000f }, { "pipereg", 0.899f }, { "pipeflue", 0.211f }, { "chiff", 0.382f }, { "pedal", 0.753f }, { "choirs", 0.267f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.043f }, { "bglvl", 0.000f }, { "space", 5.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -0.5f }, { "sand", 0.000f }, { "grainms", 192.265f }, { "density", 27.251f }, { "scatter", 0.317f }, { "gpitch", 5.112f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 3.924f }, { "pendlen", 0.893f }, { "pendswing", 0.262f }, { "orramt", 0.000f }, { "orryear", 18.416f }, { "echo", 0.000f }, { "echotime", 796.926f }, { "pedalnoise", 0.016f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.056f }, { "every", 7.000f }, { "gradus", 8.000f }, { "bdepth", 0.932f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.132f }, { "temper", 1.000f }, { "homekey", 3.000f }, { "third", 0.350f }, { "revmix", 0.149f }, { "revdecay", 6.579f } } },
            { "Metalla", "Aes", { { "pressure", 0.165f }, { "moisture", 0.724f }, { "grit", 0.426f }, { "bowspeed", 0.401f }, { "morph", 1.141f }, { "thickness", 0.376f }, { "stiffness", 0.593f }, { "drift", 0.425f }, { "driftrate", 3.370f }, { "resonance", 0.174f }, { "attack", 0.060f }, { "release", 0.013f }, { "case", 0.065f }, { "bray", 0.698f }, { "chladni", 0.160f }, { "chexp", 1.418f }, { "vowel", -0.163f }, { "swell", 9.687f }, { "overlvl", 2.711f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.434f }, { "dronedepth", 0.364f }, { "glasslvl", 0.815f }, { "jacklvl", 0.000f }, { "pluckpos", 0.241f }, { "quill", 0.221f }, { "buff", 0.206f }, { "comblvl", 0.000f }, { "tinehard", 0.976f }, { "tinedecay", 8.106f }, { "pipelvl", 0.650f }, { "pipereg", 1.794f }, { "pipeflue", 0.599f }, { "chiff", 0.305f }, { "pedal", 0.891f }, { "choirs", 1.679f }, { "actlvl", 0.268f }, { "acttype", 3.000f }, { "actvar", 0.090f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -1.2f }, { "sand", 0.000f }, { "grainms", 295.078f }, { "density", 55.434f }, { "scatter", 0.990f }, { "gpitch", 8.766f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.860f }, { "pendlen", 0.691f }, { "pendswing", 0.757f }, { "orramt", 0.000f }, { "orryear", 3.265f }, { "echo", 0.000f }, { "echotime", 91.551f }, { "pedalnoise", 0.195f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.229f }, { "every", 7.000f }, { "gradus", 10.000f }, { "bdepth", 0.112f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.032f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.578f }, { "revmix", 0.148f }, { "revdecay", 8.808f } } },
            { "Metalla", "Campana", { { "pressure", 0.789f }, { "moisture", 0.855f }, { "grit", 0.500f }, { "bowspeed", 0.283f }, { "morph", 1.944f }, { "thickness", 0.837f }, { "stiffness", 0.513f }, { "drift", 0.504f }, { "driftrate", 0.021f }, { "resonance", 0.772f }, { "attack", 0.021f }, { "release", 0.036f }, { "case", 0.122f }, { "bray", 0.197f }, { "chladni", 0.250f }, { "chexp", 2.083f }, { "vowel", 0.837f }, { "swell", 3.000f }, { "overlvl", 0.808f }, { "dronelvl", 0.000f }, { "dronenote", 9.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.969f }, { "dronedepth", 0.705f }, { "glasslvl", 0.084f }, { "jacklvl", 0.000f }, { "pluckpos", 0.104f }, { "quill", 0.536f }, { "buff", 0.810f }, { "comblvl", 0.833f }, { "tinehard", 0.366f }, { "tinedecay", 0.748f }, { "pipelvl", 0.343f }, { "pipereg", 1.944f }, { "pipeflue", 0.711f }, { "chiff", 0.900f }, { "pedal", 0.000f }, { "choirs", 0.790f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.534f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 2.000f }, { "roomtone", 0.044f }, { "trim", 11.3f }, { "sand", 0.000f }, { "grainms", 200.827f }, { "density", 31.977f }, { "scatter", 0.319f }, { "gpitch", 0.565f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.300f }, { "pendrate", 1.899f }, { "pendlen", 1.934f }, { "pendswing", 0.793f }, { "orramt", 0.000f }, { "orryear", 19.724f }, { "echo", 0.573f }, { "echotime", 150.832f }, { "pedalnoise", 0.765f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.172f }, { "every", 8.000f }, { "gradus", 11.000f }, { "bdepth", 0.848f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.672f }, { "temper", 0.000f }, { "homekey", 9.000f }, { "third", 0.350f }, { "revmix", 0.855f }, { "revdecay", 0.948f } } },
            { "Metalla", "Tintinnabulum", { { "pressure", 0.474f }, { "moisture", 0.195f }, { "grit", 0.500f }, { "bowspeed", 0.532f }, { "morph", 1.808f }, { "thickness", 0.821f }, { "stiffness", 0.416f }, { "drift", 0.691f }, { "driftrate", 0.029f }, { "resonance", 0.618f }, { "attack", 0.003f }, { "release", 4.394f }, { "case", 0.205f }, { "bray", 0.256f }, { "chladni", 0.250f }, { "chexp", 2.086f }, { "vowel", 0.068f }, { "swell", 8.000f }, { "overlvl", 0.217f }, { "dronelvl", 0.000f }, { "dronenote", 6.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.859f }, { "dronedepth", 0.282f }, { "glasslvl", 0.994f }, { "jacklvl", 0.853f }, { "pluckpos", 0.095f }, { "quill", 0.462f }, { "buff", 0.368f }, { "comblvl", 0.000f }, { "tinehard", 0.242f }, { "tinedecay", 0.408f }, { "pipelvl", 0.000f }, { "pipereg", 0.438f }, { "pipeflue", 0.317f }, { "chiff", 0.406f }, { "pedal", 0.000f }, { "choirs", 1.862f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.097f }, { "bglvl", 0.370f }, { "space", 1.000f }, { "echotype", 0.000f }, { "roomtone", 0.256f }, { "trim", -0.5f }, { "sand", 0.000f }, { "grainms", 18.232f }, { "density", 46.631f }, { "scatter", 0.123f }, { "gpitch", 1.398f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 1.640f }, { "pendlen", 1.229f }, { "pendswing", 0.835f }, { "orramt", 0.000f }, { "orryear", 2.035f }, { "echo", 0.039f }, { "echotime", 48.270f }, { "pedalnoise", 0.038f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.556f }, { "every", 1.000f }, { "gradus", 3.000f }, { "bdepth", 0.655f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.091f }, { "temper", 0.000f }, { "homekey", 6.000f }, { "third", 0.253f }, { "revmix", 0.645f }, { "revdecay", 2.971f } } },
            { "Metalla", "Lamina", { { "pressure", 0.181f }, { "moisture", 0.663f }, { "grit", 0.500f }, { "bowspeed", 0.167f }, { "morph", 0.101f }, { "thickness", 0.126f }, { "stiffness", 0.181f }, { "drift", 0.226f }, { "driftrate", 0.512f }, { "resonance", 0.850f }, { "attack", 0.040f }, { "release", 3.919f }, { "case", 0.083f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 2.291f }, { "vowel", -0.038f }, { "swell", 5.000f }, { "overlvl", 0.236f }, { "dronelvl", 0.428f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.151f }, { "dronedepth", 0.880f }, { "glasslvl", 0.515f }, { "jacklvl", 0.636f }, { "pluckpos", 0.046f }, { "quill", 0.074f }, { "buff", 0.870f }, { "comblvl", 0.987f }, { "tinehard", 0.700f }, { "tinedecay", 1.127f }, { "pipelvl", 0.000f }, { "pipereg", 1.693f }, { "pipeflue", 0.751f }, { "chiff", 0.310f }, { "pedal", 0.000f }, { "choirs", 0.425f }, { "actlvl", 0.000f }, { "acttype", 0.000f }, { "actvar", 0.595f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 2.000f }, { "roomtone", 0.991f }, { "trim", -0.1f }, { "sand", 0.198f }, { "grainms", 46.744f }, { "density", 6.106f }, { "scatter", 0.482f }, { "gpitch", 4.776f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.300f }, { "pendrate", 0.874f }, { "pendlen", 0.779f }, { "pendswing", 0.968f }, { "orramt", 0.000f }, { "orryear", 67.183f }, { "echo", 0.000f }, { "echotime", 40.388f }, { "pedalnoise", 0.781f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.686f }, { "every", 2.000f }, { "gradus", 11.000f }, { "bdepth", 0.203f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.510f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.279f }, { "revmix", 0.045f }, { "revdecay", 1.847f } } },
            { "Metalla", "Filum", { { "pressure", 0.145f }, { "moisture", 0.835f }, { "grit", 0.316f }, { "bowspeed", 0.826f }, { "morph", 2.136f }, { "thickness", 0.881f }, { "stiffness", 0.359f }, { "drift", 0.772f }, { "driftrate", 0.163f }, { "resonance", 0.828f }, { "attack", 0.323f }, { "release", 2.273f }, { "case", 0.489f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 2.381f }, { "vowel", -0.595f }, { "swell", 5.000f }, { "overlvl", 0.161f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.643f }, { "dronedepth", 0.528f }, { "glasslvl", 0.367f }, { "jacklvl", 0.338f }, { "pluckpos", 0.297f }, { "quill", 0.193f }, { "buff", 0.091f }, { "comblvl", 0.000f }, { "tinehard", 0.208f }, { "tinedecay", 8.668f }, { "pipelvl", 0.000f }, { "pipereg", 0.366f }, { "pipeflue", 0.306f }, { "chiff", 0.301f }, { "pedal", 0.000f }, { "choirs", 1.140f }, { "actlvl", 0.793f }, { "acttype", 3.000f }, { "actvar", 0.377f }, { "bglvl", 0.000f }, { "space", 5.000f }, { "echotype", 2.000f }, { "roomtone", 0.743f }, { "trim", 0.8f }, { "sand", 0.302f }, { "grainms", 32.312f }, { "density", 1.097f }, { "scatter", 0.501f }, { "gpitch", 7.962f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 3.678f }, { "pendlen", 1.743f }, { "pendswing", 0.615f }, { "orramt", 0.000f }, { "orryear", 2.512f }, { "echo", 0.000f }, { "echotime", 42.695f }, { "pedalnoise", 0.677f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.885f }, { "every", 7.000f }, { "gradus", 3.000f }, { "bdepth", 0.755f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.026f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.301f }, { "revmix", 0.051f }, { "revdecay", 0.962f } } },
            { "Metalla", "Chorda", { { "pressure", 0.258f }, { "moisture", 0.178f }, { "grit", 0.719f }, { "bowspeed", 0.158f }, { "morph", 2.111f }, { "thickness", 0.545f }, { "stiffness", 0.481f }, { "drift", 0.928f }, { "driftrate", 0.167f }, { "resonance", 0.831f }, { "attack", 1.989f }, { "release", 7.528f }, { "case", 0.417f }, { "bray", 0.842f }, { "chladni", 0.739f }, { "chexp", 2.293f }, { "vowel", -0.436f }, { "swell", 7.915f }, { "overlvl", 1.708f }, { "dronelvl", 0.000f }, { "dronenote", 8.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.551f }, { "dronedepth", 0.545f }, { "glasslvl", 0.699f }, { "jacklvl", 0.000f }, { "pluckpos", 0.305f }, { "quill", 0.359f }, { "buff", 0.591f }, { "comblvl", 0.000f }, { "tinehard", 0.478f }, { "tinedecay", 1.470f }, { "pipelvl", 0.571f }, { "pipereg", 0.503f }, { "pipeflue", 0.583f }, { "chiff", 0.299f }, { "pedal", 0.248f }, { "choirs", 0.076f }, { "actlvl", 0.561f }, { "acttype", 2.000f }, { "actvar", 0.674f }, { "bglvl", 0.422f }, { "space", 2.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 2.3f }, { "sand", 0.000f }, { "grainms", 38.284f }, { "density", 29.929f }, { "scatter", 0.867f }, { "gpitch", 10.901f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 1.733f }, { "pendlen", 1.146f }, { "pendswing", 0.722f }, { "orramt", 0.313f }, { "orryear", 2.013f }, { "echo", 0.305f }, { "echotime", 121.379f }, { "pedalnoise", 0.275f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.511f }, { "every", 4.000f }, { "gradus", 7.000f }, { "bdepth", 0.327f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.020f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.190f }, { "revmix", 0.389f }, { "revdecay", 11.535f } } },
            { "Metalla", "Clavis", { { "pressure", 0.693f }, { "moisture", 0.593f }, { "grit", 0.500f }, { "bowspeed", 0.980f }, { "morph", 2.496f }, { "thickness", 0.790f }, { "stiffness", 0.827f }, { "drift", 0.866f }, { "driftrate", 2.754f }, { "resonance", 0.850f }, { "attack", 1.067f }, { "release", 1.420f }, { "case", 0.243f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 2.284f }, { "vowel", 0.883f }, { "swell", 3.000f }, { "overlvl", 3.701f }, { "dronelvl", 0.000f }, { "dronenote", 8.000f }, { "droneoct", 4.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.470f }, { "dronedepth", 0.385f }, { "glasslvl", 0.916f }, { "jacklvl", 0.878f }, { "pluckpos", 0.268f }, { "quill", 0.398f }, { "buff", 0.812f }, { "comblvl", 0.946f }, { "tinehard", 0.051f }, { "tinedecay", 1.370f }, { "pipelvl", 0.934f }, { "pipereg", 1.442f }, { "pipeflue", 0.255f }, { "chiff", 0.009f }, { "pedal", 0.382f }, { "choirs", 0.512f }, { "actlvl", 0.000f }, { "acttype", 0.000f }, { "actvar", 0.306f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 0.000f }, { "roomtone", 0.000f }, { "trim", -8.6f }, { "sand", 0.000f }, { "grainms", 336.229f }, { "density", 26.784f }, { "scatter", 0.412f }, { "gpitch", 9.210f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.407f }, { "pendlen", 1.545f }, { "pendswing", 0.098f }, { "orramt", 0.323f }, { "orryear", 138.350f }, { "echo", 0.709f }, { "echotime", 40.202f }, { "pedalnoise", 0.553f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.422f }, { "every", 6.000f }, { "gradus", 7.000f }, { "bdepth", 0.125f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.848f }, { "temper", 1.000f }, { "homekey", 8.000f }, { "third", 0.350f }, { "revmix", 0.683f }, { "revdecay", 5.828f } } },
            { "Metalla", "Malleus", { { "pressure", 0.988f }, { "moisture", 0.350f }, { "grit", 0.500f }, { "bowspeed", 0.330f }, { "morph", 2.045f }, { "thickness", 0.990f }, { "stiffness", 0.236f }, { "drift", 0.368f }, { "driftrate", 0.048f }, { "resonance", 0.178f }, { "attack", 0.010f }, { "release", 0.468f }, { "case", 0.223f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 1.934f }, { "vowel", 0.103f }, { "swell", 3.000f }, { "overlvl", 3.321f }, { "dronelvl", 0.000f }, { "dronenote", 9.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.104f }, { "dronedepth", 0.086f }, { "glasslvl", 0.601f }, { "jacklvl", 0.000f }, { "pluckpos", 0.358f }, { "quill", 0.132f }, { "buff", 0.640f }, { "comblvl", 0.000f }, { "tinehard", 0.062f }, { "tinedecay", 0.931f }, { "pipelvl", 0.000f }, { "pipereg", 1.079f }, { "pipeflue", 0.774f }, { "chiff", 0.657f }, { "pedal", 0.000f }, { "choirs", 1.414f }, { "actlvl", 0.007f }, { "acttype", 4.000f }, { "actvar", 0.237f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 2.000f }, { "roomtone", 0.570f }, { "trim", -1.9f }, { "sand", 0.384f }, { "grainms", 16.500f }, { "density", 2.216f }, { "scatter", 0.785f }, { "gpitch", 1.315f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 1.717f }, { "pendlen", 0.674f }, { "pendswing", 0.853f }, { "orramt", 0.127f }, { "orryear", 175.427f }, { "echo", 0.000f }, { "echotime", 391.167f }, { "pedalnoise", 0.992f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.875f }, { "every", 7.000f }, { "gradus", 9.000f }, { "bdepth", 0.558f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.460f }, { "temper", 2.000f }, { "homekey", 9.000f }, { "third", 0.350f }, { "revmix", 0.193f }, { "revdecay", 1.157f } } },
            { "Metalla", "Incus", { { "pressure", 0.832f }, { "moisture", 0.549f }, { "grit", 0.787f }, { "bowspeed", 0.807f }, { "morph", 1.381f }, { "thickness", 0.119f }, { "stiffness", 0.437f }, { "drift", 0.478f }, { "driftrate", 3.715f }, { "resonance", 0.925f }, { "attack", 0.092f }, { "release", 3.238f }, { "case", 0.515f }, { "bray", 0.022f }, { "chladni", 0.029f }, { "chexp", 1.552f }, { "vowel", 0.495f }, { "swell", 6.351f }, { "overlvl", 3.156f }, { "dronelvl", 0.000f }, { "dronenote", 11.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.857f }, { "dronedepth", 0.567f }, { "glasslvl", 0.719f }, { "jacklvl", 0.691f }, { "pluckpos", 0.046f }, { "quill", 0.746f }, { "buff", 0.337f }, { "comblvl", 0.000f }, { "tinehard", 0.131f }, { "tinedecay", 3.361f }, { "pipelvl", 0.000f }, { "pipereg", 0.891f }, { "pipeflue", 0.724f }, { "chiff", 0.679f }, { "pedal", 0.507f }, { "choirs", 1.429f }, { "actlvl", 0.488f }, { "acttype", 1.000f }, { "actvar", 0.796f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 3.000f }, { "roomtone", 0.722f }, { "trim", -6.2f }, { "sand", 0.000f }, { "grainms", 133.229f }, { "density", 63.534f }, { "scatter", 0.344f }, { "gpitch", 2.812f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 3.141f }, { "pendlen", 0.532f }, { "pendswing", 0.377f }, { "orramt", 0.000f }, { "orryear", 9.818f }, { "echo", 0.437f }, { "echotime", 173.366f }, { "pedalnoise", 0.360f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.948f }, { "every", 6.000f }, { "gradus", 7.000f }, { "bdepth", 0.060f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.883f }, { "temper", 1.000f }, { "homekey", 10.000f }, { "third", 0.612f }, { "revmix", 0.076f }, { "revdecay", 3.079f } } },
            { "Ligna", "Abies", { { "glasslvl", 0.0f }, { "jacklvl", 1.0f }, { "quill", 0.8f }, { "pluckpos", 0.12f }, { "space", 1.0f }, { "revmix", 0.2f }, { "actlvl", 0.4f }, { "trim", -7.3f } } },
            { "Ligna", "Picea", { { "glasslvl", 0.0f }, { "jacklvl", 1.0f }, { "buff", 0.85f }, { "quill", 0.4f }, { "pluckpos", 0.2f }, { "space", 2.0f }, { "revmix", 0.25f }, { "trim", -6.7f } } },
            { "Ligna", "Buxus", { { "glasslvl", 0.0f }, { "jacklvl", 0.9f }, { "buff", 1.0f }, { "quill", 0.1f }, { "actlvl", 0.7f }, { "pedalnoise", 0.8f }, { "space", 1.0f }, { "trim", -6.9f } } },
            { "Ligna", "Acer", { { "pressure", 0.691f }, { "moisture", 0.718f }, { "grit", 0.500f }, { "bowspeed", 0.335f }, { "morph", 2.906f }, { "thickness", 0.337f }, { "stiffness", 0.961f }, { "drift", 0.054f }, { "driftrate", 0.020f }, { "resonance", 0.663f }, { "attack", 0.001f }, { "release", 0.010f }, { "case", 0.229f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 1.673f }, { "vowel", 0.259f }, { "swell", 5.000f }, { "overlvl", 2.256f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 4.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.458f }, { "dronedepth", 0.992f }, { "glasslvl", 0.916f }, { "jacklvl", 0.960f }, { "pluckpos", 0.366f }, { "quill", 0.315f }, { "buff", 0.006f }, { "comblvl", 0.000f }, { "tinehard", 0.118f }, { "tinedecay", 4.511f }, { "pipelvl", 0.000f }, { "pipereg", 0.559f }, { "pipeflue", 0.863f }, { "chiff", 0.380f }, { "pedal", 0.000f }, { "choirs", 0.217f }, { "actlvl", 0.300f }, { "acttype", 0.000f }, { "actvar", 0.560f }, { "bglvl", 0.800f }, { "space", 4.000f }, { "echotype", 2.000f }, { "roomtone", 0.290f }, { "trim", -9.5f }, { "sand", 0.000f }, { "grainms", 61.102f }, { "density", 4.488f }, { "scatter", 0.065f }, { "gpitch", 2.431f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.052f }, { "pendrate", 0.823f }, { "pendlen", 1.083f }, { "pendswing", 0.541f }, { "orramt", 0.000f }, { "orryear", 142.321f }, { "echo", 0.000f }, { "echotime", 196.653f }, { "pedalnoise", 0.979f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.573f }, { "every", 5.000f }, { "gradus", 3.000f }, { "bdepth", 0.193f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.402f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.251f }, { "revmix", 0.359f }, { "revdecay", 2.500f } } },
            { "Ligna", "Ebenus", { { "pressure", 0.720f }, { "moisture", 0.584f }, { "grit", 0.179f }, { "bowspeed", 0.581f }, { "morph", 2.086f }, { "thickness", 0.443f }, { "stiffness", 0.236f }, { "drift", 0.927f }, { "driftrate", 0.951f }, { "resonance", 0.850f }, { "attack", 0.027f }, { "release", 1.506f }, { "case", 0.984f }, { "bray", 0.056f }, { "chladni", 0.250f }, { "chexp", 1.538f }, { "vowel", -0.955f }, { "swell", 8.000f }, { "overlvl", 2.303f }, { "dronelvl", 0.533f }, { "dronenote", 0.000f }, { "droneoct", 4.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.657f }, { "dronedepth", 0.093f }, { "glasslvl", 0.583f }, { "jacklvl", 0.000f }, { "pluckpos", 0.061f }, { "quill", 0.402f }, { "buff", 0.932f }, { "comblvl", 0.000f }, { "tinehard", 0.397f }, { "tinedecay", 0.300f }, { "pipelvl", 0.570f }, { "pipereg", 1.146f }, { "pipeflue", 0.328f }, { "chiff", 0.550f }, { "pedal", 0.000f }, { "choirs", 0.251f }, { "actlvl", 0.000f }, { "acttype", 0.000f }, { "actvar", 0.862f }, { "bglvl", 0.000f }, { "space", 5.000f }, { "echotype", 1.000f }, { "roomtone", 0.195f }, { "trim", -9.7f }, { "sand", 0.000f }, { "grainms", 276.783f }, { "density", 29.972f }, { "scatter", 0.178f }, { "gpitch", 6.582f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 3.565f }, { "pendlen", 1.382f }, { "pendswing", 0.861f }, { "orramt", 0.000f }, { "orryear", 10.838f }, { "echo", 0.000f }, { "echotime", 539.945f }, { "pedalnoise", 0.872f }, { "barrels", 1.000f }, { "seqmode", 0.000f }, { "chance", 0.011f }, { "every", 7.000f }, { "gradus", 11.000f }, { "bdepth", 0.942f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.337f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.350f }, { "revmix", 0.516f }, { "revdecay", 6.191f } } },
            { "Ligna", "Cedrus", { { "pressure", 0.221f }, { "moisture", 0.598f }, { "grit", 0.500f }, { "bowspeed", 0.309f }, { "morph", 2.675f }, { "thickness", 0.937f }, { "stiffness", 0.068f }, { "drift", 0.682f }, { "driftrate", 0.272f }, { "resonance", 0.477f }, { "attack", 2.530f }, { "release", 0.231f }, { "case", 0.020f }, { "bray", 0.350f }, { "chladni", 0.241f }, { "chexp", 1.957f }, { "vowel", -0.390f }, { "swell", 6.000f }, { "overlvl", 3.120f }, { "dronelvl", 0.716f }, { "dronenote", 5.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.468f }, { "dronedepth", 0.757f }, { "glasslvl", 0.353f }, { "jacklvl", 0.017f }, { "pluckpos", 0.188f }, { "quill", 0.390f }, { "buff", 0.893f }, { "comblvl", 0.683f }, { "tinehard", 0.081f }, { "tinedecay", 1.402f }, { "pipelvl", 0.000f }, { "pipereg", 0.782f }, { "pipeflue", 0.731f }, { "chiff", 0.253f }, { "pedal", 0.000f }, { "choirs", 1.613f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.447f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 11.8f }, { "sand", 0.000f }, { "grainms", 10.037f }, { "density", 77.846f }, { "scatter", 0.139f }, { "gpitch", 0.952f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.785f }, { "pendlen", 1.304f }, { "pendswing", 0.608f }, { "orramt", 0.795f }, { "orryear", 15.677f }, { "echo", 0.000f }, { "echotime", 311.419f }, { "pedalnoise", 0.396f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.772f }, { "every", 7.000f }, { "gradus", 8.000f }, { "bdepth", 0.558f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.938f }, { "temper", 2.000f }, { "homekey", 5.000f }, { "third", 0.350f }, { "revmix", 0.674f }, { "revdecay", 2.332f } } },
            { "Ligna", "Taxus", { { "pressure", 0.244f }, { "moisture", 0.797f }, { "grit", 0.500f }, { "bowspeed", 0.726f }, { "morph", 0.247f }, { "thickness", 0.312f }, { "stiffness", 0.554f }, { "drift", 0.378f }, { "driftrate", 0.025f }, { "resonance", 0.630f }, { "attack", 0.006f }, { "release", 0.012f }, { "case", 0.704f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 1.744f }, { "vowel", 0.742f }, { "swell", 3.000f }, { "overlvl", 2.263f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.498f }, { "dronedepth", 0.626f }, { "glasslvl", 0.040f }, { "jacklvl", 0.875f }, { "pluckpos", 0.185f }, { "quill", 0.721f }, { "buff", 0.448f }, { "comblvl", 0.000f }, { "tinehard", 0.498f }, { "tinedecay", 9.993f }, { "pipelvl", 0.000f }, { "pipereg", 1.687f }, { "pipeflue", 0.307f }, { "chiff", 0.051f }, { "pedal", 0.103f }, { "choirs", 0.434f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.624f }, { "bglvl", 0.685f }, { "space", 5.000f }, { "echotype", 3.000f }, { "roomtone", 0.000f }, { "trim", -3.6f }, { "sand", 0.111f }, { "grainms", 16.717f }, { "density", 3.433f }, { "scatter", 0.530f }, { "gpitch", 9.663f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.300f }, { "pendrate", 1.301f }, { "pendlen", 0.761f }, { "pendswing", 0.922f }, { "orramt", 0.000f }, { "orryear", 109.041f }, { "echo", 0.922f }, { "echotime", 846.050f }, { "pedalnoise", 0.962f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.170f }, { "every", 1.000f }, { "gradus", 9.000f }, { "bdepth", 0.774f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.150f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.350f }, { "revmix", 0.829f }, { "revdecay", 3.371f } } },
            { "Ligna", "Quercus", { { "pressure", 0.423f }, { "moisture", 0.578f }, { "grit", 0.570f }, { "bowspeed", 0.966f }, { "morph", 2.983f }, { "thickness", 0.172f }, { "stiffness", 0.762f }, { "drift", 0.177f }, { "driftrate", 2.886f }, { "resonance", 0.960f }, { "attack", 0.016f }, { "release", 2.275f }, { "case", 0.867f }, { "bray", 0.165f }, { "chladni", 0.590f }, { "chexp", 1.525f }, { "vowel", 0.443f }, { "swell", 12.952f }, { "overlvl", 0.363f }, { "dronelvl", 0.000f }, { "dronenote", 7.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.398f }, { "dronedepth", 0.803f }, { "glasslvl", 0.350f }, { "jacklvl", 0.000f }, { "pluckpos", 0.313f }, { "quill", 0.204f }, { "buff", 0.236f }, { "comblvl", 0.000f }, { "tinehard", 0.906f }, { "tinedecay", 0.300f }, { "pipelvl", 0.742f }, { "pipereg", 1.659f }, { "pipeflue", 0.615f }, { "chiff", 0.258f }, { "pedal", 0.000f }, { "choirs", 0.848f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.095f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 0.000f }, { "roomtone", 0.000f }, { "trim", -1.3f }, { "sand", 0.498f }, { "grainms", 12.643f }, { "density", 19.884f }, { "scatter", 0.682f }, { "gpitch", 0.361f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.101f }, { "pendlen", 1.500f }, { "pendswing", 0.112f }, { "orramt", 0.000f }, { "orryear", 104.055f }, { "echo", 0.000f }, { "echotime", 1077.406f }, { "pedalnoise", 0.719f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.063f }, { "every", 4.000f }, { "gradus", 7.000f }, { "bdepth", 0.680f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.726f }, { "temper", 0.000f }, { "homekey", 1.000f }, { "third", 0.252f }, { "revmix", 0.470f }, { "revdecay", 3.095f } } },
            { "Ligna", "Fraxinus", { { "pressure", 0.994f }, { "moisture", 0.629f }, { "grit", 0.500f }, { "bowspeed", 0.805f }, { "morph", 2.746f }, { "thickness", 0.167f }, { "stiffness", 0.491f }, { "drift", 0.095f }, { "driftrate", 2.666f }, { "resonance", 0.850f }, { "attack", 0.663f }, { "release", 0.075f }, { "case", 0.426f }, { "bray", 0.350f }, { "chladni", 0.054f }, { "chexp", 1.998f }, { "vowel", 0.518f }, { "swell", 5.000f }, { "overlvl", 0.036f }, { "dronelvl", 0.884f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.949f }, { "dronedepth", 0.627f }, { "glasslvl", 0.355f }, { "jacklvl", 0.832f }, { "pluckpos", 0.374f }, { "quill", 0.532f }, { "buff", 0.864f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 7.016f }, { "pipelvl", 0.000f }, { "pipereg", 0.055f }, { "pipeflue", 0.270f }, { "chiff", 0.730f }, { "pedal", 0.449f }, { "choirs", 0.148f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.823f }, { "bglvl", 0.653f }, { "space", 0.000f }, { "echotype", 2.000f }, { "roomtone", 0.525f }, { "trim", -1.6f }, { "sand", 0.000f }, { "grainms", 32.066f }, { "density", 10.179f }, { "scatter", 0.150f }, { "gpitch", 10.550f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.185f }, { "pendrate", 1.239f }, { "pendlen", 0.845f }, { "pendswing", 0.120f }, { "orramt", 0.000f }, { "orryear", 7.049f }, { "echo", 0.000f }, { "echotime", 207.751f }, { "pedalnoise", 0.295f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.214f }, { "every", 4.000f }, { "gradus", 2.000f }, { "bdepth", 0.676f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.445f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.350f }, { "revmix", 0.549f }, { "revdecay", 1.496f } } },
            { "Ligna", "Tilia", { { "pressure", 0.330f }, { "moisture", 0.388f }, { "grit", 0.689f }, { "bowspeed", 0.971f }, { "morph", 2.586f }, { "thickness", 0.267f }, { "stiffness", 0.952f }, { "drift", 0.584f }, { "driftrate", 0.029f }, { "resonance", 0.890f }, { "attack", 0.022f }, { "release", 1.348f }, { "case", 0.983f }, { "bray", 0.081f }, { "chladni", 0.824f }, { "chexp", 1.891f }, { "vowel", 0.200f }, { "swell", 3.891f }, { "overlvl", 3.861f }, { "dronelvl", 0.000f }, { "dronenote", 10.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.141f }, { "dronedepth", 0.777f }, { "glasslvl", 0.381f }, { "jacklvl", 0.980f }, { "pluckpos", 0.326f }, { "quill", 0.117f }, { "buff", 0.002f }, { "comblvl", 0.000f }, { "tinehard", 0.885f }, { "tinedecay", 4.777f }, { "pipelvl", 0.000f }, { "pipereg", 1.863f }, { "pipeflue", 0.111f }, { "chiff", 0.892f }, { "pedal", 0.000f }, { "choirs", 1.610f }, { "actlvl", 0.000f }, { "acttype", 4.000f }, { "actvar", 0.604f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 3.000f }, { "roomtone", 0.934f }, { "trim", -6.1f }, { "sand", 0.000f }, { "grainms", 92.217f }, { "density", 31.134f }, { "scatter", 0.320f }, { "gpitch", 7.713f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.118f }, { "pendrate", 3.953f }, { "pendlen", 0.590f }, { "pendswing", 0.758f }, { "orramt", 0.000f }, { "orryear", 17.228f }, { "echo", 0.801f }, { "echotime", 143.791f }, { "pedalnoise", 0.704f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.590f }, { "every", 2.000f }, { "gradus", 6.000f }, { "bdepth", 0.717f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.931f }, { "temper", 0.000f }, { "homekey", 4.000f }, { "third", 0.633f }, { "revmix", 0.518f }, { "revdecay", 4.707f } } },
            { "Ligna", "Juglans", { { "pressure", 0.980f }, { "moisture", 0.231f }, { "grit", 0.232f }, { "bowspeed", 0.208f }, { "morph", 1.067f }, { "thickness", 0.550f }, { "stiffness", 0.706f }, { "drift", 0.408f }, { "driftrate", 0.030f }, { "resonance", 0.146f }, { "attack", 0.002f }, { "release", 0.982f }, { "case", 0.895f }, { "bray", 0.854f }, { "chladni", 0.165f }, { "chexp", 2.393f }, { "vowel", 0.716f }, { "swell", 13.779f }, { "overlvl", 2.226f }, { "dronelvl", 0.000f }, { "dronenote", 5.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.154f }, { "dronedepth", 0.905f }, { "glasslvl", 0.807f }, { "jacklvl", 0.084f }, { "pluckpos", 0.304f }, { "quill", 0.865f }, { "buff", 0.174f }, { "comblvl", 0.000f }, { "tinehard", 0.548f }, { "tinedecay", 1.256f }, { "pipelvl", 0.000f }, { "pipereg", 0.327f }, { "pipeflue", 0.958f }, { "chiff", 0.609f }, { "pedal", 0.000f }, { "choirs", 0.314f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.864f }, { "bglvl", 0.347f }, { "space", 4.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -12.4f }, { "sand", 0.650f }, { "grainms", 239.609f }, { "density", 7.583f }, { "scatter", 0.581f }, { "gpitch", 1.181f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.324f }, { "pendlen", 1.638f }, { "pendswing", 0.961f }, { "orramt", 0.000f }, { "orryear", 150.911f }, { "echo", 0.877f }, { "echotime", 40.052f }, { "pedalnoise", 0.674f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.051f }, { "every", 6.000f }, { "gradus", 7.000f }, { "bdepth", 0.852f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.581f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.238f }, { "revmix", 0.899f }, { "revdecay", 0.510f } } },
            { "Ligna", "Pirus", { { "pressure", 0.225f }, { "moisture", 0.747f }, { "grit", 0.033f }, { "bowspeed", 0.969f }, { "morph", 0.004f }, { "thickness", 0.273f }, { "stiffness", 0.990f }, { "drift", 0.863f }, { "driftrate", 1.179f }, { "resonance", 0.365f }, { "attack", 0.659f }, { "release", 0.331f }, { "case", 0.570f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 2.103f }, { "vowel", -0.809f }, { "swell", 8.000f }, { "overlvl", 1.820f }, { "dronelvl", 0.000f }, { "dronenote", 1.000f }, { "droneoct", 4.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.170f }, { "dronedepth", 0.991f }, { "glasslvl", 0.927f }, { "jacklvl", 0.719f }, { "pluckpos", 0.473f }, { "quill", 0.208f }, { "buff", 0.101f }, { "comblvl", 0.000f }, { "tinehard", 0.494f }, { "tinedecay", 6.462f }, { "pipelvl", 0.000f }, { "pipereg", 1.178f }, { "pipeflue", 0.631f }, { "chiff", 0.159f }, { "pedal", 0.621f }, { "choirs", 1.249f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.272f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -7.3f }, { "sand", 0.536f }, { "grainms", 79.267f }, { "density", 11.827f }, { "scatter", 0.337f }, { "gpitch", 4.273f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 1.720f }, { "pendlen", 1.821f }, { "pendswing", 0.218f }, { "orramt", 0.000f }, { "orryear", 126.268f }, { "echo", 0.000f }, { "echotime", 360.894f }, { "pedalnoise", 0.143f }, { "barrels", 1.000f }, { "seqmode", 1.000f }, { "chance", 0.258f }, { "every", 2.000f }, { "gradus", 9.000f }, { "bdepth", 0.982f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.184f }, { "temper", 2.000f }, { "homekey", 1.000f }, { "third", 0.350f }, { "revmix", 0.286f }, { "revdecay", 3.507f } } },
            { "Ligna", "Cupressus", { { "pressure", 0.640f }, { "moisture", 0.387f }, { "grit", 0.500f }, { "bowspeed", 0.420f }, { "morph", 0.239f }, { "thickness", 0.346f }, { "stiffness", 0.575f }, { "drift", 0.917f }, { "driftrate", 3.682f }, { "resonance", 0.850f }, { "attack", 0.883f }, { "release", 4.585f }, { "case", 0.737f }, { "bray", 0.350f }, { "chladni", 0.121f }, { "chexp", 2.011f }, { "vowel", 0.151f }, { "swell", 3.000f }, { "overlvl", 2.029f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.261f }, { "dronedepth", 0.465f }, { "glasslvl", 0.840f }, { "jacklvl", 0.000f }, { "pluckpos", 0.473f }, { "quill", 0.809f }, { "buff", 0.686f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 1.841f }, { "pipelvl", 0.000f }, { "pipereg", 0.534f }, { "pipeflue", 0.465f }, { "chiff", 0.587f }, { "pedal", 0.000f }, { "choirs", 1.617f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.947f }, { "bglvl", 0.221f }, { "space", 1.000f }, { "echotype", 0.000f }, { "roomtone", 0.000f }, { "trim", -6.3f }, { "sand", 0.000f }, { "grainms", 17.301f }, { "density", 37.229f }, { "scatter", 0.259f }, { "gpitch", 2.087f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.300f }, { "pendrate", 0.128f }, { "pendlen", 1.548f }, { "pendswing", 0.384f }, { "orramt", 0.521f }, { "orryear", 2.019f }, { "echo", 0.000f }, { "echotime", 434.102f }, { "pedalnoise", 0.338f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.167f }, { "every", 8.000f }, { "gradus", 7.000f }, { "bdepth", 0.416f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.332f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.350f }, { "revmix", 0.217f }, { "revdecay", 0.956f } } },
            { "Lapides", "Marmor", { { "space", 4.0f }, { "revmix", 0.55f }, { "drift", 0.2f }, { "pressure", 0.6f }, { "trim", 0.8f } } },
            { "Lapides", "Basaltes", { { "pressure", 0.118f }, { "moisture", 0.179f }, { "grit", 0.252f }, { "bowspeed", 0.995f }, { "morph", 2.601f }, { "thickness", 0.362f }, { "stiffness", 0.716f }, { "drift", 0.516f }, { "driftrate", 0.060f }, { "resonance", 0.850f }, { "attack", 0.521f }, { "release", 0.783f }, { "case", 0.307f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 1.888f }, { "vowel", -0.522f }, { "swell", 5.000f }, { "overlvl", 2.760f }, { "dronelvl", 0.999f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.983f }, { "dronedepth", 0.484f }, { "glasslvl", 0.526f }, { "jacklvl", 0.000f }, { "pluckpos", 0.261f }, { "quill", 0.871f }, { "buff", 0.927f }, { "comblvl", 0.000f }, { "tinehard", 0.334f }, { "tinedecay", 7.469f }, { "pipelvl", 0.000f }, { "pipereg", 0.028f }, { "pipeflue", 0.861f }, { "chiff", 0.012f }, { "pedal", 0.000f }, { "choirs", 1.598f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.525f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 2.000f }, { "roomtone", 0.281f }, { "trim", 18.0f }, { "sand", 0.000f }, { "grainms", 41.473f }, { "density", 39.439f }, { "scatter", 0.806f }, { "gpitch", 8.814f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.230f }, { "pendlen", 0.950f }, { "pendswing", 0.947f }, { "orramt", 0.000f }, { "orryear", 77.399f }, { "echo", 0.554f }, { "echotime", 526.093f }, { "pedalnoise", 0.130f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.898f }, { "every", 5.000f }, { "gradus", 10.000f }, { "bdepth", 0.223f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.940f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.350f }, { "revmix", 0.494f }, { "revdecay", 5.785f } } },
            { "Lapides", "Porphyrites", { { "pressure", 0.964f }, { "moisture", 0.111f }, { "grit", 0.500f }, { "bowspeed", 0.017f }, { "morph", 2.920f }, { "thickness", 0.960f }, { "stiffness", 0.476f }, { "drift", 0.947f }, { "driftrate", 3.386f }, { "resonance", 0.543f }, { "attack", 0.001f }, { "release", 2.380f }, { "case", 0.528f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 1.963f }, { "vowel", 0.314f }, { "swell", 2.000f }, { "overlvl", 1.770f }, { "dronelvl", 0.000f }, { "dronenote", 4.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.079f }, { "dronedepth", 0.168f }, { "glasslvl", 0.973f }, { "jacklvl", 0.174f }, { "pluckpos", 0.428f }, { "quill", 0.877f }, { "buff", 0.318f }, { "comblvl", 0.000f }, { "tinehard", 0.156f }, { "tinedecay", 3.170f }, { "pipelvl", 0.000f }, { "pipereg", 1.568f }, { "pipeflue", 0.256f }, { "chiff", 0.150f }, { "pedal", 0.486f }, { "choirs", 1.389f }, { "actlvl", 0.000f }, { "acttype", 1.000f }, { "actvar", 0.042f }, { "bglvl", 0.580f }, { "space", 0.000f }, { "echotype", 2.000f }, { "roomtone", 0.683f }, { "trim", -11.8f }, { "sand", 0.000f }, { "grainms", 224.209f }, { "density", 2.224f }, { "scatter", 0.059f }, { "gpitch", 9.079f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.864f }, { "pendlen", 0.829f }, { "pendswing", 0.773f }, { "orramt", 0.000f }, { "orryear", 155.408f }, { "echo", 0.986f }, { "echotime", 946.883f }, { "pedalnoise", 0.789f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.801f }, { "every", 2.000f }, { "gradus", 3.000f }, { "bdepth", 0.624f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.739f }, { "temper", 1.000f }, { "homekey", 4.000f }, { "third", 0.231f }, { "revmix", 0.971f }, { "revdecay", 4.269f } } },
            { "Lapides", "Alabastrum", { { "pressure", 0.349f }, { "moisture", 0.538f }, { "grit", 0.500f }, { "bowspeed", 0.597f }, { "morph", 2.987f }, { "thickness", 0.897f }, { "stiffness", 0.467f }, { "drift", 0.392f }, { "driftrate", 0.021f }, { "resonance", 0.292f }, { "attack", 0.049f }, { "release", 5.824f }, { "case", 0.783f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 1.813f }, { "vowel", 0.367f }, { "swell", 3.000f }, { "overlvl", 3.122f }, { "dronelvl", 0.350f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.220f }, { "dronedepth", 0.316f }, { "glasslvl", 0.616f }, { "jacklvl", 0.000f }, { "pluckpos", 0.255f }, { "quill", 0.841f }, { "buff", 0.622f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 0.739f }, { "pipelvl", 0.534f }, { "pipereg", 1.147f }, { "pipeflue", 0.520f }, { "chiff", 0.969f }, { "pedal", 0.000f }, { "choirs", 1.539f }, { "actlvl", 0.496f }, { "acttype", 3.000f }, { "actvar", 0.286f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 3.000f }, { "roomtone", 0.000f }, { "trim", 3.6f }, { "sand", 0.000f }, { "grainms", 156.662f }, { "density", 5.244f }, { "scatter", 0.767f }, { "gpitch", 0.096f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.047f }, { "pendrate", 0.299f }, { "pendlen", 0.401f }, { "pendswing", 0.521f }, { "orramt", 0.000f }, { "orryear", 63.519f }, { "echo", 0.000f }, { "echotime", 1061.178f }, { "pedalnoise", 0.426f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.960f }, { "every", 4.000f }, { "gradus", 10.000f }, { "bdepth", 0.189f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.168f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.330f }, { "revmix", 0.686f }, { "revdecay", 0.635f } } },
            { "Lapides", "Lazurium", { { "pressure", 0.143f }, { "moisture", 0.273f }, { "grit", 0.500f }, { "bowspeed", 0.963f }, { "morph", 1.918f }, { "thickness", 0.541f }, { "stiffness", 0.175f }, { "drift", 0.742f }, { "driftrate", 3.521f }, { "resonance", 0.850f }, { "attack", 3.850f }, { "release", 0.035f }, { "case", 0.324f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 1.852f }, { "vowel", 0.704f }, { "swell", 5.000f }, { "overlvl", 2.180f }, { "dronelvl", 0.808f }, { "dronenote", 0.000f }, { "droneoct", 4.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.126f }, { "dronedepth", 0.864f }, { "glasslvl", 0.835f }, { "jacklvl", 0.000f }, { "pluckpos", 0.377f }, { "quill", 0.186f }, { "buff", 0.405f }, { "comblvl", 0.000f }, { "tinehard", 0.688f }, { "tinedecay", 1.438f }, { "pipelvl", 0.740f }, { "pipereg", 0.139f }, { "pipeflue", 0.011f }, { "chiff", 0.906f }, { "pedal", 0.000f }, { "choirs", 1.536f }, { "actlvl", 0.000f }, { "acttype", 0.000f }, { "actvar", 0.249f }, { "bglvl", 0.260f }, { "space", 1.000f }, { "echotype", 2.000f }, { "roomtone", 0.445f }, { "trim", 1.3f }, { "sand", 0.717f }, { "grainms", 117.612f }, { "density", 18.380f }, { "scatter", 0.986f }, { "gpitch", 11.096f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.742f }, { "pendlen", 1.041f }, { "pendswing", 0.463f }, { "orramt", 0.930f }, { "orryear", 8.347f }, { "echo", 0.000f }, { "echotime", 1119.575f }, { "pedalnoise", 0.615f }, { "barrels", 1.000f }, { "seqmode", 1.000f }, { "chance", 0.355f }, { "every", 8.000f }, { "gradus", 9.000f }, { "bdepth", 0.917f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.878f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.293f }, { "revmix", 0.067f }, { "revdecay", 9.230f } } },
            { "Lapides", "Iaspis", { { "pressure", 0.120f }, { "moisture", 0.785f }, { "grit", 0.341f }, { "bowspeed", 0.641f }, { "morph", 2.023f }, { "thickness", 0.419f }, { "stiffness", 0.143f }, { "drift", 0.337f }, { "driftrate", 1.292f }, { "resonance", 0.794f }, { "attack", 3.320f }, { "release", 2.320f }, { "case", 0.191f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 1.696f }, { "vowel", 0.956f }, { "swell", 3.000f }, { "overlvl", 1.817f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 4.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.113f }, { "dronedepth", 0.111f }, { "glasslvl", 0.450f }, { "jacklvl", 0.213f }, { "pluckpos", 0.227f }, { "quill", 0.224f }, { "buff", 0.539f }, { "comblvl", 0.501f }, { "tinehard", 0.700f }, { "tinedecay", 4.859f }, { "pipelvl", 0.033f }, { "pipereg", 1.822f }, { "pipeflue", 0.749f }, { "chiff", 0.271f }, { "pedal", 0.702f }, { "choirs", 1.673f }, { "actlvl", 0.556f }, { "acttype", 1.000f }, { "actvar", 0.484f }, { "bglvl", 0.089f }, { "space", 1.000f }, { "echotype", 3.000f }, { "roomtone", 0.002f }, { "trim", 3.8f }, { "sand", 0.000f }, { "grainms", 120.438f }, { "density", 52.707f }, { "scatter", 0.908f }, { "gpitch", 11.218f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.300f }, { "pendrate", 0.121f }, { "pendlen", 1.878f }, { "pendswing", 0.374f }, { "orramt", 0.587f }, { "orryear", 178.043f }, { "echo", 0.000f }, { "echotime", 882.721f }, { "pedalnoise", 0.231f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.021f }, { "every", 8.000f }, { "gradus", 5.000f }, { "bdepth", 0.735f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.754f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.350f }, { "revmix", 0.818f }, { "revdecay", 0.884f } } },
            { "Lapides", "Onyx", { { "pressure", 0.210f }, { "moisture", 0.007f }, { "grit", 0.193f }, { "bowspeed", 0.061f }, { "morph", 2.724f }, { "thickness", 0.229f }, { "stiffness", 0.382f }, { "drift", 0.037f }, { "driftrate", 1.031f }, { "resonance", 0.228f }, { "attack", 0.695f }, { "release", 0.213f }, { "case", 0.466f }, { "bray", 0.350f }, { "chladni", 0.050f }, { "chexp", 2.122f }, { "vowel", -0.209f }, { "swell", 8.000f }, { "overlvl", 0.121f }, { "dronelvl", 0.350f }, { "dronenote", 0.000f }, { "droneoct", 4.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.787f }, { "dronedepth", 0.866f }, { "glasslvl", 0.378f }, { "jacklvl", 0.000f }, { "pluckpos", 0.230f }, { "quill", 0.823f }, { "buff", 0.969f }, { "comblvl", 0.528f }, { "tinehard", 0.281f }, { "tinedecay", 0.323f }, { "pipelvl", 0.000f }, { "pipereg", 1.919f }, { "pipeflue", 0.771f }, { "chiff", 0.889f }, { "pedal", 0.327f }, { "choirs", 1.842f }, { "actlvl", 0.897f }, { "acttype", 4.000f }, { "actvar", 0.548f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 2.000f }, { "roomtone", 0.964f }, { "trim", 9.4f }, { "sand", 0.245f }, { "grainms", 251.054f }, { "density", 9.722f }, { "scatter", 0.754f }, { "gpitch", 6.620f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.608f }, { "pendlen", 0.735f }, { "pendswing", 0.279f }, { "orramt", 0.000f }, { "orryear", 3.953f }, { "echo", 0.659f }, { "echotime", 1235.146f }, { "pedalnoise", 0.810f }, { "barrels", 1.000f }, { "seqmode", 0.000f }, { "chance", 0.249f }, { "every", 4.000f }, { "gradus", 8.000f }, { "bdepth", 0.185f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.362f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.350f }, { "revmix", 0.314f }, { "revdecay", 10.228f } } },
            { "Lapides", "Achates", { { "pressure", 0.220f }, { "moisture", 0.706f }, { "grit", 0.206f }, { "bowspeed", 0.294f }, { "morph", 2.467f }, { "thickness", 0.713f }, { "stiffness", 0.983f }, { "drift", 0.077f }, { "driftrate", 2.228f }, { "resonance", 0.850f }, { "attack", 0.050f }, { "release", 0.024f }, { "case", 0.592f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 1.933f }, { "vowel", 0.803f }, { "swell", 5.000f }, { "overlvl", 2.993f }, { "dronelvl", 0.790f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.018f }, { "dronedepth", 0.219f }, { "glasslvl", 0.800f }, { "jacklvl", 0.000f }, { "pluckpos", 0.433f }, { "quill", 0.928f }, { "buff", 0.472f }, { "comblvl", 0.000f }, { "tinehard", 0.275f }, { "tinedecay", 9.335f }, { "pipelvl", 0.000f }, { "pipereg", 0.741f }, { "pipeflue", 0.722f }, { "chiff", 0.670f }, { "pedal", 0.000f }, { "choirs", 1.570f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.520f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 2.000f }, { "roomtone", 0.425f }, { "trim", -1.6f }, { "sand", 0.000f }, { "grainms", 18.096f }, { "density", 1.848f }, { "scatter", 0.342f }, { "gpitch", 2.678f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 1.268f }, { "pendlen", 1.802f }, { "pendswing", 0.713f }, { "orramt", 0.000f }, { "orryear", 150.892f }, { "echo", 0.000f }, { "echotime", 40.683f }, { "pedalnoise", 0.478f }, { "barrels", 1.000f }, { "seqmode", 0.000f }, { "chance", 0.071f }, { "every", 7.000f }, { "gradus", 10.000f }, { "bdepth", 0.525f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.188f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.350f }, { "revmix", 0.778f }, { "revdecay", 11.629f } } },
            { "Lapides", "Sardonyx", { { "pressure", 0.662f }, { "moisture", 0.637f }, { "grit", 0.500f }, { "bowspeed", 0.726f }, { "morph", 2.416f }, { "thickness", 0.453f }, { "stiffness", 0.131f }, { "drift", 0.166f }, { "driftrate", 0.562f }, { "resonance", 0.850f }, { "attack", 0.264f }, { "release", 7.814f }, { "case", 0.197f }, { "bray", 0.350f }, { "chladni", 0.034f }, { "chexp", 1.879f }, { "vowel", 0.958f }, { "swell", 5.000f }, { "overlvl", 1.564f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 4.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.367f }, { "dronedepth", 0.998f }, { "glasslvl", 0.800f }, { "jacklvl", 0.000f }, { "pluckpos", 0.297f }, { "quill", 0.259f }, { "buff", 0.324f }, { "comblvl", 0.000f }, { "tinehard", 0.055f }, { "tinedecay", 4.541f }, { "pipelvl", 0.000f }, { "pipereg", 0.910f }, { "pipeflue", 0.006f }, { "chiff", 0.400f }, { "pedal", 0.000f }, { "choirs", 1.696f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.562f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 3.000f }, { "roomtone", 0.000f }, { "trim", -5.4f }, { "sand", 0.000f }, { "grainms", 21.166f }, { "density", 69.514f }, { "scatter", 0.769f }, { "gpitch", 11.518f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.397f }, { "pendlen", 1.815f }, { "pendswing", 0.166f }, { "orramt", 0.000f }, { "orryear", 123.854f }, { "echo", 0.696f }, { "echotime", 747.775f }, { "pedalnoise", 0.216f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.126f }, { "every", 7.000f }, { "gradus", 9.000f }, { "bdepth", 0.835f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.914f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.018f }, { "revmix", 0.596f }, { "revdecay", 3.131f } } },
            { "Lapides", "Haematites", { { "pressure", 0.598f }, { "moisture", 0.628f }, { "grit", 0.492f }, { "bowspeed", 0.205f }, { "morph", 2.987f }, { "thickness", 0.769f }, { "stiffness", 0.352f }, { "drift", 0.798f }, { "driftrate", 0.054f }, { "resonance", 0.844f }, { "attack", 0.018f }, { "release", 1.100f }, { "case", 0.668f }, { "bray", 0.350f }, { "chladni", 0.036f }, { "chexp", 2.298f }, { "vowel", 0.136f }, { "swell", 8.000f }, { "overlvl", 1.811f }, { "dronelvl", 0.892f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.598f }, { "dronedepth", 0.737f }, { "glasslvl", 0.893f }, { "jacklvl", 0.000f }, { "pluckpos", 0.076f }, { "quill", 0.232f }, { "buff", 0.730f }, { "comblvl", 0.000f }, { "tinehard", 0.450f }, { "tinedecay", 0.868f }, { "pipelvl", 0.000f }, { "pipereg", 0.416f }, { "pipeflue", 0.376f }, { "chiff", 0.429f }, { "pedal", 0.000f }, { "choirs", 0.284f }, { "actlvl", 0.000f }, { "acttype", 1.000f }, { "actvar", 0.429f }, { "bglvl", 0.565f }, { "space", 3.000f }, { "echotype", 3.000f }, { "roomtone", 0.000f }, { "trim", -11.7f }, { "sand", 0.524f }, { "grainms", 55.834f }, { "density", 36.878f }, { "scatter", 0.238f }, { "gpitch", 6.395f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.201f }, { "pendrate", 1.090f }, { "pendlen", 1.405f }, { "pendswing", 0.777f }, { "orramt", 0.697f }, { "orryear", 109.126f }, { "echo", 0.000f }, { "echotime", 40.947f }, { "pedalnoise", 0.492f }, { "barrels", 1.000f }, { "seqmode", 1.000f }, { "chance", 0.302f }, { "every", 7.000f }, { "gradus", 5.000f }, { "bdepth", 0.316f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.148f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.350f }, { "revmix", 0.910f }, { "revdecay", 7.631f } } },
            { "Automata", "Succinum", { { "comblvl", 0.8f }, { "glasslvl", 0.4f }, { "barrels", 1.0f }, { "chance", 0.5f }, { "every", 1.0f }, { "bdepth", 0.6f }, { "trim", 1.1f } } },
            { "Automata", "Cera", { { "arkon", 1.0f }, { "morph", 3.0f }, { "arkdepth", 0.8f }, { "syllable", 1.0f }, { "drift", 0.2f }, { "pressure", 0.6f }, { "trim", -9.1f } } },
            { "Automata", "Ebur", { { "barrels", 1.0f }, { "arkon", 1.0f }, { "every", 4.0f }, { "bdepth", 0.5f }, { "arkdepth", 0.5f }, { "morph", 0.4f }, { "resonance", 0.75f }, { "trim", -2.1f } } },
            { "Automata", "Corallium", { { "pressure", 0.352f }, { "moisture", 0.220f }, { "grit", 0.648f }, { "bowspeed", 0.168f }, { "morph", 2.190f }, { "thickness", 0.129f }, { "stiffness", 0.543f }, { "drift", 0.075f }, { "driftrate", 0.021f }, { "resonance", 0.659f }, { "release", 2.930f }, { "case", 0.523f }, { "bray", 0.515f }, { "chladni", 0.841f }, { "chexp", 1.457f }, { "vowel", -0.975f }, { "swell", 5.585f }, { "glasslvl", 0.289f }, { "pluckpos", 0.136f }, { "quill", 0.345f }, { "buff", 0.485f }, { "tinehard", 0.268f }, { "tinedecay", 7.990f }, { "pipelvl", 0.031f }, { "pipereg", 0.652f }, { "pipeflue", 0.228f }, { "chiff", 0.600f }, { "pedal", 0.263f }, { "choirs", 0.905f }, { "actlvl", 0.275f }, { "acttype", 2.000f }, { "actvar", 0.905f }, { "space", 4.000f }, { "trim", 10.3f }, { "sand", 0.571f }, { "density", 14.261f }, { "scatter", 0.036f }, { "gpitch", 7.501f }, { "janissary", 0.238f }, { "pendrate", 0.150f }, { "pendlen", 0.601f }, { "pendswing", 0.555f }, { "orramt", 0.828f }, { "echo", 0.567f }, { "pedalnoise", 0.134f }, { "chance", 0.782f }, { "every", 1.000f }, { "gradus", 11.000f }, { "bdepth", 0.672f }, { "syllable", 2.000f }, { "arkdepth", 0.486f }, { "third", 0.698f }, { "revmix", 0.838f }, { "revdecay", 0.608f } } },
            { "Automata", "Margarita", { { "pressure", 0.163f }, { "moisture", 0.093f }, { "grit", 0.301f }, { "bowspeed", 0.383f }, { "morph", 2.559f }, { "thickness", 0.888f }, { "stiffness", 0.560f }, { "drift", 0.759f }, { "driftrate", 0.217f }, { "resonance", 0.365f }, { "release", 0.010f }, { "case", 0.455f }, { "bray", 0.315f }, { "chladni", 0.458f }, { "chexp", 2.200f }, { "vowel", 0.833f }, { "swell", 3.471f }, { "glasslvl", 0.841f }, { "pluckpos", 0.068f }, { "quill", 0.812f }, { "buff", 0.442f }, { "tinehard", 0.896f }, { "tinedecay", 7.925f }, { "pipelvl", 0.514f }, { "pipereg", 0.339f }, { "pipeflue", 0.962f }, { "chiff", 0.507f }, { "pedal", 0.259f }, { "choirs", 0.113f }, { "acttype", 1.000f }, { "actvar", 0.836f }, { "space", 2.000f }, { "echotype", 2.000f }, { "trim", 2.9f }, { "sand", 0.118f }, { "density", 1.000f }, { "scatter", 0.814f }, { "gpitch", 8.372f }, { "janissary", 0.726f }, { "pendamt", 0.580f }, { "pendrate", 1.191f }, { "pendlen", 0.703f }, { "pendswing", 0.316f }, { "orramt", 0.438f }, { "echo", 0.113f }, { "pedalnoise", 0.423f }, { "chance", 0.449f }, { "every", 5.000f }, { "bdepth", 0.359f }, { "syllable", 0.000f }, { "arkdepth", 0.055f }, { "third", 0.386f }, { "revmix", 0.968f }, { "revdecay", 10.169f } } },
            { "Automata", "Ambra", { { "pressure", 0.245f }, { "moisture", 0.954f }, { "grit", 0.817f }, { "bowspeed", 0.071f }, { "morph", 2.676f }, { "thickness", 0.760f }, { "stiffness", 0.519f }, { "drift", 0.919f }, { "driftrate", 0.042f }, { "resonance", 0.191f }, { "release", 1.441f }, { "case", 0.701f }, { "bray", 0.899f }, { "chladni", 0.586f }, { "chexp", 1.525f }, { "vowel", 0.607f }, { "swell", 5.232f }, { "glasslvl", 0.279f }, { "jacklvl", 0.167f }, { "pluckpos", 0.290f }, { "quill", 0.587f }, { "buff", 0.876f }, { "tinehard", 0.452f }, { "tinedecay", 2.978f }, { "pipelvl", 0.810f }, { "pipereg", 1.706f }, { "pipeflue", 0.190f }, { "chiff", 0.087f }, { "pedal", 0.625f }, { "choirs", 0.968f }, { "actlvl", 0.422f }, { "acttype", 1.000f }, { "actvar", 0.934f }, { "bglvl", 0.192f }, { "space", 4.000f }, { "echotype", 1.000f }, { "roomtone", 0.079f }, { "trim", -8.9f }, { "sand", 0.795f }, { "density", 13.951f }, { "scatter", 0.173f }, { "gpitch", 7.963f }, { "janissary", 0.816f }, { "pendrate", 0.100f }, { "pendlen", 1.137f }, { "pendswing", 0.693f }, { "orramt", 0.184f }, { "pedalnoise", 0.660f }, { "seqmode", 1.000f }, { "chance", 0.455f }, { "every", 7.000f }, { "gradus", 9.000f }, { "bdepth", 0.870f }, { "arkon", 1.000f }, { "arkdepth", 0.366f }, { "third", 0.038f }, { "revmix", 0.436f }, { "revdecay", 4.377f } } },
            { "Automata", "Pix", { { "pressure", 0.543f }, { "moisture", 0.075f }, { "grit", 0.058f }, { "bowspeed", 0.673f }, { "morph", 1.240f }, { "thickness", 0.716f }, { "stiffness", 0.523f }, { "drift", 0.515f }, { "driftrate", 2.364f }, { "resonance", 0.056f }, { "release", 1.074f }, { "case", 0.289f }, { "bray", 0.079f }, { "chladni", 0.501f }, { "chexp", 1.609f }, { "vowel", -0.309f }, { "swell", 5.394f }, { "glasslvl", 0.624f }, { "pluckpos", 0.459f }, { "quill", 0.031f }, { "buff", 0.851f }, { "tinehard", 0.600f }, { "tinedecay", 0.638f }, { "pipereg", 1.748f }, { "pipeflue", 0.569f }, { "chiff", 0.905f }, { "pedal", 0.068f }, { "choirs", 1.171f }, { "acttype", 2.000f }, { "actvar", 0.234f }, { "bglvl", 0.571f }, { "space", 2.000f }, { "echotype", 2.000f }, { "roomtone", 0.036f }, { "trim", 1.9f }, { "sand", 0.434f }, { "density", 1.385f }, { "scatter", 0.025f }, { "gpitch", 1.530f }, { "janissary", 0.828f }, { "pendrate", 1.274f }, { "pendlen", 1.917f }, { "pendswing", 0.678f }, { "echo", 0.418f }, { "pedalnoise", 0.859f }, { "chance", 0.961f }, { "every", 4.000f }, { "gradus", 9.000f }, { "bdepth", 0.838f }, { "syllable", 2.000f }, { "arkdepth", 0.121f }, { "homekey", 1.000f }, { "third", 0.879f }, { "revmix", 0.953f }, { "revdecay", 8.138f } } },
            { "Automata", "Sal", { { "pressure", 0.163f }, { "moisture", 0.093f }, { "grit", 0.301f }, { "bowspeed", 0.383f }, { "morph", 2.559f }, { "thickness", 0.888f }, { "stiffness", 0.560f }, { "drift", 0.759f }, { "driftrate", 0.217f }, { "resonance", 0.365f }, { "release", 0.010f }, { "case", 0.455f }, { "bray", 0.315f }, { "chladni", 0.458f }, { "chexp", 2.200f }, { "vowel", 0.833f }, { "swell", 3.471f }, { "glasslvl", 0.841f }, { "pluckpos", 0.068f }, { "quill", 0.812f }, { "buff", 0.442f }, { "tinehard", 0.896f }, { "tinedecay", 7.925f }, { "pipelvl", 0.514f }, { "pipereg", 0.339f }, { "pipeflue", 0.962f }, { "chiff", 0.507f }, { "pedal", 0.259f }, { "choirs", 0.113f }, { "acttype", 1.000f }, { "actvar", 0.836f }, { "space", 2.000f }, { "echotype", 2.000f }, { "trim", 6.2f }, { "sand", 0.118f }, { "density", 1.000f }, { "scatter", 0.814f }, { "gpitch", 8.372f }, { "janissary", 0.726f }, { "pendamt", 0.580f }, { "pendrate", 1.191f }, { "pendlen", 0.703f }, { "pendswing", 0.316f }, { "orramt", 0.438f }, { "echo", 0.113f }, { "pedalnoise", 0.423f }, { "chance", 0.449f }, { "every", 5.000f }, { "bdepth", 0.359f }, { "syllable", 0.000f }, { "arkdepth", 0.055f }, { "homekey", 11.000f }, { "third", 0.924f }, { "revmix", 0.679f }, { "revdecay", 0.596f } } },
            { "Automata", "Mel", { { "pressure", 0.257f }, { "moisture", 0.433f }, { "grit", 0.011f }, { "bowspeed", 0.142f }, { "morph", 2.965f }, { "thickness", 0.980f }, { "stiffness", 0.931f }, { "drift", 0.211f }, { "driftrate", 0.022f }, { "resonance", 0.914f }, { "attack", 0.660f }, { "release", 1.149f }, { "case", 0.894f }, { "bray", 0.450f }, { "chladni", 0.370f }, { "chexp", 2.352f }, { "vowel", 0.471f }, { "swell", 6.426f }, { "overlvl", 2.731f }, { "dronelvl", 0.000f }, { "dronenote", 9.000f }, { "droneoct", 4.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.289f }, { "dronedepth", 0.942f }, { "glasslvl", 0.126f }, { "jacklvl", 0.503f }, { "pluckpos", 0.369f }, { "quill", 0.349f }, { "buff", 0.613f }, { "comblvl", 0.000f }, { "tinehard", 0.891f }, { "tinedecay", 0.305f }, { "pipelvl", 0.200f }, { "pipereg", 1.162f }, { "pipeflue", 0.461f }, { "chiff", 0.773f }, { "pedal", 0.168f }, { "choirs", 1.228f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.172f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 0.000f }, { "roomtone", 0.580f }, { "trim", -2.7f }, { "sand", 0.223f }, { "grainms", 10.018f }, { "density", 56.502f }, { "scatter", 0.969f }, { "gpitch", 5.498f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 1.728f }, { "pendlen", 0.893f }, { "pendswing", 0.896f }, { "orramt", 0.000f }, { "orryear", 10.717f }, { "echo", 0.716f }, { "echotime", 323.977f }, { "pedalnoise", 0.821f }, { "barrels", 1.000f }, { "seqmode", 0.000f }, { "chance", 0.670f }, { "every", 3.000f }, { "gradus", 6.000f }, { "bdepth", 0.205f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.920f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.194f }, { "revmix", 0.133f }, { "revdecay", 0.565f } } },
            { "Automata", "Lacca", { { "pressure", 0.227f }, { "moisture", 0.234f }, { "grit", 0.826f }, { "bowspeed", 0.235f }, { "morph", 2.900f }, { "thickness", 0.615f }, { "stiffness", 0.354f }, { "drift", 0.841f }, { "driftrate", 0.614f }, { "resonance", 0.398f }, { "attack", 0.018f }, { "release", 1.203f }, { "case", 0.623f }, { "bray", 0.059f }, { "chladni", 0.242f }, { "chexp", 1.632f }, { "vowel", -0.418f }, { "swell", 15.939f }, { "overlvl", 0.462f }, { "dronelvl", 0.000f }, { "dronenote", 5.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.912f }, { "dronedepth", 0.845f }, { "glasslvl", 0.930f }, { "jacklvl", 0.731f }, { "pluckpos", 0.463f }, { "quill", 0.942f }, { "buff", 0.459f }, { "comblvl", 0.000f }, { "tinehard", 0.862f }, { "tinedecay", 5.684f }, { "pipelvl", 0.000f }, { "pipereg", 0.370f }, { "pipeflue", 0.646f }, { "chiff", 0.285f }, { "pedal", 0.722f }, { "choirs", 1.131f }, { "actlvl", 0.412f }, { "acttype", 4.000f }, { "actvar", 0.915f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -7.1f }, { "sand", 0.000f }, { "grainms", 131.939f }, { "density", 27.268f }, { "scatter", 0.552f }, { "gpitch", 1.142f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.100f }, { "pendlen", 1.339f }, { "pendswing", 0.219f }, { "orramt", 0.000f }, { "orryear", 2.131f }, { "echo", 0.000f }, { "echotime", 47.271f }, { "pedalnoise", 0.982f }, { "barrels", 1.000f }, { "seqmode", 1.000f }, { "chance", 0.058f }, { "every", 8.000f }, { "gradus", 8.000f }, { "bdepth", 0.290f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.062f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.903f }, { "revmix", 0.029f }, { "revdecay", 2.409f } } },
            { "Automata", "Myrrha", { { "pressure", 0.733f }, { "moisture", 0.254f }, { "grit", 0.642f }, { "bowspeed", 0.533f }, { "morph", 1.065f }, { "thickness", 0.237f }, { "stiffness", 0.412f }, { "drift", 0.566f }, { "driftrate", 0.172f }, { "resonance", 0.344f }, { "attack", 3.729f }, { "release", 4.269f }, { "case", 0.330f }, { "bray", 0.402f }, { "chladni", 0.090f }, { "chexp", 1.567f }, { "vowel", -0.392f }, { "swell", 2.179f }, { "overlvl", 1.135f }, { "dronelvl", 0.000f }, { "dronenote", 8.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.034f }, { "dronedepth", 0.058f }, { "glasslvl", 0.155f }, { "jacklvl", 0.921f }, { "pluckpos", 0.249f }, { "quill", 0.743f }, { "buff", 0.506f }, { "comblvl", 0.988f }, { "tinehard", 0.534f }, { "tinedecay", 0.340f }, { "pipelvl", 0.327f }, { "pipereg", 1.979f }, { "pipeflue", 0.974f }, { "chiff", 0.439f }, { "pedal", 0.759f }, { "choirs", 0.304f }, { "actlvl", 0.000f }, { "acttype", 4.000f }, { "actvar", 0.518f }, { "bglvl", 0.178f }, { "space", 4.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -5.0f }, { "sand", 0.000f }, { "grainms", 182.255f }, { "density", 13.549f }, { "scatter", 0.026f }, { "gpitch", 9.562f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.470f }, { "pendlen", 0.833f }, { "pendswing", 0.919f }, { "orramt", 0.000f }, { "orryear", 2.362f }, { "echo", 0.000f }, { "echotime", 96.311f }, { "pedalnoise", 0.718f }, { "barrels", 1.000f }, { "seqmode", 0.000f }, { "chance", 0.345f }, { "every", 7.000f }, { "gradus", 4.000f }, { "bdepth", 0.982f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.211f }, { "temper", 2.000f }, { "homekey", 8.000f }, { "third", 0.958f }, { "revmix", 0.921f }, { "revdecay", 9.179f } } },
            { "Automata", "Camphora", { { "pressure", 0.471f }, { "moisture", 0.308f }, { "grit", 0.500f }, { "bowspeed", 0.563f }, { "morph", 2.415f }, { "thickness", 0.074f }, { "stiffness", 0.678f }, { "drift", 0.565f }, { "driftrate", 1.106f }, { "resonance", 0.227f }, { "attack", 2.881f }, { "release", 5.169f }, { "case", 0.000f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 1.418f }, { "vowel", 0.674f }, { "swell", 5.000f }, { "overlvl", 0.206f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.320f }, { "dronedepth", 0.607f }, { "glasslvl", 0.671f }, { "jacklvl", 0.000f }, { "pluckpos", 0.200f }, { "quill", 0.817f }, { "buff", 0.945f }, { "comblvl", 0.000f }, { "tinehard", 0.145f }, { "tinedecay", 0.575f }, { "pipelvl", 0.027f }, { "pipereg", 0.099f }, { "pipeflue", 0.835f }, { "chiff", 0.912f }, { "pedal", 0.529f }, { "choirs", 1.316f }, { "actlvl", 0.932f }, { "acttype", 2.000f }, { "actvar", 0.776f }, { "bglvl", 0.446f }, { "space", 2.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", 1.2f }, { "sand", 0.000f }, { "grainms", 304.262f }, { "density", 6.571f }, { "scatter", 0.665f }, { "gpitch", 4.154f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.139f }, { "pendlen", 1.406f }, { "pendswing", 0.671f }, { "orramt", 0.000f }, { "orryear", 11.195f }, { "echo", 0.555f }, { "echotime", 1361.255f }, { "pedalnoise", 0.104f }, { "barrels", 1.000f }, { "seqmode", 1.000f }, { "chance", 0.180f }, { "every", 5.000f }, { "gradus", 5.000f }, { "bdepth", 0.178f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.684f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.350f }, { "revmix", 0.886f }, { "revdecay", 2.099f } } },
            { "Automata", "Gummi", { { "pressure", 0.765f }, { "moisture", 0.498f }, { "grit", 0.897f }, { "bowspeed", 0.989f }, { "morph", 2.367f }, { "thickness", 0.378f }, { "stiffness", 0.674f }, { "drift", 0.923f }, { "driftrate", 0.144f }, { "resonance", 0.158f }, { "attack", 0.770f }, { "release", 0.129f }, { "case", 0.269f }, { "bray", 0.274f }, { "chladni", 0.344f }, { "chexp", 1.683f }, { "vowel", -0.492f }, { "swell", 15.055f }, { "overlvl", 0.464f }, { "dronelvl", 0.000f }, { "dronenote", 1.000f }, { "droneoct", 4.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.879f }, { "dronedepth", 0.590f }, { "glasslvl", 0.108f }, { "jacklvl", 0.639f }, { "pluckpos", 0.399f }, { "quill", 0.154f }, { "buff", 0.777f }, { "comblvl", 0.000f }, { "tinehard", 0.128f }, { "tinedecay", 1.260f }, { "pipelvl", 0.000f }, { "pipereg", 1.615f }, { "pipeflue", 0.141f }, { "chiff", 0.880f }, { "pedal", 0.383f }, { "choirs", 1.419f }, { "actlvl", 0.825f }, { "acttype", 2.000f }, { "actvar", 0.176f }, { "bglvl", 0.190f }, { "space", 4.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -3.0f }, { "sand", 0.000f }, { "grainms", 19.999f }, { "density", 6.832f }, { "scatter", 0.928f }, { "gpitch", 10.163f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.261f }, { "pendlen", 1.437f }, { "pendswing", 0.784f }, { "orramt", 0.247f }, { "orryear", 212.312f }, { "echo", 0.662f }, { "echotime", 844.531f }, { "pedalnoise", 0.253f }, { "barrels", 1.000f }, { "seqmode", 0.000f }, { "chance", 0.277f }, { "every", 6.000f }, { "gradus", 10.000f }, { "bdepth", 0.636f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.401f }, { "temper", 0.000f }, { "homekey", 4.000f }, { "third", 0.406f }, { "revmix", 0.043f }, { "revdecay", 5.953f } } },
            { "Automata", "Sepia", { { "pressure", 0.359f }, { "moisture", 0.174f }, { "grit", 0.500f }, { "bowspeed", 0.960f }, { "morph", 2.923f }, { "thickness", 0.413f }, { "stiffness", 0.263f }, { "drift", 0.387f }, { "driftrate", 2.443f }, { "resonance", 0.617f }, { "attack", 3.255f }, { "release", 0.452f }, { "case", 0.565f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 1.713f }, { "vowel", -0.573f }, { "swell", 3.000f }, { "overlvl", 1.121f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.855f }, { "dronedepth", 0.721f }, { "glasslvl", 0.678f }, { "jacklvl", 0.703f }, { "pluckpos", 0.093f }, { "quill", 0.613f }, { "buff", 0.775f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 0.688f }, { "pipelvl", 0.000f }, { "pipereg", 0.418f }, { "pipeflue", 0.570f }, { "chiff", 0.811f }, { "pedal", 0.000f }, { "choirs", 1.030f }, { "actlvl", 0.555f }, { "acttype", 3.000f }, { "actvar", 0.384f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 2.000f }, { "roomtone", 0.444f }, { "trim", 3.3f }, { "sand", 0.000f }, { "grainms", 66.461f }, { "density", 5.695f }, { "scatter", 0.354f }, { "gpitch", 1.769f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.578f }, { "pendlen", 0.787f }, { "pendswing", 0.214f }, { "orramt", 0.000f }, { "orryear", 7.182f }, { "echo", 0.000f }, { "echotime", 40.185f }, { "pedalnoise", 0.172f }, { "barrels", 1.000f }, { "seqmode", 1.000f }, { "chance", 0.905f }, { "every", 5.000f }, { "gradus", 8.000f }, { "bdepth", 0.408f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.905f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.350f }, { "revmix", 0.570f }, { "revdecay", 1.110f } } },
            { "Automata", "Concha", { { "pressure", 0.689f }, { "moisture", 0.799f }, { "grit", 0.110f }, { "bowspeed", 0.196f }, { "morph", 2.933f }, { "thickness", 0.193f }, { "stiffness", 0.412f }, { "drift", 0.235f }, { "driftrate", 2.636f }, { "resonance", 0.179f }, { "attack", 0.180f }, { "release", 0.042f }, { "case", 0.785f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 1.786f }, { "vowel", 0.997f }, { "swell", 4.000f }, { "overlvl", 2.555f }, { "dronelvl", 0.000f }, { "dronenote", 8.000f }, { "droneoct", 4.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.380f }, { "dronedepth", 0.740f }, { "glasslvl", 0.573f }, { "jacklvl", 0.000f }, { "pluckpos", 0.289f }, { "quill", 0.144f }, { "buff", 0.064f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 2.020f }, { "pipelvl", 0.312f }, { "pipereg", 0.519f }, { "pipeflue", 0.243f }, { "chiff", 0.197f }, { "pedal", 0.000f }, { "choirs", 0.753f }, { "actlvl", 0.996f }, { "acttype", 0.000f }, { "actvar", 0.887f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -8.0f }, { "sand", 0.000f }, { "grainms", 127.279f }, { "density", 56.564f }, { "scatter", 0.379f }, { "gpitch", 11.269f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.300f }, { "pendrate", 1.826f }, { "pendlen", 1.994f }, { "pendswing", 0.530f }, { "orramt", 0.000f }, { "orryear", 34.144f }, { "echo", 0.000f }, { "echotime", 340.559f }, { "pedalnoise", 0.045f }, { "barrels", 1.000f }, { "seqmode", 0.000f }, { "chance", 0.327f }, { "every", 2.000f }, { "gradus", 9.000f }, { "bdepth", 0.984f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.290f }, { "temper", 0.000f }, { "homekey", 8.000f }, { "third", 0.350f }, { "revmix", 0.518f }, { "revdecay", 0.862f } } },
            { "Automata", "Cornu", { { "pressure", 0.368f }, { "moisture", 0.082f }, { "grit", 0.413f }, { "bowspeed", 0.843f }, { "morph", 2.470f }, { "thickness", 0.455f }, { "stiffness", 0.741f }, { "drift", 0.580f }, { "driftrate", 0.071f }, { "resonance", 0.215f }, { "attack", 0.563f }, { "release", 1.177f }, { "case", 0.192f }, { "bray", 0.913f }, { "chladni", 0.996f }, { "chexp", 2.099f }, { "vowel", -0.115f }, { "swell", 8.823f }, { "overlvl", 0.475f }, { "dronelvl", 0.350f }, { "dronenote", 8.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.864f }, { "dronedepth", 0.269f }, { "glasslvl", 0.169f }, { "jacklvl", 0.000f }, { "pluckpos", 0.426f }, { "quill", 0.597f }, { "buff", 0.914f }, { "comblvl", 0.994f }, { "tinehard", 0.045f }, { "tinedecay", 0.301f }, { "pipelvl", 0.000f }, { "pipereg", 1.100f }, { "pipeflue", 0.624f }, { "chiff", 0.260f }, { "pedal", 0.000f }, { "choirs", 1.356f }, { "actlvl", 0.000f }, { "acttype", 0.000f }, { "actvar", 0.871f }, { "bglvl", 0.000f }, { "space", 0.000f }, { "echotype", 2.000f }, { "roomtone", 0.076f }, { "trim", 2.3f }, { "sand", 0.000f }, { "grainms", 13.398f }, { "density", 18.703f }, { "scatter", 0.440f }, { "gpitch", 3.811f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.072f }, { "pendrate", 0.110f }, { "pendlen", 0.791f }, { "pendswing", 0.450f }, { "orramt", 0.227f }, { "orryear", 3.311f }, { "echo", 0.000f }, { "echotime", 192.867f }, { "pedalnoise", 0.566f }, { "barrels", 1.000f }, { "seqmode", 1.000f }, { "chance", 0.439f }, { "every", 2.000f }, { "gradus", 2.000f }, { "bdepth", 0.107f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.249f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.332f }, { "revmix", 0.199f }, { "revdecay", 3.710f } } },
            { "Automata", "Testudo", { { "pressure", 0.817f }, { "moisture", 0.798f }, { "grit", 0.189f }, { "bowspeed", 0.114f }, { "morph", 0.296f }, { "thickness", 0.396f }, { "stiffness", 0.388f }, { "drift", 0.110f }, { "driftrate", 0.644f }, { "resonance", 0.736f }, { "attack", 2.722f }, { "release", 3.790f }, { "case", 0.295f }, { "bray", 0.027f }, { "chladni", 0.250f }, { "chexp", 1.876f }, { "vowel", 0.948f }, { "swell", 8.000f }, { "overlvl", 2.527f }, { "dronelvl", 0.000f }, { "dronenote", 4.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.547f }, { "dronedepth", 0.899f }, { "glasslvl", 0.710f }, { "jacklvl", 0.877f }, { "pluckpos", 0.383f }, { "quill", 0.289f }, { "buff", 0.594f }, { "comblvl", 0.000f }, { "tinehard", 0.700f }, { "tinedecay", 1.950f }, { "pipelvl", 0.000f }, { "pipereg", 1.406f }, { "pipeflue", 0.493f }, { "chiff", 0.900f }, { "pedal", 0.000f }, { "choirs", 1.570f }, { "actlvl", 0.000f }, { "acttype", 4.000f }, { "actvar", 0.699f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 0.000f }, { "roomtone", 0.000f }, { "trim", 1.0f }, { "sand", 0.000f }, { "grainms", 53.191f }, { "density", 9.783f }, { "scatter", 0.937f }, { "gpitch", 6.210f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.300f }, { "pendrate", 1.970f }, { "pendlen", 1.304f }, { "pendswing", 0.367f }, { "orramt", 0.693f }, { "orryear", 8.824f }, { "echo", 0.000f }, { "echotime", 180.271f }, { "pedalnoise", 0.627f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.937f }, { "every", 3.000f }, { "gradus", 2.000f }, { "bdepth", 0.010f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.839f }, { "temper", 2.000f }, { "homekey", 4.000f }, { "third", 0.195f }, { "revmix", 0.536f }, { "revdecay", 9.724f } } },
            { "Automata", "Purpura", { { "pressure", 0.459f }, { "moisture", 0.047f }, { "grit", 0.500f }, { "bowspeed", 0.588f }, { "morph", 0.169f }, { "thickness", 0.899f }, { "stiffness", 0.759f }, { "drift", 0.433f }, { "driftrate", 0.397f }, { "resonance", 0.046f }, { "attack", 1.840f }, { "release", 0.191f }, { "case", 0.242f }, { "bray", 0.350f }, { "chladni", 0.060f }, { "chexp", 2.365f }, { "vowel", -0.650f }, { "swell", 5.000f }, { "overlvl", 3.478f }, { "dronelvl", 0.000f }, { "dronenote", 8.000f }, { "droneoct", 2.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.058f }, { "dronedepth", 0.149f }, { "glasslvl", 0.844f }, { "jacklvl", 0.000f }, { "pluckpos", 0.481f }, { "quill", 0.025f }, { "buff", 0.395f }, { "comblvl", 0.000f }, { "tinehard", 0.617f }, { "tinedecay", 5.296f }, { "pipelvl", 0.000f }, { "pipereg", 0.103f }, { "pipeflue", 0.379f }, { "chiff", 0.824f }, { "pedal", 0.496f }, { "choirs", 1.190f }, { "actlvl", 0.164f }, { "acttype", 2.000f }, { "actvar", 0.521f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 2.5f }, { "sand", 0.213f }, { "grainms", 12.062f }, { "density", 23.388f }, { "scatter", 0.021f }, { "gpitch", 0.877f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.300f }, { "pendrate", 0.101f }, { "pendlen", 0.783f }, { "pendswing", 0.108f }, { "orramt", 0.937f }, { "orryear", 70.856f }, { "echo", 0.000f }, { "echotime", 1122.943f }, { "pedalnoise", 0.425f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.714f }, { "every", 6.000f }, { "gradus", 5.000f }, { "bdepth", 0.566f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.751f }, { "temper", 1.000f }, { "homekey", 8.000f }, { "third", 0.350f }, { "revmix", 0.737f }, { "revdecay", 1.843f } } },
            { "Automata", "Indicum", { { "pressure", 0.268f }, { "moisture", 0.075f }, { "grit", 0.206f }, { "bowspeed", 0.392f }, { "morph", 2.626f }, { "thickness", 0.219f }, { "stiffness", 0.348f }, { "drift", 0.077f }, { "driftrate", 0.333f }, { "resonance", 0.850f }, { "attack", 2.159f }, { "release", 4.495f }, { "case", 0.485f }, { "bray", 0.132f }, { "chladni", 0.174f }, { "chexp", 2.070f }, { "vowel", 0.497f }, { "swell", 2.000f }, { "overlvl", 3.488f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.011f }, { "dronedepth", 0.370f }, { "glasslvl", 0.276f }, { "jacklvl", 0.000f }, { "pluckpos", 0.120f }, { "quill", 0.186f }, { "buff", 0.855f }, { "comblvl", 0.000f }, { "tinehard", 0.130f }, { "tinedecay", 0.306f }, { "pipelvl", 0.000f }, { "pipereg", 1.189f }, { "pipeflue", 0.376f }, { "chiff", 0.809f }, { "pedal", 0.000f }, { "choirs", 1.893f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.420f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 3.000f }, { "roomtone", 0.000f }, { "trim", 11.4f }, { "sand", 0.000f }, { "grainms", 313.731f }, { "density", 76.427f }, { "scatter", 0.051f }, { "gpitch", 5.464f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.726f }, { "pendlen", 1.884f }, { "pendswing", 0.564f }, { "orramt", 0.797f }, { "orryear", 28.444f }, { "echo", 0.064f }, { "echotime", 62.151f }, { "pedalnoise", 0.986f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.503f }, { "every", 5.000f }, { "gradus", 5.000f }, { "bdepth", 0.027f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.429f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.215f }, { "revmix", 0.239f }, { "revdecay", 7.888f } } },
            { "Automata", "Crocus", { { "pressure", 0.410f }, { "moisture", 0.768f }, { "grit", 0.105f }, { "bowspeed", 0.982f }, { "morph", 0.282f }, { "thickness", 0.153f }, { "stiffness", 0.597f }, { "drift", 0.099f }, { "driftrate", 2.760f }, { "resonance", 0.850f }, { "attack", 1.190f }, { "release", 0.219f }, { "case", 0.685f }, { "bray", 0.350f }, { "chladni", 0.040f }, { "chexp", 1.738f }, { "vowel", -0.528f }, { "swell", 3.000f }, { "overlvl", 1.863f }, { "dronelvl", 0.000f }, { "dronenote", 10.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.730f }, { "dronedepth", 0.865f }, { "glasslvl", 0.917f }, { "jacklvl", 0.899f }, { "pluckpos", 0.163f }, { "quill", 0.932f }, { "buff", 0.388f }, { "comblvl", 0.000f }, { "tinehard", 0.466f }, { "tinedecay", 0.455f }, { "pipelvl", 0.858f }, { "pipereg", 0.861f }, { "pipeflue", 0.080f }, { "chiff", 0.392f }, { "pedal", 0.000f }, { "choirs", 1.306f }, { "actlvl", 0.526f }, { "acttype", 1.000f }, { "actvar", 0.241f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 0.000f }, { "roomtone", 0.000f }, { "trim", -4.4f }, { "sand", 0.448f }, { "grainms", 94.046f }, { "density", 1.071f }, { "scatter", 0.222f }, { "gpitch", 7.856f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 2.532f }, { "pendlen", 0.821f }, { "pendswing", 0.808f }, { "orramt", 0.683f }, { "orryear", 30.224f }, { "echo", 0.000f }, { "echotime", 514.424f }, { "pedalnoise", 0.777f }, { "barrels", 0.000f }, { "seqmode", 1.000f }, { "chance", 0.380f }, { "every", 2.000f }, { "gradus", 7.000f }, { "bdepth", 0.731f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.898f }, { "temper", 1.000f }, { "homekey", 10.000f }, { "third", 0.189f }, { "revmix", 0.464f }, { "revdecay", 1.498f } } },
            { "Automata", "Galla", { { "pressure", 0.983f }, { "moisture", 0.689f }, { "grit", 0.500f }, { "bowspeed", 0.611f }, { "morph", 1.669f }, { "thickness", 0.126f }, { "stiffness", 0.027f }, { "drift", 0.102f }, { "driftrate", 0.513f }, { "resonance", 0.610f }, { "attack", 2.786f }, { "release", 0.012f }, { "case", 0.264f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 1.941f }, { "vowel", 0.062f }, { "swell", 2.000f }, { "overlvl", 3.155f }, { "dronelvl", 0.000f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.276f }, { "dronedepth", 0.070f }, { "glasslvl", 0.189f }, { "jacklvl", 0.356f }, { "pluckpos", 0.423f }, { "quill", 0.282f }, { "buff", 0.423f }, { "comblvl", 0.000f }, { "tinehard", 0.367f }, { "tinedecay", 2.845f }, { "pipelvl", 0.000f }, { "pipereg", 0.194f }, { "pipeflue", 0.323f }, { "chiff", 0.098f }, { "pedal", 0.000f }, { "choirs", 0.829f }, { "actlvl", 0.000f }, { "acttype", 3.000f }, { "actvar", 0.580f }, { "bglvl", 0.000f }, { "space", 0.000f }, { "echotype", 2.000f }, { "roomtone", 0.415f }, { "trim", -5.5f }, { "sand", 0.000f }, { "grainms", 202.822f }, { "density", 79.058f }, { "scatter", 0.070f }, { "gpitch", 5.509f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.127f }, { "pendlen", 1.352f }, { "pendswing", 0.722f }, { "orramt", 0.125f }, { "orryear", 94.763f }, { "echo", 0.674f }, { "echotime", 339.892f }, { "pedalnoise", 0.387f }, { "barrels", 1.000f }, { "seqmode", 1.000f }, { "chance", 0.363f }, { "every", 4.000f }, { "gradus", 7.000f }, { "bdepth", 0.501f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.952f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.350f }, { "revmix", 0.248f }, { "revdecay", 1.200f } } },
            { "Automata", "Atramentum", { { "pressure", 0.076f }, { "moisture", 0.491f }, { "grit", 0.500f }, { "bowspeed", 0.687f }, { "morph", 0.175f }, { "thickness", 0.613f }, { "stiffness", 0.567f }, { "drift", 0.943f }, { "driftrate", 0.855f }, { "resonance", 0.712f }, { "attack", 1.340f }, { "release", 5.291f }, { "case", 0.223f }, { "bray", 0.241f }, { "chladni", 0.250f }, { "chexp", 1.731f }, { "vowel", 0.312f }, { "swell", 6.000f }, { "overlvl", 2.718f }, { "dronelvl", 0.982f }, { "dronenote", 0.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.833f }, { "dronedepth", 0.107f }, { "glasslvl", 0.841f }, { "jacklvl", 0.000f }, { "pluckpos", 0.357f }, { "quill", 0.404f }, { "buff", 0.793f }, { "comblvl", 0.000f }, { "tinehard", 0.168f }, { "tinedecay", 1.931f }, { "pipelvl", 0.000f }, { "pipereg", 0.776f }, { "pipeflue", 0.870f }, { "chiff", 0.626f }, { "pedal", 0.683f }, { "choirs", 0.479f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.272f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 1.2f }, { "sand", 0.000f }, { "grainms", 332.439f }, { "density", 1.099f }, { "scatter", 0.133f }, { "gpitch", 4.392f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.398f }, { "pendlen", 1.321f }, { "pendswing", 0.138f }, { "orramt", 0.769f }, { "orryear", 228.546f }, { "echo", 0.000f }, { "echotime", 251.745f }, { "pedalnoise", 0.911f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.459f }, { "every", 4.000f }, { "gradus", 10.000f }, { "bdepth", 0.270f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.566f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.350f }, { "revmix", 0.114f }, { "revdecay", 10.515f } } },
            { "Automata", "Os", { { "pressure", 0.520f }, { "moisture", 0.161f }, { "grit", 0.970f }, { "bowspeed", 0.524f }, { "morph", 1.607f }, { "thickness", 0.714f }, { "stiffness", 0.379f }, { "drift", 0.342f }, { "driftrate", 3.972f }, { "resonance", 0.572f }, { "attack", 0.003f }, { "release", 3.098f }, { "case", 0.086f }, { "bray", 0.618f }, { "chladni", 0.683f }, { "chexp", 1.449f }, { "vowel", -0.497f }, { "swell", 5.467f }, { "overlvl", 1.126f }, { "dronelvl", 0.000f }, { "dronenote", 2.000f }, { "droneoct", 3.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.169f }, { "dronedepth", 0.754f }, { "glasslvl", 0.996f }, { "jacklvl", 0.000f }, { "pluckpos", 0.135f }, { "quill", 0.318f }, { "buff", 0.540f }, { "comblvl", 0.000f }, { "tinehard", 0.338f }, { "tinedecay", 4.143f }, { "pipelvl", 0.330f }, { "pipereg", 0.618f }, { "pipeflue", 0.738f }, { "chiff", 0.913f }, { "pedal", 0.000f }, { "choirs", 1.604f }, { "actlvl", 0.532f }, { "acttype", 0.000f }, { "actvar", 0.300f }, { "bglvl", 0.000f }, { "space", 2.000f }, { "echotype", 3.000f }, { "roomtone", 0.043f }, { "trim", -6.8f }, { "sand", 0.000f }, { "grainms", 10.680f }, { "density", 60.469f }, { "scatter", 0.141f }, { "gpitch", 5.842f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.880f }, { "pendrate", 3.144f }, { "pendlen", 0.705f }, { "pendswing", 0.387f }, { "orramt", 0.000f }, { "orryear", 176.858f }, { "echo", 0.872f }, { "echotime", 91.148f }, { "pedalnoise", 0.293f }, { "barrels", 1.000f }, { "seqmode", 1.000f }, { "chance", 0.186f }, { "every", 3.000f }, { "gradus", 9.000f }, { "bdepth", 0.014f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.355f }, { "temper", 0.000f }, { "homekey", 4.000f }, { "third", 0.982f }, { "revmix", 0.196f }, { "revdecay", 4.079f } } },
            { "Automata", "Tus", { { "pressure", 0.177f }, { "moisture", 0.790f }, { "grit", 0.500f }, { "bowspeed", 0.038f }, { "morph", 1.718f }, { "thickness", 0.664f }, { "stiffness", 0.753f }, { "drift", 0.672f }, { "driftrate", 0.021f }, { "resonance", 0.325f }, { "attack", 0.011f }, { "release", 1.037f }, { "case", 0.748f }, { "bray", 0.350f }, { "chladni", 0.250f }, { "chexp", 1.484f }, { "vowel", 0.865f }, { "swell", 2.000f }, { "overlvl", 1.026f }, { "dronelvl", 0.350f }, { "dronenote", 0.000f }, { "droneoct", 4.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.779f }, { "dronedepth", 0.082f }, { "glasslvl", 0.826f }, { "jacklvl", 0.210f }, { "pluckpos", 0.196f }, { "quill", 0.206f }, { "buff", 0.184f }, { "comblvl", 0.000f }, { "tinehard", 0.086f }, { "tinedecay", 2.147f }, { "pipelvl", 0.588f }, { "pipereg", 1.288f }, { "pipeflue", 0.301f }, { "chiff", 0.931f }, { "pedal", 0.000f }, { "choirs", 1.643f }, { "actlvl", 0.000f }, { "acttype", 1.000f }, { "actvar", 0.534f }, { "bglvl", 0.000f }, { "space", 1.000f }, { "echotype", 2.000f }, { "roomtone", 0.000f }, { "trim", -5.8f }, { "sand", 0.578f }, { "grainms", 177.066f }, { "density", 10.289f }, { "scatter", 0.339f }, { "gpitch", 4.739f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.000f }, { "pendrate", 0.262f }, { "pendlen", 1.770f }, { "pendswing", 0.339f }, { "orramt", 0.312f }, { "orryear", 90.018f }, { "echo", 0.000f }, { "echotime", 1134.751f }, { "pedalnoise", 0.185f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.445f }, { "every", 3.000f }, { "gradus", 8.000f }, { "bdepth", 0.697f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.519f }, { "temper", 0.000f }, { "homekey", 0.000f }, { "third", 0.350f }, { "revmix", 0.265f }, { "revdecay", 0.501f } } },
            { "Extrema", "Sulphur", { { "grit", 1.0f }, { "pressure", 1.0f }, { "moisture", 0.0f }, { "bowspeed", 1.0f }, { "resonance", 0.98f }, { "bray", 1.0f }, { "case", 1.0f }, { "drift", 1.0f }, { "driftrate", 4.0f }, { "trim", -10.2f } } },
            { "Extrema", "Arsenicum", { { "moisture", 1.0f }, { "pressure", 0.15f }, { "resonance", 0.98f }, { "revmix", 0.8f }, { "revdecay", 12.0f }, { "space", 4.0f }, { "release", 8.0f }, { "trim", 1.7f } } },
            { "Extrema", "Vitriolum", { { "morph", 1.0f }, { "grit", 1.0f }, { "drift", 1.0f }, { "driftrate", 4.0f }, { "resonance", 0.95f }, { "chladni", 1.0f }, { "trim", -1.4f } } },
            { "Extrema", "Realgar", { { "morph", 2.0f }, { "grit", 1.0f }, { "bray", 1.0f }, { "resonance", 0.98f }, { "bowspeed", 0.1f }, { "pressure", 1.0f }, { "trim", -8.2f } } },
            { "Extrema", "Auripigmentum", { { "morph", 3.0f }, { "pressure", 1.0f }, { "grit", 0.9f }, { "resonance", 0.98f }, { "vowel", 1.0f }, { "trim", -13.3f } } },
            { "Extrema", "Nitrum", { { "revmix", 0.0f }, { "case", 1.0f }, { "bray", 0.8f }, { "resonance", 0.3f }, { "grit", 0.6f }, { "trim", -13.0f } } },
            { "Extrema", "Calx", { { "grit", 1.0f }, { "pressure", 0.95f }, { "bowspeed", 0.15f }, { "morph", 0.6f }, { "resonance", 0.85f }, { "trim", -1.0f } } },
            { "Extrema", "Antimonium", { { "jacklvl", 0.6f }, { "comblvl", 0.6f }, { "pipelvl", 0.5f }, { "actlvl", 0.5f }, { "barrels", 1.0f }, { "arkon", 1.0f }, { "space", 3.0f }, { "revmix", 0.45f }, { "bglvl", 0.3f }, { "acttype", 4.0f }, { "trim", -3.9f } } },
            { "Extrema", "Alumen", { { "pressure", 0.422f }, { "moisture", 0.684f }, { "grit", 0.323f }, { "bowspeed", 0.852f }, { "morph", 2.368f }, { "thickness", 0.762f }, { "stiffness", 0.427f }, { "drift", 0.536f }, { "driftrate", 0.020f }, { "resonance", 0.345f }, { "attack", 0.444f }, { "release", 0.010f }, { "case", 0.457f }, { "bray", 0.577f }, { "chladni", 0.275f }, { "chexp", 2.078f }, { "vowel", -0.668f }, { "swell", 14.309f }, { "overlvl", 2.316f }, { "dronelvl", 0.000f }, { "dronenote", 5.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.504f }, { "dronedepth", 0.884f }, { "glasslvl", 0.800f }, { "jacklvl", 0.000f }, { "pluckpos", 0.262f }, { "quill", 0.751f }, { "buff", 0.047f }, { "comblvl", 0.000f }, { "tinehard", 0.446f }, { "tinedecay", 9.879f }, { "pipelvl", 0.000f }, { "pipereg", 0.232f }, { "pipeflue", 0.955f }, { "chiff", 0.722f }, { "pedal", 0.000f }, { "choirs", 0.672f }, { "actlvl", 0.000f }, { "acttype", 1.000f }, { "actvar", 0.527f }, { "bglvl", 0.666f }, { "space", 4.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", -15.8f }, { "sand", 0.135f }, { "grainms", 10.008f }, { "density", 24.852f }, { "scatter", 0.125f }, { "gpitch", 2.444f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.802f }, { "pendrate", 3.700f }, { "pendlen", 1.758f }, { "pendswing", 0.401f }, { "orramt", 0.992f }, { "orryear", 185.364f }, { "echo", 0.000f }, { "echotime", 1450.823f }, { "pedalnoise", 0.332f }, { "barrels", 1.000f }, { "seqmode", 1.000f }, { "chance", 0.930f }, { "every", 7.000f }, { "gradus", 11.000f }, { "bdepth", 0.974f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 0.000f }, { "arkdepth", 0.173f }, { "temper", 0.000f }, { "homekey", 2.000f }, { "third", 0.404f }, { "revmix", 0.373f }, { "revdecay", 7.101f } } },
            { "Extrema", "Borax", { { "pressure", 0.014f }, { "moisture", 0.492f }, { "grit", 0.646f }, { "bowspeed", 0.464f }, { "morph", 2.494f }, { "thickness", 0.437f }, { "stiffness", 0.995f }, { "drift", 0.544f }, { "driftrate", 3.098f }, { "resonance", 0.844f }, { "attack", 0.399f }, { "release", 0.465f }, { "case", 0.911f }, { "bray", 0.572f }, { "chladni", 0.218f }, { "chexp", 2.331f }, { "vowel", -0.954f }, { "swell", 14.724f }, { "overlvl", 3.506f }, { "dronelvl", 0.000f }, { "dronenote", 10.000f }, { "droneoct", 2.000f }, { "dronefifth", 0.000f }, { "dronewidth", 0.311f }, { "dronedepth", 0.972f }, { "glasslvl", 0.430f }, { "jacklvl", 0.000f }, { "pluckpos", 0.469f }, { "quill", 0.650f }, { "buff", 0.628f }, { "comblvl", 0.000f }, { "tinehard", 0.365f }, { "tinedecay", 6.318f }, { "pipelvl", 0.557f }, { "pipereg", 0.082f }, { "pipeflue", 0.085f }, { "chiff", 0.997f }, { "pedal", 0.000f }, { "choirs", 0.358f }, { "actlvl", 0.000f }, { "acttype", 2.000f }, { "actvar", 0.756f }, { "bglvl", 0.000f }, { "space", 4.000f }, { "echotype", 1.000f }, { "roomtone", 0.426f }, { "trim", 15.1f }, { "sand", 0.000f }, { "grainms", 28.945f }, { "density", 10.631f }, { "scatter", 0.954f }, { "gpitch", 8.618f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.700f }, { "pendrate", 1.875f }, { "pendlen", 1.159f }, { "pendswing", 0.275f }, { "orramt", 0.000f }, { "orryear", 3.831f }, { "echo", 0.000f }, { "echotime", 1109.731f }, { "pedalnoise", 0.446f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.924f }, { "every", 5.000f }, { "gradus", 4.000f }, { "bdepth", 0.036f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.855f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.184f }, { "revmix", 0.806f }, { "revdecay", 2.346f } } },
            { "Extrema", "Ammoniacum", { { "pressure", 0.758f }, { "moisture", 0.403f }, { "grit", 0.600f }, { "bowspeed", 0.804f }, { "morph", 2.080f }, { "thickness", 0.674f }, { "stiffness", 0.043f }, { "drift", 0.131f }, { "driftrate", 2.482f }, { "resonance", 0.391f }, { "attack", 0.201f }, { "release", 4.538f }, { "case", 0.683f }, { "bray", 0.533f }, { "chladni", 0.854f }, { "chexp", 2.143f }, { "vowel", 0.919f }, { "swell", 15.011f }, { "overlvl", 2.426f }, { "dronelvl", 0.000f }, { "dronenote", 3.000f }, { "droneoct", 3.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.684f }, { "dronedepth", 0.599f }, { "glasslvl", 0.676f }, { "jacklvl", 0.000f }, { "pluckpos", 0.136f }, { "quill", 0.309f }, { "buff", 0.838f }, { "comblvl", 0.000f }, { "tinehard", 0.413f }, { "tinedecay", 1.162f }, { "pipelvl", 0.246f }, { "pipereg", 1.397f }, { "pipeflue", 0.003f }, { "chiff", 0.277f }, { "pedal", 0.108f }, { "choirs", 0.196f }, { "actlvl", 0.169f }, { "acttype", 2.000f }, { "actvar", 0.574f }, { "bglvl", 0.000f }, { "space", 3.000f }, { "echotype", 2.000f }, { "roomtone", 0.581f }, { "trim", -5.6f }, { "sand", 0.000f }, { "grainms", 360.014f }, { "density", 1.425f }, { "scatter", 0.981f }, { "gpitch", 4.121f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.032f }, { "pendrate", 1.141f }, { "pendlen", 0.889f }, { "pendswing", 0.051f }, { "orramt", 0.000f }, { "orryear", 13.060f }, { "echo", 0.581f }, { "echotime", 132.912f }, { "pedalnoise", 0.419f }, { "barrels", 0.000f }, { "seqmode", 0.000f }, { "chance", 0.754f }, { "every", 1.000f }, { "gradus", 6.000f }, { "bdepth", 0.025f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 1.000f }, { "arkdepth", 0.060f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.060f }, { "revmix", 0.679f }, { "revdecay", 0.500f } } },
            { "Extrema", "Tartarum", { { "pressure", 0.329f }, { "moisture", 0.981f }, { "grit", 0.837f }, { "bowspeed", 0.933f }, { "morph", 1.475f }, { "thickness", 0.091f }, { "stiffness", 0.779f }, { "drift", 0.527f }, { "driftrate", 0.627f }, { "resonance", 0.752f }, { "attack", 3.460f }, { "release", 0.010f }, { "case", 0.592f }, { "bray", 0.130f }, { "chladni", 0.376f }, { "chexp", 1.609f }, { "vowel", 0.622f }, { "swell", 4.718f }, { "overlvl", 3.133f }, { "dronelvl", 0.000f }, { "dronenote", 8.000f }, { "droneoct", 1.000f }, { "dronefifth", 1.000f }, { "dronewidth", 0.481f }, { "dronedepth", 0.294f }, { "glasslvl", 0.105f }, { "jacklvl", 0.106f }, { "pluckpos", 0.048f }, { "quill", 0.978f }, { "buff", 0.952f }, { "comblvl", 0.000f }, { "tinehard", 0.795f }, { "tinedecay", 2.548f }, { "pipelvl", 0.937f }, { "pipereg", 1.001f }, { "pipeflue", 0.315f }, { "chiff", 0.808f }, { "pedal", 0.918f }, { "choirs", 0.122f }, { "actlvl", 0.475f }, { "acttype", 1.000f }, { "actvar", 0.520f }, { "bglvl", 0.993f }, { "space", 1.000f }, { "echotype", 1.000f }, { "roomtone", 0.000f }, { "trim", 6.3f }, { "sand", 0.480f }, { "grainms", 90.776f }, { "density", 49.153f }, { "scatter", 0.089f }, { "gpitch", 4.346f }, { "freeze", 0.000f }, { "janissary", 0.000f }, { "pendamt", 0.773f }, { "pendrate", 2.032f }, { "pendlen", 1.678f }, { "pendswing", 0.598f }, { "orramt", 0.921f }, { "orryear", 19.677f }, { "echo", 0.432f }, { "echotime", 1028.314f }, { "pedalnoise", 0.045f }, { "barrels", 1.000f }, { "seqmode", 1.000f }, { "chance", 0.197f }, { "every", 2.000f }, { "gradus", 3.000f }, { "bdepth", 0.985f }, { "arkon", 0.000f }, { "strict", 1.000f }, { "syllable", 2.000f }, { "arkdepth", 0.626f }, { "temper", 1.000f }, { "homekey", 0.000f }, { "third", 0.517f }, { "revmix", 0.348f }, { "revdecay", 0.631f } } },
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

//==============================================================================
// Your own presets: one file each in ~/Library/Audio/Presets/inter_mission/Hyalophone, listed after the
// built-in ones in the folder "Servata" (kept things).
juce::File HyaloProcessor::userPresetDir()
{
    return juce::File::getSpecialLocation (juce::File::userHomeDirectory)
             .getChildFile ("Library/Audio/Presets/inter_mission/Hyalophone");
}

std::vector<HyaloProcessor::UserPreset>& HyaloProcessor::userPresets()
{
    static std::vector<UserPreset> list;
    return list;
}

void HyaloProcessor::rescanUserPresets()
{
    auto& list = userPresets();
    list.clear();
    for (const auto& f : userPresetDir().findChildFiles (juce::File::findFiles, false, "*.hyalo"))
        list.push_back ({ f.getFileNameWithoutExtension(), f });
    std::sort (list.begin(), list.end(), [] (const UserPreset& a, const UserPreset& b) { return a.name.compareNatural (b.name) < 0; });
    favourites().clear();
    favourites().addLines (userPresetDir().getChildFile ("Favourites.txt").loadFileAsString());
    favourites().removeEmptyStrings();
}

bool HyaloProcessor::saveUserPreset (const juce::String& rawName)
{
    const auto name = juce::File::createLegalFileName (rawName.trim());
    if (name.isEmpty()) return false;
    const auto dir = userPresetDir();
    if (! dir.createDirectory()) return false;
    auto state = apvts.copyState();
    state.removeProperty ("program", nullptr);
    auto xml = state.createXml();
    if (xml == nullptr || ! xml->writeTo (dir.getChildFile (name + ".hyalo"))) return false;
    rescanUserPresets();
    const auto& list = userPresets();
    for (size_t k = 0; k < list.size(); ++k)
        if (list[k].name == name) { currentProgram = (int) (presets().size() + k); thrown = 0; }
    return true;
}

// Favourites: built-in or saved, kept by folder and name in Favourites.txt beside the saved presets
juce::StringArray& HyaloProcessor::favourites()
{
    static juce::StringArray list;
    return list;
}

juce::String HyaloProcessor::favouriteKey (int i)
{
    return getProgramFolder (i) + "/" + getProgramName (i);
}

bool HyaloProcessor::isFavourite (int i) { return favourites().contains (favouriteKey (i)); }

void HyaloProcessor::toggleFavourite (int i)
{
    if (! juce::isPositiveAndBelow (i, getNumPrograms())) return;
    auto& f = favourites();
    const auto k = favouriteKey (i);
    if (f.contains (k)) f.removeString (k); else f.add (k);
    if (userPresetDir().createDirectory())
        userPresetDir().getChildFile ("Favourites.txt").replaceWithText (f.joinIntoString ("\n"));
}

juce::String HyaloProcessor::currentDisplayName()
{
    return thrown > 0 ? "Iactus " + juce::String (thrown) : getProgramName (currentProgram);
}

int HyaloProcessor::getNumPrograms() { return (int) (presets().size() + userPresets().size()); }

juce::String HyaloProcessor::getProgramFolder (int i)
{
    const int nf = (int) presets().size();
    if (juce::isPositiveAndBelow (i, nf)) return presets()[(size_t) i].folder;
    return juce::isPositiveAndBelow (i - nf, (int) userPresets().size()) ? juce::String ("Servata") : juce::String();
}

const juce::String HyaloProcessor::getProgramName (int i)
{
    const int nf = (int) presets().size();
    if (juce::isPositiveAndBelow (i, nf)) return presets()[(size_t) i].name;
    return juce::isPositiveAndBelow (i - nf, (int) userPresets().size()) ? userPresets()[(size_t) (i - nf)].name : juce::String();
}

void HyaloProcessor::setCurrentProgram (int i)
{
    if (! juce::isPositiveAndBelow (i, getNumPrograms()))
        return;
    // Hosts (Logic among them) re-select the saved program number right after restoring a session.
    // Applying the preset then would overwrite the restored settings, so that one call is skipped.
    if (restoringState && i == currentProgram) { restoringState = false; return; }
    restoringState = false;
    currentProgram = i;
    thrown = 0;
    const int nf = (int) presets().size();
    if (i >= nf)
    {
        if (auto xml = juce::XmlDocument::parse (userPresets()[(size_t) (i - nf)].file))
            if (xml->hasTagName (apvts.state.getType()))
            {
                apvts.replaceState (juce::ValueTree::fromXml (*xml));
                loadMechanismState();
            }
        return;
    }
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
    // each slot keeps its own sound and the name of the preset or throw it came from
    abStore[abSlot] = apvts.copyState();
    abProgram[abSlot] = currentProgram; abThrown[abSlot] = thrown;
    abSlot = slot;
    if (abStore[slot].isValid())
    {
        apvts.replaceState (abStore[slot].createCopy());
        currentProgram = abProgram[slot]; thrown = abThrown[slot];
        loadMechanismState();
    }
}

void HyaloProcessor::copyAtoB()
{
    // copy the slot you are on into the other one and move there, so the copy is what you now hear and edit
    const int other = 1 - abSlot;
    abStore[other] = apvts.copyState();
    abStore[abSlot] = apvts.copyState();
    abProgram[other] = abProgram[abSlot] = currentProgram;
    abThrown[other] = abThrown[abSlot] = thrown;
    abSlot = other;
}

//==============================================================================
// Search
float HyaloProcessor::measureLoudness() { return measure().rms; }

// Roughness after Plomp and Levelt (1965), in Sethares' form: every pair of spectral peaks closer than
// a critical band beats against each other. The test chord is C3, G3, E4 (consonant in itself), so what
// is measured is the roughness the instrument's own partials add.
static float roughnessOf (const std::vector<float>& x, double rate)
{
    const int order = 13, N = 1 << order;
    if ((int) x.size() < N) return 0.0f;
    juce::dsp::FFT fft (order);
    std::vector<float> buf (2 * N, 0.0f);
    for (int i = 0; i < N; ++i) buf[(size_t) i] = x[x.size() - (size_t) N + (size_t) i] * (0.5f - 0.5f * std::cos (6.2831853f * (float) i / (float) N));
    fft.performFrequencyOnlyForwardTransform (buf.data());
    struct Pk { double f, a; };
    std::vector<Pk> peaks;
    for (int i = 2; i < N / 2 - 2; ++i)
        if (buf[(size_t) i] > buf[(size_t) i - 1] && buf[(size_t) i] >= buf[(size_t) i + 1] && buf[(size_t) i] > buf[(size_t) i - 2] && buf[(size_t) i] >= buf[(size_t) i + 2])
            peaks.push_back ({ i * rate / N, (double) buf[(size_t) i] });
    std::sort (peaks.begin(), peaks.end(), [] (const Pk& a, const Pk& b) { return a.a > b.a; });
    if (peaks.size() > 48) peaks.resize (48);
    double r = 0.0, e = 0.0;
    for (size_t i = 0; i < peaks.size(); ++i)
    {
        e += peaks[i].a * peaks[i].a;
        for (size_t j = i + 1; j < peaks.size(); ++j)
        {
            const double fmin = std::min (peaks[i].f, peaks[j].f), df = std::abs (peaks[i].f - peaks[j].f);
            const double sc = 0.24 / (0.0207 * fmin + 18.96);
            r += peaks[i].a * peaks[j].a * (std::exp (-3.5 * sc * df) - std::exp (-5.75 * sc * df));
        }
    }
    return e > 0.0 ? (float) (r / e) : 0.0f;
}

HyaloProcessor::Measure HyaloProcessor::measure()
{
    // The test phrase: a C3-G3-E4 chord held for a second and released, two seconds in all, plus the
    // drone when one is set. Loudness is K-weighted (ITU-R BS.1770: the ear's lift above 1.5 kHz and
    // its loss below 100 Hz) and taken as the mean of the gated integrated loudness and the loudest
    // 400 ms, so plucked sounds that die away and held sounds that swell are judged alike.
    const int rate = 48000, len = rate * 2, holdLen = rate;
    std::vector<float> mono;
    std::vector<std::unique_ptr<FaustBase>> vs;
    std::vector<ZoneUI> uis (4);
    std::vector<float> scale;
    const float droneLvl = eff ("dronelvl");
    const int droneNote = juce::jlimit (12, 96, 12 * (1 + juce::roundToInt (param ("droneoct"))) + juce::roundToInt (param ("dronenote")));
    const int notes[4] = { 48, 55, 64, droneNote };
    for (int i = 0; i < (droneLvl > 0.001f ? 4 : 3); ++i)
    {
        vs.emplace_back (createVoiceDSP());
        vs.back()->buildUserInterface (&uis[(size_t) i]);
        vs.back()->init (rate);
        for (const auto& d : paramDefs())
            if (*d.faustLabel != 0)
                if (auto* z = uis[(size_t) i].get (d.faustLabel)) *z = eff (d.id);
        if (auto* z = uis[(size_t) i].get ("freq")) *z = (float) juce::MidiMessage::getMidiNoteInHertz (notes[i]);
        if (auto* z = uis[(size_t) i].get ("gain")) *z = i == 3 ? 0.7f : 0.75f;
        if (auto* z = uis[(size_t) i].get ("gate")) *z = 1.0f;
        scale.push_back (i == 3 ? droneLvl : 1.0f);
    }
    std::unique_ptr<FaustBase> f (createFxDSP());
    ZoneUI fu; f->buildUserInterface (&fu); f->init (rate);
    for (const auto& d : paramDefs())
        if (*d.faustLabel != 0)
            if (auto* z = fu.get (d.faustLabel)) *z = eff (d.id);
    if (auto* z = fu.get ("Output Trim")) *z = 0.0f;
    std::vector<float> l (256), r (256), ol (256), orr (256), al (256), ar (256);
    // K-weighting at 48 kHz: high shelf, then high pass
    struct Bq { double b0, b1, b2, a1, a2, z1 = 0, z2 = 0; double run (double x) { const double y = b0 * x + z1; z1 = b1 * x - a1 * y + z2; z2 = b2 * x - a2 * y; return y; } };
    Bq k1[2] = { { 1.53512485958697, -2.69169618940638, 1.19839281085285, -1.69065929318241, 0.73248077421585 },
                 { 1.53512485958697, -2.69169618940638, 1.19839281085285, -1.69065929318241, 0.73248077421585 } };
    Bq k2[2] = { { 1.0, -2.0, 1.0, -1.99004745483398, 0.99007225036621 }, { 1.0, -2.0, 1.0, -1.99004745483398, 0.99007225036621 } };
    std::vector<double> power;   // K-weighted power per 100 ms
    double acc = 0.0; int accN = 0;
    for (int pos = 0; pos < len; pos += 256)
    {
        if (pos >= holdLen)
            for (auto& u : uis) if (auto* z = u.get ("gate")) *z = 0.0f;
        if (droneLvl > 0.001f) if (auto* z = uis[3].get ("gate")) *z = 1.0f;
        std::fill (al.begin(), al.end(), 0.0f); std::fill (ar.begin(), ar.end(), 0.0f);
        for (size_t vi = 0; vi < vs.size(); ++vi)
        {
            float* o[2] = { l.data(), r.data() };
            vs[vi]->compute (256, nullptr, o);
            for (int i = 0; i < 256; ++i) { al[(size_t) i] += l[(size_t) i] * scale[vi]; ar[(size_t) i] += r[(size_t) i] * scale[vi]; }
        }
        float* in[2] = { al.data(), ar.data() }; float* out[2] = { ol.data(), orr.data() };
        f->compute (256, in, out);
        for (int i = 0; i < 256; ++i)
        {
            const bool ok = std::isfinite (ol[(size_t) i]) && std::isfinite (orr[(size_t) i]);
            const double xl = ok ? ol[(size_t) i] : 0.0, xr = ok ? orr[(size_t) i] : 0.0;
            mono.push_back ((float) (0.5 * (xl + xr)));
            const double wl = k2[0].run (k1[0].run (xl)), wr = k2[1].run (k1[1].run (xr));
            acc += wl * wl + wr * wr;
            if (++accN == rate / 10) { power.push_back (acc / accN); acc = 0.0; accN = 0; }
        }
    }
    auto lufs = [] (double pw) { return -0.691 + 10.0 * std::log10 (pw + 1.0e-12); };
    double maxMomentary = -120.0;
    std::vector<double> blocks;
    for (size_t b = 0; b + 4 <= power.size(); ++b)
    {
        const double pw = 0.25 * (power[b] + power[b + 1] + power[b + 2] + power[b + 3]);
        blocks.push_back (pw);
        maxMomentary = juce::jmax (maxMomentary, lufs (pw));
    }
    auto gatedMean = [&] (double floorL) { double sm = 0.0; int n = 0; for (auto pw : blocks) if (lufs (pw) > floorL) { sm += pw; ++n; } return n > 0 ? sm / n : 0.0; };
    const double absGated = gatedMean (-70.0);
    const double integrated = lufs (gatedMean (lufs (absGated) - 10.0));
    const double loud = 0.5 * (integrated + maxMomentary);
    return { (float) std::pow (10.0, (loud + 0.691) / 20.0), roughnessOf (mono, rate) };
}

void HyaloProcessor::balanceLoudness()
{
    const float level = measureLoudness();
    const float reference = loudnessReference;
    const float trimDb = level > 1.0e-6f ? juce::jlimit (-24.0f, 18.0f, juce::Decibels::gainToDecibels (reference / level)) : 0.0f;
    if (auto* p = apvts.getParameter ("trim")) p->setValueNotifyingHost (p->convertTo0to1 (trimDb));
}

void HyaloProcessor::randomiseParams (const juce::StringArray& ids, float dist, bool tonal)
{
    static const juce::StringArray layerLevels { "jacklvl", "comblvl", "pipelvl", "sand", "pendamt", "orramt", "echo", "bglvl", "roomtone", "actlvl",
                                                 "dronelvl", "janissary", "pedal" };
    auto setN = [this] (const juce::String& id, float v01) { if (auto* p = apvts.getParameter (id)) p->setValueNotifyingHost (juce::jlimit (0.0f, 1.0f, v01)); };
    auto setV = [this] (const juce::String& id, float v) { if (auto* p = apvts.getParameter (id)) p->setValueNotifyingHost (p->convertTo0to1 (p->getNormalisableRange().snapToLegalValue (v))); };
    auto clampV = [this, &setV] (const char* id, float lo, float hi) { const float v = param (id); if (v < lo || v > hi) setV (id, juce::jlimit (lo, hi, v)); };
    for (const auto& id : ids)
    {
        auto* p = apvts.getParameter (id);
        if (p == nullptr) continue;
        float target = throwRng.nextFloat();
        if (layerLevels.contains (id) && throwRng.nextFloat() < 0.6f) target = 0.0f;   // most layers stay off in any one throw
        if (id == "dronelvl") target = throwRng.nextFloat() < 0.5f ? 0.0f : 0.45f + 0.5f * throwRng.nextFloat();
        if (id == "barrels" || id == "arkon") target = throwRng.nextFloat() < 0.25f ? 1.0f : 0.0f;
        setN (id, p->getValue() + dist * (target - p->getValue()));
    }
    // limits that keep every throw stable
    if (param ("pressure") > 0.85f && param ("grit") > 0.8f) clampV ("resonance", 0.0f, 0.9f);
    clampV ("resonance", 0.0f, 0.96f);
    if (! tonal) return;
    // Consonant throws: whole-number overtones, the inharmonic settings kept low, glass and reed
    // favoured over the Bessel-tuned mercury, and no meantone wolf.
    auto inIds = [&ids] (const char* id) { return ids.contains (id); };
    if (inIds ("swell"))     { static const int h[6] = { 2, 3, 4, 5, 6, 8 }; setV ("swell", (float) h[throwRng.nextInt (6)]); }
    if (inIds ("chladni"))   clampV ("chladni", 0.0f, 0.25f);
    if (inIds ("grit"))      clampV ("grit", 0.0f, 0.5f);
    if (inIds ("bray"))      clampV ("bray", 0.0f, 0.35f);
    if (inIds ("third"))     clampV ("third", 0.0f, 0.35f);
    if (inIds ("resonance")) clampV ("resonance", 0.0f, 0.85f);
    if (inIds ("pendamt"))   clampV ("pendamt", 0.0f, 0.3f);
    if (inIds ("temper") && param ("temper") > 2.5f) setV ("temper", (float) throwRng.nextInt (3));
    if (inIds ("morph"))     { const float m = param ("morph"); if (m > 0.4f && m < 1.6f) setV ("morph", throwRng.nextBool() ? 0.4f * throwRng.nextFloat() : 2.6f + 0.4f * throwRng.nextFloat()); }
    if (inIds ("dronenote")) setV ("dronenote", param ("homekey"));
    if (inIds ("tinehard"))  clampV ("tinehard", 0.0f, 0.7f);
}

void HyaloProcessor::throwState()
{
    // Move every sound parameter part of the way (Search distance) towards a fresh random value.
    // Seven throws in ten are consonant ones: constrained as above, then rendered and
    // its roughness measured; up to five tries, the smoothest kept. Then the loudness is evened out.
    thrown = ++throwCount;
    const float dist = param ("searchdist");
    const bool keepRoom = param ("keeproom") > 0.5f, keepStops = param ("keepstops") > 0.5f, keepTuning = param ("keeptuning") > 0.5f;
    if (history.empty()) history.push_back ({ apvts.copyState(), param ("morph") / 3.0f, juce::jlimit (0.0f, 1.0f, 0.5f * (param ("grit") + param ("pressure"))) });

    static const juce::StringArray fixed { "master", "mwidth", "mdepth", "level", "trim", "searchdist", "keeproom", "keepstops", "keeptuning", "freeze", "strict", "figures", "sing", "idle", "janmode" };
    static const juce::StringArray room  { "space", "revmix", "revdecay", "echo", "echotype", "echotime", "roomtone" };
    static const juce::StringArray stops { "glasslvl", "jacklvl", "pluckpos", "quill", "buff", "choirs", "comblvl", "tinehard", "tinedecay",
                                           "pipelvl", "pipereg", "pipeflue", "chiff", "pedal", "actlvl", "acttype", "actvar", "bglvl", "pedalnoise", "janissary" };
    static const juce::StringArray tuning { "temper", "homekey" };
    juce::StringArray ids;
    for (const auto& d : paramDefs())
    {
        const juce::String id (d.id);
        if (fixed.contains (id) || id.endsWith ("on") || (keepRoom && room.contains (id)) || (keepStops && stops.contains (id)) || (keepTuning && tuning.contains (id)))
            continue;
        ids.add (id);
    }
    const bool tonal = throwRng.nextFloat() < 0.7f;   // seven throws in ten are consonant
    const auto start = apvts.copyState();
    juce::ValueTree best; float bestR = 1.0e9f;
    for (int attempt = 0; attempt < (tonal ? 5 : 1); ++attempt)
    {
        if (attempt > 0) apvts.replaceState (start.createCopy());
        randomiseParams (ids, dist, tonal);
        if (param ("glasslvl") < 0.2f && param ("jacklvl") < 0.2f && param ("comblvl") < 0.2f && param ("pipelvl") < 0.2f)
            if (auto* p = apvts.getParameter ("glasslvl")) p->setValueNotifyingHost (0.8f);
        if (! tonal) { best = apvts.copyState(); break; }
        const float r = measure().roughness;
        if (r < bestR) { bestR = r; best = apvts.copyState(); }
        if (r < 0.12f) break;
    }
    apvts.replaceState (best.createCopy());
    balanceLoudness();

    history.push_back ({ apvts.copyState(), param ("morph") / 3.0f, juce::jlimit (0.0f, 1.0f, 0.5f * (param ("grit") + param ("pressure"))) });
    if (history.size() > 16) history.erase (history.begin());
    historyPos = (int) history.size() - 1;
}

// The dice on one section: only that section's settings move, at full distance. Seven in ten are
// consonant, the smoothest of three kept. The section is switched on and its own level kept audible,
// then the whole is evened out in loudness.
void HyaloProcessor::randomiseSection (const juce::StringArray& ids, const char* switchId)
{
    static const juce::StringArray never { "master", "mwidth", "mdepth", "level", "trim", "searchdist", "keeproom", "keepstops", "keeptuning", "figures", "sing", "idle", "janmode" };
    static const juce::StringArray levels { "glasslvl", "jacklvl", "comblvl", "pipelvl", "sand", "pendamt", "orramt", "actlvl", "dronelvl" };
    juce::StringArray use;
    for (const auto& id : ids) if (! never.contains (id) && ! id.endsWith ("on")) use.add (id);
    if (use.isEmpty()) return;
    auto setV = [this] (const juce::String& id, float v) { if (auto* p = apvts.getParameter (id)) p->setValueNotifyingHost (p->convertTo0to1 (v)); };
    if (switchId != nullptr) setV (switchId, 1.0f);
    const bool tonal = throwRng.nextFloat() < 0.7f;
    const auto start = apvts.copyState();
    juce::ValueTree best; float bestR = 1.0e9f;
    for (int attempt = 0; attempt < (tonal ? 3 : 1); ++attempt)
    {
        if (attempt > 0) apvts.replaceState (start.createCopy());
        randomiseParams (use, 1.0f, tonal);
        for (const auto& id : use)
            if (levels.contains (id) && param (id.toRawUTF8()) < 0.25f) setV (id, 0.35f + 0.5f * throwRng.nextFloat());
        if (! tonal) { best = apvts.copyState(); break; }
        const float r = measure().roughness;
        if (r < bestR) { bestR = r; best = apvts.copyState(); }
        if (r < 0.12f) break;
    }
    apvts.replaceState (best.createCopy());
    loadMechanismState();
    balanceLoudness();
}

// Load only the given settings from a preset (a section taken from another sound)
void HyaloProcessor::loadSectionFrom (int program, const juce::StringArray& ids)
{
    std::map<juce::String, float> vals;
    const int nf = (int) presets().size();
    if (juce::isPositiveAndBelow (program, nf))
    {
        for (const auto& kv : presetBase()) vals[kv.first] = kv.second;
        for (const auto& kv : presets()[(size_t) program].values) vals[kv.first] = kv.second;
    }
    else if (juce::isPositiveAndBelow (program - nf, (int) userPresets().size()))
    {
        if (auto xml = juce::XmlDocument::parse (userPresets()[(size_t) (program - nf)].file))
            for (auto* e : xml->getChildIterator())
                if (e->hasAttribute ("id")) vals[e->getStringAttribute ("id")] = (float) e->getDoubleAttribute ("value");
    }
    for (const auto& id : ids)
    {
        auto* p = apvts.getParameter (id);
        if (p == nullptr) continue;
        const auto it = vals.find (id);
        const float v = it != vals.end() ? it->second : p->convertFrom0to1 (p->getDefaultValue());
        p->setValueNotifyingHost (p->convertTo0to1 (v));
    }
    balanceLoudness();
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
// Section switches: a section that is off sends its levels to zero.
static const std::vector<std::pair<const char*, std::vector<const char*>>>& switches()
{
    static const std::vector<std::pair<const char*, std::vector<const char*>>> t = {
        { "railon",  { "glasslvl" } },                    { "spinon",  { "drift", "overlvl", "third" } },
        { "caseon",  { "case", "bray" } },                { "jackon",  { "jacklvl" } },
        { "combon",  { "comblvl" } },                     { "panon",   { "pipelvl", "pedal", "janissary" } },
        { "acton",   { "actlvl", "bglvl", "pedalnoise" } }, { "roomon", { "revmix", "echo", "roomtone" } },
        { "sandon",  { "sand" } },                        { "pendon",  { "pendamt" } },
        { "orron",   { "orramt" } },                      { "droneon", { "dronelvl" } } };
    return t;
}

const char* HyaloProcessor::switchFor (const juce::String& id)
{
    for (auto& sw : switches())
        for (auto* p : sw.second)
            if (id == p) return sw.first;
    return nullptr;
}

float HyaloProcessor::eff (const char* id) const
{
    if (auto* sw = switchFor (id))
        if (apvts.getRawParameterValue (sw)->load() < 0.5f) return 0.0f;
    return param (id);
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
    if (eff ("pendamt") > 0.001f)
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
        const float a = eff ("pendamt");
        modTarget[mech::rPressure] += a * 0.25f * (float) std::sin (pend[0]);
        modTarget[mech::rGrit]     += a * 0.3f * (float) (0.5 - 0.5 * std::cos (pend[1]));
        modTarget[mech::rMorph]    += a * 0.9f * (float) std::sin (pend[1]);
        modTarget[mech::rMoisture] += a * 0.3f * (float) std::sin (pend[0] - pend[1]);
        uiPend[0].store ((float) pend[0]); uiPend[1].store ((float) pend[1]);
    }

    // Orrery: Mercury, Venus, Earth and Mars at their sidereal periods (0.2408, 0.6152, 1, 1.8809 years)
    if (eff ("orramt") > 0.001f)
    {
        static const double periods[4] = { 0.2408, 0.6152, 1.0, 1.8809 };
        const double dYear = (double) n / sr / juce::jmax (0.5f, param ("orryear"));
        for (int i = 0; i < 4; ++i) { orbit[i] = std::fmod (orbit[i] + dYear / periods[i], 1.0); uiOrbit[i].store ((float) orbit[i]); }
        const float a = eff ("orramt"), tp = juce::MathConstants<float>::twoPi;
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
    // Franklin turned the spindle with a treadle and a mahogany flywheel weighted with lead: each stroke
    // of the foot speeds the bowls, the flywheel carries them between strokes. About 50 strokes a minute.
    if (const float tr = param ("treadle"); tr > 0.001f)
    {
        treadlePhase = std::fmod (treadlePhase + (double) n / sr * 0.85, 1.0);
        const float ph = (float) treadlePhase;
        const float push = std::pow (std::max (0.0f, std::sin (juce::MathConstants<float>::twoPi * ph)), 3.0f);
        flywheel += (push - flywheel) * (float) n / (float) sr * 2.5f;
        modTarget[mech::rSpeed] += tr * (0.6f * flywheel - 0.2f);
        modTarget[mech::rPressure] += tr * 0.08f * push;
    }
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
                    // Kircher's stylus floridus: a long syllable broken into four running notes, each
                    // re-articulated, the vowel turning towards the next syllable's (a melisma)
                    if (param ("florid") > 0.5f && arkSylAudio[i].longQ)
                    {
                        const float sub = std::fmod (ph * 4.0f, 1.0f);
                        const int k = (int) (ph * 4.0f);
                        modNow[mech::rPressure] += depth * 0.12f * std::exp (-8.0f * sub);
                        const float nextV = arkSylAudio[(i + 1) % arkSylAudio.size()].vowel;
                        modNow[mVowel] = depth * ((k % 2 == 1) ? 0.5f * (arkSylAudio[i].vowel + nextV) : arkSylAudio[i].vowel);
                    }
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
// Strike "Keys": a played layer. Each key strikes one of them by register, as loud as it was played:
// low keys (below C3) the drum, middle keys the cymbal, keys from C5 up the triangle.
// Strike "Barrels": they follow the running barrels. Drum on the bar, cymbal on the back beats when
// the state lifts the bray row, triangle on the off-beats when it lifts speed.
// In both, the sustain pedal strikes drum and cymbal together, as the Janissary pedal did.
void HyaloProcessor::strikePercussion (int note, float velocity)
{
    if (eff ("janissary") < 0.001f || param ("janmode") > 0.5f) return;
    if (hitVelZone != nullptr) *hitVelZone = (FAUSTFLOAT) juce::jlimit (0.05f, 1.0f, velocity);
    const int inst = juce::roundToInt (param ("janinst"));
    if (inst == 1) hit (drumZone); else if (inst == 2) hit (cymbalZone); else if (inst == 3) hit (triangleZone); else if (inst == 4) hit (cannonZone);
    else hit (note < 36 ? cannonZone : note < 48 ? drumZone : note < 72 ? cymbalZone : triangleZone);
}

void HyaloProcessor::janissary()
{
    const long beat = (long) std::floor (ppq), eighth = (long) std::floor (ppq * 2.0);
    if (eff ("janissary") >= 0.001f && param ("janmode") > 0.5f && param ("barrels") > 0.5f)
    {
        if (hitVelZone != nullptr) *hitVelZone = 0.85f;
        const uint8_t mask = pins[(size_t) curState].load();
        if (beat != lastBeat)
        {
            const int inBar = (int) (((beat % tsNum) + tsNum) % tsNum);
            if (inBar == 0) hit (drumZone);
            if ((inBar % 2) == 1 && (mask & (1u << mech::rBray))) hit (cymbalZone);
        }
        if (eighth != lastEighth && (eighth % 2) == 1 && (mask & (1u << mech::rSpeed))) hit (triangleZone);
    }
    lastBeat = beat; lastEighth = eighth;
    if (eff ("janissary") >= 0.001f && sustainDown && ! lastSustainHit)
    {
        if (hitVelZone != nullptr) *hitVelZone = 0.9f;
        hit (drumZone); hit (cymbalZone);
    }
    lastSustainHit = sustainDown;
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
            if (l.onFlag != nullptr && l.onFlag->load() < 0.5f) x = 0.0f;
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
    apvts.state.setProperty ("thrown", thrown, nullptr);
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
            thrown = (int) apvts.state.getProperty ("thrown", 0);
            restoringState = true;
            loadMechanismState();
        }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new HyaloProcessor();
}
