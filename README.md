# Organum

6-voice stick-slip friction / air-reed physical-model synth (Faust DSP, JUCE; AU and VST3).

- `dsp/hyalophone.dsp` — voice engine (also runs in faustide.grame.fr)
- `dsp/fx.dsp` — shared effects: room and echo profiles, Sand granular layer, Janissary percussion, background sounds
- `Source/` — JUCE plugin, custom GUI, voice allocation, MIDI (CC1 moisture, CC2 / aftertouch pressure, pitch bend ±2, sustain)
- GitHub Actions builds `ORGANUM-AU.zip` and `ORGANUM-VST3.zip` on every push.
- AU goes in `~/Library/Audio/Plug-Ins/Components/` (Logic Pro loads AU only). VST3 goes in `~/Library/Audio/Plug-Ins/VST3/` (Ableton Live, Bitwig, Reaper, Cubase).

Install: unzip to `~/Library/Audio/Plug-Ins/Components/`, then
`xattr -dr com.apple.quarantine ~/Library/Audio/Plug-Ins/Components/Organum.component`

Install or update: run `curl -fsSL https://raw.githubusercontent.com/enemy-alias/hyalophone/main/install.sh | bash` in Terminal. It downloads the newest build, removes older copies (including HYALOPHONE), installs the AU and VST3 and checks the AU.

Saved presets: `Save` in the header writes `~/Library/Audio/Presets/inter_mission/Organum/<name>.hyalo`; they appear in the preset menu under *Servata*.

Fonts: Libre Caslon Text (SIL Open Font License 1.1, `Resources/fonts/LibreCaslonText-OFL.txt`).

## Sources of musical data

- Kircher, *Musurgia universalis* (Rome, 1650), book 8, Arca musarithmica, Syntagma I, Pinax I and II: the tables in `Source/Kircher.h` were converted from the transcription in Andrew A. Cashner's *arca* (https://github.com/andrewacashner/kircher). Copyright (c) 2022 Andrew A. Cashner. Redistribution and use in source and binary forms, with or without modification, are permitted provided that the copyright notice, this list of conditions and the following disclaimer are retained; neither the name of the author nor the names of contributors may be used to endorse or promote products derived from this software without specific prior written permission. THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES ARE DISCLAIMED.
- *Musikalisches Würfelspiel*, K.516f (N. Simrock, Bonn): the 176 measures and the dice table in `Source/Wurfel.h` were converted from the ABC transcription in *mdg2abc* by Justine Leon A. Uro (https://github.com/justineuro/mdg2abc), licensed under CC BY 4.0 (https://creativecommons.org/licenses/by/4.0/).
- ISO 226:2003 equal-loudness parameters (Equal loudness setting).


Fonts: Grenze and Grenze Gotisch by Omnibus-Type, SIL Open Font License 1.1 (Resources/fonts). Weights fixed and lining figures set as default with fontTools.
