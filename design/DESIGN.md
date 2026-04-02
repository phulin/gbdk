# LANTERN DEPTHS

**Platform:** Original Game Boy (DMG)  
**Genre:** Action-Adventure / Dungeon Crawler  
**Engine:** GBDK (Game Boy Development Kit)  
**Resolution:** 160x144, 4 shades of gray  
**Cart size target:** 256 KB (MBC1)

---

## Concept

You are **Wren**, a lamplighter's apprentice in the village of **Ashenwick**, a settlement built on the rim of an ancient sinkhole called **the Maw**. The village's lanterns — enchanted glass vessels — keep the creeping dark at bay, but one by one they are going out. Something stirs below.

Armed with your mentor's **Focusing Lantern** — a weapon, tool, and light source all in one — you descend through five strata of interconnected caverns to reach the source of the darkness and rekindle the **Hearthstone** at the bottom of the world.

The core hook: **light is a resource.** Your lantern burns oil, and its radius shrinks as oil depletes. Enemies are stronger in darkness. Puzzles require directing light. The game constantly asks you to decide: explore further into the dark, or retreat and refuel?

---

## Design Pillars

1. **Light vs. Dark** — Every system ties back to the lantern. Combat, exploration, puzzles, and narrative all revolve around managing and manipulating light.
2. **Interconnected World** — The five strata connect through shortcuts, vertical shafts, and hidden passages. No level-select screen; the world is one continuous space (like a vertical Metroidvania).
3. **Readable on 4 Shades** — Art direction leans into the Game Boy's limitations. Light radius literally changes which tiles are visible/dimmed. The 4-shade palette becomes a gameplay mechanic, not just a constraint.
4. **Respects the Player's Time** — Runs are meant to be 3-5 hours. Save points are generous. No grinding required; skill and resource management are king.

---

## Story

See [STORY.md](STORY.md) for the full narrative outline, character descriptions, and dialogue notes.

**Summary:** Wren's mentor, **Old Sable**, vanishes after descending into the Maw to investigate the failing lanterns. Wren follows with Sable's Focusing Lantern. Each stratum reveals more about the Maw's history — it was not a natural sinkhole but a sealed prison for **the Pale**, a formless entity of anti-light that was bound centuries ago by the original lamplighters. The seals (one per stratum) are breaking. Wren must restore each seal, confront the Pale, and make a final choice: destroy the Pale (sealing the Maw forever, losing the lantern magic) or absorb it (gaining immense power but becoming the new keeper, bound underground forever).

---

## Game Mechanics

See [MECHANICS.md](MECHANICS.md) for detailed system breakdowns, formulas, and edge cases.

### Controls

| Button | Action |
|--------|--------|
| D-pad | Move (4-directional, tile-based with smooth scrolling) |
| A | Lantern pulse (attack / interact) |
| B | Use equipped secondary item |
| Start | Pause / inventory menu |
| Select | Toggle lantern mode (Narrow beam / Wide glow) |

### The Focusing Lantern

The lantern is the central mechanic. It has three properties:

- **Oil** (0-100): Depletes over time while lit. At 0, the lantern goes out and Wren is in total darkness. Oil is found in wall sconces, dropped by enemies, and at refueling stations.
- **Intensity** (1-3): Upgraded at each seal restoration. Higher intensity reveals hidden paths, damages stronger enemies, and unlocks new puzzle interactions.
- **Mode** (Narrow / Wide):
  - *Narrow Beam* — 6-tile cone in the facing direction. Deals double damage. Reveals hidden doors.
  - *Wide Glow* — 3-tile radius circle. Lights up surroundings evenly. Weakens nearby shadow enemies. Burns oil 50% faster.

**Lantern Pulse** (A button): A short-range burst of light. Costs 5 oil. Damages enemies in range, activates light-sensitive switches, and briefly illuminates a large area. This is the primary "attack."

### Health & Damage

