# Switch8 Acceptance Checklist (owner ear tests, VoiceOver + Rack)

Restart Rack after install. All tests with a fresh module unless noted.

## Selection

- [ ] Selector knob speaks "Input 1" through "Input 8" in order; the live
      input matches the number and the jack position (both rows, 1–4 top,
      5–8 bottom).
- [ ] Previous/Next buttons step and wrap at both ends (8 → 1, 1 → 8).
- [ ] Select CV: unpatched, knob rules. Patched: 0 V = Input 1, 1 V =
      Input 2, … 7 V = Input 8, clamped beyond; the Selector knob speaks
      the effective input while CV drives it. Unpatch: knob position rules
      again.
- [ ] Trigger Advance: each pulse steps to the next input and wraps.
- [ ] Unpatched selected input outputs silence (0 V) — no auto-skip.

## Mute

- [ ] Mute switch silences the output; selection unchanged. Change
      selection while muted, unmute lands on the new source.
- [ ] Mute Gate: output muted only while the gate is at/above 1 V;
      releases immediately when it falls.
- [ ] Muted output is a clean 0 V for both audio and CV sources.

## Sound and CV behaviour

- [ ] Flicking between unlike audio sources is click-free (smoothing on).
- [ ] CV switching steps cleanly with no audible lag or smeared steps
      beyond the sub-millisecond smoothing.
- [ ] Two Switch8 units sharing one Select CV stay in lockstep (stereo
      gang test).

## Persistence

- [ ] Save a patch/preset with Input 6 selected and muted; reload: same
      selection, same mute, on this machine.
- [ ] Export config JSON, change the panel, import the JSON back:
      selection and mute restored. (Cross-machine: the same file opens
      portably — no paths or device names involved.)

## Spoken values and tab order

- [ ] Full tab walk in panel order: Selector, Previous, Next, Mute,
      Select CV, Trigger Advance, Mute Gate, Output, Inputs 1–8 — every
      name specific, no dead controls.
