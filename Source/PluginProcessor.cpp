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
        const bool stepped = pid == "temper" || pid == "homekey";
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
            if (! d.fx)
                if (auto* z = v.ui.get (d.faustLabel))
                    v.links.push_back ({ z, apvts.getRawParameterValue (d.id) });
    }

    setCurrentProgram (0);

    fx.reset (createFxDSP());
    fx->buildUserInterface (&fxUI);
    for (const auto& d : paramDefs())
        if (d.fx)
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

    for (auto& v : voices)
        for (auto& l : v.links)
            *l.zone = l.value->load();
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
    struct Preset { const char* name; std::vector<std::pair<const char*, float>> values; };

    const std::vector<Preset>& presets()
    {
        static const std::vector<Preset> list = {
            { "Wet rim",            {} },
            { "Mercury bloom",      { { "morph", 1.0f }, { "grit", 0.85f } } },
            { "Spring choir",       { { "morph", 2.0f }, { "resonance", 0.9f }, { "drift", 0.6f } } },
            { "Free reed, vowels",  { { "morph", 3.0f }, { "drift", 0.7f }, { "driftrate", 1.2f } } },
            { "Clockwork",          { { "morph", 1.5f }, { "resonance", 0.95f }, { "drift", 1.0f }, { "driftrate", 0.8f }, { "grit", 0.6f }, { "pressure", 0.7f } } },
            { "Chladni glass",      { { "resonance", 0.7f }, { "drift", 0.3f }, { "grit", 0.35f }, { "pressure", 0.6f }, { "chladni", 0.75f } } },
            { "Meantone reed",      { { "temper", 3.0f }, { "morph", 3.0f }, { "drift", 0.4f }, { "driftrate", 0.6f }, { "pressure", 0.7f } } },
            { "Dry chalk",          { { "morph", 0.2f }, { "grit", 1.0f }, { "moisture", 0.0f }, { "pressure", 0.95f }, { "bowspeed", 0.3f }, { "resonance", 0.4f }, { "drift", 0.1f } } },
            { "Whisper",            { { "pressure", 0.22f }, { "moisture", 1.0f }, { "grit", 0.05f }, { "resonance", 0.8f }, { "drift", 0.2f }, { "attack", 1.5f }, { "release", 3.0f } } },
            { "Spring edge",        { { "morph", 2.0f }, { "resonance", 0.98f }, { "drift", 1.0f }, { "driftrate", 2.5f }, { "grit", 0.7f }, { "pressure", 0.75f }, { "bray", 0.8f } } },
            { "Bell organ",         { { "temper", 3.0f }, { "chladni", 1.0f }, { "chexp", 2.4f }, { "morph", 2.7f }, { "pressure", 0.7f }, { "resonance", 0.75f }, { "drift", 0.3f } } },
            { "Struck glass",       { { "chladni", 0.6f }, { "morph", 0.5f }, { "attack", 0.001f }, { "release", 0.25f }, { "bowspeed", 1.0f }, { "pressure", 0.9f }, { "grit", 0.8f }, { "resonance", 0.85f } } },
            { "Third sound",        { { "third", 1.0f }, { "grit", 0.1f }, { "drift", 0.0f }, { "resonance", 0.5f } } },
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
            { "revmix", 0.3f }, { "revdecay", 3.5f } };
        return base;
    }
}

int HyaloProcessor::getNumPrograms() { return (int) presets().size(); }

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
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new HyaloProcessor();
}
