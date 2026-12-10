#include <bitset>
#include "Mechanisms.h"
#include "Kircher.h"

namespace mech
{
    const char* rowName (int row)
    {
        static const char* n[numRows] = { "pressure", "moisture", "grit", "speed", "material", "chladni", "resonance", "bray" };
        return n[juce::jlimit (0, numRows - 1, row)];
    }

    float rowLift (int row)
    {
        static const float d[numRows] = { 0.2f, 0.45f, 0.4f, 0.3f, 1.0f, 0.6f, 0.15f, 0.4f };
        return d[juce::jlimit (0, numRows - 1, row)];
    }

    //==========================================================================
    static bool isVowel (juce::juce_wchar c) { return juce::String ("aeiouy").containsChar (c); }

    static float vowelValue (const juce::String& nucleus)
    {
        if (nucleus == "ae") return 0.25f;
        if (nucleus == "au") return -0.5f;
        if (nucleus == "oe") return -0.2f;
        switch (nucleus[0])
        {
            case 'a': return 0.0f;
            case 'e': return 0.5f;
            case 'i': case 'y': return 1.0f;
            case 'o': return -0.7f;
            case 'u': return -1.0f;
            default:  return 0.0f;
        }
    }

    std::vector<Syllable> scan (const juce::String& input, bool strict, int maxSyllables)
    {
        // letters only, word breaks kept as single spaces
        juce::String s;
        for (auto c : input.toLowerCase())
            s += juce::CharacterFunctions::isLetter (c) ? juce::String::charToString (c) : juce::String (" ");
        s = s.trim().replace ("  ", " ");
        while (s.contains ("  ")) s = s.replace ("  ", " ");

        // consonantal u after q and g (qu, gu + vowel), consonantal i at word start or between vowels
        const int n = s.length();
        std::vector<bool> vow ((size_t) n, false);
        for (int i = 0; i < n; ++i)
        {
            const auto c = s[i];
            bool v = isVowel (c);
            if (v && c == 'u' && i > 0 && (s[i - 1] == 'q' || (s[i - 1] == 'g' && i + 1 < n && isVowel (s[i + 1]))))
                v = false;
            if (v && c == 'i' && i + 1 < n && isVowel (s[i + 1]) && (i == 0 || s[i - 1] == ' ' || isVowel (s[i - 1])))
                v = false;
            vow[(size_t) i] = v;
        }

        auto isDiphthong = [&] (int i)
        {
            if (i + 1 >= n || ! vow[(size_t) i] || ! vow[(size_t) i + 1]) return false;
            const auto two = s.substring (i, i + 2);
            return two == "ae" || two == "au" || two == "oe" || (! strict && (two == "ei" || two == "eu" || two == "ou" || two == "ea" || two == "ee" || two == "oo"));
        };
        auto consonantWeight = [&] (int i) { const auto c = s[i]; return (c == 'x' || c == 'z') ? 2 : (c == 'h' ? 0 : 1); };
        auto isMute   = [] (juce::juce_wchar c) { return juce::String ("pbtdcg").containsChar (c); };
        auto isLiquid = [] (juce::juce_wchar c) { return c == 'l' || c == 'r'; };

        std::vector<Syllable> out;
        int i = 0, prevEnd = 0;
        while (i < n && (int) out.size() < maxSyllables)
        {
            while (i < n && ! vow[(size_t) i]) ++i;
            if (i >= n) break;
            const bool diph = isDiphthong (i);
            const int j = i + (diph ? 2 : 1);
            const juce::String nucleus = s.substring (i, j);

            // consonants up to the next vowel (across word breaks)
            int k = j, weight = 0;
            juce::String cons;
            while (k < n && ! vow[(size_t) k]) { if (s[k] != ' ') { weight += consonantWeight (k); cons += juce::String::charToString (s[k]); } ++k; }
            const bool muteLiquid = cons.length() == 2 && isMute (cons[0]) && isLiquid (cons[1]);
            const bool quCluster = cons.startsWith ("qu") || cons == "q";

            bool lng = diph || (weight >= 2 && ! muteLiquid && ! (quCluster && weight <= 2));
            if (! strict)
            {
                // any language: also lengthen the first syllable of a word that has more than one
                const bool wordStart = prevEnd == 0 || s.substring (prevEnd, i).contains (" ") || (i > 0 && s[i - 1] == ' ');
                int nextV = k; bool sameWord = nextV < n && ! s.substring (j, nextV).contains (" ");
                lng = lng || (wordStart && sameWord);
            }

            int start = i;
            while (start > prevEnd && s[start - 1] != ' ' && ! vow[(size_t) start - 1]) --start;
            int end = j;
            if (weight >= 2 && end < n && s[end] != ' ' && ! muteLiquid) ++end;   // first consonant of a cluster closes the syllable

            Syllable sy;
            sy.text = s.substring (start, end).trim(); sy.longQ = lng; sy.vowel = vowelValue (nucleus);
            sy.wordStart = start == 0 || s[start - 1] == ' ';
            out.push_back (sy);
            prevEnd = end;
            i = j;
        }
        // Latin accent (the law of the penult)
        for (size_t a = 0; a < out.size();)
        {
            size_t b = a + 1;
            while (b < out.size() && ! out[b].wordStart) ++b;
            const size_t len = b - a;
            if (len == 1) out[a].stressed = true;
            else if (len == 2) out[a].stressed = true;
            else out[out[b - 2].longQ ? b - 2 : b - 3].stressed = true;
            a = b;
        }
        return out;
    }

