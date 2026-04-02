# LANTERN DEPTHS — Game Mechanics

This document specifies exact rules, formulas, and values for all gameplay systems. All values are subject to playtesting adjustment.

---

## Core Constants

```
TILE_SIZE         = 8px (metatile = 16px)
ROOM_WIDTH        = 20 metatiles (160px = full screen)
ROOM_HEIGHT       = 18 metatiles (144px = full screen)
FRAME_RATE        = 60 fps (GB native)
MOVE_SPEED        = 1 pixel/frame (2.5 metatiles/second)
WATER_MOVE_SPEED  = 0.5 pixels/frame
```

---

## The Focusing Lantern

### Oil System

```
MAX_OIL           = 100
OIL_DRAIN_WIDE    = 1 per 60 frames (1 per second)
OIL_DRAIN_NARROW  = 1 per 90 frames (0.67 per second)
OIL_DRAIN_HEAT    = 1 per 30 frames (2x normal rate, Stratum 4 heat zones)
OIL_COST_PULSE    = 5
OIL_PICKUP_SMALL  = 10 (from sconces and enemy drops)
OIL_PICKUP_FLASK  = 30 (from Oil Flask item)
OIL_PICKUP_VENT   = 3 per 30 frames (while standing on active ember vent)
```

When oil reaches 0:
- Lantern extinguishes. Light radius drops to 0.
- All tiles render in "dark" palette.
- Enemy damage increases to maximum.
- Wren can still move and use non-lantern items (Flint Shard, Smoke Pellet).
- Lantern re-ignites automatically when oil > 0 (from pickup or vent).

### Light Radius

Light radius determines how many metatiles around Wren are lit. Each metatile gets a light level (0-3):

**Wide Glow mode:**
```
Radius by oil level:
  Oil 76-100: 4 metatile radius (bright 2, lit 3-4, dim beyond)
  Oil 51-75:  3 metatile radius
  Oil 26-50:  2 metatile radius
  Oil 1-25:   1 metatile radius
  Oil 0:      0 (total darkness)

Light level assignment (distance from Wren in metatiles):
  Distance 0-1: Level 3 (bright — white/light gray palette)
  Distance 2:   Level 2 (lit — light gray/dark gray palette)
  Distance 3-4: Level 1 (dim — dark gray/black palette)
  Distance 5+:  Level 0 (dark — solid black)
```

**Narrow Beam mode:**
```
Cone shape: 2 metatiles wide at origin, 4 metatiles wide at max range.
Range by oil level:
  Oil 76-100: 6 metatiles
  Oil 51-75:  5 metatiles
  Oil 26-50:  4 metatiles
  Oil 1-25:   3 metatiles
  Oil 0:      0

Light levels same as wide glow but applied to cone geometry.
Tiles outside the cone are Level 0 regardless of distance.
```

**Lantern Intensity** (upgraded at seal restorations):
```
Intensity 1 (default): No modifier.
Intensity 2 (after Stratum 1): +1 to all light levels (capped at 3).
    Reveals hidden doors (marked in tilemap metadata).
Intensity 3 (after Stratum 2): +1 more. Reveals secret passages.
    Narrow beam deals bonus damage to shadow-type enemies.
```

### Light Map Calculation

Per frame, the light map (20x18 byte array) is recalculated:

1. Initialize all tiles to Level 0.
2. Apply environmental light sources (torches, ember vents, bioluminescent fungi): set affected tiles to their fixed light level.
3. Apply Wren's lantern:
   - Calculate affected tile set based on mode and oil level.
   - For each affected tile, set light level = max(current_level, lantern_level + intensity_bonus).
4. Apply Stratum 5 inversion if active: level = 3 - level for all tiles.
5. Push light map to palette swap buffer for VBlank.

Environmental lights are stored per-room in ROM. Only Wren's lantern requires per-frame calculation.

---

## Combat

### Lantern Pulse (A Button)

