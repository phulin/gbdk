# LANTERN DEPTHS — Implementation Plan

## Goal

Turn the current prototype into a full Game Boy production codebase that can ship the complete game described in the design documents: hub area, five strata, full lantern mechanics, bosses, save data, audio, endings, and QA coverage.

This plan is grounded in:

- `design/DESIGN.md`
- `design/MECHANICS.md`
- `design/WORLD.md`
- `design/PROGRESSION.md`
- `design/STORY.md`
- `design/ART.md`
- `design/AUDIO.md`
- `src/main.c`
- local GBDK docs in `docs/pages/`

## Current State

The existing game code is a useful prototype, but it is not a scalable base for the full game:

- Runtime logic is concentrated in `src/main.c`.
- Art, tiles, and room maps are hardcoded in headers.
- The build does not yet support autobanking, generated assets, save data configuration, or test targets.
- Room logic is hardcoded for a tiny 2x2 layout rather than a content-driven world.

The implementation should therefore proceed as a controlled rewrite into a modular, bank-aware game architecture.

## Technical Direction

### Cartridge and memory strategy

- Use `MBC5 + SRAM + battery`, not MBC1.
- Use GBDK autobanking for most content banks.
- Keep Bank 0 reserved for code that must always be callable: boot, main loop, input, scene dispatch, IRQ/VBlank code, core rendering coordination, save entrypoints, and bank-safe wrappers.
- Put world data, per-stratum content, dialogue, music, and bosses into switchable banks.
- Reserve SRAM for:
  - 2 save slots
  - options/settings
  - lightweight debug/test markers if needed

### Engine model

The game should be built as a room-based engine with optional scrolling transitions, not a single giant continuous map in RAM.

Core runtime model:

- One active scene at a time: title, gameplay, dialogue, pause, cutscene, ending.
- One active room at a time, with a small set of adjacent-room metadata for transitions.
- A fixed-capacity actor table for enemies, hazards, projectiles, pickups, and scripted entities.
- A per-room light buffer in WRAM, rebuilt each frame from static light sources plus lantern effects.
- World state stored as flags and compact room state rather than mutated room maps in RAM.

## Target Codebase Structure

Recommended structure:

```text
src/
  main.c
  platform/
    hw.h
    hw.c
    interrupts.c
    banks.c
    save.c
  engine/
    game.h
    game.c
    scene.h
    scene.c
    input.h
    input.c
    camera.h
    camera.c
    rng.h
    rng.c
    timer.h
    timer.c
    debug.h
    debug.c
  render/
    bg.h
    bg.c
    lightmap.h
    lightmap.c
    metasprite.h
    metasprite.c
    hud.h
    hud.c
    window.h
    window.c
    transitions.h
    transitions.c
  world/
    world.h
    world.c
    room.h
    room.c
    room_loader.c
    collision.c
    exits.c
    triggers.c
    puzzle_state.c
    world_flags.h
  actors/
    actor.h
    actor.c
    player.h
    player.c
    enemy.h
    enemy.c
    boss.h
    boss.c
    projectile.c
    pickup.c
    npc.c
  gameplay/
    lantern.h
    lantern.c
    combat.h
    combat.c
    items.h
    items.c
    inventory.h
    inventory.c
    health.h
    health.c
    oil.h
    oil.c
    interaction.h
    interaction.c
  ui/
    dialogue.h
    dialogue.c
    pause_menu.c
    title.c
    ending.c
  audio/
    audio.h
    audio.c
    music_router.c
    sfx.c
    huge_driver/
  content/
    data_ids.h
    stratum0_hub/
    stratum1_wick/
    stratum2_drowned/
    stratum3_fungal/
    stratum4_ash/
    stratum5_pale/
    shared/
  assets/
    generated/
      tiles/
      sprites/
      maps/
      ui/
      audio/
  tools/
    build_assets.sh
    export_rooms.py
    validate_rooms.py
    validate_banks.sh
    test/
      smoke_routes.py
      screenshot_specs.py
      save_tests.py
```

### Ownership by layer

- `platform/`: hardware access, interrupts, ROM/SRAM banking wrappers.
- `engine/`: game loop, scene switching, frame timing, debug toggles.
- `render/`: all tile, sprite, HUD, lightmap, and transition rendering.
- `world/`: room loading, exits, triggers, room metadata, persistent world flags.
- `actors/`: actor table and behavior dispatch.
- `gameplay/`: lantern rules, combat rules, items, damage, economy.
- `ui/`: title, pause, dialogue, ending flows.
- `audio/`: hUGEDriver integration, SFX routing, oil-reactive music logic.
- `content/`: room definitions, enemy spawns, puzzle metadata, dialogue scripts, boss parameters.
- `assets/generated/`: only generated output checked into source if the team wants deterministic builds.