    void setFromTables (std::vector<Syllable>& syl, juce::Random& r)
    {
        // a word of one syllable joins the next: Kircher's pinakes I and II begin at two syllables
        size_t a = 0;
        while (a < syl.size())
        {
            size_t b = a + 1;
            while (b < syl.size() && (! syl[b].wordStart || b - a < 2)) ++b;

            size_t pos = a;
            while (pos < b)
            {
                size_t n = juce::jmin<size_t> (6, b - pos);
                if (b - pos - n == 1) n -= 1;                     // never leave a single syllable
                n = juce::jmax<size_t> (2, n);
                if (pos + n > b) n = b - pos;
                if (n < 2) { syl[pos].minims = 1.0f; for (int v = 0; v < 4; ++v) syl[pos].degree[v] = v == 3 ? 1 : (v == 0 ? 5 : 3); ++pos; continue; }
                const int pinax = syl[pos + n - 2].longQ ? 0 : 1;   // long or short penultimate
                const auto& col = kircher::pinakes[pinax][n - 2];
                const int vp = r.nextInt (col.numV), rp = r.nextInt (col.numR);
                for (size_t k = 0; k < n; ++k)
                {
                    for (int v = 0; v < 4; ++v) syl[pos + k].degree[v] = col.v[(vp * 4 + v) * col.syllables + (int) k];
                    syl[pos + k].minims = std::abs (col.r[rp * col.syllables + (int) k]);
                    syl[pos + k].pinax = pinax; syl[pos + k].column = (int) n;
                }
                pos += n;
            }
            a = b;
        }
    }

    //==========================================================================
    int gradus (int n)
    {
        int g = 1;
        for (int p = 2; n > 1; ++p)
            while (n % p == 0) { g += p - 1; n /= p; }
        return g;
    }

    std::vector<int> swellPartials (int limit)
    {
        std::vector<int> p;
        for (int k = 2; k <= 12; ++k)
            if (gradus (k) <= limit) p.push_back (k);
        std::stable_sort (p.begin(), p.end(), [] (int a, int b) { return gradus (a) < gradus (b); });
        if (p.empty()) p.push_back (2);
        return p;
    }

    //==========================================================================
    static uint8_t bits (std::initializer_list<int> rows) { uint8_t m = 0; for (int r : rows) m |= (uint8_t) (1u << r); return m; }

    Pins defaultPins()
    {
        // barrel A works the rub; barrel B carries every state one material along
        return { bits ({}),                              bits ({ rPressure, rGrit }),         bits ({ rMoisture, rChladni }),
                 bits ({ rSpeed, rBray }),               bits ({ rGrit, rResonance }),        bits ({ rPressure, rChladni }),
                 bits ({ rMoisture, rSpeed, rBray }),    bits ({ rChladni, rResonance }),
                 bits ({ rMorph }),                      bits ({ rMorph, rGrit }),            bits ({ rMorph, rMoisture }),
                 bits ({ rMorph, rChladni }),            bits ({ rMorph, rPressure, rBray }), bits ({ rMorph, rSpeed }),
                 bits ({ rMorph, rResonance }),          bits ({ rMorph, rChladni, rResonance }) };
    }

    bool passesChecks (uint8_t m)
    {
        auto has = [m] (int r) { return (m & (1u << r)) != 0; };
        int count = 0; for (int r = 0; r < numRows; ++r) count += has (r) ? 1 : 0;
        if (count > 4) return false;
        if (has (rPressure) && has (rResonance) && has (rBray)) return false;   // too loud and too harsh together
        if (has (rGrit) && has (rBray) && has (rResonance)) return false;       // noise fed back into the loop
        return true;
    }

    void repin (Pins& pins, juce::Random& rnd)
    {
        for (int b = 0; b < 2; ++b)
            for (int v = 1; v <= 6; ++v)
            {
                const int idx = b * 8 + v;
                for (int attempt = 0; attempt < 64; ++attempt)
                {
                    uint8_t m = b == 1 ? (uint8_t) (1u << rMorph) : 0;
                    const int want = 2 + rnd.nextInt (2);
                    while ((int) std::bitset<8> (m).count() < want) m |= (uint8_t) (1u << rnd.nextInt (numRows));
                    if (b == 0) m &= (uint8_t) ~(1u << rMorph);
                    if (m == 0 || ! passesChecks (m)) continue;
                    if (m == pins[(size_t) (b * 8)] || m == pins[(size_t) (b * 8 + 7)] || m == pins[(size_t) (idx - 1)]) continue;
                    pins[(size_t) idx] = m;
                    break;
                }
            }
    }

    int diceState (int sum)
    {
        // most likely sums stay near home; the rare ones reach the far states of barrel B
        static const int table[11] = { 8 + 4, 8 + 2, 6, 4, 2, 0, 1, 3, 5, 8 + 1, 8 + 3 };
        return table[juce::jlimit (2, 12, sum) - 2];
    }
}