- Wren has **5 Heart Flames** (HP). Taking damage extinguishes a flame. They can be restored at **braziers** (save/heal points) or with rare **Ember Drops**.
- Damage from enemies scales with darkness: in full lantern light enemies deal 1/2 heart, in dim light 1 heart, in darkness 1.5 hearts (rounded up). This makes oil management critical to survival, not just visibility.
- No leveling system. Wren's power comes from lantern upgrades, secondary items, and player skill.

### Secondary Items

Found throughout the world. Wren can carry up to 6, equip 1 at a time (B button):

| Item | Effect |
|------|--------|
| **Flint Shard** | Thrown projectile. Bounces off walls once. Deals 1 damage in any light level. |
| **Oil Flask** | Restores 30 oil. Consumable (find more in the world). |
| **Moth Lure** | Places a decoy light source for 10 seconds. Draws enemies. |
| **Mirror Shard** | Reflects lantern beam 90 degrees. Used in puzzles and to hit enemies around corners. |
| **Smoke Pellet** | Creates a 3x3 cloud that blocks enemy line-of-sight for 5 seconds. |
| **Anchor Chain** | Grapples to metal fixtures. Allows crossing gaps and reaching high ledges. |

### Puzzles

Light-based puzzles are central to progression. Types include:

- **Beam routing** — Use Mirror Shards and fixed reflectors to direct lantern light to a target crystal.
- **Shadow matching** — Stand in specific positions so Wren's shadow (cast by environmental light sources) falls on floor glyphs.
- **Dark rooms** — Navigate rooms with no light sources; memorize layout during brief lantern pulses.
- **Timed sequences** — Light a chain of torches before the first one goes out.
- **Moth puzzles** — Lure light-seeking moths to carry flame to unreachable torches.

---

## World Structure

See [WORLD.md](WORLD.md) for detailed room-by-room maps, connections, and item placements.

The Maw is a vertical world divided into 5 strata, each with a distinct visual theme, enemy set, and boss. Strata connect vertically (main shafts, elevators, falls) and occasionally horizontally (tunnels between strata at the same depth).

### Overworld: Ashenwick Village

- Tutorial area. ~8 rooms.
- Learn movement, lantern basics, first puzzle (light the village gate lantern).
- Talk to NPCs for lore and hints.
- The Maw entrance is in the village square.
- Wren can return here at any time to talk to NPCs (dialogue updates as story progresses) and buy Oil Flasks from the shopkeep.

### Stratum 1: The Wick Warrens (Depth: Shallow)

- **Theme:** Abandoned mine tunnels. Wooden supports, rusted rails, dripping water.
- **Color feel:** Brightest stratum. Lots of ambient light from phosphorescent moss.
- **Rooms:** ~20 rooms, mostly horizontal layout.
- **Enemies:** Shadow Mites (small, fast, weak), Wick Wraiths (slow, snuff out nearby light sources).
- **Puzzle focus:** Basic beam routing, introductory dark rooms.
- **Boss:** **The Snuffer** — A massive moth-like creature that dives at light sources, extinguishing them. Fight takes place in a room with 4 corner torches; you must keep at least one lit while dealing damage during its dive recovery.
- **Seal:** Restored after boss defeat. Lantern upgrades to Intensity 2.
- **Key item found:** Mirror Shard.

### Stratum 2: The Drowned Galleries (Depth: Moderate)

- **Theme:** Flooded ruins of an underground cathedral. Stained glass (rendered in 4 shades), waist-deep water in places.
- **Color feel:** Mid-tones. Water reflects and distorts light.
- **Rooms:** ~25 rooms, mix of horizontal and vertical.
- **Mechanic introduction:** Water sections where movement is slowed and lantern pulse creates expanding ripple-rings of light.
- **Enemies:** Drowners (emerge from water, grab Wren), Glass Shades (transparent; only visible in narrow beam mode), Choir Specters (stationary, emit a "scream" wave that pushes Wren back).
- **Puzzle focus:** Light refraction through water, shadow matching on submerged floor tiles.
- **Boss:** **The Congregation** — A swarm of Choir Specters that form a humanoid shape. The boss splits into components when hit with light; you must destroy all components before they reform. The water arena adds complexity as pulses ripple unpredictably.
- **Seal:** Restored. Lantern upgrades to Intensity 3.
- **Key item found:** Anchor Chain.

