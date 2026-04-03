# Lantern Depths Status

This tracks progress against [design/IMPLEMENTATION.md](/Users/phulin/Documents/Projects/gbdk/design/IMPLEMENTATION.md).

## Snapshot

- Current state: Phase 1 scaffolding is complete and the repo now has a modularized prototype plus build/test tooling.
- Current gameplay scope: one playable 2x2-room prototype in `src/main.c`.
- Current implementation focus: begin Phase 2 by replacing the remaining prototype room/world coordination with reusable room-system structures.

## Phase 1: Project Reset and Scaffolding

- [x] Design and implementation docs reviewed
- [x] Root-level status tracker added
- [x] First gameplay/world modules extracted from `src/main.c`
- [x] Shared render helpers extracted from `src/main.c`
- [x] Prototype room map data moved out of `src/tiles.h`
- [x] Room render cache and tile-selection policy moved into `src/render/`
- [x] Prototype walkability and body collision checks moved into `src/world/`
- [x] Prototype enemy/drop state and update logic moved into `src/actors/`
- [x] Player and pulse sprite selection/placement moved into `src/render/`
- [x] Sprite asset data moved out of `src/sprites.h`
- [x] Mutable player/checkpoint state moved into `src/gameplay/`
- [x] Switch and brazier room-scanning rules moved into `src/world/`
- [x] Bank 0 runtime loop isolated in `src/engine/`
- [x] `src/Makefile` updated to discover nested source files
- [x] MBC5 SRAM+battery build configured
- [x] Asset/test/romusage targets added

## Phase 2: Core Traversal and Room Framework

- [ ] Authored room format
- [ ] Reusable room loader
- [ ] Generic exits and transitions
- [ ] Generic actor slots and spawn tables
- [ ] Persistent world flags

## Phase 3: Player, Lantern, HUD, and Save Braziers

- [ ] Player module
- [ ] Lightmap renderer
- [ ] HUD/pause module
- [ ] Save/load format
- [ ] SRAM flow

## Phase 4: Combat and Enemies

- [ ] Shared enemy state machine
- [ ] Damage/knockback/drop pipeline
- [ ] Baseline enemy set
- [ ] Hazard systems

## Active Tasks

- Start Phase 2 room-framework work: reusable room metadata, exits, transitions, and persistent room flags.
- Replace prototype room arrays with authored room definitions and loaders.
- Generalize the remaining room-state arrays in `src/main.c` into reusable world/scene modules.
