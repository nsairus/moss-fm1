# Understory

A foley drum machine for organic house, for the **M-VAVE FM-1**. 11 tracks (kick, thud, snap, wood, paper, cloth, motion, shake, water, glass, metal), 16 steps a bar, up to 4 bars, 152 sounds, 54 presets plus an empty one it starts on, 16 slots, 16 effects to play live, echo, reverb. The kicks are synthesized; everything else is foley, some of it layered with recorded hand percussion (conga, cajon, frame drum, bongo, claps, shakers). Background noise (rain, vinyl, forest, sea) is off until you press ARP. Sixteen landscapes move with the hits.

**Status: beta.** Version 0.9.1 has been installed and played on an FM-1 by its maker. Understory doesn't read other firmwares' projects and may overwrite them: back up first.

## Sounds

`sounds/` holds 152 files: 8 kicks, 12 for each track, then 24 more claps, woods and other foley; ALGO shows them right after the other sounds of their track. 35 are synthesized for Understory by `tools/synth_sounds.py`: the 8 kicks and 27 modelled foley hits. The other 117 are real recordings under CC0 1.0 (public domain). Every foley hit starts on its attack; most are short, some have a longer tail. You can share this repository and the built firmware. [sounds/CREDITS.md](sounds/CREDITS.md) lists who recorded what.

To use your own, replace WAV files in `sounds/`, keep `sounds/map.json` in step and run `python3 tools/make_sounds.py` (needs numpy and scipy). Share the result only if your samples' licence allows it.

## Live effects

Hold FX and press white keys 1 to 16, or press FX twice to keep the white keys on effects (FX again goes back to steps).

1 Repeat 1/8 · 2 Repeat 1/16 · 3 Repeat 1/32 · 4 Roll · 5 Reverse · 6 Half speed · 7 Tape stop · 8 Low pass · 9 High pass · 10 Radio · 11 Crush · 12 Gate · 13 Echo · 14 Space · 15 Flanger · 16 No kick

1 to 7 change time, so the last one pressed wins. The others add up. K1-K4 set depth, speed, color and mix. SEL + key locks an effect on, when the white keys are on effects.

## Build it from a Mac

1. Unzip, then in GitHub Desktop: File > Add Local Repository, choose this folder, click "create a repository", then "Publish repository". (GitHub's web page takes at most 100 files at a time and hides `.github`, so the app is easier.)
2. Open the **Actions** tab. "Build Understory" starts by itself.
3. When it is green, download the `understory-firmware` artifact. It contains `understory.fwsc`.

If a step is red, don't install anything: its log says what to fix.

## Install the file you built

The hub installs only firmwares it lists. For your own `understory.fwsc` use [M-Flasher](https://jvitkauskas.github.io/m-apps/flasher/guide/): DOWNLOAD MODE, BACKUP FULL FLASH, then FLASH FIRMWARE.

## Before you install

- FM-1 only. Never on an SMK-37 or another model.
- Back up your projects and sounds: changing firmware can erase them.
- Charge the battery fully and don't unplug the cable while it writes.
- Read the rescue page first: https://thefirmwarehub.com/tools/rescue/
- This is unofficial firmware, installed at your own risk.

## Controls

| Control | What it does |
| --- | --- |
| Black keys | Play and select a track |
| White keys | Turn the 16 steps on and off |
| Hold a step + K1-K4 | Force, chance, repeat, pitch of that step |
| PRESET / SEL + PRESET | Whole preset / sounds only |
| ALGO | The track's sound |
| SELECT | Tempo |
| EDIT, ENV, FX, LFO, GLO | K1-K4 page: Sound, Feel, Space, Noise, Time |
| HOME, then HOME again | Cinema: the landscape fills the screen (HOME goes back) |
| FX held + white | Live effects 1-16 |
| ARP | Background noise on / off. When on, K1-K4 set type, amount, tone and pump. The level stays constant: the kick, the live effects and preset changes do not move it. PUMP (0 by default) lets the kick duck it |
| REC | Record hits while playing |
| SEQ / SEQ + white 1-4 | Next bar / number of bars |
| SAVE / SAVE + white | Save / save to slot 1-16 |
| SEL + white | Load a slot |
| SEL + black | Mute |
| SEL + REC / SEL + HOME | Clear the track / undo |
| OCT- OCT+ | Shift the pattern by a step |

USB MIDI: hits go out on channel 10, notes 36-46. The same notes in play the tracks. It follows external Start, Stop and clock.

## Folders

`app/` firmware, `sim/` test bench, `sounds/` sounds and credits, `tools/` sound and font tools, `web/` playable page

## Licence

Code: GPL-3.0-or-later (see LICENSE). Sounds in `sounds/`: CC0 1.0. Barlow font: SIL OFL 1.1. A built package also contains fm1-base and felucca-bsp (MPL-2.0) and JieLi SDK files (Apache-2.0).