### Stratum 3: The Fungal Mezzanine (Depth: Deep)

- **Theme:** Vast cavern filled with bioluminescent fungi. Some fungi help, some harm.
- **Color feel:** High contrast — bright fungal patches against deep black.
- **Rooms:** ~25 rooms, open layout with multiple paths.
- **Mechanic introduction:** Fungi that react to light — some bloom and create platforms when lit, some explode, some absorb light (creating portable dark zones).
- **Enemies:** Spore Carriers (slow, explode on death creating temporary dark zones), Root Crawlers (move along walls/ceilings), Mycelium Knights (armored, only vulnerable when their mushroom cap is lit).
- **Puzzle focus:** Fungal chain reactions, timed platforming across blooming fungi, using dark-fungi to block enemy sight lines.
- **Boss:** **The Heartcap** — An enormous fungus at the cavern's center. It alternates between photophilic phase (draws in all nearby light, powering up a devastating spore burst) and photophobic phase (retreats from light, exposing its vulnerable root core). You must manage light to avoid feeding it while attacking during its retreat.
- **Seal:** Restored (this is the midpoint — Old Sable's journal is found here, revealing the Pale's nature).
- **Key item found:** Moth Lure.

### Stratum 4: The Ash Veins (Depth: Very Deep)

- **Theme:** Volcanic tunnels. Rivers of dim ember-glow. Soot and heat distortion.
- **Color feel:** Dark overall with harsh bright spots (lava). Screen-shake when near eruptions.
- **Rooms:** ~25 rooms, narrow and winding.
- **Mechanic introduction:** Heat zones that drain oil faster. Ember vents that can recharge oil but also damage if stood on too long. Unstable ground that crumbles.
- **Enemies:** Cinder Wraiths (teleport between ember vents), Ash Golems (massive, slow; attacks leave lingering dark patches), Smolder Bats (fly in patterns, drop damaging soot).
- **Puzzle focus:** Timed traversal past heat zones, using ember vents strategically, complex beam routing with heat-warped mirrors.
- **Boss:** **The Crucible** — A humanoid figure of molten rock that is perpetually cooling. When cool (dark), it's armored and slow. When heated (near ember vents), it's fast and aggressive but vulnerable. You must lure it into the right thermal state to create openings. The arena's ember vents cycle on and off.
- **Seal:** Restored. Old Sable is found alive but weakened — gives Wren the **Sable Lens** (lantern attachment that lets you see the Pale's true form in the final stratum).
- **Key item found:** Smoke Pellet.

### Stratum 5: The Pale Reach (Depth: Abyss)

- **Theme:** The prison of the Pale. Geometry is wrong — walls shift, rooms loop. Anti-light (white darkness) inverts the palette.
- **Color feel:** Inverted. The "darkest" shade becomes the brightest. Light sources appear as dark holes. Deeply disorienting.
- **Rooms:** ~20 rooms, non-linear and deceptive.
- **Mechanic introduction:** Palette inversion — lantern light creates "dark" zones in the inverted space. Puzzles require thinking in reverse. Some enemies are only hittable in inverted-light.
- **Enemies:** Pale Echoes (copies of previous bosses, weaker but with inverted patterns), Hollow Wren (a shadow-copy of the player that mirrors movements), Void Tendrils (environmental hazard that emerge from walls).
- **Puzzle focus:** Inversion logic, navigating shifting rooms, using the Sable Lens to see through illusions.
- **Boss:** **The Pale** — Final boss, two phases.
  - *Phase 1:* A formless mass that fills the room from the edges inward. Wren must pulse light to push it back while finding and destroying 4 anchor points. The Pale spawns Hollow Wren to interfere.
  - *Phase 2:* The Pale takes a humanoid form (mirroring Wren). It uses inverted versions of all your abilities. The Sable Lens reveals its true weak point — a flickering heart flame inside its chest, visible only in narrow beam mode.
- **Final choice:** After the Pale is defeated, the Hearthstone is exposed. Two interactions are possible:
  - **Rekindle** (pulse the Hearthstone): Destroys the Pale. The lantern magic fades from Ashenwick forever, but the village is safe. Wren returns to the surface. Bittersweet ending.
  - **Absorb** (use the Sable Lens on the Hearthstone): Wren takes the Pale's power into the lantern. Immense power, but Wren must remain underground as the new keeper. Sable returns to the village alone. Ambiguous ending.

---

## Progression & Pacing

See [PROGRESSION.md](PROGRESSION.md) for the detailed item/ability unlock timeline and difficulty curve.

```
Ashenwick (10 min) -> Wick Warrens (30 min) -> Drowned Galleries (40 min)
    -> Fungal Mezzanine (45 min) -> Ash Veins (40 min) -> Pale Reach (35 min)
    -> Final boss & ending (15 min)
Total: ~3.5 hours first playthrough
```

### Difficulty Curve

- **Stratum 1:** Generous oil, weak enemies, simple puzzles. Teaches all core mechanics.
- **Stratum 2:** Oil starts to feel tight. New enemy types demand mode-switching. Puzzles layer mechanics.
- **Stratum 3:** Multiple paths let players choose difficulty. First real resource crunch.
- **Stratum 4:** Oil is scarce but ember vents provide risk/reward refueling. Boss requires mastery.
- **Stratum 5:** All bets are off. Inversion recontextualizes every mechanic. Resource management is critical.

### Backtracking & Shortcuts

- Each stratum has a **one-way shortcut back** to the previous stratum (a chute, waterfall, etc.) and a **two-way elevator** that unlocks after the boss is defeated.
- Intensity 2 and 3 lantern reveal hidden passages in earlier strata containing optional health upgrades and lore tablets.
- Returning to Ashenwick mid-game updates NPC dialogue and unlocks the shopkeep's advanced inventory.

---

## Visual Design

See [ART.md](ART.md) for tile set specifications, sprite sheets, and animation frames.

### Palette Philosophy

The Game Boy's 4 shades (black, dark gray, light gray, white) are mapped to:

| Shade | Meaning |
|-------|---------|
| **White** | Direct light, UI elements, Wren's lantern flame |
| **Light gray** | Lit areas, friendly NPCs, interactive objects |
| **Dark gray** | Dim areas, background detail, passive elements |
| **Black** | Darkness, hazards, enemies in shadow |

In Stratum 5 (Pale Reach), this mapping inverts — creating an immediate visual unease.

### Sprite Sizes

- **Wren:** 16x16 pixels (standard GB sprite). 4-frame walk cycle per direction, idle animation (lantern flicker), pulse animation, hurt animation.
- **Enemies:** 16x16 (small), 16x32 or 32x32 (large), bosses use multiple sprites composited.
- **Tiles:** 8x8 base tiles, combined into 16x16 metatiles for level design.
- **UI:** Top status bar (8px high) showing hearts and oil gauge. Kept minimal to maximize play area.

### Light Rendering

The lantern's light radius is rendered by dynamically swapping tile palettes:
- Tiles within the light radius use their "lit" palette (lighter shades).
- Tiles outside use their "dim" palette (darker shades).
- Tiles far outside use solid black.
- This is updated every frame based on Wren's position and lantern mode/oil level.

This approach works within the Game Boy's hardware by leveraging background palette swaps and window layer tricks rather than per-pixel lighting (which the hardware can't do).

