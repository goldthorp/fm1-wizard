# Vibe Wizard

Vibe Wizard is a fork of AMB-1 for the M-VAVE FM-1. It keeps AMB-1's stock sound generation but
replaces its default pieces with a wizard and retains the stock parameter pages for manual editing. The original
[AMB-1 manual](https://charlesvestal.github.io/fm1-amb/manual/) explains the underlying instrument
in detail; the wizard's controls and mappings are below.

## 1. Choose a vibe

Power on and the screen says **Choose a vibe**. Nothing plays until you choose. Turn SELECT to
browse and press SEL to choose, or press one of the first eight keys, F3–C4, for the
corresponding choice: **Slow**, **Upbeat**, **Dreamy**, **Dark**, **Bright**, **Minimal**, **Airy**,
**Driving**. The music starts immediately. Choosing a vibe again gives a fresh, lightly randomized
result. MASTER controls the volume.

In the browser, click a vibe to start audio; browsers require a click to enable sound. The browser
and FM-1 each have their own library.

## 2. Shape your vibe

Turn SELECT to browse the available actions and press SEL to apply one. The first eight keys
directly apply the displayed group of eight actions; browse to later groups to reach the rest.
OCT− and OCT+ also move to the previous and next choice. ENV returns to this screen from elsewhere.
Press **EDIT** to open the stock AMB-1 parameter pages; it is separate from SEL and does not apply
the highlighted wizard choice. EDIT again, or SEL in the parameter editor, returns to the wizard.

| Action | What changes |
| --- | --- |
| Make it darker / lighter | Pad brightness, bell tone and hat tone; at strong extremes it can choose Aeolian / Lydian if the scale has not been customized |
| More / less drums | Pulse level and the number of Euclidean hits; less can turn the drums off |
| More / less bass | Bass level |
| More / less bells | Bell level and density; less can turn bells off |
| More / less space | Echo, reverb and size/feedback |
| Make it faster / slower | Tempo, 30–120 BPM |
| More / less movement | Motion, Evolve and chord Drift |
| More / less pad | The breathing pad's level |
| More / less swing | The delay on off sixteenths; 50% is straight and 75% is maximum |

Both directions are available when useful; a direction is hidden at its boundary. Actions that
favor the current state come first, but opposite choices are still available when they can change
the sound. The choices are relative: repeatedly applying one moves toward that direction and then
stops at its boundary. The stock engine continues to generate the notes, chords, loops and
rhythms; actions change its parameters, not its sound-generation code.

PLAY rests/starts the current vibe. REC freezes the current chord and lets the reverb ring; press
again to thaw. HOME returns to choosing a new vibe. PRESETS opens Saved vibes and can browse it.
MIDI clock, start and stop are still supported; MIDI notes on channel 1 toggle their pitch class
in the scale (the root stays, with at least three notes).

### Manual parameter editing

After choosing a vibe, press EDIT to open the stock Garden page. The page buttons work just as in
AMB-1: **HOME** Garden, **ENV** Pad, **ARP** Bells, **LFO** Bass, **SEQ** Pulse, **FX** Space and
**GLO** Setup. Turn SELECT to step through the pages, and KNOB 1–4 to set the four values shown.
Hold HOME and turn SELECT to change tempo from any page. ALGORITHM changes the mode and loads its
scale; the keys toggle their notes (the root stays and the scale keeps at least three notes).
OCT− / OCT+ change the bells' octave. The editor remembers the last page while you are there.
SAVE still opens the name editor, and EDIT or SEL returns to the wizard.

## 3. Save and recall

Press SAVE to name your vibe. On the FM-1, the first 26 keys type A–Z (F3 through F5); the last
key types space. Alternatively turn SELECT to any printable character and press SEL to add it.
REC deletes the last character. Press SAVE again to confirm. Names are 1–16 printable characters,
with no leading or trailing spaces; names are case-insensitive and must be unique. In the browser,
enter a name and press **Save vibe**.

Up to **16** named vibes fit. Saving under the current name replaces that vibe; a different name
creates a new slot when room remains. Saving a name already in another slot is refused. A flash
or browser-storage error is reported and does not replace the previous slot. The device and browser
do not synchronize. Browser data stays in the current browser and can be cleared by browser
settings; it is not a backup service.

From the wizard, press GLO to open **Saved vibes**, turn SELECT to browse, and press SEL to load. In the browser,
click **Saved vibes** and select a name. Loading starts the music. On power-up, the wizard still
asks for a vibe first; saved vibes are available from GLO.

## 4. Stock engine reference

The pad is four breathing voices (Rhodes or sung voices), with independent cycles. Bells are FM
voices in four loops of 13, 17, 23 and 29 beats. Bass glides between chord tones; the pulse is a
thump and two hats on Euclidean patterns of 16, 12 and 7 sixteenths. The effects are a tape echo,
a longer tape loop and a plate reverb. A slow tide and Evolve introduce movement and rests.

| Parameter | Range | Meaning |
| --- | --- | --- |
| Tempo | 30–120 BPM | Grid speed |
| Pad, bells, bass, pulse | 0–100 | Layer volume |
| Density | 0–100 | Notes in each bell loop (0–5) |
| Hits | 0–100 | Pulse pattern density; 0 is silent |
| Bright, bell tone, hats | 0–100 | Dark/round to bright/metallic/crisp |
| Echo, reverb | 0–100 | Send amounts |
| Size | 0–100 | Plate decay and echo feedback |
| Motion, Evolve | 0–100 | Slow variation and rests/changes |
| Drift | 0–100 | About 20 seconds to 5 minutes per chord |
| Swing | 0–100 | 50%–75% off-sixteenth delay |

For installation and recovery, see [BUILDING.md](../BUILDING.md) and the original
[AMB-1 manual](https://charlesvestal.github.io/fm1-amb/manual/). Installing other firmware is at
your own risk; the upstream web installer can restore M-VAVE's firmware.
