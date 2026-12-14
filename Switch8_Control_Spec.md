# Switch8 Control Spec (frozen build contract)

Frozen 2026-12-14. Implements `Switch8_Design_Spec.md`; builder details
here are fixed unless the owner changes them. Plugin version must meet the
VCV Rack manifest requirement (MAJOR matches Rack ABI major, currently 2;
manifests use 2.0.0) — see suite AGENTS.md packaging gate.

## Frozen parameter IDs (creation = panel order)

| ID | Widget | Name (spoken) | Range / encoding | Default |
|---|---|---|---|---|
| SELECTOR_PARAM | RoundBlackSnapKnob, snap enabled | "Selector" (quantity speaks effective "Input N") | 0–7 internal index | 0 (Input 1) |
| PREVIOUS_PARAM | VCVButton | "Previous input" | momentary | — |
| NEXT_PARAM | VCVButton | "Next input" | momentary | — |
| MUTE_PARAM | CKSS | "Mute" {Off, On} | 0–1 | 0 (Off) |

PARAMS_LEN = 4.

## Frozen input IDs (creation order)

| ID | Name | Behaviour |
|---|---|---|
| SELECT_CV_INPUT | "Select CV Input" | while connected, absolute index = clamp(round(sanitised volts), 0, 7); 0 V = Input 1, +1 V per input up |
| TRIGGER_ADVANCE_INPUT | "Trigger Advance Input" | rising edge (SchmittTrigger default thresholds) steps selector +1, wrapping 8→1 |
| MUTE_GATE_INPUT | "Mute Gate Input" | muted while ≥ 1 V |
| INPUT_1 … INPUT_8 (ENUMS base INPUT_1) | "Input 1" … "Input 8" | mono source inputs |

INPUTS_LEN = 11.

## Frozen output ID

| ID | Name |
|---|---|
| OUTPUT | "Output" (mono) |

OUTPUTS_LEN = 1. LIGHTS_LEN = 0 (no lights in v1).

## Selector state rules (exact)

- `knobIndex` = SELECTOR_PARAM value, snapped integer 0–7.
- `cvIndex` (only while SELECT_CV connected) = clamp((int)round(sanitise(cv)), 0, 7).
- Effective index = cvIndex if connected, else knobIndex.
- Previous/Next buttons and Trigger Advance edges adjust **knobIndex**
  ±1 with wrap (0↔7), and write it back to SELECTOR_PARAM. While Select
  CV is patched those adjustments have no audible effect until unpatched
  (CV stays absolute) — intentional and documented.
- Selector quantity `getDisplayValueString()` returns `Input <eff+1>`
  using the effective index (CV included), so VoiceOver always speaks the
  live selection. `setDisplayValueString` parses the first integer/float,
  clamps 1–8, sets knobIndex = value−1; garbage-safe (parseFirstFloat
  pattern).
- No auto-skip: an unpatched selected input contributes 0 V.

## Mute rules (exact)

- muted = (MUTE_PARAM > 0.5) || (Mute Gate connected && volts ≥ 1.0).
- While muted, target = 0 V regardless of selection; selection may still
  change (silent flicking).

## Output smoothing (exact)

- One-pole toward target every sample:
  `c = 1 - exp(-1 / (0.0005 * sampleRate))` (≈0.5 ms), state sanitised,
  output clamped ±10 V. Always on, no control.

## Panel coordinates (px, panel 266 × 380; SVG 90 mm × 128.5 mm)

| Widget | Centre |
|---|---|
| Selector | (45, 52) |
| Previous input | (110, 52) |
| Next input | (155, 52) |
| Mute | (220, 52) |
| Select CV Input | (45, 140) |
| Trigger Advance Input | (110, 140) |
| Mute Gate Input | (175, 140) |
| Output | (235, 140) |
| Input 1–4 | (40,235) (105,235) (170,235) (235,235) |
| Input 5–8 | (40,320) (105,320) (170,320) (235,320) |

Creation order: Selector, Previous, Next, Mute, Select CV, Trigger
Advance, Mute Gate, Output, Input 1…8 (monotonic top-to-bottom,
left-to-right per row). Screws at four box corners from `box.size`.

## Reset behaviour

Rack's default `onReset()` restores parameter defaults (Input 1, unmuted);
the builder additionally zeroes the smoothing state in `onReset()`.

## Export/Import JSON schema (context menu)

```json
{ "selector": <int 0-7>, "mute": <bool> }
```

- Export writes exactly these two keys (suggested filename
  `switch8-config.json`) via osdialog save dialog.
- Import reads the file, validates types/ranges (selector integer
  0–7, mute boolean), ignores unknown keys, applies atomically; invalid
  files leave the module unchanged. No status parameter exists in v1;
  the file dialogs themselves are the feedback.
- All other state is panel parameters (Rack patch/preset persistence);
  no absolute paths, device names, or machine-specific data anywhere.

## Manifest

- slug `Switch8`, name `Switch8`, version `2.0.0`, brand/author
  Warrior Audio Labs, licence GPL-3.0-or-later, one module slug
  `Switch8`, tags ["Utility"].
