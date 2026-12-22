# Vibe Wizard for the M-VAVE FM-1

Vibe Wizard is a fork of [Charles Vestal's AMB-1](https://github.com/charlesvestal/fm1-amb). It uses the
stock AMB-1 sound engine, but replaces its eight stock pieces with a natural-language music wizard.
The stock parameter pages are still available for manual tweaks. It works on the FM-1 and in a
browser; no FM-1 is needed to try it.

1. **Choose a vibe:** Slow, Upbeat, Dreamy, Dark, Bright, Minimal, Airy or Driving. Music starts
   immediately; each choice gives a fresh, lightly randomized starting point.
2. **Shape your vibe:** choose actions such as *Make it darker/lighter*, *More/less drums*, *More/less
   bass*, *More/less bells*, *More/less space*, *Make it faster/slower*, *More/less movement*,
   *More/less pad*, or *More/less swing*. Choices are filtered at their limits and ordered around
   the current sound.
3. **Save:** give it a name. Up to 16 named vibes are kept in the device or browser. Reopen them from
   **Saved vibes**. Saving the same name to the current slot updates it; a new name makes a new slot
   if there is room. Duplicate names (case-insensitive) are rejected.

## Controls

| FM-1 | Action |
| --- | --- |
| SELECT / KNOB 1 / OCT− / OCT+ | Browse wizard choices; PRESETS opens Saved vibes and browses it |
| SEL | Choose a vibe, apply an action, or load a saved vibe; in parameters, return to the wizard |
| EDIT | Once a vibe is chosen, open the stock parameter pages; press again to return to the wizard |
| Keys 0–7 (F3–C4) | Directly choose/apply the first eight choices; on later pages, the next eight |
| HOME / ENV | Choose a new vibe / return to shaping the current one |
| GLO | Saved vibes |
| SAVE | Open the name editor; press again to confirm. A failed save never replaces the previous slot |
| Keys 0–25 in the name editor | Type A–Z; the last key (26) is space. SELECT + SEL types any printable character |
| REC | In the name editor: delete; otherwise: freeze/thaw the chord |
| PLAY | Rest/play the current creation; does nothing before choosing a vibe |
| MASTER | Volume |

The browser has equivalent buttons, plus a normal text field for naming. Browser audio starts after
selecting a vibe (required by browser autoplay rules); the device waits for a vibe too. The browser
and device have separate libraries. MIDI clock/start/stop and USB MIDI output use the stock engine;
MIDI notes on channel 1 still edit the scale.

In the parameter editor, the stock AMB-1 page buttons are active: **HOME** Garden, **ENV** Pad,
**ARP** Bells, **LFO** Bass, **SEQ** Pulse, **FX** Space and **GLO** Setup. Turn **SELECT** to
step through these pages; **KNOB 1–4** adjust their four values. Hold **HOME** and turn **SELECT**
to change tempo from any page. **ALGORITHM** changes the mode, **OCT− / OCT+** change bell octave,
and the keys toggle notes in the scale. **EDIT** or **SEL** returns to the wizard; **GLO** opens
Saved vibes again once back in the wizard. **SAVE** still opens the name editor from either screen.

## Parameter mapping

The [AMB-1 manual](https://charlesvestal.github.io/fm1-amb/manual/) is the source for the ranges and
sound behavior; a local reference is in [docs/MANUAL.md](docs/MANUAL.md). The wizard makes bounded,
relative changes (not fixed presets):

| Choice | Stock parameters |
| --- | --- |
| Darker / lighter | Pad brightness −/+14, bell tone +/−12, hats +/−10; at brightness <28 / >72, switch to Aeolian / Lydian if the scale is still its mode's default |
| More / less drums | Pulse level ±15 and hits ±12; from silence starts at level 20 / hits 25; below level 8 goes to silence |
| More / less bass | Bass level ±15 |
| More / less bells | Bell level ±15 and density ±12; from silence starts at 20/20; below level 8 goes to silence |
| More / less space | Echo ±15, reverb ±12, size ±10 |
| Faster / slower | Tempo ±8 BPM, 30–120 |
| More / less movement | Motion ±15, Evolve ±12, Drift ∓10 |
| More / less pad | Pad level ±15 |
| More / less swing | Swing ±20, 0–100 (straight 50% to 75%) |

The vibe seeds start from internal AMB-1 recipes, then set a mode, a characteristic tempo and layer
balance, and lightly jitter the root, tempo, pad, bells, bass, pulse, brightness, echo, reverb and
motion. The recipes are internal starting material, not exposed as default pieces. The same seed
produces the same parameters; successive selections use fresh seeds. Actions never change the
tempo outside 30–120 or other parameters outside their engine ranges. At a boundary, the unavailable
direction is hidden; both directions are shown when useful. The first displayed actions favor the
current sound, with opposite actions also available. The library and names are not a replacement
for a project backup; browser data is local to that browser.

## Build and test

Clone recursively: `git clone --recursive https://github.com/goldthorp/fm1-wizard.git`.
See [BUILDING.md](BUILDING.md) for the toolchain and installation instructions. The upstream
`amb.fwsc` filename and package identity are retained for compatibility with its tools.

```
sh tests/run_tests.sh
./build.sh                  # firmware package
./build.sh --host           # FM-1 simulator
./build.sh --web            # device emulator
sh web/app/build.sh         # standalone browser app
```

The stock sound engine and upstream code remain MPL-2.0; see [LICENSING.md](LICENSING.md).
M-VAVE and FM-1 are trademarks of their owners. Vibe Wizard is not affiliated with M-VAVE or Brian Eno.
