#pragma once

#include <juce_core/juce_core.h>
#include <array>
#include <vector>

// The period mechanisms that drive the engine over time.
//
// Barrels (Componium, Winkel 1821): two pinned barrels, eight variations each.
// A pin at (variation, row) lifts that row's parameter while the variation plays.
// Variation 0 is the home state and variation 7 the cadence; 1 to 6 are the interior.
//
// Dice (Musikalisches Wuerfelspiel, 1790s): two dice pick the state each step, so
// the sum 7 (home) is most likely; every eighth step is a fixed cadence.
//
// Ark (Kircher, Musurgia universalis 1650): text is scanned into long and short
// syllables; the rhythm shapes the pressure, the vowels set the free reed's formants.
namespace mech
{
    enum Row { rPressure, rMoisture, rGrit, rSpeed, rMorph, rChladni, rResonance, rBray, numRows };

    const char* rowName (int row);
    float rowLift (int row);    // how far a pin lifts its parameter at full depth

    struct Syllable
    {
        juce::String text;
        bool longQ = false;
        float vowel = 0.0f;   // -1 u, -0.7 o, 0 a, 0.5 e, 1 i
        bool wordStart = false;
        bool stressed = false;   // Latin accent: the penult if long, else the antepenult; two syllables, the first
        // set from Kircher's tables when the Ark uses them: length in minims and the four voices' scale degrees
        float minims = 0.0f;
        int degree[4] = { 0, 0, 0, 0 };
        int pinax = -1, column = 0;   // Pinax I or II (0, 1) and the column's syllable count
    };
    // Kircher, Syntagma I, Pinax I and II: a setting for each word (by syllables and its penult) from the
    // tables, the voice and rhythm permutations chosen by the random source
    void setFromTables (std::vector<Syllable>&, juce::Random&);

    std::vector<Syllable> scan (const juce::String& text, bool strictLatin, int maxSyllables = 64);

    int gradus (int n);                          // Euler, Tentamen (1739): 1 + sum of (p - 1) over prime factors
    std::vector<int> swellPartials (int limit);  // partials 2..12 whose gradus is within the limit, simplest first

    using Pins = std::array<uint8_t, 16>;        // [barrel * 8 + variation], bit = row
    Pins defaultPins();
    bool passesChecks (uint8_t mask);
    void repin (Pins&, juce::Random&);            // new interior variations; home and cadence kept

    // dice sum 2..12 -> barrel * 8 + variation
    int diceState (int sum);
}