## Data Format Plan

### Room definition

Each room should compile into a compact struct with:

- room ID
- tileset ID
- collision map ID
- metatile map ID
- exit table
- static light source table
- enemy spawn table
- pickup table
- trigger table
- script IDs for enter/clear/interact events
- room flags:
  - dark room
  - water room
  - heat room
  - inverted room
  - boss room
  - scrolling room

### World state

Persistent world data should be flag-based:

- restored seals
- acquired items and abilities
- unlocked elevators/shortcuts
- opened secrets
- bought shop inventory
- read lore tablets
- boss defeated flags
- ending reached

Transient room state should be reconstructed from canonical definitions plus persistent flags.

### Dialogue and scripting

Use a compact command stream rather than handwritten branching code per scene. Minimum command set:

- show text
- wait for input
- set flag
- branch on flag
- give item
- play SFX/music
- start cutscene action
- warp room
- start boss
- choose ending branch

## Asset Pipeline Plan

### Graphics

- Author art in external tools, export PNGs, convert with `png2asset`.
- Build 16x16 metatiles and collision metadata from authored tilemaps.
- Keep shared UI/common tiles separate from stratum-specific tilesets.
- Create explicit budgets for:
  - BG tiles per stratum
  - sprite tiles per enemy set
  - boss sprite allocations
  - HUD/window tile usage

### Rooms and maps

- Store source room layouts in a higher-level editable format.
- Add `tools/export_rooms.py` to emit:
  - metatile data
  - collision maps
  - exit metadata
  - light-source tables
  - trigger tables
  - validation reports

### Audio

- Use hUGEDriver.
- Treat music data as content banks.
- Implement runtime hooks for:
  - oil-level channel suppression
  - boss phase switching on bar boundaries
  - Stratum 5 corruption variants

## Engine Milestones

### Phase 1: Project reset and scaffolding

Goals:

- Replace the current one-file architecture with the target module layout.
- Upgrade the build to support autobanking and content generation.
- Establish a clean Bank 0 core loop.

Tasks:

- Split `src/main.c` into engine, world, render, and gameplay modules.
- Add `Makefile` targets for:
  - `all`
  - `clean`
  - `assets`
  - `run`
  - `test-smoke`
  - `test-screens`
  - `romusage`
- Configure MBC5 SRAM+battery build flags.
- Add bank validation and ROM usage reporting.
- Preserve the existing prototype as a temporary reference scene only if it helps migration.

Exit criteria:

- The game boots through the new architecture.
- One placeholder gameplay room runs through the new loop.
- ROM builds cleanly with bank reporting enabled.

### Phase 2: Core traversal and room framework

Goals:

- Build the reusable world/room system before implementing most content.

Tasks:

- Implement room loading from data.
- Implement collision, exits, and room transitions.
- Implement scrolling or stepped transitions for double rooms where needed.
- Implement spawn tables and a generic actor slot system.
- Implement static room light sources.

Exit criteria:

- Hub and at least 6 sample rooms load from authored data.
- Room transitions, hazards, and persistent flags work.

### Phase 3: Player, lantern, HUD, and save braziers

Goals:

- Finish the minimum exploration loop.

Tasks:

- Player movement, facing, pushback, invulnerability, death/recovery.
- Lantern modes, oil drain, pulse, and intensity handling.
- Lightmap rebuild and palette application.
- HUD, pause menu shell, and brazier interaction.
- Save/load format and SRAM write/read flow.

Exit criteria:

- Player can traverse authored rooms, consume/recover oil, save, die, reload, and continue.

### Phase 4: Core combat and baseline enemies

Goals:

- Reach a stable vertical slice combat loop.

Tasks:

- General enemy state machine.
- Hitboxes, damage, drops, knockback, stun, death.
- Implement first enemy set:
  - Shadow Mite
  - Wick Wraith
  - Drowner
  - Glass Shade
- Implement environmental hazards:
  - water slow
  - dark zones
  - ember vents

Exit criteria:

- At least two strata worth of enemy behaviors are playable and tunable.

### Phase 5: Puzzle framework and key items

Goals:

- Build reusable puzzle systems instead of one-off room hacks.

Tasks:

- Beam-routing system
- mirror/reflection logic
- timed torch chains
- shadow-position checks
- moth-lure entity behavior
- anchor-chain traversal
- smoke blocking zones
- hidden-door reveal system

Exit criteria:

