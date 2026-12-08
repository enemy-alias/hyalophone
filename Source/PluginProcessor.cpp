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
        { "swell",      "Swell Ratio",        "Swell Ratio",          2.0f,  9.0f,  5.0f,  -1.0f,  "",   false },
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
        { "keynoise",   "Key Noise",          "Key Noise",            0.0f,  1.0f,  0.0f,  -1.0f,  "",   false },
        { "space",      "Space",              "Space",                0.0f,  4.0f,  0.0f,  -1.0f,  "",   true  },
        { "echo",       "Echo",               "Echo",                 0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "echotime",   "Echo Time",          "Echo Time",           40.0f,1500.0f, 380.0f, 300.0f, "ms", true  },
        { "clock",      "Clockwork",          "Clockwork",            0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "tickrate",   "Tick Rate",          "Tick Rate",            0.5f,  8.0f,  2.0f,   2.0f,  "Hz", true  },
        { "bellows",    "Bellows",            "Bellows",              0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
        { "ambience",   "Ambience",           "Ambience",             0.0f,  1.0f,  0.0f,  -1.0f,  "",   true  },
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
                          || pid == "gradus" || pid == "arkon" || pid == "strict" || pid == "syllable" || pid == "space";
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
            if (! d.fx && *d.faustLabel != 0)
                if (auto* z = v.ui.get (d.faustLabel))
                {
                    static const char* modIds[numMods] = { "pressure", "moisture", "grit", "bowspeed", "morph", "chladni", "resonance", "bray", "vowel", "swell" };
                    int mod = -1;
                    for (int m = 0; m < numMods; ++m) if (juce::String (d.id) == modIds[m]) mod = m;
                    v.links.push_back ({ z, apvts.getRawParameterValue (d.id), mod, d.min, d.max });
                }
    }

    const auto dp = mech::defaultPins();
    for (size_t i = 0; i < pins.size(); ++i) pins[i].store (dp[i]);
    setArkText (getArkText());
    apvts.addParameterListener ("strict", this);

    setCurrentProgram (0);

    fx.reset (createFxDSP());
    fx->buildUserInterface (&fxUI);
    sustainZone = fxUI.get ("Sustain Pedal");
    for (const auto& d : paramDefs())
        if (d.fx && *d.faustLabel != 0)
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
    if (m.isNoteOn())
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

        for (auto& v : voices)
        {
            if (! v.active)
                continue;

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

            const size_t vi = (size_t) (&v - voices.data());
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
            { "Glass", "Glass, wet rim", {} },
            { "Glass", "Glass, Chladni figure", { { "resonance", 0.7f }, { "drift", 0.3f }, { "grit", 0.35f }, { "pressure", 0.6f }, { "chladni", 0.75f } } },
            { "Glass", "Glass, whisper", { { "pressure", 0.22f }, { "moisture", 1.0f }, { "grit", 0.05f }, { "resonance", 0.8f }, { "drift", 0.2f }, { "attack", 1.5f }, { "release", 3.0f } } },
            { "Glass", "Glass, dry chalk", { { "morph", 0.2f }, { "grit", 1.0f }, { "moisture", 0.0f }, { "pressure", 0.95f }, { "bowspeed", 0.3f }, { "resonance", 0.4f }, { "drift", 0.1f } } },
            { "Glass", "Glass, struck", { { "chladni", 0.6f }, { "morph", 0.5f }, { "attack", 0.001f }, { "release", 0.25f }, { "bowspeed", 1.0f }, { "pressure", 0.9f }, { "grit", 0.8f }, { "resonance", 0.85f } } },
            { "Glass", "Glass, third sound", { { "third", 1.0f }, { "grit", 0.1f }, { "drift", 0.0f }, { "resonance", 0.5f } } },
            { "Glass", "Glass, in the nave", { { "space", 4.0f }, { "revmix", 0.55f }, { "drift", 0.2f }, { "pressure", 0.6f } } },
            { "Bodies", "Mercury, bloom", { { "morph", 1.0f }, { "grit", 0.85f } } },
            { "Bodies", "Mercury to spring, drifting", { { "morph", 1.5f }, { "resonance", 0.95f }, { "drift", 1.0f }, { "driftrate", 0.8f }, { "grit", 0.6f }, { "pressure", 0.7f } } },
            { "Bodies", "Spring, choir", { { "morph", 2.0f }, { "resonance", 0.9f }, { "drift", 0.6f } } },
            { "Bodies", "Spring, at the edge", { { "morph", 2.0f }, { "resonance", 0.98f }, { "drift", 1.0f }, { "driftrate", 2.5f }, { "grit", 0.7f }, { "pressure", 0.75f }, { "bray", 0.8f } } },
            { "Bodies", "Free reed, vowels", { { "morph", 3.0f }, { "drift", 0.7f }, { "driftrate", 1.2f } } },
            { "Bodies", "Free reed, meantone", { { "temper", 3.0f }, { "morph", 3.0f }, { "drift", 0.4f }, { "driftrate", 0.6f }, { "pressure", 0.7f } } },
            { "Bodies", "Free reed, bell figures", { { "temper", 3.0f }, { "chladni", 1.0f }, { "chexp", 2.4f }, { "morph", 2.7f }, { "pressure", 0.7f }, { "resonance", 0.75f }, { "drift", 0.3f } } },
            { "Mechanisms", "Componium, two barrels", { { "barrels", 1.0f }, { "chance", 0.4f }, { "every", 2.0f }, { "bdepth", 0.7f }, { "drift", 0.3f }, { "resonance", 0.7f } } },
            { "Mechanisms", "Componium, pinned comb", { { "comblvl", 0.8f }, { "glasslvl", 0.4f }, { "barrels", 1.0f }, { "chance", 0.5f }, { "every", 1.0f }, { "bdepth", 0.6f } } },
            { "Mechanisms", "Dice game, gradus 8", { { "barrels", 1.0f }, { "seqmode", 1.0f }, { "every", 1.0f }, { "bdepth", 0.8f }, { "gradus", 8.0f }, { "chladni", 0.3f } } },
            { "Mechanisms", "Ark, Ave maris stella", { { "arkon", 1.0f }, { "morph", 3.0f }, { "arkdepth", 0.8f }, { "syllable", 1.0f }, { "drift", 0.2f }, { "pressure", 0.6f } } },
            { "Mechanisms", "Ark over barrels", { { "barrels", 1.0f }, { "arkon", 1.0f }, { "every", 4.0f }, { "bdepth", 0.5f }, { "arkdepth", 0.5f }, { "morph", 0.4f }, { "resonance", 0.75f } } },
            { "Stops", "Jack, quill", { { "glasslvl", 0.0f }, { "jacklvl", 1.0f }, { "quill", 0.8f }, { "pluckpos", 0.12f }, { "space", 1.0f }, { "revmix", 0.2f }, { "keynoise", 0.4f } } },
            { "Stops", "Jack, buff stop", { { "glasslvl", 0.0f }, { "jacklvl", 1.0f }, { "buff", 0.85f }, { "quill", 0.4f }, { "pluckpos", 0.2f }, { "space", 2.0f }, { "revmix", 0.25f } } },
            { "Stops", "Jack, felt", { { "glasslvl", 0.0f }, { "jacklvl", 0.9f }, { "buff", 1.0f }, { "quill", 0.1f }, { "keynoise", 0.7f }, { "pedalnoise", 0.8f }, { "space", 1.0f } } },
            { "Stops", "Jack over glass", { { "jacklvl", 0.7f }, { "quill", 0.7f }, { "glasslvl", 0.8f } } },
            { "Stops", "Comb, serinette", { { "glasslvl", 0.0f }, { "comblvl", 1.0f }, { "tinehard", 0.7f }, { "tinedecay", 4.0f }, { "space", 2.0f }, { "clock", 0.3f }, { "tickrate", 3.0f } } },
            { "Stops", "Comb, long decay", { { "glasslvl", 0.0f }, { "comblvl", 1.0f }, { "tinedecay", 10.0f }, { "tinehard", 1.0f }, { "echo", 0.4f }, { "echotime", 560.0f } } },
            { "Stops", "Pipe, stopped 8ft", { { "glasslvl", 0.0f }, { "pipelvl", 1.0f }, { "pipeflue", 0.0f }, { "chiff", 0.8f }, { "space", 1.0f }, { "revmix", 0.3f } } },
            { "Stops", "Pipe, open 8ft", { { "glasslvl", 0.0f }, { "pipelvl", 1.0f }, { "pipeflue", 0.9f }, { "chiff", 0.6f }, { "space", 3.0f }, { "revmix", 0.5f } } },
            { "Stops", "Pipe, pedal 16ft", { { "glasslvl", 0.4f }, { "pipelvl", 0.25f }, { "pedal", 1.0f }, { "pipeflue", 0.3f }, { "space", 3.0f }, { "revmix", 0.45f } } },
            { "Stops", "Pipe, bellows", { { "glasslvl", 0.0f }, { "pipelvl", 0.9f }, { "bellows", 0.6f }, { "chiff", 0.7f }, { "pipeflue", 0.6f }, { "space", 3.0f }, { "keynoise", 0.3f } } },
            { "Stops", "Pipe 16ft under glass", { { "pipelvl", 0.5f }, { "pipereg", 0.0f }, { "pipeflue", 0.2f }, { "space", 4.0f }, { "revmix", 0.5f } } },
            { "Stops", "Consort, glass jack comb", { { "jacklvl", 0.5f }, { "comblvl", 0.4f }, { "glasslvl", 0.6f }, { "space", 1.0f }, { "revmix", 0.3f } } },
            { "Rooms", "Room, cabinet", { { "space", 2.0f }, { "revmix", 0.35f }, { "keynoise", 0.6f }, { "clock", 0.4f }, { "comblvl", 0.3f }, { "morph", 1.2f } } },
            { "Rooms", "Room, workshop", { { "keynoise", 0.8f }, { "clock", 0.7f }, { "tickrate", 4.0f }, { "bellows", 0.5f }, { "ambience", 0.5f }, { "glasslvl", 0.7f }, { "grit", 0.7f } } },
            { "Rooms", "Room, whispering gallery", { { "echo", 0.5f }, { "echotime", 620.0f }, { "space", 4.0f }, { "revmix", 0.4f }, { "morph", 0.3f } } },
            { "Extremes", "Extreme, shattering", { { "grit", 1.0f }, { "pressure", 1.0f }, { "moisture", 0.0f }, { "bowspeed", 1.0f }, { "resonance", 0.98f }, { "bray", 1.0f }, { "case", 1.0f }, { "drift", 1.0f }, { "driftrate", 4.0f } } },
            { "Extremes", "Extreme, drowned glass", { { "moisture", 1.0f }, { "pressure", 0.15f }, { "resonance", 0.98f }, { "revmix", 0.8f }, { "revdecay", 12.0f }, { "space", 4.0f }, { "release", 8.0f } } },
            { "Extremes", "Extreme, mercury storm", { { "morph", 1.0f }, { "grit", 1.0f }, { "drift", 1.0f }, { "driftrate", 4.0f }, { "resonance", 0.95f }, { "chladni", 1.0f } } },
            { "Extremes", "Extreme, rusted spring", { { "morph", 2.0f }, { "grit", 1.0f }, { "bray", 1.0f }, { "resonance", 0.98f }, { "bowspeed", 0.1f }, { "pressure", 1.0f } } },
            { "Extremes", "Extreme, overblown reed", { { "morph", 3.0f }, { "pressure", 1.0f }, { "grit", 0.9f }, { "resonance", 0.98f }, { "vowel", 1.0f } } },
            { "Extremes", "Extreme, inharmonic bells", { { "chladni", 1.0f }, { "chexp", 2.4f }, { "morph", 0.4f }, { "thickness", 1.0f }, { "resonance", 0.9f }, { "swell", 7.0f }, { "temper", 3.0f } } },
            { "Extremes", "Extreme, third sound held", { { "third", 1.0f }, { "chladni", 0.6f }, { "resonance", 0.9f }, { "drift", 0.6f }, { "temper", 0.0f } } },
            { "Extremes", "Extreme, clockwork runaway", { { "barrels", 1.0f }, { "every", 1.0f }, { "chance", 1.0f }, { "bdepth", 1.0f }, { "driftrate", 4.0f }, { "drift", 1.0f }, { "clock", 0.6f }, { "tickrate", 8.0f } } },
            { "Extremes", "Extreme, dice storm", { { "barrels", 1.0f }, { "seqmode", 1.0f }, { "every", 1.0f }, { "bdepth", 1.0f }, { "gradus", 12.0f }, { "grit", 0.6f } } },
            { "Extremes", "Extreme, glacial", { { "attack", 4.0f }, { "release", 8.0f }, { "pressure", 0.4f }, { "moisture", 0.9f }, { "resonance", 0.9f }, { "revmix", 0.7f }, { "revdecay", 10.0f }, { "space", 4.0f } } },
            { "Extremes", "Extreme, dead room", { { "revmix", 0.0f }, { "case", 1.0f }, { "bray", 0.8f }, { "resonance", 0.3f }, { "grit", 0.6f } } },
            { "Extremes", "Extreme, subharmonic growl", { { "grit", 1.0f }, { "pressure", 0.95f }, { "bowspeed", 0.15f }, { "morph", 0.6f }, { "resonance", 0.85f } } },
            { "Extremes", "Extreme, every stop drawn", { { "jacklvl", 0.6f }, { "comblvl", 0.6f }, { "pipelvl", 0.5f }, { "keynoise", 0.5f }, { "barrels", 1.0f }, { "arkon", 1.0f }, { "space", 3.0f }, { "revmix", 0.45f }, { "clock", 0.3f } } },
        };
        return list;
    }

    const std::vector<std::pair<const char*, float>>& presetBase()
    {
        static const std::vector<std::pair<const char*, float>> base = {
            { "pressure", 0.65f }, { "moisture", 0.25f }, { "grit", 0.4f }, { "bowspeed", 0.5f }, { "morph", 0.0f },
            { "thickness", 0.4f }, { "stiffness", 0.5f }, { "drift", 0.25f }, { "driftrate", 0.5f }, { "resonance", 0.6f },
            { "attack", 0.03f }, { "release", 1.2f }, { "level", 0.8f }, { "case", 0.5f }, { "bray", 0.35f },
            { "chladni", 0.0f }, { "chexp", 1.9f }, { "temper", 1.0f }, { "homekey", 0.0f }, { "third", 0.3f },
            { "revmix", 0.3f }, { "revdecay", 3.5f }, { "vowel", 0.0f }, { "swell", 5.0f }, { "barrels", 0.0f }, { "seqmode", 0.0f },
            { "chance", 0.3f }, { "every", 2.0f }, { "gradus", 6.0f }, { "bdepth", 0.6f }, { "arkon", 0.0f }, { "strict", 1.0f },
            { "syllable", 1.0f }, { "arkdepth", 0.6f }, { "glasslvl", 1.0f }, { "jacklvl", 0.0f }, { "pluckpos", 0.13f }, { "quill", 0.6f },
            { "buff", 0.0f }, { "comblvl", 0.0f }, { "tinehard", 0.5f }, { "tinedecay", 3.0f }, { "pipelvl", 0.0f }, { "pipereg", 1.0f },
            { "pipeflue", 0.5f }, { "chiff", 0.4f }, { "pedal", 0.0f }, { "keynoise", 0.0f }, { "space", 0.0f }, { "echo", 0.0f },
            { "echotime", 380.0f }, { "clock", 0.0f }, { "tickrate", 2.0f }, { "bellows", 0.0f }, { "ambience", 0.0f }, { "pedalnoise", 0.0f } };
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
    if (abSlot == 0) abStore[1] = apvts.copyState();
    else if (abStore[0].isValid()) { abStore[1] = abStore[0].createCopy(); apvts.replaceState (abStore[1].createCopy()); }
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

void HyaloProcessor::applyLinks()
{
    for (auto& v : voices)
        for (auto& l : v.links)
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
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void HyaloProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
        {
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
            loadMechanismState();
        }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new HyaloProcessor();
}
