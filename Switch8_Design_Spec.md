# Switch8 — Design Spec

Version 1 design, co-designed with the owner on 2026-12-14 (questions one
at a time, prose recommendations first). Build contract.

## Identity

- Module name (spoken): **Switch8** (owner choice, 2026-12-14)
- Plugin slug: `Switch8` (no spaces)
- Brand: **Warrior Audio Labs**
- Tags: Utility
- A mono eight-way selector switch for sound sources and modulation:
  eight inputs, one live at a time, flick between them, mute the current
  selection. Two units side by side sharing one Select CV act as a stereo
  switch.

## Core behaviour (owner decisions)

- **1-of-8 selector:** exactly one input passes to the output at a time.
  No summing (that is a mixer’s job — FD16/Crossfire already cover it).
- **Mono throughout:** eight mono inputs, one mono output. Identical
  behaviour for audio and CV; no Audio/CV mode switch.
- **No auto-skip:** selector positions always match jack positions. An
  unpatched selected input outputs 0 V and works as a deliberate rest.
- **De-click smoothing:** selector changes are instant, but the output
  passes through a fixed ~0.5 ms one-pole smoothing (always on, no control)
  to remove switching clicks on audio with negligible CV smear.

## Selection control

One shared selector state (internal index 0–7), driven three ways:

- **Selector knob** (panel, snapped 1–8). Custom quantity speaks the
  *effective* selection (“Input N”) including while Select CV is patched.
- **Previous / Next buttons** (momentary, wrap around at both ends).
- **Trigger Advance input:** each rising edge advances to the next input,
  wrapping from 8 to 1.
- **Select CV input:** while patched, sets the selection absolutely —
  0 V = Input 1, each additional volt one input up (+1 V per input),
  clamped to Inputs 1–8, rounded to nearest. While patched it overrides
  the knob/buttons/trigger (which adjust the knob’s base position so
  unpatching resumes predictably from the knob value).

## Mute

- **Mute switch** (panel, latching CKSS): while On, output is 0 V.
- **Mute Gate input:** while ≥ 1 V, output is muted (momentary).
- Muting silences only the output; the selection itself never moves, and
  the selection can be changed while muted (silent flicking, unmute onto
  the new source). Output is a clean 0 V while muted for audio and CV.

## Controls (panel creation = tab order)

1. **Selector** — snap knob 1–8, default 1. Spoken: effective “Input N”.
2. **Previous input** — momentary button.
3. **Next input** — momentary button.
4. **Mute** — CKSS Off/On, default Off.
5. **Select CV Input** jack — 0 V = Input 1 … +7 V = Input 8, clamped.
6. **Trigger Advance Input** jack — rising edge steps to next input.
7. **Mute Gate Input** jack — ≥1 V mutes while held.
8. **Output** jack — mono output (selected input, smoothed, or 0 V muted).
9. **Input 1 … Input 8** jacks — sources, left-to-right in two rows of four
   (1–4 top row, 5–8 bottom row), matching selector numbers.

## Panel

- Wide panel, 18 HP class (90 mm × 128.5 mm, 266 × 380 px), standard height.
- Top row (y≈52): Selector knob, Previous/Next buttons, Mute switch.
- Middle row (y≈140): Select CV, Trigger Advance, Mute Gate inputs; Output
  at the right end.
- Input rows (y≈235 and y≈320): Inputs 1–4, then 5–8, pitch 65 px.
- Creation order equals panel order (top-to-bottom, left-to-right in each
  row); every configured control must be read in `process()` (dead-control
  audit gate); SVG generated from final coordinates with a label above
  every control; scripted bounds/duplicate/overlap check before packaging.
- Standard widgets only (RoundBlackSnapKnob, VCVButton, CKSS, PJ301MPort);
  spoken names specific; values in real units (input numbers, volts implied
  by CV convention documented in the manual section of the README).

## Persistence and presets (owner decisions, 2026-12-14)

- **No factory presets.** Defaults are the module’s natural state.
- **Cross-machine portability by construction:** all state is panel
  parameters (selector, mute), saved by Rack in patches/presets that travel
  unchanged between machines. No file paths, device names, or
  machine-specific state exist in the module.
- **Export/Import config JSON** in the context menu (suite pattern, cf.
  Librarian Legend) for saving/sharing/backing up a setup as a plain file.

## Out of scope for v1

Per-input enables, sums/mixes, stereo pairs on one panel, renamable inputs,
MIDI control. (MIDI-Map/ConFlyp can map the selector knob and buttons like
any Rack parameter.)

## Acceptance (by ear, RackAccess)

1. Selector knob speaks Inputs 1–8 in order; Prev/Next wrap at both ends.
2. Select CV: 0 V → Input 1, 1 V → Input 2, …, 7 V → Input 8, clamped;
   effective selection spoken while patched; unpatch returns to knob base.
3. Trigger Advance steps and wraps; works rhythmically from a sequencer.
4. Mute switch silences output without moving selection; re-select while
   muted, unmute lands on the new source. Mute Gate chops while held.
5. Audio switching between unlike sources is click-free (smoothing); CV
   switching steps cleanly with no audible lag.
6. Unpatched selected input outputs 0 V; selection numbers match jacks.
7. Two units sharing one Select CV switch in lockstep (stereo gang test).
8. Full tab walk in panel order, every name specific, no dead controls;
   panel audit clean before packaging.
9. Preset saved on this machine loads identically on a second machine
   (or via Export/Import JSON round-trip).