- Each puzzle family has at least one fully shippable representative room.

### Phase 6: Hub, progression loop, and inventory

Goals:

- Make the game structurally playable from start through midgame.

Tasks:

- Ashenwick NPC interactions
- shop logic and Cinder Coin economy
- item inventory and equip flow
- shortcut/elevator unlocks
- lantern intensity upgrades
- optional upgrades and secrets framework

Exit criteria:

- A player can start in Ashenwick, descend, earn upgrades, return, shop, save, and backtrack coherently.

### Phase 7: Boss framework and first full vertical slice

Goals:

- Prove the full game loop end-to-end on one stratum.

Tasks:

- Boss scene framework
- boss intro/outro scripting
- boss HUD
- seal-restoration sequence
- implement The Snuffer
- ship full Ashenwick + Stratum 1 slice

Exit criteria:

- New player can complete tutorial, clear Stratum 1, restore the first seal, save, and revisit the hub.

### Phase 8: Strata 2 and 3 production

Goals:

- Build the middle game and validate content throughput.

Tasks:

- Water interaction and ripple-light behavior
- fungal reactive systems
- implement Stratum 2 and 3 enemies
- implement The Congregation and The Heartcap
- add Old Sable journal discovery and narrative midpoint

Exit criteria:

- Playable game from opening through Stratum 3.

### Phase 9: Stratum 4, Sable Lens, and late-game systems

Goals:

- Finish late-game mechanics before the inversion layer.

Tasks:

- heat/oil acceleration logic
- ember vent risk/reward rules
- unstable ground
- implement Stratum 4 enemies
- Sable reunion sequence
- Sable Lens mechanic
- implement The Crucible

Exit criteria:

- Full late-game loop works without placeholder mechanics.

### Phase 10: Stratum 5 inversion and finale

Goals:

- Implement the most specialized systems last, on top of a stable engine.

Tasks:

- palette inversion mode
- shifting-room connection logic
- Hollow Wren behavior
- Pale Echo encounter framework
- final chamber scripting
- The Pale phase 1 and phase 2
- ending choice flow and credits

Exit criteria:

- Game is completable with both endings.

### Phase 11: Audio production pass

Goals:

- Integrate the full audio design once scene pacing is stable.

Tasks:

- hUGEDriver integration
- track routing by area/boss/state
- SFX priority handling
- oil-reactive music thinning
- Stratum 5 corruption implementation

Exit criteria:

- Full soundtrack and critical SFX are in-game and synchronized with state changes.

### Phase 12: Content completion and optimization

Goals:

- Finish the remaining authored rooms and fit the cartridge budget.

Tasks:

- complete all rooms, secrets, tablets, NPC text, endings
- trim tile and sprite budgets
- move oversized content across banks
- reduce Bank 0 pressure
- add compression where needed for maps/text

Exit criteria:

- All shippable content exists and the ROM/SRAM budgets are within target.

### Phase 13: QA, tuning, and release hardening

Goals:

- Convert a complete build into a reliable one.

Tasks:

- fix softlocks and progression leaks
- tune oil, enemy damage, shop economy, and boss windows
- stabilize save compatibility
- finalize credits, title, and reset behavior

Exit criteria:

- Candidate release passes the full QA matrix below.

## Recommended Build Conventions

- Bank 0 code only for always-on systems and wrappers.
- One content bank family per stratum where practical:
  - tilesets
  - room data
  - enemy data
  - boss code/data
- Shared systems in dedicated banks only if they are accessed through safe wrappers.
- Prefer `const` data in ROM and 8-bit values where possible.
- Avoid VRAM reads during gameplay.
- Use frame counters and deterministic state updates instead of blocking delays.

## QA Strategy

## Automated QA

### 1. Build and banking checks

Run on every significant change:

- clean build
- ROM generation
- `romusage` analysis
- bank overflow checks
- SRAM size/header checks

Fail build if:

- Bank 0 approaches unsafe size
- any bank overflows
- ROM header settings drift from expected cartridge type

### 2. Data validation

Add tooling that validates:

- every exit points to a valid room
- boss rooms are reachable
- required items are obtainable before their gates
- all lore tablets and shortcuts have unique IDs
- no room exceeds actor/light/trigger slot budgets

### 3. Emulator smoke tests

Use a scripted emulator harness to run deterministic routes:

- boot to title
- start new game
- leave Ashenwick
- clear first puzzle room
- save at brazier
- reload from save
- die and respawn
- complete boss intro and victory reward flow

The user mentioned PyBoy; that is a good fit for this, but no PyBoy skill is available in this session. Recommended tooling additions:
This repo already includes a local PyBoy runner helper:

