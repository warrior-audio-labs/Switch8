# Switch8

This is the Switch8, An eight-way switch plugin for VCV rack. It allows you to plug in two chains of audio, two drum voices for example, and flick between them manually to a/b them in context. Plug in your two chains to the input, connect the output of the switch to a mixer or VCA and then flick between them manually. You can also do this via CV Inputs. You can also mute whichever source is currently selected, either with the panel switch or with a gate input that silences the output while it is held. Switch8 is mono throughout, but two units side by side sharing the same Select CV will switch in lockstep, acting as a stereo switch if you need one. I made this because I needed to A/B some patches I was designing for my live set. This module is 100% compatible with rack access and should be fully usable to blind users using screen readers. It was vibe coded with AI, open code specifically. I am not a software developer and I do not claim to be one. If you are a user, feel free to enjoy this plugin and submit any bug reports or errors that you find. And if you are a developer and feel that you can meaningfully contribute to this project, then please feel free to submit your contributions for review.

An accessible mono eight-way selector switch for VCV Rack, built
RackAccess-first. Eight mono inputs feed one mono output; the Selector knob,
Previous/Next buttons, a Select CV input (0 V = Input 1 … 7 V = Input 8),
and a Trigger Advance input all flick between sources, a latching Mute
switch and momentary Mute Gate input silence the current selection without
moving it, and short de-click smoothing keeps audio switching click-free.
Two units sharing one Select CV switch in lockstep for stereo sources.

## Using Switch8 with VoiceOver and RackAccess

Tab order follows the panel:

1. **Selector** — snapped knob speaking the effective selection (“Input 1” …
   “Input 8”), including while Select CV drives it.
2. **Previous input** / **Next input** — momentary buttons, wrapping at both
   ends.
3. **Mute** — latching Off/On switch; silences the output while the
   selection stays put (change selection while muted, unmute onto the new
   source).
4. **Select CV Input** — 0 V = Input 1, +1 V per input, clamped; while
   patched it sets the selection absolutely.
5. **Trigger Advance Input** — each pulse steps to the next input, wrapping.
6. **Mute Gate Input** — output muted while the gate is at or above 1 V.
7. **Output** — mono output (selected input through de-click smoothing, or
   0 V while muted).
8. **Input 1–8** — mono sources across the bottom two rows (1–4 top row,
   5–8 bottom row), numbered to match the Selector speech. An unpatched
   selected input outputs silence (0 V) — no auto-skip.

Switching is instant with a fixed ~0.5 ms output smoothing, so audio
flicking is click-free while CV steps stay clean. No factory presets ship;
the panel state (selection and mute) is all Switch8 stores, and it travels
between machines in Rack patch/preset files unchanged. The context menu
also offers Export/Import config JSON for saving or sharing a setup as a
plain file.

## Controls reference

| Control | Range | Default | Spoken value |
|---|---|---|---|
| Selector | Input 1–8 (0–7 internal) | Input 1 | effective “Input N”, including CV |
| Previous / Next input | momentary buttons | — | step with wrap |
| Mute | Off / On (latching) | Off | On/Off |
| Select CV Input | 0–7 V effective | — | sets Input 1–8 |
| Trigger Advance Input | pulse | — | steps to next input |
| Mute Gate Input | gate ≥1 V | — | mutes while held |

## Ports

| Port | Type | Notes |
|---|---|---|
| Input 1–8 | audio/CV in (mono) | sources, one live at a time |
| Select CV Input | CV in | absolute selection, 1 V per input |
| Trigger Advance Input | CV in | rising edge steps selection |
| Mute Gate Input | CV in | momentary mute while ≥1 V |
| Output | audio/CV out (mono) | selected input, smoothed, or 0 V muted |

## Building from source

Requirements: [VCV Rack](https://vcvrack.com/) 2.x and the
[Rack SDK](https://vcvrack.com/downloads/) for your platform, plus GNU Make and a
C++11 compiler. This plugin has no extra dependencies.

```
export RACK_DIR=/path/to/Rack-SDK
make            # build plugin.dylib / plugin.dll / plugin.so
make dist       # create dist/Switch8-<version>-<os>-<cpu>.vcvplugin
make install    # build and install into your Rack user plugins folder
```

On Windows, build inside MSYS2 (mingw64 shell) with the Windows Rack SDK.
GitHub Actions builds all four packages (macOS x64 and ARM64, Windows x64,
Linux x64) on every push; pushing a tag such as `v2.0.0` publishes them as a
GitHub Release (the tag must match the version in `plugin.json` — the MAJOR
version must match the Rack ABI major, currently 2).

## Installation

Manual install: unzip the `.vcvplugin` package into Rack’s user plugins folder
(`Documents/Rack2/plugins-mac-arm64/` on macOS ARM64, `plugins-win-x64/` on
Windows, `plugins-lin-x64/` on Linux), then restart Rack. Or use `make install`
when building from source.

## Licence

Switch8 is free software under the **GNU General Public License v3.0 or
later** (see the `LICENSE` file). Original implementation; no third-party code
or content is included.
