# Changelog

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
