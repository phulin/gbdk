# LANTERN DEPTHS — Progression & Difficulty

This document tracks the player's ability unlock timeline, resource availability curve, and difficulty tuning targets.

---

## Ability / Item Unlock Timeline

```
TIME (approx)    EVENT                           NEW CAPABILITY
─────────────    ─────                           ──────────────
0:00             Game start                      Move, Lantern (Wide/Narrow), Pulse
0:05             Tutorial complete (A1)          Basic puzzle solving
0:10             Enter Stratum 1 (W1)            —
0:25             Find Mirror Shard (W12)         Beam redirection, puzzle solving
0:40             Defeat Snuffer (W20)            Intensity 2: hidden doors visible
0:45             Enter Stratum 2 (G1)            Water mechanics
1:00             Find Anchor Chain (G18)         Cross gaps, reach heights
1:20             Defeat Congregation (G25)       Intensity 3: secret passages, bonus damage
1:25             Enter Stratum 3 (F1)            Fungal interactions
1:40             Find Moth Lure (F15)            Enemy manipulation, remote light
1:50             [Optional] Heart Upgrade 1      Max HP: 6
2:10             Defeat Heartcap (F21)           Full story context (Sable's journal)
2:15             Enter Stratum 4 (V1)            Heat zones, ember vents
2:25             Find Smoke Pellet (V7)          Stealth option
2:50             Defeat Crucible (V21)           —
2:55             Find Sable (V22)                Sable Lens (see Pale's true form)
                                                 Deep Express shortcut
3:00             Enter Stratum 5 (P1)            Palette inversion mechanics
3:15             [Optional] Heart Upgrade 2      Max HP: 7
3:30             Defeat The Pale (P20)           —
3:35             Final choice                    Ending
```

---

## Resource Availability Curve

### Oil Economy

The game's difficulty is primarily tuned through oil. The goal: the player should *almost always* feel a little low on oil, but never completely helpless unless they've made poor decisions.

| Stratum | Oil Sources per Room (avg) | Drain Rate (effective) | Net Oil Trend |
|---------|---------------------------|----------------------|---------------|
| 1 | 1.5 sconces/room + enemy drops | Low (lots of moss = less lantern needed) | Surplus. Player builds confidence. |
| 2 | 1.0 sconces/room + enemy drops | Medium (water areas drain more, but less combat) | Balanced. First taste of scarcity. |
| 3 | 0.75 sources/room + enemy drops | Medium-high (dark-fungi absorb oil passively in some rooms) | Slight deficit. Player must be strategic. |
| 4 | 0.5 sconces + ember vents (risk/reward) | High (heat zones 2x drain) | Deficit. Ember vents require timing/risk. |
| 5 | 0.5 sources/room, no vents | Very high (Pale suppresses light radius, requiring more pulses) | Critical. Every pulse counts. |

### Oil Flask Availability

| Source | Count | Total Oil |
|--------|-------|-----------|
| World pickups (Strata 1-4) | 8 | 240 |
| Briar's shop | Up to 6 purchasable | 180 |
| Harsk's Lab (secret) | 3 | 90 |
| Sable's cache (secret) | 3 | 90 |
| Total maximum | 20 | 600 |

A player who finds most flasks and uses them wisely will have enough. A player who misses secrets and wastes oil will struggle in Stratum 4-5 but not be softlocked (braziers fully restore oil, and there are always enough sconces to limp to the next brazier).

### Heart Economy

| Source | Hearts |
|--------|--------|
| Braziers (full heal) | 14 total across the game |
| Ember Drops (world) | 5 found in world |
| Ember Drops (shop) | 3 purchasable |
| Heart Upgrades | 2 (optional, +1 max each) |

Average distance between braziers: ~5-7 rooms. A player taking 1 heart damage every 2-3 rooms can survive between braziers. Taking damage every room means they'll die before reaching the next save — appropriate pressure.

---

## Difficulty Tuning Targets

### Per-Stratum Death Rate Targets

These are aspirational targets for an "average" player (familiar with action-adventure games but not speedrunners):

