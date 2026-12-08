#pragma once

// Minimal Faust runtime interfaces for the generated C++ classes.

#include <cmath>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <map>
#include <string>
#include <vector>

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif

struct Soundfile;

struct Meta
{
    virtual ~Meta() = default;
    virtual void declare (const char* key, const char* value) = 0;
};

struct UI
{
    virtual ~UI() = default;
    virtual void openTabBox (const char* label) = 0;
    virtual void openHorizontalBox (const char* label) = 0;
    virtual void openVerticalBox (const char* label) = 0;
    virtual void closeBox() = 0;
    virtual void addButton (const char* label, FAUSTFLOAT* zone) = 0;
    virtual void addCheckButton (const char* label, FAUSTFLOAT* zone) = 0;
    virtual void addVerticalSlider (const char* label, FAUSTFLOAT* zone, FAUSTFLOAT init, FAUSTFLOAT min, FAUSTFLOAT max, FAUSTFLOAT step) = 0;
    virtual void addHorizontalSlider (const char* label, FAUSTFLOAT* zone, FAUSTFLOAT init, FAUSTFLOAT min, FAUSTFLOAT max, FAUSTFLOAT step) = 0;
    virtual void addNumEntry (const char* label, FAUSTFLOAT* zone, FAUSTFLOAT init, FAUSTFLOAT min, FAUSTFLOAT max, FAUSTFLOAT step) = 0;
    virtual void addHorizontalBargraph (const char* label, FAUSTFLOAT* zone, FAUSTFLOAT min, FAUSTFLOAT max) = 0;
    virtual void addVerticalBargraph (const char* label, FAUSTFLOAT* zone, FAUSTFLOAT min, FAUSTFLOAT max) = 0;
    virtual void addSoundfile (const char* label, const char* filename, Soundfile** sf_zone) = 0;
    virtual void declare (FAUSTFLOAT*, const char*, const char*) {}
};

// Base class of the generated DSP classes (faust -scn FaustBase).
class FaustBase
{
public:
    virtual ~FaustBase() = default;
    virtual int getNumInputs() = 0;
    virtual int getNumOutputs() = 0;
    virtual void buildUserInterface (UI* ui) = 0;
    virtual void init (int sampleRate) = 0;
    virtual void instanceClear() = 0;
    virtual void compute (int count, FAUSTFLOAT** inputs, FAUSTFLOAT** outputs) = 0;
};

// Collects control zones by label.
struct ZoneUI : public UI
{
    std::map<std::string, FAUSTFLOAT*> zones;

    FAUSTFLOAT* get (const std::string& label) const
    {
        auto it = zones.find (label);
        return it == zones.end() ? nullptr : it->second;
    }

    void openTabBox (const char*) override {}
    void openHorizontalBox (const char*) override {}
    void openVerticalBox (const char*) override {}
    void closeBox() override {}
    void addButton (const char* l, FAUSTFLOAT* z) override { zones[l] = z; }
    void addCheckButton (const char* l, FAUSTFLOAT* z) override { zones[l] = z; }
    void addVerticalSlider (const char* l, FAUSTFLOAT* z, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) override { zones[l] = z; }
    void addHorizontalSlider (const char* l, FAUSTFLOAT* z, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) override { zones[l] = z; }
    void addNumEntry (const char* l, FAUSTFLOAT* z, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT, FAUSTFLOAT) override { zones[l] = z; }
    void addHorizontalBargraph (const char*, FAUSTFLOAT*, FAUSTFLOAT, FAUSTFLOAT) override {}
    void addVerticalBargraph (const char*, FAUSTFLOAT*, FAUSTFLOAT, FAUSTFLOAT) override {}
    void addSoundfile (const char*, const char*, Soundfile**) override {}
};

FaustBase* createVoiceDSP();
FaustBase* createFxDSP();
