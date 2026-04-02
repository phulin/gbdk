# LANTERN DEPTHS — Art Design

## Constraints

- **Resolution:** 160x144 pixels
- **Tile size:** 8x8 pixels
- **Palette:** 4 shades — white (#FFFFFF), light gray (#AAAAAA), dark gray (#555555), black (#000000)
- **Sprites per scanline:** Max 10 (hardware limit)
- **OAM entries:** Max 40 sprites on screen
- **BG tile bank:** 256 tiles (shared between BG and Window layers)
- **Sprite tile bank:** 256 tiles

---

## Art Direction

The game's look should feel **hand-carved** — like woodcut illustrations. Bold outlines, high contrast, clear silhouettes. Every element should read clearly at 160x144.

Key principles:
1. **Silhouette first.** If you can't tell what something is from its outline, the detail won't help.
2. **Shade = meaning.** White = light/safety, black = dark/danger. Don't use shades decoratively if it conflicts with gameplay readability.
3. **Animate sparingly.** 2-3 frame animations read better on GB than trying for smoothness. The lantern flicker is the most important animation in the game.
4. **Negative space.** Don't fill every tile with detail. Empty space makes the detailed parts pop and helps the light system work visually.

---

## Tile Sets

Each stratum has a unique tile set. Shared tiles (Wren, UI, common items) live in a common set loaded into all banks.

### Common Tiles (~60 tiles)

| Tile(s) | Description |
|---------|-------------|
| Wren standing (4 dir) | 4 tiles, 16x16 each direction |
| Wren walking (4 dir x 4 frames) | 16 tiles |
| Wren pulse animation (2 frames) | 2 tiles |
| Wren hurt (1 frame) | 1 tile |
| Lantern flame overlay (3 frames flicker) | 3 tiles (composited over Wren sprite) |
| Heart flame (UI, full/empty) | 2 tiles |
| Oil gauge segments | 4 tiles (full, 3/4, 1/2, 1/4, empty via palette) |
| Secondary item icons (6 items) | 6 tiles |
| Brazier (2 frame animation) | 2 tiles |
| Door (open/closed) | 2 tiles |
| Lore tablet | 1 tile |
| Cinder coin pickup | 1 tile |
| Oil pickup (sconce) | 1 tile |
| Font (uppercase A-Z, 0-9, basic punctuation) | ~40 tiles |

### Stratum 1: Wick Warrens (~50 tiles)

| Category | Tiles | Notes |
|----------|-------|-------|
| Ground | 4 | Dirt floor variants (slight texture differences to avoid monotony) |
| Walls | 6 | Stone walls (top, side, corner variations) |
| Wood supports | 4 | Horizontal beams, vertical posts, broken variants |
| Rails | 3 | Mine rail straight, curve, end |
| Mine cart | 2 | Cart on rail, cart crashed |
| Moss patches | 3 | Phosphorescent moss (light source markers) — use lightest shades |
| Water drip | 2 | Animated drip tiles for ceilings |
| Rubble | 3 | Collapsed passage fill |
| Shadow Mite | 2 | 8x8 sprite, 2-frame scuttle |
| Wick Wraith | 4 | 16x16 sprite, 2-frame float + 2-frame snuff animation |
| Snuffer (boss) | 12 | 32x32 composite (4 sprites). Wings up/down = 2 poses. Dive pose. Stunned pose. Death crumble (2 frames) |
| Torches | 2 | Wall torch lit/unlit |
| Seal | 2 | Inactive/active seal glyph |

### Stratum 2: Drowned Galleries (~55 tiles)

| Category | Tiles | Notes |
|----------|-------|-------|
| Stone floor | 4 | Polished stone, cracked, submerged, dry |
| Cathedral walls | 6 | Arched walls, pillars, alcoves |
| Stained glass | 6 | 3 window designs x 2 states (intact, broken). Use all 4 shades for the "glass" look |
| Water surface | 4 | Animated ripple (4-frame cycle) |
| Water depth | 2 | Shallow (Wren walks through) and deep (hazard) visual distinction |
| Pews | 2 | Intact, broken |
| Drowner | 4 | 16x16 sprite. Hidden (just eyes above water), emerging, grabbing, full body |
| Glass Shade | 3 | 16x16 sprite. Visible (narrow beam), flickering, invisible (just a 1px outline shimmer) |
| Choir Specter | 4 | 16x16 sprite. Idle, wind-up, push wave emission, dissolve |
| Congregation (boss) | 16 | Humanoid form (32x32, 4 sprites, 2 poses). Individual specters reuse Choir Specter tiles. Reform animation (4 frames) |
| Ripple pulse effect | 3 | Expanding ring sprites for water pulse visualization |

### Stratum 3: Fungal Mezzanine (~55 tiles)

| Category | Tiles | Notes |
|----------|-------|-------|
| Cave floor | 4 | Organic, uneven ground with mycelium threads |
| Cave walls | 4 | Rounded, organic shapes (contrast with angular Stratum 2) |
| Bioluminescent fungi (small) | 4 | 3 color intensities + dark (light source tiles, animated glow cycle) |
| Bloom fungi (large) | 4 | Closed, opening, open (platform), wilting |
| Explosive fungi | 2 | Intact, triggered (puff sprite) |
| Absorption fungi | 2 | Dark tiles that visually "eat" adjacent light |
| Mycelium web | 3 | Background detail, connects fungal structures |
| Spore Carrier | 4 | 16x16. Walking, alerted, death, spore cloud |
| Root Crawler | 4 | 16x16. Floor, wall, ceiling, transition |
| Mycelium Knight | 6 | 16x16. Walk, idle, cap-dark (armored), cap-lit (vulnerable), attack, death |
| Heartcap (boss) | 16 | 32x32 (4 sprites). Stationary rooted (2 poses), uprooted walking (2 poses), cap open/closed, tendrils (4 positions), death wither (2 frames) |
| Stone pillars | 2 | Cover for spore burst attack |

### Stratum 4: Ash Veins (~50 tiles)

| Category | Tiles | Notes |
|----------|-------|-------|
| Rock floor | 4 | Volcanic rock, cracked, scorched, crumbling |
| Rock walls | 4 | Jagged, layered volcanic stone |
| Lava tiles | 4 | 2 surface animation frames x 2 brightness levels |
| Ember vents | 4 | Off, warming, active (bright), cooling |
| Ash particles | 2 | Falling ash foreground sprites (atmospheric) |
| Soot patches | 2 | Floor hazard from Smolder Bats |
| Metal fixtures | 2 | Anchor Chain targets on walls/ceilings |
| Cinder Wraith | 4 | 16x16. Materialization (2 frames), attack, dematerialization |
| Ash Golem | 8 | 16x32 (2 sprites tall). Walk (2 frames), slam, dark patch attack, crumble (2 frames) |
| Smolder Bat | 3 | 8x8 sprite. Wing up, wing down, soot drop |
| Crucible (boss) | 16 | 32x32 (4 sprites). Cold state (dark, 2 poses), hot state (bright, 2 poses), slam, charge, crumble (2 frames). State transition (2 frames) |
| Sable NPC | 4 | 16x16. Standing (weak), giving lens, pointing, sitting |

### Stratum 5: Pale Reach (~45 tiles)

| Category | Tiles | Notes |
|----------|-------|-------|
| Void floor | 3 | White-dominant tiles (inverted). Cracks, veins of darkness |
| Void walls | 4 | Inverted versions of generic cave walls. Geometry slightly "wrong" (angles that don't quite work) |
| Corrupted versions of earlier tiles | 8 | Inverted palette copies of distinctive tiles from Strata 1-4 (for Echo Halls) |
| Void tendril | 4 | Emerging, extended, retracting, dormant |
| Pale edge | 4 | The encroaching void — gradient tiles from normal to white |
| Pale Echo enemies | 0 | Reuse boss sprites with inverted palette |
| Hollow Wren | 4 | Inverted Wren sprite. Same frames but palette-swapped. Heart flame overlay (flickering dark sprite) |
| The Pale Phase 1 | 4 | Anchor crystals (intact/broken), void mass edge tiles |
| The Pale Phase 2 | 6 | Humanoid form (reuse Wren animations, inverted), heart flame exposed, shatter animation (3 frames) |
| Hearthstone | 4 | Dim, flickering, blazing (rekindle), absorbing (gray glow) |

---

## Sprite Composition

### Wren (16x16, composite of 4 8x8 tiles in 2x2 grid)

```
+----+----+
|Head|Hood|     Wren facing right
|    |    |     (mirrored for left)
+----+----+
|Body|Lntn|     Lntn = Lantern hand
|    |    |
+----+----+
```

The lantern is part of the body sprite. The flame is a separate sprite overlaid on the lantern position, flickering between 2-3 frames on a semi-random timer (frame count modulo prime numbers for organic feel).

For facing up/down, the 2x2 grid rearranges:
- **Down:** Head top-left, hood top-right, body+lantern bottom. Standard view.
- **Up:** Body+lantern on top (back visible), head bottom (back of head). Lantern sprite still visible above Wren's shoulder.

### Walk Cycle (per direction, 4 frames)

```
Frame 1: Stand (slight lean forward)
Frame 2: Step (lead foot forward)
Frame 3: Stand (neutral)
Frame 4: Step (other foot forward)
```

Each frame is a full 2x2 tile swap. At 4 tiles per frame x 4 frames x 4 directions = 64 tiles. Mirroring left/right reduces this to 48 tiles. Sharing stand frames between directions can reduce further.

### Boss Sprites

Bosses use multiple OAM entries composited:

| Boss | Size | Sprites | Notes |
|------|------|---------|-------|
| Snuffer | 32x32 | 4 (2x2 grid) | Wings use sprite flip for animation |
| Congregation | 32x32 (formed) | 4 + 8 scattered | Scattered specters reuse common enemy sprite |
| Heartcap | 32x32 | 4 + tendril sprites | Tendrils are separate sprites positioned dynamically |
| Crucible | 32x32 | 4 | Palette swap between cold/hot states (BG palette change on the sprite tiles during H-blank if needed, or simpler: two full sprite sets swapped) |
| Pale (Phase 2) | 16x16 | Same as Wren | Inverted palette. Simple and eerie. |

---

## UI Layout

```
+----------------------------------+
| ♥ ♥ ♥ ♥ ♥   OIL [████████░░] |  <- 8px tall status bar (Window layer)
+----------------------------------+
|                                  |
|                                  |
|         GAME AREA               |
|         152x136 visible          |
|                                  |
|                                  |
+----------------------------------+
```

- **Hearts:** 5 small flame icons (8x8 each). Lit = full, dark outline = empty.
- **Oil gauge:** 40px wide bar. Fills from left (white) to right (black). Segments drain visually as oil decreases.
- **Secondary item:** Small icon (8x8) displayed at right end of status bar when an item is equipped.

During boss fights, the bottom 8px becomes the boss health bar (red fill, left to right). Hearts and oil move to top-left corner, compressed.

### Pause / Inventory Menu

Full-screen overlay (Window layer covers BG):

```
+----------------------------------+
|  LANTERN DEPTHS                  |
|                                  |
|  ♥♥♥♥♥  OIL: 73                |
|                                  |
|  ITEMS:                          |
|  > Flint Shard                   |
|    Oil Flask (x2)                |
|    Mirror Shard                  |
|    Moth Lure                     |
|    Anchor Chain                  |
|                                  |
|  COINS: 142                      |
|  TIME:  1:23:45                  |
|                                  |
|  START to resume                 |
+----------------------------------+
```

D-pad navigates, A equips selected item to B button, Start resumes.

---

## Animation Frame Counts

| Animation | Frames | Speed | Loop |
|-----------|--------|-------|------|
| Wren walk | 4 | 8 ticks/frame | Loop |
| Wren idle (lantern flicker) | 3 | 12 ticks/frame | Loop |
| Wren pulse | 3 | 4 ticks/frame | Once |
| Wren hurt | 2 | 8 ticks/frame | Once (then invincibility flash) |
| Wren death | 6 | 10 ticks/frame | Once |
| Shadow Mite scuttle | 2 | 6 ticks/frame | Loop |
| Wick Wraith float | 2 | 16 ticks/frame | Loop |
| Water ripple | 4 | 8 ticks/frame | Loop |
| Torch flame | 3 | 10 ticks/frame | Loop |
| Ember vent cycle | 4 | 30 ticks/frame | Loop |
| Bioluminescent pulse | 4 | 16 ticks/frame | Loop |
| Brazier flame | 2 | 12 ticks/frame | Loop |
| Door opening | 4 | 6 ticks/frame | Once |
| Boss death (generic) | 6 | 8 ticks/frame | Once |
| Seal activation | 8 | 6 ticks/frame | Once |
| Palette inversion (S5) | 2 | Instant swap | Once per room entry |

---

## Tile Memory Budget

| Category | Tiles | Bank |
|----------|-------|------|
| Common (Wren, UI, items, font) | ~100 | Shared (always loaded) |
| Stratum-specific (terrain, enemies, boss) | ~55 per stratum | Swapped per stratum |
| Available per stratum | 256 - 100 = 156 | Comfortable margin |
| Sprite tiles | Wren (~48) + enemies (~30) + boss (~16) + effects (~10) = ~104 | Under 256 limit |

Tight but feasible. Font tiles can be loaded on-demand (only during dialogue/menu) to free ~40 tiles during gameplay.