```
PULSE_RANGE_WIDE   = 3 metatiles (circle around Wren)
PULSE_RANGE_NARROW = 4 metatiles (cone in facing direction)
PULSE_DAMAGE_WIDE  = 1
PULSE_DAMAGE_NARROW = 2
PULSE_OIL_COST     = 5
PULSE_COOLDOWN     = 30 frames (0.5 seconds)
PULSE_FLASH_DURATION = 10 frames (illuminates to Level 3 in pulse area)
```

Pulse interaction with enemies:
- Damages all enemies within pulse area.
- Applies knockback: 2 metatiles away from Wren.
- Shadow-type enemies take +1 damage from pulse (they are weak to direct light).
- At Intensity 3, pulse briefly stuns non-boss enemies for 20 frames.

### Enemy Damage to Wren

Damage dealt to Wren depends on the light level of Wren's tile at the moment of hit:

```
Light Level 3 (bright): 0.5 hearts (need 2 hits to lose 1 heart)
Light Level 2 (lit):     0.5 hearts
Light Level 1 (dim):     1.0 heart
Light Level 0 (dark):    1.5 hearts (rounded up: actually costs 2 hearts)
```

**Invincibility frames** after taking damage: 60 frames (1 second). Wren flashes (sprite toggled every 4 frames).

### Heart Flames (HP)

```
MAX_HEARTS         = 5 (can be extended to 7 with 2 optional upgrades)
HEAL_BRAZIER       = Full restore (also saves and refills oil to 100)
HEAL_EMBER_DROP    = 1 heart (rare consumable item)
```

When hearts reach 0:
- Death screen: lantern extinguishes animation, fade to black.
- Respawn at last brazier with 3 hearts and 50 oil.
- Room enemies reset. Puzzle state for current room resets. Boss HP resets.
- No penalty beyond progress loss from last save. No lives system.

---

## Enemy Specifications

### General AI Framework

All enemies use a state machine with common states:

```
IDLE     -> Patrol pattern (enemy-specific)
ALERT    -> Player detected; transition to CHASE or ATTACK
CHASE    -> Move toward player (pathfinding: simple direct approach or wall-following)
ATTACK   -> Execute attack pattern (enemy-specific)
HURT     -> Taking damage (invincibility, knockback)
DEAD     -> Death animation, drop loot
```

Detection is based on light: enemies "see" Wren when Wren is in a lit tile within their detection radius. Some enemies (e.g., Drowners) detect by proximity instead.

### Enemy Table

