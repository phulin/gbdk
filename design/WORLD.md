# LANTERN DEPTHS — World Design

This document describes the layout, room connections, and key locations for each area of the game. Room maps are described textually here; actual tile-level layout will be done in a map editor.

---

## World Overview

The world is vertical. Ashenwick sits at the top. The Maw descends through 5 strata to the Hearthstone chamber at the bottom. The structure resembles a branching tree growing downward.

```
                    ASHENWICK (surface)
                        |
                   [Maw Entrance]
                        |
              === STRATUM 1: WICK WARRENS ===
             /          |          \
          [West      [Central    [East
           Mine]      Shaft]      Mine]
             \          |          /
              ===[ BOSS: SNUFFER ]===
                        |
                   [Waterfall Drop]
                        |
            === STRATUM 2: DROWNED GALLERIES ===
           /            |            \
        [Flooded    [Cathedral    [Crypt
         Nave]       Transept]     Wing]
           \            |            /
            ===[ BOSS: CONGREGATION ]===
                        |
                   [Root Shaft]
                        |
          === STRATUM 3: FUNGAL MEZZANINE ===
         /       /      |      \       \
      [Spore  [Bloom  [Grove  [Mycelium [Hidden
       Caves]  Path]  Center]  Depths]   Lab]
         \       \      |      /       /
          ===[ BOSS: HEARTCAP ]===
                        |
                   [Lava Chute]
                        |
            === STRATUM 4: ASH VEINS ===
           /            |            \
        [Outer      [Crucible    [Inner
         Tunnels]    Forge]       Veins]
           \            |            /
            ===[ BOSS: CRUCIBLE ]===
                  |            |
             [Sable's      [Deep
              Alcove]       Shaft]
                             |
            === STRATUM 5: PALE REACH ===
           /            |            \
        [Echo       [Inversion   [Mirror
         Halls]      Core]        Maze]
           \            |            /
            ===[ BOSS: THE PALE ]===
                        |
                [Hearthstone Chamber]
```

---

## Ashenwick Village

**Room count:** 8  
**Enemies:** None  
**Hazards:** None  
**Theme:** Quaint village on the rim of a massive sinkhole. Lanterns line the paths. The sky is always overcast (dark gray).

### Room Layout

```
[A1: Village Gate] -- [A2: Main Road] -- [A3: Village Square]
                                              |
                                         [A4: Maw Rim]
                                              |
                                         [A5: Maw Entrance]

[A6: Briar's Shop] (accessible from A2)
[A7: Lantern Shrine] (accessible from A3)
[A8: Sable's House] (accessible from A2)
```

### Room Details

**A1 — Village Gate**
- Tutorial room. Gate is dark. Maren stands nearby and teaches Wren to use the lantern pulse to light the gate lantern.
- First lore: Maren's dialogue introduces the premise.
- Exit: East to A2.

**A2 — Main Road**
- Central path. NPCs mill about (2-3 villagers with single-line dialogue).
- Doors to Briar's Shop (A6, north) and Sable's House (A8, south).
- Exit: East to A3.

**A3 — Village Square**
- Open area with the Great Lantern (centerpiece, flickering/dimming as story progresses).
- Maren stands near the Lantern Shrine entrance (A7, north).
- Exit: South to A4.

**A4 — Maw Rim**
- The edge. A vast black void stretches below. Wind sounds.
- No gameplay — purely atmospheric. A low wall prevents falling.
- Exit: South (down) to A5.

**A5 — Maw Entrance**
- Short vertical shaft with ladder. Point of no return for the tutorial, but Wren can always climb back.
- Exit: Down to Stratum 1 (room W1).

**A6 — Briar's Shop**
- Single room. Briar behind a counter. Inventory on shelves.
- Interact with Briar to buy/sell. Simple menu: select item, confirm purchase.
- Returns to A2.

**A7 — Lantern Shrine**
- Maren provides lore and hints. A brazier here serves as the first save point.
- Wall mural (background tiles) depicts the original lamplighters.
- Returns to A3.

**A8 — Sable's House**
- Empty. Wren's bed (decorative). Sable's desk has a note: "Gone to check the deep seals. Don't follow me. I mean it." This is the inciting incident if the player explores here before the Maw.
- Returns to A2.

---

## Stratum 1: The Wick Warrens

**Room count:** 20  
**Enemies:** Shadow Mite, Wick Wraith  
**Hazards:** Crumbling floor (fall damage, 0.5 hearts), dark pits (instant respawn at room entrance)  
**Environmental lights:** Phosphorescent moss patches (Level 1 light, always on)  
**Key items:** Mirror Shard (room W12)  
**Braziers:** 2 (rooms W5 and W15)  
**Lore tablets:** 2 (rooms W3 and W18)

### Connection Map