---

## Audio Design

See [AUDIO.md](AUDIO.md) for music composition notes and SFX specifications.

### Music

The Game Boy has 4 sound channels: 2 pulse waves, 1 wave channel, 1 noise channel.

| Area | Mood | Tempo | Notes |
|------|------|-------|-------|
| Ashenwick | Warm, melancholy | Slow | Folk melody on pulse 1, gentle arpeggios on wave |
| Wick Warrens | Cautious, curious | Medium | Sparse. Lots of silence. Dripping water SFX on noise. |
| Drowned Galleries | Somber, reverent | Slow | Cathedral-like echoing chords. Wave channel doing reverb-like swells. |
| Fungal Mezzanine | Alien, whimsical | Medium-fast | Staccato pulse melodies, bubbly wave bass, organic noise percussion |
| Ash Veins | Tense, driving | Fast | Minor key. Aggressive pulse leads. Heavy noise percussion. |
| Pale Reach | Unsettling, atonal | Variable | Melody fragments from all previous tracks, distorted. Channel 3 doing dissonant drones. |
| Boss fights | Intense, rhythmic | Fast | Unique per boss. Snuffer is frantic; Congregation is choral; Heartcap is pulsing; Crucible is pounding; Pale is all themes combined. |
| Final choice | Silent except ambient | — | Silence after the intensity. Just Wren's footsteps and the Hearthstone's hum. |