| Enemy | HP | Damage | Speed | Detection | Drop | Behavior |
|-------|----|--------|-------|-----------|------|----------|
| Shadow Mite | 1 | 0.5 | 1.5x Wren | 4 tiles (light) | Oil (20%) | Swarms in groups of 3-4. Retreats from pulse. |
| Wick Wraith | 3 | 1.0 | 0.5x Wren | 6 tiles (light) | Oil (40%) | Approaches lit torches and extinguishes them over 3 seconds. Weak to narrow beam. |
| Drowner | 2 | 1.0 | 0.75x Wren | 3 tiles (proximity) | Oil (30%) | Hidden in water tiles. Emerges and grabs Wren, dealing damage + slowing for 2 seconds. |
| Glass Shade | 2 | 1.0 | 1.0x Wren | 5 tiles (light) | Flint Shard (15%) | Invisible in wide glow. Only visible + hittable in narrow beam mode. |
| Choir Specter | 2 | 0.5 | Stationary | Always | None | Emits a 3-tile push wave every 4 seconds. Can push Wren into hazards. |
| Spore Carrier | 2 | 0.5 | 0.5x Wren | 3 tiles (proximity) | Oil (25%) | On death, creates 3x3 dark zone for 5 seconds (sets light level to 0 in area). |
| Root Crawler | 2 | 1.0 | 1.0x Wren | 4 tiles (light) | Oil (20%) | Moves along walls and ceilings. Can only be hit when on the floor. |
| Mycelium Knight | 4 | 1.5 | 0.75x Wren | 5 tiles (light) | Ember Drop (10%) | Armored. Takes no damage unless mushroom cap is lit (requires sustained narrow beam for 1 second). |
| Cinder Wraith | 3 | 1.0 | 1.5x Wren (teleport) | 6 tiles (light) | Oil (30%) | Teleports between ember vents. 1-second vulnerability window after materialization. |
| Ash Golem | 6 | 2.0 | 0.25x Wren | 4 tiles (proximity) | Ember Drop (20%) | Slow but devastating. Attacks leave 2x2 dark patches for 3 seconds. |
| Smolder Bat | 1 | 0.5 | 1.5x Wren | Always (patrol) | Oil (15%) | Flies in fixed sine-wave patterns. Drops damaging soot (1-tile hazard, lasts 2 seconds). |
| Pale Echo | Varies | Varies | Varies | 5 tiles (light) | None | Stratum 5 only. Weakened versions of previous bosses. HP = 50% of original boss. |
| Hollow Wren | 5 | 1.0 | 1.0x Wren | Always | None | Mirrors Wren's movement (inverted). Immune to wide glow. Only damaged by narrow beam while its "heart" is visible (flickers every 3 seconds for 1 second). |
| Void Tendril | Infinite | 1.5 | N/A | 2 tiles (proximity) | None | Environmental hazard. Emerges from walls in Stratum 5. Cannot be killed — only pushed back by pulse for 3 seconds. |

### Boss Specifications

See individual boss entries below. All bosses have:
- A health bar displayed at the bottom of the screen (replaces the normal UI bar temporarily).
- No drops — seal restoration is the reward.
- Unique arenas (boss rooms are always single-screen, no scrolling).
- Phase transitions at 50% HP (where applicable).

#### Boss: The Snuffer (Stratum 1)

```
HP: 12
Arena: 20x18 room with 4 corner torches (environmental light sources)
```

**Behavior cycle:**
1. **Circling (3 seconds):** Flies in a circle at screen edge. Invulnerable.
2. **Dive:** Targets a lit torch. Dives across room toward it. If it reaches the torch, extinguishes it. Deals 1 heart contact damage to Wren.
3. **Recovery (2 seconds):** After dive, lands on ground, stunned. Vulnerable. Takes normal pulse damage.
4. Repeat.

**Player strategy:** Use pulse to damage during recovery. Re-light extinguished torches by pulsing adjacent to them (costs oil). If all 4 torches go out, the room goes dark and Snuffer becomes faster (dives every 1.5 seconds) and harder to see. Keep at least 1 torch lit.

**Defeat:** At 0 HP, the Snuffer crumbles into moths that scatter. First seal glows and restores.

#### Boss: The Congregation (Stratum 2)

```
HP: 16 (distributed across 8 Specter components, 2 HP each)
Arena: 20x18 flooded room, waist-deep water throughout
```

**Behavior cycle:**
1. **Formed (humanoid):** Walks toward Wren slowly. Emits a large push wave every 3 seconds. Contact damage: 1.5 hearts.
2. **Struck by pulse:** Splits into 8 individual Choir Specters that scatter. Each has 2 HP.
3. **Scattered (5 seconds):** Specters move independently, each emitting small push waves. Kill as many as possible.
4. **Reform:** Surviving specters reform into the humanoid. Its HP = 2 x remaining specters.
5. Repeat until all specters destroyed.

**Water mechanic:** Pulse creates expanding light ripple in water, hitting specters in a ring pattern rather than a circle. This rewards timing — wait for specters to spread to ring distance before pulsing.

**Defeat:** Final specter dissolves with a fading chord. Second seal restores.

#### Boss: The Heartcap (Stratum 3)

```
HP: 20
Arena: 20x18 cavern with the Heartcap at center (4x4 metatile sprite)
```