```
[W1]--[W2]--[W3]--[W4]--[W5: Brazier]
               |           |
              [W6]        [W7]--[W8]
               |                  |
[W9]--[W10]--[W11]--[W12: Mirror]--[W13]
                       |
              [W14]--[W15: Brazier]--[W16]
                       |
              [W17]--[W18]--[W19]
                               |
                        [W20: BOSS - Snuffer]
```

### Notable Rooms

**W1 — Maw Entry:** First room of the descent. Ladder from Ashenwick above. Narrow tunnel, well-lit by moss. 2 Shadow Mites as introduction enemies.

**W5 — First Brazier Chamber:** Safe room with save point. Moss covers walls, giving a greenish tinge. A sign scratched into the wall: "Lamplighters: keep your wicks trimmed and your oil full."

**W8 — Cart Puzzle Room:** An old mine cart on rails. Wren must pulse a lever to send the cart crashing into a blocked passage, opening the path to W13.

**W12 — Mirror Shard Room:** The Mirror Shard sits on a pedestal in a small shrine. A carved relief shows lamplighters using mirrors to direct light beams. This room also serves as a tutorial: a beam routing puzzle blocks the exit (direct lantern narrow beam via 1 fixed mirror to a target crystal).

**W18 — Lore Chamber:** Large room with crumbling pillars. Lore tablet L02 on the far wall. A Wick Wraith patrols here — the first encounter with this enemy type.

**W20 — Snuffer Arena:** Circular room, 4 corner torches, high ceiling (suggested by tile art). Boss fight. After victory, a door opens to a chamber containing the first seal (brief cutscene: seal glows, lantern upgrades to Intensity 2). A chute in the floor leads to Stratum 2. A one-way shortcut (ladder) back to W15 also unlocks.

---

## Stratum 2: The Drowned Galleries

**Room count:** 25  
**Enemies:** Drowner, Glass Shade, Choir Specter  
**Hazards:** Deep water (instant respawn), push waves (from Specters and water currents)  
**Environmental lights:** Glowing stained glass windows (Level 2 light, colored by tile palette tricks)  
**Key items:** Anchor Chain (room G18)  
**Braziers:** 3 (rooms G1, G10, G20)  
**Lore tablets:** 2 (rooms G7 and G14)

### Connection Map

```
[G1: Brazier]--[G2]--[G3]--[G4]--[G5]
     |                        |
    [G6]--[G7: Lore]--[G8]  [G9]
                        |      |
              [G10: Brazier]--[G11]--[G12]
                   |                    |
              [G13]--[G14: Lore]       [G15]
                   |                    |
              [G16]--[G17]--[G18: Chain]--[G19]
                               |
                        [G20: Brazier]
                               |
                  [G21]--[G22]--[G23]
                               |
                        [G24]--[G25: BOSS]
```

### Notable Rooms

**G1 — Waterfall Landing:** Arrive from Stratum 1 via waterfall. Immediate brazier. Water flows through the room — first introduction to waist-deep water mechanics (slowed movement, ripple pulse).

**G7 — Nave of the Wick:** Grand cathedral room (double-width: 40x18, scrolling). Stained glass on back wall. Lore tablet L03. Choir Specters are positioned like a choir, pushing Wren back toward the entrance if approached head-on. Must approach from side passages.

**G14 — Sister Cael's Chapel:** Small, broken room. Glass shattered on floor. Lore tablet L04. A Glass Shade lurks here — first encounter, teaching the player to switch to narrow beam.

**G18 — Chain Vault:** The Anchor Chain hangs from a fixture on the ceiling. Wren must solve a beam routing puzzle (narrow beam through 2 mirrors and water, accounting for refraction) to lower it. After obtaining it, a gap in the floor can be crossed using the chain for the first time.

**G25 — Congregation Arena:** Flooded room. Water everywhere. No dry ground. The Congregation forms from individual specters that rise from the water.

---

## Stratum 3: The Fungal Mezzanine

**Room count:** 25  
**Enemies:** Spore Carrier, Root Crawler, Mycelium Knight  
**Hazards:** Explosive fungi (1 heart damage if Wren is in blast radius), absorption fungi (drain 5 oil on contact), collapsing platforms  
**Environmental lights:** Bioluminescent fungi (Level 1-2, flickering — light level changes every 60 frames)  
**Key items:** Moth Lure (room F15)  
**Braziers:** 3 (rooms F1, F12, F20)  
**Lore tablets:** 2 (rooms F8 and F19)

### Design Note

Stratum 3 is the most open stratum. Multiple paths branch from the Grove Center. The player can tackle sub-areas in any order. This provides a sense of freedom at the midpoint and lets players choose easier or harder paths.

### Branch Structure