### Sound Effects

- Lantern pulse: Short bright burst on pulse channel
- Oil pickup: Ascending arpeggio
- Damage taken: Noise burst + descending tone
- Heart flame extinguish: Distinct "whoosh-out" on wave channel
- Door opening: Low grinding tone
- Seal restoration: Triumphant ascending chord (held for 2 seconds)
- Palette inversion (Stratum 5): Unsettling chromatic sweep

---

## Technical Architecture

### Memory Layout

- **ROM Bank 0 (16KB):** Core engine — player logic, collision, lantern system, UI rendering, interrupt handlers.
- **ROM Banks 1-7 (16KB each):** Stratum data (maps, tilesets, enemy definitions) — approximately 1 bank per stratum plus shared assets.
- **ROM Banks 8-12:** Music data, SFX, dialogue text, cutscene scripts.
- **ROM Banks 13-15:** Boss logic, ending sequences, credits.
- **WRAM:** Player state, current room state, enemy state table (max 6 active enemies), light calculation buffer.
- **HRAM:** Joypad state, frame counter, interrupt flags.

### Room System

- Each room is 20x18 tiles (full screen, no scrolling within a room) or 40x18 / 20x36 for double-rooms that scroll.
- Rooms are stored as compressed tile maps with a connection table (north/south/east/west exits + destination room ID).
- Transition: Smooth 16-frame scroll in the direction of exit, new room loads during scroll.
- Max 6 enemies per room. Enemy state stored in a fixed 6-slot table.

### Save System

- Uses the cartridge's SRAM (8KB battery-backed).
- **2 save slots**, each storing: current room, player HP, oil, inventory, boss/seal completion flags, shortcut flags.
- Save triggered at braziers (explicit) and auto-saved on stratum transitions.

### Rendering Pipeline

1. VBlank interrupt: Push OAM buffer (sprites), swap BG palette for light radius tiles.
2. Main loop: Read input -> update player -> update enemies -> update lantern light map -> update UI -> wait for VBlank.
3. Light map is a 20x18 byte array, one byte per metatile, values 0-3 (dark to bright). Recalculated each frame based on Wren's position, lantern mode, oil level, and environmental light sources.

---

## Detailed Sub-Documents

| Document | Contents |
|----------|----------|
| [STORY.md](STORY.md) | Full narrative outline, character bios, dialogue scripts, lore tablets |
| [MECHANICS.md](MECHANICS.md) | Detailed system rules, damage formulas, oil consumption rates, enemy AI patterns |
| [WORLD.md](WORLD.md) | Room-by-room maps, connection graphs, item placements, secret locations |
| [ART.md](ART.md) | Tile specifications, sprite sheets, animation frame lists, palette tables |
| [AUDIO.md](AUDIO.md) | Music composition notes, SFX channel assignments, driver requirements |
| [PROGRESSION.md](PROGRESSION.md) | Unlock timeline, difficulty tuning, playtest checkpoints |

---

## Open Questions

- [ ] Should there be a New Game+ mode with remixed enemy placements and a harder Pale fight?
- [ ] Is 5 Heart Flames too few? Playtest needed. Could add 2 optional upgrades (7 max).
- [ ] Mirror Shard as a permanent item vs. consumable — permanent feels better for puzzles, but consumable adds tension.
- [ ] How much dialogue is feasible given ROM constraints? May need to keep it very terse.
- [ ] Should the two endings have gameplay differences in the final moments, or just different cutscenes?