**Phase 1 — Photophilic (HP 20-10):**
1. Heartcap is stationary. Tendrils extend from the edges.
2. Every 4 seconds, the Heartcap "inhales" — all light in the room is pulled toward it (light levels decrease by 1 across the room for 2 seconds).
3. After inhaling, it stores light. After 3 inhales, it releases a **Spore Burst** — screen-wide damaging attack (1.5 hearts). Wren must hide behind one of 2 stone pillars to avoid.
4. Damage: During inhale, the Heartcap's cap opens, exposing the vulnerable core. Pulse it.
5. To slow its charging: stay in narrow beam mode (less ambient light to absorb) and extinguish torches in the room.

**Phase 2 — Photophobic (HP 10-0):**
1. The Heartcap uproots and slowly retreats from Wren's light.
2. Its root core is exposed at the base while it's moving. Only hittable from behind.
3. It spawns Spore Carriers (max 3 active) as defense.
4. Strategy: Chase it while managing spawned enemies. Use narrow beam to force it into corners.

**Defeat:** Heartcap withers. Old Sable's journal is revealed beneath its roots. Third seal restores.

#### Boss: The Crucible (Stratum 4)

```
HP: 24
Arena: 20x18 with 4 ember vents that cycle ON (3 sec) / OFF (3 sec), staggered
```

**States (continuous cycle):**
- **Cold (away from active vents):** Dark palette. Armored — takes half damage from pulse. Moves slowly (0.25x Wren speed). Attack: ground slam creating 3x3 shockwave (1 heart, avoidable by jumping away).
- **Heated (standing on or adjacent to active vent):** Bright palette. Unarmored — takes full damage. Moves fast (1.5x Wren speed). Attack: charges at Wren in a line (1.5 hearts, must dodge perpendicular).

**Player strategy:** Lure the Crucible toward vents that are about to activate. When heated, it's fast and aggressive but vulnerable — deal damage then dodge. When cold, play defensive and reposition.

**Complication:** At 50% HP, the Crucible's ground slam can destroy ember vents (permanently off). If all 4 are destroyed, it stays cold permanently — slower but armored, making the fight longer and more resource-intensive.

**Defeat:** Crucible crumbles to ash. Sable is found in a side passage. Fourth seal restores.

#### Boss: The Pale — Phase 1

```
HP: N/A (objective-based)
Arena: 24x18 (scrolling room, wider than screen)
The Hearthstone at center. 4 anchor points at cardinal directions.
```

**Mechanic:**
1. The Pale encroaches from all screen edges as white void (inverted palette). It advances 1 pixel every 2 seconds.
2. Wren must find and destroy 4 anchor points (2 HP each) — dark crystals that tether the Pale to the Hearthstone.
3. Pulse pushes the Pale's edge back 8 pixels in a 5-metatile cone.
4. Hollow Wren spawns at 2 anchors remaining, interfering.
5. If the Pale reaches the Hearthstone (center): instant death, restart phase.

**Anchor destruction:** Each anchor is protected by a Void Tendril. Pulse the tendril to retract it (3 seconds), then pulse the anchor twice.

#### Boss: The Pale — Phase 2

```
HP: 16
Arena: 20x18, Hearthstone at center (non-interactive during fight)
```

**The Pale takes Wren's form.** Inverted palette Wren sprite. It has the following:
- Mirrors your movement with a 0.5-second delay (inverted: moves opposite direction).
- Uses its own "dark pulse" (same range as yours, deals 1.5 hearts). Telegraphed by a 0.5-second wind-up animation.
- Has a visible "heart flame" (flickering dark flame in chest) visible ONLY through the Sable Lens (Select button) in narrow beam mode.
- The heart flame is exposed for 1.5 seconds every 5-second cycle.
- Damage window: Must be in narrow beam + Sable Lens active, within 4 metatiles, facing it. Pulse during the exposure window.

**Defeat:** After 8 successful pulses (16 damage), the Pale's form shatters. The room returns to normal palette. The Hearthstone flickers. The choice is presented.

