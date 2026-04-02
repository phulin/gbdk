# LANTERN DEPTHS — Audio Design

## Hardware

The Game Boy has 4 sound channels:

| Channel | Type | Capabilities |
|---------|------|-------------|
| CH1 | Pulse wave | Frequency sweep, 4 duty cycles (12.5%, 25%, 50%, 75%), volume envelope |
| CH2 | Pulse wave | Same as CH1 but no frequency sweep |
| CH3 | Wave | Programmable 4-bit 32-sample waveform, volume: 0%, 25%, 50%, 100% |
| CH4 | Noise | LFSR-based noise, variable frequency, volume envelope |

All channels: 4-bit volume (0-15), length counter, stereo panning (left/right).

---

## Sound Driver

We'll need a music/SFX driver that runs during VBlank. Options:

- **hUGEDriver** — Popular open-source GB music driver. Supports hUGETracker editor. Good community support. Recommended.
- **GBT Player** — Converts from MIDI. Less control but easier to author.

**Decision: Use hUGEDriver.** It gives us per-channel control needed for the dynamic audio this game requires.

### Dynamic Audio Requirements

The game has special audio needs beyond static track playback:

1. **Oil-based filtering:** As oil drops, music progressively loses channels. At 75% oil, full arrangement. At 50%, CH2 drops out. At 25%, CH3 drops out (melody + noise only). At 0%, silence except ambient noise on CH4.
2. **Stratum 5 corruption:** Music tracks from earlier strata replay but with detuned frequencies and irregular timing. This requires runtime pitch modification.
3. **Seamless transitions:** Moving between rooms shouldn't restart the music. Track continues, but can crossfade to a variant (e.g., approaching a boss door triggers a tension variant).

### Channel Allocation

During gameplay:
```
CH1: Melody / lead
CH2: Harmony / countermelody / arpeggios
CH3: Bass / pads (wave channel)
CH4: Percussion / ambient noise
```

During SFX, CH2 is temporarily stolen for sound effects (pulse attacks, pickups). The music composition must account for CH2 dropping out gracefully.

---

## Music Tracks

### Track List

| ID | Name | Area | BPM | Key | Duration | Notes |
|----|------|------|-----|-----|----------|-------|
| M01 | "Ashenwick" | Village | 80 | C minor | 32 bars (loop) | Warm folk melody. 3/4 time (waltz feel). |
| M02 | "The Descent" | Maw entrance, transitions | 100 | A minor | 16 bars (loop) | Tension builder. Descending bass line. Sparse. |
| M03 | "Wick and Stone" | Stratum 1 | 90 | D minor | 48 bars (loop) | Cautious exploration. CH1 plays a simple motif that echoes. Long silences between phrases. Water drip on CH4. |
| M04 | "The Snuffer" | Boss 1 | 140 | D minor | 32 bars (loop) | Frantic. Rapid pulse arpeggios. Flutter-like CH4 patterns. |
| M05 | "Hymn of the Drowned" | Stratum 2 | 70 | E-flat major | 64 bars (loop) | Cathedral reverb simulated via CH3 sustained chords with CH1/CH2 echoing each other offset by 2 beats. Solemn, beautiful. |
| M06 | "The Congregation" | Boss 2 | 120 | E-flat minor | 32 bars (loop) | Choral feel. CH1+CH2 in harmony (thirds). Wave of sound that builds and recedes. |
| M07 | "Spore Song" | Stratum 3 | 110 | F major | 48 bars (loop) | Playful, alien. Staccato notes. CH3 plays bubbly bass. CH4 uses organic-sounding noise patterns. |
| M08 | "The Heartcap" | Boss 3 | 100 | F minor | 32 bars (loop) | Pulsing, heartbeat-like. Bass drum pattern on CH4 (thud-thud, thud-thud). Builds intensity. |
| M09 | "Ember and Ash" | Stratum 4 | 130 | G minor | 48 bars (loop) | Driving, tense. Minor key power. Heavy CH4 percussion. CH1 does aggressive lead. |
| M10 | "The Crucible" | Boss 4 | 150 | G minor | 32 bars (loop) | Most intense track. Pounding rhythm. Alternates between two sections (cold=slow, hot=fast) matching boss phases. |
| M11 | "Pale Light" | Stratum 5 | Variable | Atonal | 48 bars (loop) | Fragments of M03, M05, M07, M09 stitched together and detuned. Tempo shifts. Channel 3 holds a dissonant drone. Deeply unsettling. |
| M12 | "The Pale" | Final boss | 140 | C minor | 64 bars (2 phases) | Phase 1: Chaotic, all channels maxed. Phase 2: Strips down to CH1 only — Wren's motif from M03, played against silence. Then builds back up as the fight intensifies. |
| M13 | "Rekindle" | Ending A | 70 | C major | 24 bars (no loop) | Resolution of the Ashenwick theme (M01) in major key. Bittersweet. Fades to silence. |
| M14 | "The Keeper's Vigil" | Ending B | 60 | C minor | 24 bars (no loop) | M01 melody played on CH3 (wave) alone — hollow, distant. A new low drone on CH1 accompanies it. Doesn't resolve. |
| M15 | "Title / Credits" | Menus | 90 | C minor -> C major | 48 bars | Opens with M02's motif, transitions through all stratum themes, ends on M13's resolution. A summary of the whole journey. |

