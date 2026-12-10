# Changelog

## 1.7.0: Organum

- Renamed Organum: Latin for instrument, the name of the earliest written polyphony, and through Bacon's Novum Organum (1620) a new instrument of reasoning. Logic's internal ID is unchanged, so songs made with HYALOPHONE open with Organum.
- Saved presets move from Presets/inter_mission/Hyalophone to Presets/inter_mission/Organum on first launch.
- Type: Grenze for text and Grenze Gotisch (blackletter) for the name and titles, both by Omnibus-Type under the SIL Open Font License.
- Modules renamed: Finger to Glass, Jacks to Plectrum, Comb to Tines, Sand to Grains, Case to Body; the Body panel is now Material, its slider Blend. Lift squeal is now Lift noise.
- Continuous sliders have no arrows; settings with set positions keep them.
- Themes named Maelzel, Intaglio, Holywell, Winkel, Berlin and Folio.

## 1.6.0

- One control form for every setting: name and value above; an arrow at each end and a track between, ticked at each step. Drag or click the track, click an arrow, Option-click to reset.
- Settings renamed to exact names and put in order: level first, then character, then timing. Each module's main volume or amount is called Level. A setting with no effect is drawn faint; the help line says why ("No effect now: Amount is at 0").
- A module counts as on only when it is switched on and one of its levels is above 0, so on and off are shown truly. Switching a silent module on brings its level up so it is heard at once.
- The module squares blink every two beats on the editor's own clock at the project tempo, also when Logic is stopped. Setting rows no longer flicker.
- New folder Machina: 13 presets, each featuring a module (pipes, reeds, jacks, music box, orrery, pendulum, barrels, waltz, Ark, sand, drone, echo, percussion).
- Layer balance: Comb tines 8 dB quieter, Jacks 4 dB quieter, Panharmonicon pipes 10 dB louder, percussion 6 dB louder. Factory presets keep their balance, apart from the comb.
- Room figure redrawn: the reverb as a fading area, echoes as bars, captions "Reverb fades out in 2.2 s" and "Echo every 1/4".
- Jacks figure redrawn: the strings for one key with the pluck point and felt, and the harmonics the pluck gives.
- Header: Themes, Compact; dice-throw settings and MPE removed from the menu; page Effects; Depth removed; Width a half column; the blend shows a percentage; Save is a disk icon.
- The theme is applied after its menu closes, so no blank menu box is left on screen.
- Find and Save name fields close on a click anywhere else.
- Panels renamed Voices and Body; the table's last column is Source; with nothing sounding it reads n/a. The marks on the rings are gone.
- Depth and material: plates lit from above with a soft cast shadow, sunk wells with an inner shadow and glass sheen, cut slots and raised index caps on the tracks, the case shaded from the top centre.

## 1.5.0

- Two pages. Instrument: the glasses, the body, then Finger, Drone, Jacks, Comb and Panharmonicon. Effects, time: Spindle, Case, Action, Room and Sand on one row; Orrery, Pendulum, Barrels, Ark and Würfelspiel on the other.
- A module that is off is darkened. While a module acts on the sound, its square blinks every two beats of the project tempo. Click a module's name to switch it on or off; the Würfelspiel included.
- Every continuous setting reads 0 to 10 in steps of 0.5. Settings with set positions (register, harmonic, semitones, note values, on and off) are steps chosen with the arrows or by clicking a step, and sound at whole steps.
- New help text for every setting and module, in plain terms. Point at a module's name for what it does.
- A setting that has no effect says what to change (for example "Raise Level").
- A mechanism moving a setting is marked with a dot after the setting's name, and the help line names it. The second, moving index on the sliders is gone.
- Width and Depth of the whole instrument are in the header.
- A and B with a blend bar between them; Copy removed. Tuning menu titled Tuning, without the deviations list.
- Module menus removed. Dice throw settings moved to the title menu. Maker-and-date captions removed.
- Dice show a new face on each throw; keys sink while pressed.
- The Würfelspiel plays Simrock's waltz on its own module; Barrels steps in turn or by dice.
- The Ark sings, and the barrels strike the drum, only while keys are held. Running noise and room tone play only while you play, unless set to Always.
- Keys and mechanisms keep separate voices, so a mechanism no longer restarts or releases a held key.
- The note table shows only notes that can be heard, Hz to one decimal; the partials are one spectrum.
- One grid for everything: five columns of 240 with 12 between. The glasses span three columns and the body two; the header keys sit on the same columns, in halves and quarters. Both pages have two rows of equal height. Every module has the same figure height and 22-unit rows, so settings start on one line across a row. The percussion stop moved from Panharmonicon to Action to fit.
- Colour schemes give the modules one colour, two (sound and effects in one, the time mechanisms in the other) or five (one per column), never three repeated.

## 1.4.0

### Playing and editing
- Option-click resets a control; Shift-drag moves it in fine steps; double-click types a value.
- Right-click a control: MIDI learn, forget, reset, or fix it against throws.
- Undo and Redo, and Find, in the preset menu.
- Help for the control under the pointer, at the foot of the window.
- Marks on the controls the mechanisms are moving, showing where they are now.
- Drag across A and B to morph between the two slots.
- CPU and short-term loudness (LUFS, ITU-R BS.1770) beside the master volume.
- Title menu: colours (now with a high-contrast scheme), voices (4 to 16), MPE, 2x oversampling, repeatable throws, throw within a folder, compact view, version.
- Window from 75% to 200%.

### Sound
- Finger: Lift, Warm-up. Body: Shell, Water, and four layers. Spindle: Bellows, Irregularity.
- Jacks: Lute stop and the coupled choirs. Comb: Tines and Bells as two layers.
- Panharmonicon: Speech, and the reed rank as trumpet, clarinet or oboe.
- Case: Sympathy, Spread, Equal loudness (ISO 226), Excite (side-chain input).
- Temperaments: Vallotti, Young, Pythagorean; Scala .scl and .kbm files; deviations per key.

### Mechanisms
- Barrels: Walzer (the Simrock dice table), Latch, Dice weight, Speed in turns a minute, Shift.
- MIDI button: drag the mechanisms' last 16 bars into the host.
- Ark: Kircher's tables (Syntagma I, Pinax I and II), four parts, Latin accent.
- Drone follows the lowest key; Orrery moves the sound, the finger or the body.
- Tempo sync for the pendulum, the orrery and the grains.
- Each start of playback begins the mechanisms' choices afresh from that bar.

### Presets
- 130 presets: the original 40 and 90 from 24 sound families, levelled in loudness.
- Saved throws are offered a Latin name.