---

## Secondary Items — Detailed Specs

### Flint Shard
```
Type: Throwable (unlimited uses, 1 active at a time)
Damage: 1 (ignores light level)
Range: 8 metatiles in facing direction
Bounce: Reflects off walls once at same angle
Speed: 2x Wren move speed
Cooldown: 20 frames
```

### Oil Flask
```
Type: Consumable
Effect: +30 oil (capped at 100)
Max carry: 3
Sources: Briar's shop (cost: 50 currency), world pickups
```

### Moth Lure
```
Type: Placeable (unlimited uses)
Effect: Creates a light source (Level 2, 2-metatile radius) at placement location for 10 seconds.
Enemies within 4 metatiles are drawn toward it.
Cooldown: 15 seconds (cannot place a new one while one is active)
```

### Mirror Shard
```
Type: Placeable (unlimited uses)
Effect: Place on any wall-adjacent floor tile. Reflects lantern narrow beam 90 degrees.
Reflected beam maintains damage and light properties.
Max active: 3 (placing a 4th removes the oldest)
Can be picked up and re-placed.
```

### Smoke Pellet
```
Type: Throwable consumable
Effect: Creates 3x3 smoke cloud for 5 seconds.
Blocks enemy line-of-sight (enemies in CHASE revert to IDLE if Wren enters smoke).
Does not block light.
Max carry: 5
Sources: World pickups only (not purchasable)
```

### Anchor Chain
```
Type: Utility (unlimited uses)
Effect: Fires a chain at the nearest metal fixture within 5 metatiles in facing direction.
If a fixture is hit: Wren is pulled to it (2x move speed).
Can cross gaps, reach higher ledges (if fixture is above).
Cooldown: 10 frames after landing.
```

---

## Currency

Simple system to enable the shop without adding grinding:

- **Cinder Coins:** Dropped by enemies (30% chance, 1 coin) and found in world (fixed placements).
- Only used at Briar's shop in Ashenwick.
- Shop inventory:
  - Oil Flask: 50 coins (always available)
  - Flint Shard refill (restores 10 extra shards for ranged attacks... no, Flint Shard is unlimited. Instead:)
  - Oil Flask: 30 coins
  - Ember Drop: 80 coins (limited: 3 total available from shop across the game)
  - Hint Stone: 20 coins (Briar gives a hint about the current stratum — flavor text with light mechanical advice)

Total coins available in game: ~500. Total shop spend for all items: ~370. Enough for everything with moderate exploration, but not by just rushing through.

---

## Save System Details

### Brazier Interaction

When Wren touches a brazier (marked tiles in each stratum):
1. HP restored to max.
2. Oil restored to 100.
3. Game state saved to SRAM.
4. Brief animation: Wren kneels, lantern flares.

### Save Data Format (per slot, ~200 bytes)

```
Byte 0:      Current room ID (0-255)
Byte 1:      Wren facing direction (0-3)
Byte 2:      Current HP (0-7, supports max 7 with upgrades)
Byte 3:      Current oil (0-100)
Byte 4:      Lantern intensity (1-3)
Byte 5:      Lantern mode (0=wide, 1=narrow)
Byte 6-7:    Boss/seal completion flags (5 bits each)
Byte 8-9:    Shortcut unlock flags (5 bits)
Byte 10:     Secondary item inventory (6 slots, 4 bits each = 3 bytes)
Byte 11-12:  Equipped secondary item index
Byte 13-14:  Oil flask count, Smoke pellet count, Ember drop count
Byte 15-16:  Cinder coin count (16-bit, max 65535)
Byte 17-18:  Lore tablet collection flags (11 bits)
Byte 19:     Heart upgrade flags (2 bits)
Byte 20-23:  Playtime counter (frames, 32-bit)
Byte 24:     Checksum (XOR of bytes 0-23)
```

Two save slots = ~50 bytes used out of 8KB SRAM. Plenty of room for expansion.