```
                [F1: Brazier] (from Stratum 2)
                      |
              [F2]--[F3]--[F4]
                      |
            [F5: Grove Center (hub)]
           /       |        |       \
     [Spore    [Bloom    [Mycelium  [Hidden
      Branch]   Branch]   Branch]    Lab]
     F6-F9     F10-F13   F14-F17   F18-F19
         \       |        /       /
          [F20: Brazier / pre-boss]
                   |
            [F21: BOSS - Heartcap]
```

**Spore Branch (F6-F9):** Dense with Spore Carriers. Dark zones are frequent. Teaches managing darkness caused by enemy deaths. Rewards: Oil caches, Cinder Coins.

**Bloom Branch (F10-F13):** Platforming focus. Bloom fungi create temporary platforms when lit — Wren must light them in sequence and cross before they retract. Rewards: Heart upgrade #1 (optional, hidden in F13 behind an Intensity 2 door).

**Mycelium Branch (F14-F17):** Combat focus. Mycelium Knights patrol narrow corridors. Teaches sustained narrow beam targeting. Moth Lure found in F15. Rewards: Smoke Pellets.

**Hidden Lab (F18-F19):** Only accessible with Intensity 2 (a hidden door in F5). Contains Lore tablet L06 and a stash of Oil Flasks. Environmental storytelling: old lamplighter experiments, jars of preserved fungi, Brother Harsk's workbench.

---

## Stratum 4: The Ash Veins

**Room count:** 25  
**Enemies:** Cinder Wraith, Ash Golem, Smolder Bat  
**Hazards:** Heat zones (2x oil drain), ember vents (heal oil but deal 0.5 heart/sec if standing on), lava tiles (instant 2 heart damage), crumbling floor  
**Environmental lights:** Ember glow (Level 1, constant in vent areas), lava glow (Level 2-3 near flows)  
**Key items:** Smoke Pellet (room V7), Sable Lens (from Sable in V22)  
**Braziers:** 3 (rooms V1, V11, V18)  
**Lore tablets:** 2 (rooms V5 and V15)

### Connection Map

```
[V1: Brazier] (from Stratum 3)
      |
[V2]--[V3]--[V4]--[V5: Lore]
                     |
      [V6]--[V7: Smoke]--[V8]--[V9]
                            |
                    [V10]--[V11: Brazier]
                     |        |
              [V12]--[V13]--[V14]--[V15: Lore]
                               |
                        [V16]--[V17]--[V18: Brazier]
                                        |
                  [V19]--[V20]--[V21: BOSS - Crucible]
                                        |
                                [V22: Sable's Alcove]
                                        |
                                [V23]--[V24]--[V25: Deep Shaft to Stratum 5]
```

### Notable Rooms

**V5 — The Scar:** A wide room where lava cuts across the center. Lore tablet L07 on the far side. Requires Anchor Chain to cross (metal fixtures on the ceiling above the lava flow).

**V11 — Vent Crossroads:** Hub room with 4 ember vents. Safe room to refuel oil, but vents cycle — timing required to avoid damage. Key strategic rest point.

**V15 — The Lock Chamber:** Contains Lore tablet L08. A massive carved stone depicting the Hearthstone, cracked down the middle. Environmental storytelling: this is where the original sealing ritual was performed. Scorch marks everywhere.

**V21 — Crucible Arena:** Four ember vents in a cross pattern. Arena walls are rough-hewn volcanic rock. After the boss, a passage opens to V22.

**V22 — Sable's Alcove:** Small, safe room. Sable huddles by a dying ember vent. Dialogue scene (longest in the game). Sable gives Wren the Sable Lens. A brazier-equivalent auto-save triggers here. The shortcut elevator to Ashenwick also unlocks from here.

---

## Stratum 5: The Pale Reach

**Room count:** 20  
**Enemies:** Pale Echo, Hollow Wren, Void Tendril  
**Hazards:** Palette inversion, shifting rooms (connections change after certain events), void walls (damage on contact)  
**Environmental lights:** Inverted — "light" sources appear as dark holes. Wren's lantern creates "dark" zones in the inverted space (but still functions mechanically — damage and detection are based on the true light value, not the visual).  
**Key items:** None (all tools should be acquired by now)  
**Braziers:** 2 (rooms P1 and P12)  
**Lore tablets:** 3 corrupted (rooms P5, P10, P16)

### Design Philosophy

Stratum 5 is deliberately disorienting. Rooms loop. Connections shift. The palette is wrong. The player's mastery of all previous mechanics is tested in an environment that recontextualizes them.

### Connection Map (Initial State)

```
[P1: Brazier] (from Stratum 4)
      |
[P2]--[P3]--[P4]--[P5: Lore]
               |
[P6]--[P7]--[P8]--[P9]
               |
       [P10: Lore]--[P11]--[P12: Brazier]
                               |
                  [P13]--[P14]--[P15]
                            |
                     [P16: Lore]--[P17]
                                    |
                        [P18]--[P19]--[P20: BOSS]
```