### Total Music Data Estimate

Each track averages ~1KB in hUGEDriver format (pattern + instrument data). 15 tracks = ~15KB. Well within our ROM budget.

---

## Musical Motifs

### The Lamplighter's Theme (Primary Motif)

A 4-note ascending phrase: C - Eb - F - G (in C minor). Represents Wren, duty, and light.

- Heard in M01 (Ashenwick) as the main melody.
- Echoed in M03 (Stratum 1) as a background fragment.
- Submerged in M05 (Stratum 2) as a bass line.
- Distorted in M11 (Stratum 5) — notes arrive in wrong order.
- Triumphant in M12 Phase 2 — returns clearly when Wren fights back.
- Resolved in M13 (Rekindle ending) — played in major: C - E - F - G.
- Unresolved in M14 (Absorb ending) — played once, then fades into the drone.

### The Pale's Counter-Motif

G - F - Eb - C (the Lamplighter's Theme inverted, descending). Represents the Pale, hunger, and darkness.

- First heard subtly in M03 (Stratum 1) on CH3, backward — players won't notice consciously.
- More prominent in M09 (Stratum 4) as a bass counterpoint.
- Dominant in M11 (Stratum 5) — it plays as the lead while the Lamplighter's Theme is fragmented.
- In M12 (final boss), both motifs play simultaneously, clashing.

### The Seal Motif

A rising perfect fifth: C - G. Two notes, clean and bright. Plays when each seal is restored. Simple, memorable, satisfying.

---

## Sound Effects

### SFX Channel Policy

- SFX play on CH2 (pulse) and CH4 (noise).
- Music on CH2 is silenced during SFX playback, then resumes.
- CH1 (melody) and CH3 (bass) are NEVER interrupted by SFX to maintain musical coherence.
- If two SFX trigger simultaneously, the higher-priority one plays.

### SFX Table

| ID | Name | Channel | Priority | Duration | Description |
|----|------|---------|----------|----------|-------------|
| S01 | Lantern Pulse | CH2 | High | 6 frames | Bright ascending sweep (C5->C6 in 6 frames). The game's most-heard sound — must be satisfying. |
| S02 | Oil Pickup | CH2 | Medium | 12 frames | Quick 4-note ascending arpeggio (C-E-G-C). Positive confirmation. |
| S03 | Coin Pickup | CH2 | Low | 8 frames | Two-note ping (E5-G5). Short and sweet. |
| S04 | Damage Taken | CH2+CH4 | High | 15 frames | CH2: Descending tone (C5->C3). CH4: Short noise burst. |
| S05 | Heart Extinguish | CH2 | High | 20 frames | Breathy descending sweep with CH2 duty cycle change (50%->12.5%) for a "whoosh" quality. |
| S06 | Enemy Hit | CH4 | Medium | 8 frames | Short noise pop. Satisfying crunch. |
| S07 | Enemy Death | CH2+CH4 | Medium | 18 frames | Descending warble on CH2 + scattering noise on CH4. |
| S08 | Door Open | CH4 | Low | 24 frames | Low grinding noise. Long LFSR period for rumble quality. |
| S09 | Seal Restored | CH2+CH3 | Critical | 60 frames | Full chord: CH2 plays the seal motif (C-G), CH3 holds a C major chord. Held for 1 second. Overrides music briefly. |
| S10 | Flint Throw | CH4 | Medium | 6 frames | Short high-pitched noise tick. |
| S11 | Flint Bounce | CH4 | Medium | 4 frames | Quick noise ping, slightly lower pitch than throw. |
| S12 | Anchor Chain | CH4 | Medium | 12 frames | Metallic rattling — rapid noise with frequency modulation. |
| S13 | Smoke Pellet | CH4 | Low | 10 frames | Soft hiss — low-frequency noise, quick fade. |
| S14 | Moth Lure Place | CH2 | Low | 8 frames | Gentle flutter — rapid duty-cycle alternation on CH2. |
| S15 | Water Step | CH4 | Low | 4 frames | Tiny splash — very short noise burst. Plays every step in water. |
| S16 | Wren Death | CH2+CH4 | Critical | 30 frames | Lantern extinguish sound (S05) followed by low fade on both channels. Silence. |
| S17 | Menu Select | CH2 | Low | 4 frames | Single clean tone (G5). |
| S18 | Menu Confirm | CH2 | Low | 6 frames | Two-note confirmation (C5-E5). |
| S19 | Palette Inversion | CH2+CH4 | High | 15 frames | Chromatic sweep up on CH2 + noise swell on CH4. Jarring. |
| S20 | Brazier Save | CH2 | Medium | 24 frames | Warm ascending arpeggio (C-E-G-C-E), slower than oil pickup. Comforting. |
| S21 | Lantern Empty | CH2 | High | 12 frames | Descending whistle — lantern dying. Ends abruptly. |
| S22 | Boss Intro | CH2+CH4 | Critical | 30 frames | Low rumble (CH4) building to a sharp hit (CH2). Plays once before boss music begins. |
| S23 | Text Advance | CH2 | Low | 2 frames | Tiny click for each character of dialogue displayed. |

---

## Ambient Sound

In areas with sparse music (Stratum 1 and the Pale Reach), ambient sound fills the gap:

- **Water drips (S1):** CH4, very quiet, randomized timing (every 120-300 frames). Noise burst with fast decay.
- **Wind (S5):** CH4, slow low-frequency noise swell. Gentle, periodic.
- **Ember crackle (S4):** CH4, rapid short noise ticks at irregular intervals. Near lava/vents.
- **Fungal bubble (S3):** CH4, low-pitched pop. Random timing. Paired with bioluminescent flicker.
- **Void hum (S5):** CH3, continuous very low wave tone. Barely audible. Stratum 5 only. Gets louder near the Pale.

These ambient sounds are layered independently of music. In areas with full music, ambient sounds are suppressed to avoid channel conflicts.

---

## Audio Memory Budget

```
Music data:       ~15 KB (15 tracks)
SFX data:         ~2 KB (23 effects, most are just envelope + frequency parameters)
Wave samples:     ~0.5 KB (16 wave patterns for CH3 variety)
Driver code:      ~2 KB (hUGEDriver)
Total:            ~19.5 KB

Allocated ROM:    Banks 8-10 (48 KB) — plenty of headroom
```

---

## Implementation Notes

### Oil-Based Music Fading

The music driver needs a custom hook that checks the current oil level each frame and enables/disables channels:

```
Oil 76-100: All 4 channels active
Oil 51-75:  CH2 silenced (harmony drops)
Oil 26-50:  CH2 + CH3 silenced (melody + percussion only)
Oil 1-25:   CH2 + CH3 + CH1 at 50% volume
Oil 0:      All music silenced. Only ambient CH4 remains.
```

This creates a powerful feedback loop — as oil drops, the music thins, creating tension that reinforces the gameplay pressure.

### Boss Music Phase Switching

Boss tracks (M04, M06, M08, M10, M12) need to support phase transitions:
- Track is composed in two sections.
- Driver receives a "phase" flag from the game logic.
- At the next bar boundary, driver jumps to the corresponding section.
- This ensures transitions are musically clean (never mid-measure).

For M10 (Crucible), the hot/cold phase switching happens more frequently (every few seconds). The track alternates between 120 BPM and 150 BPM sections, with the driver crossfading by letting the current bar finish before switching.

### Stratum 5 Corruption

M11 (Pale Light) is not a single composed track. It's a runtime system:
1. Load pattern data from M03, M05, M07, or M09 (selected by current room).
2. Apply pitch offset table (slight detuning — +/- 1-2 semitones per note).
3. Apply timing jitter (notes delayed or advanced by 1-2 ticks randomly).
4. CH3 holds a constant dissonant drone (tritone interval).
5. Every 16 bars, the source track switches abruptly.

This creates a feeling of familiarity-gone-wrong — the player almost recognizes the music but it's unsettling.
