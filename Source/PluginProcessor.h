#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <array>
#include <atomic>
#include <memory>
#include "FaustBase.h"

struct ParamDef
{
    const char* id;
    const char* faustLabel;   // label of the Faust control it drives
    const char* name;
    float min, max, def, skewCentre;   // skewCentre < 0: linear
    const char* unit;
    bool fx;                  // true: reverb DSP, false: every voice
};

class HyaloProcessor : public juce::AudioProcessor
{
public:
    static constexpr int numVoices = 6;

    HyaloProcessor();
    ~HyaloProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "HYALOPHONE"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 10.0; }

    int getNumPrograms() override;
    int getCurrentProgram() override { return currentProgram; }
    void setCurrentProgram (int) override;
    const juce::String getProgramName (int) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    static const std::vector<ParamDef>& paramDefs();
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

    juce::AudioProcessorValueTreeState apvts;
    juce::MidiKeyboardState keyboardState;

    // read by the editor
    std::array<std::atomic<int>, numVoices> uiNote;
    std::array<std::atomic<float>, numVoices> uiLevel;
    std::atomic<float> uiPeakL { 0.0f }, uiPeakR { 0.0f };

    // A/B comparison
    int abSlot = 0;
    juce::ValueTree abStore[2];
    void selectSlot (int slot);
    void copyAtoB();

    float param (const char* id) const { return apvts.getRawParameterValue (id)->load(); }

private:
    struct Link { FAUSTFLOAT* zone; std::atomic<float>* value; };

    struct Voice
    {
        std::unique_ptr<FaustBase> dsp;
        ZoneUI ui;
        FAUSTFLOAT* freq = nullptr;
        FAUSTFLOAT* gain = nullptr;
        FAUSTFLOAT* gate = nullptr;
        std::vector<Link> links;
        int note = -1;
        float baseHz = 440.0f;
        bool held = false;      // key down
        bool sustained = false; // key up while sustain pedal down
        bool active = false;    // producing sound
        uint64_t stamp = 0;
        int silentSamples = 0;
    };

    void renderVoices (juce::AudioBuffer<float>& buffer, int start, int end);
    void handleMidi (const juce::MidiMessage& m);
    void noteOn (int note, float velocity);
    void noteOff (int note);
    void releaseVoice (Voice& v);
    void setParamFromMidi (const char* id, float value01);

    std::array<Voice, numVoices> voices;
    std::unique_ptr<FaustBase> fx;
    ZoneUI fxUI;
    std::vector<Link> fxLinks;

    static constexpr int chunk = 256;
    std::vector<float> voiceL, voiceR, fxInL, fxInR;

    int currentProgram = 0;
    uint64_t counter = 0;
    float bendRatio = 1.0f;
    bool sustainDown = false;
    double sr = 44100.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HyaloProcessor)
};