### Room Shifts

After destroying each Pale anchor in the boss fight (Phase 1), the stratum's connections simplify (shifting rooms settle). This makes backtracking easier post-boss. However, during exploration, certain rooms connect differently depending on which direction Wren enters:

- **P6:** Enter from west, exit leads to P3. Enter from east, exit leads to P10. This creates a loop that's confusing until the player recognizes it.
- **P9:** Contains a Hollow Wren encounter. After defeating it, the room's connections stabilize.
- **P15:** A "mirror room" — looks identical to P3 but mirrored. The exit leads to P16 instead of P4. The Sable Lens reveals the difference (cracks in the mirror version's walls).

### Notable Rooms

**P2 — Echo Hall:** Contains a Pale Echo of the Snuffer (50% HP, same attack patterns but inverted — dives at dark spots instead of light).

**P5 — Corrupted Tablet Room:** Lore tablet L09. The room is a corrupted version of W3 from Stratum 1 — same layout but inverted palette and wrong details (pillars are upside down, the moss is on the ceiling).

**P10 — The Pale's Voice:** Lore tablet L10. Central room with no enemies. The screen briefly flickers when the tablet is read. After reading all three Stratum 5 tablets, a hidden passage opens in P16 leading to a final optional room with the last Heart upgrade (#2).

**P20 — Hearthstone Chamber:** Two-phase boss arena. After the fight, the room calms. The Hearthstone hovers at center, barely glowing. No UI. No prompts. Just Wren and the stone. A pulse (A) rekindles it. The Sable Lens (Select) absorbs it. The player must figure this out from context.

---

## Secret Areas & Optional Content

### Heart Upgrade #1
- **Location:** Stratum 3, room F13 (Bloom Branch)
- **Access:** Behind an Intensity 2 hidden door
- **Challenge:** Timed bloom-fungi platforming gauntlet
- **Reward:** Max HP increases from 5 to 6

### Heart Upgrade #2
- **Location:** Stratum 5, hidden room off P16
- **Access:** Read all 3 corrupted lore tablets in Stratum 5
- **Challenge:** Survive a gauntlet of all non-boss enemy types (one room, waves)
- **Reward:** Max HP increases from 6 to 7

### Sable's Secret Cache
- **Location:** Stratum 1, room W6 (requires Intensity 3 to reveal)
- **Contents:** 3 Oil Flasks, 50 Cinder Coins, a personal note from Sable: "If you're reading this, I hope I'm still alive to be embarrassed."
- **Access:** Only reachable on backtracking after Stratum 2 (need Intensity 3)

### Harsk's Lab Extension
- **Location:** Stratum 3, room F19 (Hidden Lab)
- **Access:** Use Mirror Shard to redirect a beam in F18 to a hidden crystal in F19's back wall
- **Contents:** A prototype item: **Harsk's Prism** — splits narrow beam into 3 beams. Purely optional; makes some beam puzzles trivially easy, but drains oil 2x.

### The Deep Well
- **Location:** Stratum 2, room G12
- **Access:** Use Anchor Chain on a ceiling fixture to descend into a hidden sub-room
- **Contents:** Lore-only. A chamber with writings from before the Order of the Wick — prehistoric cave paintings of humans and a vast white shape. Implies the Pale predates human civilization.

---

## Shortcut & Elevator System

| Shortcut | Type | Connects | Unlocked |
|----------|------|----------|----------|
| Maw Ladder | Two-way | Ashenwick <-> Stratum 1 top | Always |
| Warren Chute | One-way down | Stratum 1 bottom -> Stratum 2 top | After Snuffer |
| Warren Elevator | Two-way | Stratum 1 (W15) <-> Stratum 2 (G1) | After Snuffer |
| Gallery Falls | One-way down | Stratum 2 bottom -> Stratum 3 top | After Congregation |
| Gallery Elevator | Two-way | Stratum 2 (G10) <-> Stratum 3 (F1) | After Congregation |
| Root Drop | One-way down | Stratum 3 bottom -> Stratum 4 top | After Heartcap |
| Mezzanine Elevator | Two-way | Stratum 3 (F12) <-> Stratum 4 (V1) | After Heartcap |
| Lava Chute | One-way down | Stratum 4 bottom -> Stratum 5 top | After Crucible |
| Vein Elevator | Two-way | Stratum 4 (V18) <-> Stratum 5 (P1) | After Crucible |
| Deep Express | Two-way | Ashenwick <-> Stratum 4 (V22) | After finding Sable |

The **Deep Express** is a special shortcut: an ancient lamplighter express shaft that Sable reveals after being found. It allows quick return to the surface from deep in the Maw, useful for shopping and NPC dialogue updates before the final stratum.