| Stratum | Target Deaths (first playthrough) | Notes |
|---------|----------------------------------|-------|
| Ashenwick | 0 | Tutorial, cannot die |
| Stratum 1 | 0-1 | Learning. Maybe 1 death to a dark pit. |
| Stratum 2 | 1-2 | First real challenge. Drowners are surprising. |
| Stratum 3 | 2-3 | Multiple paths mean some are harder. Mycelium Knights are tough. |
| Stratum 4 | 2-4 | Oil scarcity is punishing. Crucible is the skill check. |
| Stratum 5 | 3-5 | Inversion is disorienting. Void Tendrils are relentless. |
| Final Boss | 2-5 | Two phases, long fight. Expected to take multiple attempts. |
| **Total** | **10-20 deaths** | |

### Boss Difficulty Tuning

| Boss | Target Attempts | Tuning Levers |
|------|----------------|---------------|
| Snuffer | 1-2 | Torch relight cost, dive recovery window |
| Congregation | 2-3 | Scatter duration, number of specters, water pulse timing |
| Heartcap | 2-3 | Inhale warning time, spore burst damage, Phase 2 speed |
| Crucible | 3-4 | Vent timing, cold armor reduction %, charge speed |
| Pale Phase 1 | 2-3 | Void advance speed, anchor HP, tendril retract time |
| Pale Phase 2 | 3-5 | Heart flame exposure duration, dark pulse telegraph, mirror delay |

Each lever can be adjusted independently. Playtesting should focus on:
1. Is the player learning between attempts? (If not: telegraphing is too subtle)
2. Does the fight feel fair? (If not: hitboxes or timing windows need adjustment)
3. Is the fight too long? (If so: reduce boss HP, not player damage)

---

## Pacing Beats

The game alternates between tension and release. Key moments:

| Time | Beat | Tension Level | Purpose |
|------|------|---------------|---------|
| 0:00 | Village exploration | Low | Establish world, learn controls |
| 0:10 | First descent | Rising | Atmosphere shift, first enemies |
| 0:25 | Mirror Shard puzzle | Medium | First real puzzle challenge |
| 0:35 | Snuffer approach | High | Pre-boss tension, enemies intensify |
| 0:40 | Snuffer fight | Peak | First boss climax |
| 0:42 | Seal restoration | Release | Reward, power upgrade, feeling of progress |
| 0:45 | Drowned Galleries entry | Low-medium | New environment, beauty of cathedral |
| 1:10 | Congregation fight | Peak | Second boss |
| 1:12 | Seal restoration | Release | |
| 1:25 | Fungal Mezzanine hub | Low | Exploration freedom, multiple paths |
| 1:50 | Heartcap + Sable's journal | Peak -> Emotional | Story revelation, motivation shift |
| 2:15 | Ash Veins (heat pressure) | Sustained high | Resource scarcity creates constant tension |
| 2:50 | Crucible + finding Sable | Peak -> Emotional | Reunion, relief, new stakes |
| 3:00 | Pale Reach entry | Dread | Inversion, disorientation, everything changes |
| 3:15 | Hollow Wren encounter | Uncanny | Fighting yourself — thematic peak |
| 3:30 | Final boss Phase 1 | Peak | Desperation, pushing back the void |
| 3:32 | Final boss Phase 2 | Highest | Mirror fight, all skills tested |
| 3:35 | The choice | Profound silence | Contrast with intensity. Player decides. |
| 3:37 | Ending | Release / ambiguity | Emotional resolution. Credits. |

---

## Speedrun Considerations

While not designing for speedrunning specifically, a well-designed game naturally supports it. Notes for future consideration:

- **Sequence breaks:** The vertical world with shortcuts means skilled players could potentially skip parts of Stratum 3 (the most open area). This is fine — let it happen.
- **Boss optimization:** Each boss has a theoretical minimum-hit kill count. Snuffer: 6 pulses. Congregation: 8 pulses. Heartcap: 10 pulses. Crucible: 12 pulses. Pale: 12 pulses (4 anchors + 8 Phase 2 hits).
- **Oil routing:** Speed players will use narrow beam (slower drain) and minimize wide glow. The oil constraint creates interesting routing decisions.
- **Any% vs 100%:** Any% = reach an ending. 100% = all tablets, all hearts, all secrets. The two runs would feel very different.

---

## New Game+ (Tentative)

If implemented (see DESIGN.md open questions):

- All enemies have +1 HP.
- Oil drain rates increased by 25%.
- Boss patterns add one new attack each.
- Lore tablets have additional text (post-game context).
- Hollow Wren appears as a recurring enemy in ALL strata, not just Stratum 5.
- A new secret room in Stratum 5 reveals what happened after the chosen ending — implying both endings lead to the same place, centuries later.
