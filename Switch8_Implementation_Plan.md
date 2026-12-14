# Switch8 — Implementation Plan

Build plan for `Switch8_Design_Spec.md` (owner co-designed 2026-12-14).
Single-file C++ module, suite scaffold pattern (Supercolour/Distortion).
Build only on owner go-ahead; compile, sweeps, packaging, hash-verified
install, and owner ear tests at the end.

## Phase 1 — Scaffold and frozen enums

- Project folder `Switch8/` with `src/`, `res/`, suite Makefile,
  `plugin.json` (Warrior Audio Labs, slug `Switch8`, version 2.0.0,
  Utility tag), `plugin.hpp/cpp` registering `modelSwitch8`.
- Param enum frozen in panel creation order:
  SELECT, PREV (button), NEXT (button), MUTE (switch);
  Input enum: SELECT_CV, TRIG_ADVANCE, MUTE_GATE, OUTPUT is OutputId,
  INPUT_1..8.
  Exact names: "Selector" (quantity speaks "Input N"), "Previous input",
  "Next input", "Mute", "Select CV Input", "Trigger Advance Input",
  "Mute Gate Input", "Output", "Input 1".."Input 8".
- Every configured control read in `process()` (dead-control audit gate).

## Phase 2 — Selector logic and DSP

- Internal state: knobIndex (param), button/trigger edge detectors
  (SchmittTrigger), smoothing state.
- Effective index per sample: if Select CV connected, clamp(round(cv),
  0, 7); else knobIndex. Prev/Next buttons and Trigger Advance adjust
  knobIndex (wrapping), and write it back to the SELECT param so knob
  speech and unpatched resume agree.
- Muted = MUTE param On OR Mute Gate ≥ 1 V. Target = muted ? 0 :
  sanitised voltage of selected input (0 if unpatched).
- Output smoothing: one-pole with coeff from 0.5 ms at engine sample
  rate: `c = 1 - exp(-1 / (0.0005 * sr))`, applied every sample.
- Selector quantity (custom ParamQuantity, Supercolour pattern) speaks
  effective "Input N" including while CV drives; setDisplayValueString
  parses first integer 1–8.

## Phase 3 — Panel, artwork, audit

- Panel 266 × 380 px (90 mm × 128.5 mm SVG, mm units, Distortion pattern).
- Coordinates (px): title y14; row1 y52: Selector x45 (RoundBlackSnapKnob),
  Prev x110 (VCVButton), Next x155 (VCVButton), Mute x220 (CKSS);
  row2 y140: Select CV x45, Trigger Advance x110, Mute Gate x175,
  Output x235 (PJ301MPort; output is an output port, same jack style);
  row3 y235: Inputs 1–4 at x40/105/170/235; row4 y320: Inputs 5–8 same x.
- Screws at box corners sized from box.size.
- SVG generated from final coordinates (python): dark panel, title,
  label above every control matching spoken names.
- Scripted audit gate: bounds, duplicates, overlaps (radii knobs 14,
  switches/buttons 11, jacks 11), monotonic creation order, label
  correspondence, dead-control scan (every ParamId/InputId referenced
  outside enum/config/widget).

## Phase 4 — Export/Import JSON (context menu)

- Menu items: Export config…, Import config… (osdialog JSON file save/
  open, Librarian Legend pattern), writing selector index + mute only.
- Import validates ranges (index 0–7, mute 0/1); garbage-safe.
- No other module JSON (all state is params; Rack presets cover the rest).

## Phase 5 — Verification, packaging

- Clean build; panel audit green; Rack Scanner source mode (expect no
  findings on new controls).
- Standalone logic spot-checks (python replicas): CV mapping 0–7 V +
  clamp, wrap behaviour, mute truth table, smoothing coefficient at
  44.1/48/96 kHz.
- Completion sweeps per suite AGENTS.md; package plain-named
  `Switch8-mac-arm64.vcvplugin` to test builds, clean-install with
  SHA-256 verification; GitHub publish in the batch flow when the owner
  supplies the description text.
