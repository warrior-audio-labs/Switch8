# Switch8 — project notes

Accessible mono 1-of-8 selector switch (sound sources and modulation),
Warrior Audio Labs, slug `Switch8`. Design contract:
`Switch8_Design_Spec.md`; build phases: `Switch8_Implementation_Plan.md`;
owner ear tests: `Switch8_Acceptance_Checklist.md`.

Suite rules in the workspace root AGENTS.md apply in full (RackAccess
first, standard widgets only, creation order = panel order, real-unit
spoken values, append-only enums, completion sweeps before done).

Key decisions (2026-12-14): 1-of-8 selector (not summed gates), mono only
(gangable via shared Select CV), knob+Prev/Next+Select CV+Trigger Advance
sharing one selector state, latching Mute switch + momentary Mute Gate,
0.5 ms de-click smoothing always on, no auto-skip, wide panel with Inputs
1–8 across the bottom in two rows of four. No factory presets; state is
panel parameters only (cross-machine portable by construction) plus
context-menu Export/Import config JSON.
