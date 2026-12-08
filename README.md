# HYALOPHONE

6-voice stick-slip friction / air-reed physical-model synth (Faust DSP, JUCE AU).

- `dsp/hyalophone.dsp` — voice engine (also runs in faustide.grame.fr)
- `dsp/fx.dsp` — shared Zita reverb
- `Source/` — JUCE plugin, custom GUI, voice allocation, MIDI (CC1 moisture, CC2 / aftertouch pressure, pitch bend ±2, sustain)
- GitHub Actions builds `HYALOPHONE-AU.zip` on every push.

Install: unzip to `~/Library/Audio/Plug-Ins/Components/`, then
`xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/Components/HYALOPHONE.component`