- `.agents/skills/pyboy-run/SKILL.md`
- `.agents/skills/pyboy-run/pyboy_run.py`

Use that helper as the base for:

- scripted screenshot capture
- deterministic input playback
- save-state checkpoint routes

Recommended follow-on additions beyond the existing helper:

- memory-inspection/assertion utilities
- route-based regression scripts for boss clears and save/load validation

### 4. Screenshot regression tests

Capture reference screenshots for:

- title screen
- hub
- each stratum tileset
- lantern wide vs narrow
- low-oil state
- boss HUD
- pause menu
- Stratum 5 inversion
- both ending scenes

Diff screenshots after rendering changes.

### 5. Save/load regression tests

Automate scenarios covering:

- fresh save slot creation
- overwrite existing slot
- save after boss defeat
- save with all item combinations
- reload after death
- save compatibility across late-stage builds if format changes

## Manual QA

### Functional QA passes

Testers should execute explicit checklists for:

- movement and collision in every room
- all interact prompts
- every brazier, shop, elevator, and shortcut
- every item pickup and equip path
- all bosses from intro to reward sequence
- all ending branches

### Readability QA

Because the game depends on 4-shade readability, manually verify:

- player visibility against every tileset
- enemy readability in light and dark
- hidden-door clarity without being obvious
- UI readability during boss compression
- inversion readability in Stratum 5

### Difficulty and economy QA

Track:

- oil starvation frequency
- damage spikes by stratum
- average coin income
- item usage rates
- death count per boss
- backtracking burden

Tune against target outcomes in `design/PROGRESSION.md`.

## User Test Plan

### Cohort structure

Run at least three external playtest cohorts:

- 4 players familiar with Game Boy action-adventures
- 4 players comfortable with games but new to retro dungeon crawlers
- 2 players focused on speedrunning or mastery behavior

### Test rounds

#### Round A: First 20 minutes

Questions to answer:

- Do players understand pulse, oil, and lantern modes without extra explanation?
- Do they notice oil pressure as a meaningful constraint?
- Can they read the screen comfortably on DMG-style visuals?
- Do they find the first save point and shop naturally?

Success criteria:

- Most players can leave Ashenwick and enter Stratum 1 without verbal help.
- Fewer than 25% misunderstand lantern mode switching.

#### Round B: First stratum complete

Questions to answer:

- Are combat and puzzle expectations clear?
- Does the first boss communicate its vulnerability windows?
- Does seal restoration feel like a meaningful upgrade moment?

Success criteria:

- Most players can defeat The Snuffer within a reasonable attempt count.
- Players can explain the difference between wide and narrow playstyles.

#### Round C: Midgame resource and routing

Questions to answer:

- Is backtracking rewarding rather than annoying?
- Are optional upgrades legible and tempting?
- Do new items create new decisions rather than inventory clutter?

Success criteria:

- Players voluntarily revisit earlier strata when upgrades unlock secrets.
- Inventory selection remains understandable.

#### Round D: Late game and ending comprehension

Questions to answer:

- Is Stratum 5 disorienting in a compelling way instead of a frustrating one?
- Do players understand the Sable Lens requirement in the final fight?
- Do both endings feel earned and readable?

Success criteria:

- Final boss failures feel attributable to player learning, not ambiguity.
- Players understand the meaning of the ending choice.

### Playtest instrumentation

For every user test session, capture:

- route taken
- time per major milestone
- deaths by room and boss
- oil depletion events
- optional content discovered
- points of confusion
- quoted player comments

## Release Gate Checklist

The game should not be treated as release-ready until all are true:

- Fully completable on real target settings
- Both endings verified from clean saves
- No known progression softlocks
- Save/load stable across repeated sessions
- Bank 0 and total ROM usage within budget
- Rendering stable with no persistent sprite flicker or OAM over-budget cases in normal play
- Critical combat, puzzle, and story readability issues resolved
- Audio remains stable across scene transitions, boss phases, and low-oil channel suppression

## Suggested Order of Work

If the team wants the shortest path to confidence, build in this order:

1. Build scaffolding, autobanking, and asset pipeline.
2. Build room loading, player, lantern, and save loop.
3. Ship Ashenwick + Stratum 1 as a complete slice.
4. Generalize puzzle/enemy/boss frameworks from that slice.
5. Produce strata 2-4 using the proven pipeline.
6. Finish Stratum 5 and endings after the rest of the game is stable.
7. Run full QA and tuning only after the game is content-complete.

This order keeps the riskiest specialized content late, while forcing the team to solve production architecture early.
