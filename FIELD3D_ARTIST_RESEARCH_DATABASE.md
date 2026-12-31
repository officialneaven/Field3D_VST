# FIELD3D ARTIST RESEARCH DATABASE — v1.0

Research date: **2026-12-31** · Scope: **60 artist / producer / engineer profiles** covering all 15 genre families in `FIELD3D_MASTER_GENRE_TAXONOMY.md` (4 profiles per family).

> **Legal and epistemic boundary.** Every preset idea in this database is an **original Field3D design interpretation** derived from publicly observable aesthetic traits. No commercial preset file was copied, no private session, chain, or artist-authentic preset is claimed, and artist names are never used as preset titles. Artist references in metadata point to *stylistic research leads* only.

## 0. Research protocol and confidence

Evidence was collected in the taxonomy §9 order: (1) official artist/producer site → (2) official sample/preset products → (3) first-party interviews and walkthroughs → (4) credible engineering publications → (5) credits/collaborators → (6) clearly labeled secondary tutorials.

| Grade | Meaning |
|---|---|
| **A** | First-party: official product, artist interview, or direct technical walkthrough |
| **B** | Strong secondary: established engineering publication or detailed credited breakdown |
| **C** | Indicative: tutorial, overview essay, or community discussion |
| **U** | Unverified: hypothesis only; never presented as fact |

**Important limitation.** Field3D is a single stereo-input / stereo-output effect with 11 parameters (`x, y, z, spread, center, pan, width, room, ceiling, saturation, compress`). It has **no HRTF/binaural renderer, no true height localization, no head tracking, no frequency-dependent XYZ, no room convolution, no inter-instance scene sync, and no automatic genre/source classification** (taxonomy §13). Consequently every spatial character below is *design intent* expressed through gain, stereo M/S balance, cross-fed early reflections, one-pole air absorption, soft saturation, peak compression and a soft ceiling — not a physical 3D room model.

**Coordinate convention:** X −1…+1 L/R; Y −1…+1 with FRONT = −Y, REAR = +Y; Z −1…+1 Down/Up. In the current DSP, `y > 0` attenuates depth gain (`1 − 0.35·y`) and `z < 0` lowers a one-pole low-pass cutoff (`sampleRate·(0.45 − 0.25·|z|)`, 500 Hz floor).

### Summary index (60 profiles)

| ID | Artist / team | Family | Subgenre IDs | Primary stems | Space | Max conf. | Sources | Blueprint links |
|---|---|---|---|---|---|---|---:|---|
| AR-001 | KSHMR (Niles Hollowell-Dhar) | EDM | EDM-001, EDM-004 | STEM-07, STEM-14, STEM-16, STEM-24 | SPACE-15 (Cinematic) | A | 3 | BP-013 |
| AR-002 | deadmau5 (Joel Zimmerman) | EDM | EDM-001, CLUB-006 | STEM-16, STEM-22, STEM-23 | SPACE-03 (Deep) | B | 1 | BP-013 |
| AR-003 | Eric Prydz | EDM | EDM-001, CLUB-006, CLUB-010 | STEM-16, STEM-22, STEM-07 | SPACE-09 (Elevated) | A | 2 | BP-013 |
| AR-004 | Avicii (Tim Bergling) | EDM | EDM-002, EDM-014 | STEM-16, STEM-17, STEM-01 | SPACE-02 (Panoramic) | A | 2 | BP-013 |
| AR-005 | Carl Cox | CLUB | CLUB-010, CLUB-012 | STEM-07, STEM-13, STEM-11 | SPACE-10 (Underground) | A | 2 | BP-011 |
| AR-006 | Charlotte de Witte | CLUB | CLUB-010, CLUB-014 | STEM-07, STEM-13, STEM-03, STEM-24 | SPACE-10 (Underground) | A | 2 | BP-011 |
| AR-007 | Disclosure | CLUB | CLUB-001, CLUB-002 | STEM-07, STEM-13, STEM-01, STEM-18 | SPACE-07 (Room) | B | 1 | BP-019 |
| AR-008 | Black Coffee | CLUB | CLUB-007, CLUB-001 | STEM-11, STEM-13, STEM-07 | SPACE-05 (Immersive) | B | 1 | BP-019 |
| AR-009 | Skrillex (Sonny Moore) | BASS | BASS-009, EDM-009 | STEM-14, STEM-13, STEM-08, STEM-24 | SPACE-16 (Experimental) | A | 2 | BP-011 |
| AR-010 | Fred again.. | BASS | BASS-011, POP-008 | STEM-13, STEM-05, STEM-01, STEM-24 | SPACE-04 (Floating) | A | 2 | BP-010, BP-011 |
| AR-011 | Burial | BASS | BASS-010, BASS-011 | STEM-13, STEM-24, STEM-01, STEM-08 | SPACE-03 (Deep) | A | 2 | BP-015 |
| AR-012 | Rusko | BASS | BASS-009, EDM-009 | STEM-14, STEM-13, STEM-16 | SPACE-10 (Underground) | B | 1 | BP-011 |
| AR-013 | Max Martin | POP | POP-001, POP-002 | STEM-01, STEM-02, STEM-07 | SPACE-01 (Intimate) | A | 2 | BP-006 |
| AR-014 | Jack Antonoff | POP | POP-001, POP-007, ACO-004 | STEM-01, STEM-02, STEM-08, STEM-18 | SPACE-07 (Room) | A | 2 | BP-006, BP-010 |
| AR-015 | Pharrell Williams | POP | POP-001, RNB-010 | STEM-01, STEM-02, STEM-09, STEM-13 | SPACE-07 (Room) | A | 1 | BP-006, BP-019 |
| AR-016 | Taylor Swift (pop productions) | POP | POP-001, ACO-004 | STEM-01, STEM-18, STEM-20 | SPACE-01 (Intimate) | A | 2 | BP-006, BP-018 |
| AR-017 | D'Angelo | RNB | RNB-003, RNB-001 | STEM-01, STEM-02, STEM-15, STEM-18 | SPACE-07 (Room) | B | 2 | BP-017, BP-019 |
| AR-018 | Erykah Badu | RNB | RNB-003, RNB-001 | STEM-01, STEM-15, STEM-18, STEM-08 | SPACE-07 (Room) | A | 2 | BP-017, BP-019 |
| AR-019 | Kaytranada | RNB | RNB-002, RNB-013, CLUB-001 | STEM-13, STEM-08, STEM-18, STEM-01 | SPACE-07 (Room) | A | 2 | BP-010, BP-019 |
| AR-020 | Nile Rodgers | RNB | RNB-010, RNB-014 | STEM-20, STEM-15, STEM-09 | SPACE-07 (Room) | A | 1 | BP-019 |
| AR-021 | Mike Dean | RAP | RAP-001, RAP-014 | STEM-13, STEM-16, STEM-22, STEM-24 | SPACE-10 (Underground) | A | 2 | BP-011 |
| AR-022 | Metro Boomin | RAP | RAP-001, RAP-005 | STEM-13, STEM-16, STEM-10, STEM-22 | SPACE-10 (Underground) | B | 1 | BP-011 |
| AR-023 | J Dilla | RAP | RAP-002, RAP-008, RAP-009 | STEM-08, STEM-07, STEM-13, STEM-18 | SPACE-01 (Intimate) | A | 2 | BP-017 |
| AR-024 | Madlib | RAP | RAP-007, RAP-009 | STEM-18, STEM-07, STEM-13, STEM-24 | SPACE-16 (Experimental) | A | 1 | BP-017 |
| AR-025 | Kevin Shields (My Bloody Valentine) | ROCK | ROCK-003, DREAM-002 | STEM-20, STEM-01, STEM-08, STEM-24 | SPACE-05 (Immersive) | A | 3 | BP-002 |
| AR-026 | Alan Moulder | ROCK | ROCK-003, DREAM-002 | STEM-20, STEM-07, STEM-08 | SPACE-07 (Room) | B | 2 | BP-002, BP-007 |
| AR-027 | Adam Jones (Tool) | ROCK | ROCK-009, ROCK-014, MET-007 | STEM-20, STEM-07, STEM-15, STEM-24 | SPACE-07 (Room) | A | 1 | BP-007, BP-008 |
| AR-028 | Thom Yorke (Radiohead) | ROCK | ROCK-014, ROCK-003 | STEM-01, STEM-20, STEM-24, STEM-16 | SPACE-16 (Experimental) | A | 2 | BP-008, BP-009 |
| AR-029 | Robin Guthrie (Cocteau Twins) | DREAM | DREAM-001, DREAM-004 | STEM-20, STEM-01, STEM-22, STEM-24 | SPACE-14 (Ethereal) | A | 2 | BP-001 |
| AR-030 | Neil Halstead (Slowdive) | DREAM | DREAM-001, DREAM-002 | STEM-20, STEM-01, STEM-22 | SPACE-14 (Ethereal) | A | 2 | BP-001, BP-002 |
| AR-031 | Beach House (Victoria Legrand & Alex Scally) | DREAM | DREAM-001, DREAM-005 | STEM-20, STEM-01, STEM-18, STEM-22 | SPACE-04 (Floating) | A | 2 | BP-001 |
| AR-032 | Brian Wilson (Beach Boys) | DREAM | POP-010, POP-013, DREAM-001 | STEM-02, STEM-18, STEM-19, STEM-01 | SPACE-06 (Hall) | B | 2 | BP-001, BP-014 |
| AR-033 | Depeche Mode (Alan Wilder / Daniel Miller) | SYNTH | SYNTH-001, SYNTH-002 | STEM-16, STEM-15, STEM-08, STEM-22 | SPACE-02 (Panoramic) | A | 2 | BP-020, BP-006 |
| AR-034 | Vince Clarke | SYNTH | SYNTH-001, SYNTH-003, SYNTH-009 | STEM-16, STEM-17, STEM-23 | SPACE-02 (Panoramic) | A | 2 | BP-020, BP-006 |
| AR-035 | Kavinsky | SYNTH | SYNTH-005, SYNTH-006 | STEM-16, STEM-13, STEM-22, STEM-23 | SPACE-15 (Cinematic) | B | 1 | BP-005 |
| AR-036 | The Midnight (Tim McEwan & Tyler Lyle) | SYNTH | SYNTH-005, SYNTH-008 | STEM-16, STEM-21, STEM-22, STEM-01 | SPACE-02 (Panoramic) | B | 2 | BP-005 |
| AR-037 | Tatsuro Yamashita | CITY | CITY-001, CITY-004 | STEM-18, STEM-15, STEM-08, STEM-02 | SPACE-01 (Intimate) | A | 3 | BP-003, BP-004, BP-017 |
| AR-038 | Mariya Takeuchi | CITY | CITY-001, CITY-008 | STEM-01, STEM-02, STEM-18, STEM-15 | SPACE-01 (Intimate) | B | 2 | BP-003, BP-006 |
| AR-039 | Toshiki Kadomatsu | CITY | CITY-003, CITY-005 | STEM-16, STEM-18, STEM-07, STEM-21 | SPACE-02 (Panoramic) | B | 2 | BP-003, BP-005 |
| AR-040 | Eiichi Ohtaki | CITY | CITY-001, CITY-002 | STEM-18, STEM-15, STEM-20, STEM-01 | SPACE-07 (Room) | B | 2 | BP-003, BP-018 |
| AR-041 | Brian Eno | AMB | AMB-001, AMB-003 | STEM-22, STEM-24, STEM-18 | SPACE-03 (Deep) | A | 3 | BP-015 |
| AR-042 | Jon Hopkins | AMB | AMB-001, AMB-005, AMB-006 | STEM-18, STEM-22, STEM-24, STEM-13 | SPACE-05 (Immersive) | A | 2 | BP-015, BP-012 |
| AR-043 | Autechre (Sean Booth & Rob Brown) | AMB | AMB-006, AMB-010 | STEM-24, STEM-16, STEM-10, STEM-22 | SPACE-16 (Experimental) | A | 1 | BP-015 |
| AR-044 | Boards of Canada | AMB | AMB-008, AMB-001 | STEM-18, STEM-22, STEM-24, STEM-10 | SPACE-04 (Floating) | C | 2 | BP-015 |
| AR-045 | Herbie Hancock | JAZZ | JAZZ-005, JAZZ-004 | STEM-18, STEM-16, STEM-15, STEM-11 | SPACE-02 (Panoramic) | A | 2 | BP-017 |
| AR-046 | Robert Glasper | JAZZ | JAZZ-008, JAZZ-005, RNB-003 | STEM-18, STEM-08, STEM-15, STEM-01 | SPACE-07 (Room) | A | 1 | BP-017 |
| AR-047 | Miles Davis | JAZZ | JAZZ-004, JAZZ-005 | STEM-21, STEM-18, STEM-22 | SPACE-03 (Deep) | A | 2 | BP-017, BP-014 |
| AR-048 | Snarky Puppy (Michael League) | JAZZ | JAZZ-005, JAZZ-009 | STEM-15, STEM-18, STEM-19, STEM-11 | SPACE-07 (Room) | A | 2 | BP-017, BP-014 |
| AR-049 | Bon Iver (Justin Vernon / Zach Hanson) | ACO | ACO-002, ACO-006, POP-015 | STEM-01, STEM-20, STEM-18, STEM-08 | SPACE-04 (Floating) | A | 1 | BP-018, BP-010 |
| AR-050 | Fleet Foxes | ACO | ACO-002, ACO-005, ROCK-004 | STEM-02, STEM-20, STEM-01 | SPACE-06 (Hall) | B | 1 | BP-018 |
| AR-051 | Sufjan Stevens | ACO | ACO-004, ACO-006, POP-010 | STEM-01, STEM-20, STEM-18, STEM-19 | SPACE-07 (Room) | A | 1 | BP-018 |
| AR-052 | The National (Aaron Dessner) | ACO | ACO-002, ROCK-004 | STEM-01, STEM-08, STEM-20, STEM-18 | SPACE-07 (Room) | B | 1 | BP-018, BP-007 |
| AR-053 | Hans Zimmer | CIN | CIN-002, CIN-006, CIN-003 | STEM-22, STEM-13, STEM-19, STEM-24 | SPACE-15 (Cinematic) | A | 3 | BP-014, BP-008 |
| AR-054 | Ludwig Göransson | CIN | CIN-001, CIN-002, CIN-009 | STEM-19, STEM-16, STEM-13, STEM-11 | SPACE-06 (Hall) | A | 1 | BP-014 |
| AR-055 | Tom Holkenborg (Junkie XL) | CIN | CIN-002, CIN-003 | STEM-16, STEM-07, STEM-19, STEM-24 | SPACE-15 (Cinematic) | B | 2 | BP-014 |
| AR-056 | Ramin Djawadi | CIN | CIN-001, CIN-008 | STEM-19, STEM-18, STEM-21, STEM-22 | SPACE-06 (Hall) | B | 1 | BP-014 |
| AR-057 | Meshuggah | MET | MET-010, MET-007 | STEM-20, STEM-07, STEM-15 | SPACE-07 (Room) | A | 2 | BP-016 |
| AR-058 | Gojira | MET | MET-003, MET-007 | STEM-20, STEM-08, STEM-15, STEM-24 | SPACE-07 (Room) | B | 1 | BP-016, BP-008 |
| AR-059 | Tue Madsen (Meshuggah / Behemoth engineer) | MET | MET-010, MET-003 | STEM-20, STEM-07, STEM-15 | SPACE-07 (Room) | A | 1 | BP-016 |
| AR-060 | Devin Townsend | MET | MET-007, MET-008, CIN-002 | STEM-20, STEM-04, STEM-22, STEM-07 | SPACE-15 (Cinematic) | A | 2 | BP-016, BP-014, BP-008 |

---

## AR-001 — KSHMR (Niles Hollowell-Dhar)

### 1. Identity and context
- **Artist / producer:** KSHMR (Niles Hollowell-Dhar) — Producer / sound designer
- **Genre family:** EDM · **Subgenres:** EDM-001, EDM-004
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Waves Audio — KSHMR: Giving Dance Music the Human Touch (2017)](https://www.waves.com/kshmr-giving-dance-music-the-human-touch) | First-party | KSHMR states he tries to avoid the Haas effect, prefers many distinct localized sounds over one widened sound, and sometimes cuts side information on kick transients. | **A** |
| [Waves Audio — KSHMR: Giving Dance Music the Human Touch (2017)](https://www.waves.com/kshmr-giving-dance-music-the-human-touch) | First-party | He describes starting from a great mono signal and filling the stereo field with reverb or delay, and releasing royalty-free sample packs via Splice. | **A** |
| [The Guardian — producer who found accidental K-pop fame (2023)](https://www.theguardian.com/music/2023/oct/23/kshmr-niles-hollowell-dhar-producer-splice) | First-party | The Guardian documents Sounds of Kshmr sample packs and his first-party account of sample-pack creation. | **A** |

### 3. Observable sound signature
- Big but articulated festival drops; humanized pitch/articulation; controlled stereo transients; mono-first core

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-07, STEM-14, STEM-16, STEM-24.

### 5. Publicly documented tools / products
- Documented in evidence: He describes starting from a great mono signal and filling the stereo field with reverb or delay, and releasing royalty-free sample packs via Splice.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-07, STEM-14, STEM-16, STEM-24
- **Spatial character:** `SPACE-15` — Cinematic (design intent, not physical localization)
- **Macro rationale:** Mono-first center with modest spread and short-room cross-feed; kick-transient side control is approximated by keeping room and sideGain low rather than Haas widening.
- **Blueprint links:** BP-013

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.55 | -0.55 (front/direct) |
| `z` | 0.15 | +0.15 (elevated / no air LP) |
| `spread` | 0.42 | 0.42 (side gain factor 0.84 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 0.95 | 0.95 (side multiplier) |
| `room` | 0.22 | 0.22 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.14 | 0.14 (tanh drive) |
| `compress` | 0.24 | 0.24 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-002 — deadmau5 (Joel Zimmerman)

### 1. Identity and context
- **Artist / producer:** deadmau5 (Joel Zimmerman) — Producer / electronic artist
- **Genre family:** EDM · **Subgenres:** EDM-001, CLUB-006
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [EDM.com / Spin — Carl Cox and deadmau5 Kat Calls (2020)](https://edm.com/events/carl-cox-and-deadmau5-interview/) | Secondary | Spin/Kat Calls coverage documents his long-running collaboration with Carl Cox and his move between melodic progressive material and techno aliases. | **B** |

### 3. Observable sound signature
- Long-form progressive builds; layered synth chords; restrained transition density; wide-but-centered pads

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-16, STEM-22, STEM-23.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-16, STEM-22, STEM-23
- **Spatial character:** `SPACE-03` — Deep (design intent, not physical localization)
- **Macro rationale:** Rear-biased elevation and moderate side gain build a deep progressive field while retaining a solid mono center.
- **Blueprint links:** BP-013

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | 0.35 | +0.35 (rear/diffuse) |
| `z` | 0.35 | +0.35 (elevated / no air LP) |
| `spread` | 0.68 | 0.68 (side gain factor 1.36 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.25 | 1.25 (side multiplier) |
| `room` | 0.42 | 0.42 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.08 | 0.08 (tanh drive) |
| `compress` | 0.10 | 0.10 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-003 — Eric Prydz

### 1. Identity and context
- **Artist / producer:** Eric Prydz — Producer / DJ
- **Genre family:** EDM · **Subgenres:** EDM-001, CLUB-006, CLUB-010
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Your EDM — Eric Prydz with Zane Lowe (2016)](https://www.youredm.com/2016/02/08/eric-prydz-sits-down-with-zane-lowe-to-talk-production-swedish-house-mafia-and-call-on-me/) | First-party | In a Zane Lowe interview Prydz prioritizes the track over commercial compromise and describes long-form instrumental material such as 'Opus'. | **A** |
| [Your EDM — Eric Prydz on RA Exchange (2015)](https://www.youredm.com/2015/12/19/resident-advisor-sits-with-eric-prydz-for-45-minute-interview/) | Secondary | RA Exchange coverage quotes his alias split: Pryda as melodic/experimental, Cirez D as club-oriented European techno. | **B** |

### 3. Observable sound signature
- Long-form melodic arcs; high-contrast arrangement; layered synth leads and expansive but disciplined width

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-16, STEM-22, STEM-07.

### 5. Publicly documented tools / products
- Documented in evidence: RA Exchange coverage quotes his alias split: Pryda as melodic/experimental, Cirez D as club-oriented European techno.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-16, STEM-22, STEM-07
- **Spatial character:** `SPACE-09` — Elevated (design intent, not physical localization)
- **Macro rationale:** Slight forward lead placement with elevated Z and controlled width gives a wide melodic image without delaying the transient core.
- **Blueprint links:** BP-013

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.15 | -0.15 (front/direct) |
| `z` | 0.45 | +0.45 (elevated / no air LP) |
| `spread` | 0.62 | 0.62 (side gain factor 1.24 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.28 | 1.28 (side multiplier) |
| `room` | 0.30 | 0.30 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.06 | 0.06 (tanh drive) |
| `compress` | 0.12 | 0.12 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-004 — Avicii (Tim Bergling)

### 1. Identity and context
- **Artist / producer:** Avicii (Tim Bergling) — Producer / DJ
- **Genre family:** EDM · **Subgenres:** EDM-002, EDM-014
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [1001Tracklists — KSHMR: Progressing Into New Worlds (2016)](https://www.1001tracklists.com/stories/qq02tl/kshmr-progressing-into-new-worlds/index.html) | First-party | KSHMR, in a first-party interview, praises Avicii's melodies as a league of their own and cites the evolution from 'Levels' onward. | **A** |
| [Waves Audio — KSHMR: Giving Dance Music the Human Touch (2017)](https://www.waves.com/kshmr-giving-dance-music-the-human-touch) | Secondary | Broad stylistic perception: bright, hook-forward plucks and lead motifs in festival arrangements; exact plugin chains are not verified here. | **C** |

### 3. Observable sound signature
- Direct melodic hooks; bright plucks; open choruses; mid-forward lead presence

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-16, STEM-17, STEM-01.

### 5. Publicly documented tools / products
- Documented in evidence: Broad stylistic perception: bright, hook-forward plucks and lead motifs in festival arrangements; exact plugin chains are not verified here.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-16, STEM-17, STEM-01
- **Spatial character:** `SPACE-02` — Panoramic (design intent, not physical localization)
- **Macro rationale:** Forward, clear lead position with gentle lateral spread and low diffusion keeps the hook intelligible in a dense mix.
- **Blueprint links:** BP-013

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.35 | -0.35 (front/direct) |
| `z` | 0.30 | +0.30 (elevated / no air LP) |
| `spread` | 0.55 | 0.55 (side gain factor 1.10 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.18 | 1.18 (side multiplier) |
| `room` | 0.20 | 0.20 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.05 | 0.05 (tanh drive) |
| `compress` | 0.14 | 0.14 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-005 — Carl Cox

### 1. Identity and context
- **Artist / producer:** Carl Cox — DJ / recording artist
- **Genre family:** CLUB · **Subgenres:** CLUB-010, CLUB-012
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Groove — Carl Cox interview (2024)](https://groove.de/2024/01/03/carl-cox-das-waere-als-wuerde-man-sich-selbst-grundlos-bestrafen/) | First-party | In a Groove interview Cox describes combining UK breakbeats with techno, three-deck mixing, and making modular-influenced album material without grid-only placement. | **A** |
| [EDM.com / Spin — Carl Cox and deadmau5 Kat Calls (2020)](https://edm.com/events/carl-cox-and-deadmau5-interview/) | Secondary | Spin/Kat Calls documents his remix of deadmau5 & The Neptunes 'Pomegranate' with club basslines at 128 BPM. | **B** |

### 3. Observable sound signature
- Groove-led techno propulsion; percussive swing; functional club low end; uncluttered midrange

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-07, STEM-13, STEM-11.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-07, STEM-13, STEM-11
- **Spatial character:** `SPACE-10` — Underground (design intent, not physical localization)
- **Macro rationale:** Tight front-low center with minimal side gain and short room preserves kick/bass phase correlation on club PA systems.
- **Blueprint links:** BP-011

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.80 | -0.80 (front/direct) |
| `z` | -0.15 | -0.15 (low / darkened air) |
| `spread` | 0.28 | 0.28 (side gain factor 0.56 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 0.78 | 0.78 (side multiplier) |
| `room` | 0.12 | 0.12 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.10 | 0.10 (tanh drive) |
| `compress` | 0.16 | 0.16 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-006 — Charlotte de Witte

### 1. Identity and context
- **Artist / producer:** Charlotte de Witte — Producer / DJ
- **Genre family:** CLUB · **Subgenres:** CLUB-010, CLUB-014
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [The Playground — Five Minutes With Charlotte de Witte (2017)](https://playsubdomain.theplayground.co.uk/exclusive-interview-five-minutes-with-charlotte-de-witte/) | First-party | In a 2017 interview she describes her sound as 'stripped techno' at 126–127 BPM with aggressive, dancefloor-effective beats and hypnotic vocals. | **A** |
| [The Playground — Five Minutes With Charlotte de Witte (2017)](https://playsubdomain.theplayground.co.uk/exclusive-interview-five-minutes-with-charlotte-de-witte/) | First-party | She names Soundtoys Tremolator for randomising effects and Sie-Q for depth and limiting, plus Elektron Analog Four. | **A** |

### 3. Observable sound signature
- Stripped, forceful low end; dark sparse arrangement; hypnotic vocal fragments; compact stereo image

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-07, STEM-13, STEM-03, STEM-24.

### 5. Publicly documented tools / products
- Documented in evidence: She names Soundtoys Tremolator for randomising effects and Sie-Q for depth and limiting, plus Elektron Analog Four.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-07, STEM-13, STEM-03, STEM-24
- **Spatial character:** `SPACE-10` — Underground (design intent, not physical localization)
- **Macro rationale:** Very low spread and short room keep 808/sub and kick mono-compatible while light saturation adds upper harmonic audibility on small speakers.
- **Blueprint links:** BP-011

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.85 | -0.85 (front/direct) |
| `z` | -0.20 | -0.20 (low / darkened air) |
| `spread` | 0.22 | 0.22 (side gain factor 0.44 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 0.70 | 0.70 (side multiplier) |
| `room` | 0.08 | 0.08 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -2.00 | -2.0 dB (soft ceiling) |
| `saturation` | 0.18 | 0.18 (tanh drive) |
| `compress` | 0.22 | 0.22 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-007 — Disclosure

### 1. Identity and context
- **Artist / producer:** Disclosure — Producer duo
- **Genre family:** CLUB · **Subgenres:** CLUB-001, CLUB-002
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [GRAMMY.com — A Timeline Of House Music (2025)](https://www.grammy.com/news/house-music-timeline-important-artists-songs-moments/) | Secondary | GRAMMY.com's house timeline identifies Disclosure (Settle, 2013; 'Latch') as bringing classic house and UK garage influences to mainstream charts. | **B** |

### 3. Observable sound signature
- Warm house/garage groove; crisp shuffled percussion; vocal-friendly midrange; polished but grounded stereo

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-07, STEM-13, STEM-01, STEM-18.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-07, STEM-13, STEM-01, STEM-18
- **Spatial character:** `SPACE-07` — Room (design intent, not physical localization)
- **Macro rationale:** Balanced near-front center with restrained room reflections suits house drums and bass while leaving room for a lead vocal.
- **Blueprint links:** BP-019

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.65 | -0.65 (front/direct) |
| `z` | -0.05 | -0.05 (neutral) |
| `spread` | 0.40 | 0.40 (side gain factor 0.80 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 0.95 | 0.95 (side multiplier) |
| `room` | 0.24 | 0.24 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.08 | 0.08 (tanh drive) |
| `compress` | 0.16 | 0.16 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-008 — Black Coffee

### 1. Identity and context
- **Artist / producer:** Black Coffee — Producer / DJ
- **Genre family:** CLUB · **Subgenres:** CLUB-007, CLUB-001
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [GRAMMY.com — A Timeline Of House Music (2025)](https://www.grammy.com/news/house-music-timeline-important-artists-songs-moments/) | Secondary | GRAMMY.com identifies Black Coffee as a global flagbearer of Afro house with percussive, enveloping productions. | **B** |

### 3. Observable sound signature
- Layered hand percussion; warm round bass; organic depth; spacious but grounded groove

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-11, STEM-13, STEM-07.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-11, STEM-13, STEM-07
- **Spatial character:** `SPACE-05` — Immersive (design intent, not physical localization)
- **Macro rationale:** Slightly deeper placement with moderate spread supports enveloping percussion while the low end stays centered.
- **Blueprint links:** BP-019

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.40 | -0.40 (front/direct) |
| `z` | -0.05 | -0.05 (neutral) |
| `spread` | 0.52 | 0.52 (side gain factor 1.04 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.10 | 1.10 (side multiplier) |
| `room` | 0.38 | 0.38 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.10 | 0.10 (tanh drive) |
| `compress` | 0.14 | 0.14 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-009 — Skrillex (Sonny Moore)

### 1. Identity and context
- **Artist / producer:** Skrillex (Sonny Moore) — Producer / DJ
- **Genre family:** BASS · **Subgenres:** BASS-009, EDM-009
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [MusicRadar / Computer Music — Interview: Skrillex (2011)](https://www.musicradar.com/news/tech/interview-skrillex-on-ableton-live-plug-ins-production-and-more-510973) | First-party | In a 2011 Computer Music/MusicRadar interview Skrillex names FM8, Massive and Operator for monster bass, iZotope Trash and Ohmicide for distortion, and describes transient-heavy 200 Hz impact. | **A** |
| [Dazed — What is brostep? (2024)](https://www.dazeddigital.com/music/article/64343/1/what-is-brostep-five-key-tracks-skrillex-fred-again-dubstep) | Secondary | Dazed traces his 2010 brostep breakthrough and the 2023 'Rumble' return with Fred again.. and Flowdan. | **B** |

### 3. Observable sound signature
- Aggressive midrange bass motion; sharp transient edits; high-contrast spectral jumps; dense but punctuated

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-14, STEM-13, STEM-08, STEM-24.

### 5. Publicly documented tools / products
- Documented in evidence: In a 2011 Computer Music/MusicRadar interview Skrillex names FM8, Massive and Operator for monster bass, iZotope Trash and Ohmicide for distortion, and describes transient-heavy 200 Hz impact.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-14, STEM-13, STEM-08, STEM-24
- **Spatial character:** `SPACE-16` — Experimental (design intent, not physical localization)
- **Macro rationale:** Low Z darkens the top end while tanh saturation adds harmonic bite; center remains solid so bass translation survives folding to mono.
- **Blueprint links:** BP-011

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.45 | -0.45 (front/direct) |
| `z` | -0.25 | -0.25 (low / darkened air) |
| `spread` | 0.36 | 0.36 (side gain factor 0.72 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 0.90 | 0.90 (side multiplier) |
| `room` | 0.16 | 0.16 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -2.00 | -2.0 dB (soft ceiling) |
| `saturation` | 0.34 | 0.34 (tanh drive) |
| `compress` | 0.26 | 0.26 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-010 — Fred again..

### 1. Identity and context
- **Artist / producer:** Fred again.. — Producer / artist
- **Genre family:** BASS · **Subgenres:** BASS-011, POP-008
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [MusicRadar — Fred again.. 'Jungle' bass cable sample (2023)](https://www.musicradar.com/news/fred-again-jungle-bass-sound-dodgy-audio-cable) | First-party | Fred again.. publicly revealed that the bass in 'Jungle' was a sample of mains hum from a faulty cable recorded on an iPhone, then chopped and re-pitched in Logic. | **A** |
| [Dazed — What is brostep? (2024)](https://www.dazeddigital.com/music/article/64343/1/what-is-brostep-five-key-tracks-skrillex-fred-again-dubstep) | Secondary | Dazed documents his collaborations with Skrillex and Flowdan on 'Rumble'. | **B** |

### 3. Observable sound signature
- Found-sound intimacy; punchy sampled low end; abrupt drops into sparse space; emotionally direct vocal chops

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-13, STEM-05, STEM-01, STEM-24.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-13, STEM-05, STEM-01, STEM-24
- **Spatial character:** `SPACE-04` — Floating (design intent, not physical localization)
- **Macro rationale:** Close front-low sample core with a small, controlled room tail gives intimacy without washing out the sampled transient.
- **Blueprint links:** BP-010, BP-011

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.60 | -0.60 (front/direct) |
| `z` | -0.15 | -0.15 (low / darkened air) |
| `spread` | 0.45 | 0.45 (side gain factor 0.90 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.05 | 1.05 (side multiplier) |
| `room` | 0.26 | 0.26 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.16 | 0.16 (tanh drive) |
| `compress` | 0.20 | 0.20 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-011 — Burial

### 1. Identity and context
- **Artist / producer:** Burial — Producer
- **Genre family:** BASS · **Subgenres:** BASS-010, BASS-011
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Yahoo — How Burial produced Untrue on Sound Forge (2024)](https://www.yahoo.com/entertainment/burial-produced-21st-century-most-092815366.html) | First-party | Burial told Blackdown he worked in Sony Sound Forge on a grid-less timeline because he had no formal training; cited in Yahoo's retrospective. | **A** |
| [MusicRadar — Classic interview: Four Tet (2022)](https://www.musicradar.com/news/four-tet-in-the-studio-interview) | Secondary | Four Tet's first-party interview confirms Burial worked entirely in Sound Forge and never quantized to a grid, and that their collaboration was mixed in Pro Tools. | **B** |

### 3. Observable sound signature
- Rain-soaked ambience; crackle and noise beds; off-grid 2-step rhythm; deep sub with distant ghostly vocals

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-13, STEM-24, STEM-01, STEM-08.

### 5. Publicly documented tools / products
- Documented in evidence: Burial told Blackdown he worked in Sony Sound Forge on a grid-less timeline because he had no formal training; cited in Yahoo's retrospective.
- Documented in evidence: Four Tet's first-party interview confirms Burial worked entirely in Sound Forge and never quantized to a grid, and that their collaboration was mixed in Pro Tools.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-13, STEM-24, STEM-01, STEM-08
- **Spatial character:** `SPACE-03` — Deep (design intent, not physical localization)
- **Macro rationale:** Negative Z plus deeper rear placement and higher room cross-feed build a hazy distant field; low spread/width protect the sub.
- **Blueprint links:** BP-015

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | 0.55 | +0.55 (rear/diffuse) |
| `z` | -0.35 | -0.35 (low / darkened air) |
| `spread` | 0.58 | 0.58 (side gain factor 1.16 at width=1) |
| `center` | 0.95 | 0.95 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.15 | 1.15 (side multiplier) |
| `room` | 0.55 | 0.55 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -2.00 | -2.0 dB (soft ceiling) |
| `saturation` | 0.12 | 0.12 (tanh drive) |
| `compress` | 0.12 | 0.12 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-012 — Rusko

### 1. Identity and context
- **Artist / producer:** Rusko — Producer / DJ
- **Genre family:** BASS · **Subgenres:** BASS-009, EDM-009
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Dazed — What is brostep? (2024)](https://www.dazeddigital.com/music/article/64343/1/what-is-brostep-five-key-tracks-skrillex-fred-again-dubstep) | Secondary | Dazed documents Rusko's 2010 album O.M.G! as an early full-length articulation of brostep and quotes his later regret about the direction. | **B** |

### 3. Observable sound signature
- Wobble-modulated mid-bass; playful harmonic movement; heavy sub foundation; rave-facing energy

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-14, STEM-13, STEM-16.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-14, STEM-13, STEM-16
- **Spatial character:** `SPACE-10` — Underground (design intent, not physical localization)
- **Macro rationale:** Controlled medium-low width with dark Z keeps modulated bass coherent while saturation thickens the mid band.
- **Blueprint links:** BP-011

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.50 | -0.50 (front/direct) |
| `z` | -0.20 | -0.20 (low / darkened air) |
| `spread` | 0.32 | 0.32 (side gain factor 0.64 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 0.85 | 0.85 (side multiplier) |
| `room` | 0.14 | 0.14 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -2.00 | -2.0 dB (soft ceiling) |
| `saturation` | 0.26 | 0.26 (tanh drive) |
| `compress` | 0.22 | 0.22 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-013 — Max Martin

### 1. Identity and context
- **Artist / producer:** Max Martin — Producer / songwriter
- **Genre family:** POP · **Subgenres:** POP-001, POP-002
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [FACT — Max Martin on penning a smash hit (2017)](https://www.factmag.com/2017/02/28/max-martin-swedish-di-weekend-rare-interview/) | First-party | In a rare Di Weekend interview reproduced by FACT, Martin says there should never be too many new elements at once and describes balancing 'sweet and salt' in melody. | **A** |
| [Stereogum — Max Martin discusses Prince, Taylor Swift, Pharrell (2017)](https://stereogum.com/1926922/max-martin-discusses-prince-taylor-swift-and-pharrell-in-rare-interview/news) | First-party | Stereogum quotes Martin on pairing rhythmic verses with longer chorus notes and on 'Shake It Off' with Taylor Swift. | **A** |

### 3. Observable sound signature
- Hook-first arrangement; disciplined element density; vocal clarity; controlled contrast between sections

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-01, STEM-02, STEM-07.

### 5. Publicly documented tools / products
- Documented in evidence: Stereogum quotes Martin on pairing rhythmic verses with longer chorus notes and on 'Shake It Off' with Taylor Swift.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-01, STEM-02, STEM-07
- **Spatial character:** `SPACE-01` — Intimate (design intent, not physical localization)
- **Macro rationale:** Front-center vocal focus with minimal diffusion preserves lyrical intelligibility in a dense pop mix.
- **Blueprint links:** BP-006

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.85 | -0.85 (front/direct) |
| `z` | 0.00 | +0.00 (neutral) |
| `spread` | 0.38 | 0.38 (side gain factor 0.76 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 0.88 | 0.88 (side multiplier) |
| `room` | 0.14 | 0.14 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.04 | 0.04 (tanh drive) |
| `compress` | 0.14 | 0.14 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-014 — Jack Antonoff

### 1. Identity and context
- **Artist / producer:** Jack Antonoff — Producer / engineer
- **Genre family:** POP · **Subgenres:** POP-001, POP-007, ACO-004
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Sound On Sound — Jack Antonoff (2018)](https://www.soundonsound.com/people/jack-antonoff) | First-party | Sound On Sound documents Antonoff recording vocals in the control room, using Coles 4038 room mics for backing vocals, Waves Doubler and AIR Chorus, and printing reverb hits from vocal tails. | **A** |
| [Sound On Sound — Jack Antonoff (2018)](https://www.soundonsound.com/people/jack-antonoff) | First-party | He states 'An inspired take is so much more important than a correctly recorded take' and describes capturing rough bleed takes. | **A** |

### 3. Observable sound signature
- Intimate room sound; retained imperfections; small vocal doubles; spontaneous reverb hits; compressed intimate drums

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-01, STEM-02, STEM-08, STEM-18.

### 5. Publicly documented tools / products
- Documented in evidence: Sound On Sound documents Antonoff recording vocals in the control room, using Coles 4038 room mics for backing vocals, Waves Doubler and AIR Chorus, and printing reverb hits from vocal tails.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-01, STEM-02, STEM-08, STEM-18
- **Spatial character:** `SPACE-07` — Room (design intent, not physical localization)
- **Macro rationale:** Close front vocal with a short room and restrained side gain mirrors a control-room intimacy without widening the lead too far.
- **Blueprint links:** BP-006, BP-010

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.70 | -0.70 (front/direct) |
| `z` | 0.05 | +0.05 (neutral) |
| `spread` | 0.48 | 0.48 (side gain factor 0.96 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.02 | 1.02 (side multiplier) |
| `room` | 0.30 | 0.30 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.08 | 0.08 (tanh drive) |
| `compress` | 0.16 | 0.16 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-015 — Pharrell Williams

### 1. Identity and context
- **Artist / producer:** Pharrell Williams — Producer / artist
- **Genre family:** POP · **Subgenres:** POP-001, RNB-010
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Sound On Sound — Inside Track: Pharrell Williams 'Happy' (Leslie Brathwaite)](https://www.soundonsound.com/techniques/inside-track-pharrell-williams-happy) | First-party | Sound On Sound's 'Happy' breakdown quotes mixer Leslie Brathwaite on Pharrell's reference combination (André 3000 'Hey Ya!', Phil Collins, Motown) and on starting every mix with vocals, treating backing vocals almost like an instrument. | **A** |

### 3. Observable sound signature
- Rhythmically stacked backing vocals; sparse Motown-like arrangement; crisp handclaps and tight drums; forward groove

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-01, STEM-02, STEM-09, STEM-13.

### 5. Publicly documented tools / products
- Documented in evidence: Sound On Sound's 'Happy' breakdown quotes mixer Leslie Brathwaite on Pharrell's reference combination (André 3000 'Hey Ya!', Phil Collins, Motown) and on starting every mix with vocals, treating backing vocals almost like an instrument.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-01, STEM-02, STEM-09, STEM-13
- **Spatial character:** `SPACE-07` — Room (design intent, not physical localization)
- **Macro rationale:** Vocal-and-clap focused near-front image with a compact room keeps the groove dry and articulate.
- **Blueprint links:** BP-006, BP-019

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.75 | -0.75 (front/direct) |
| `z` | 0.00 | +0.00 (neutral) |
| `spread` | 0.44 | 0.44 (side gain factor 0.88 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 0.96 | 0.96 (side multiplier) |
| `room` | 0.22 | 0.22 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.06 | 0.06 (tanh drive) |
| `compress` | 0.12 | 0.12 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-016 — Taylor Swift (pop productions)

### 1. Identity and context
- **Artist / producer:** Taylor Swift (pop productions) — Artist / songwriter
- **Genre family:** POP · **Subgenres:** POP-001, ACO-004
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Stereogum — Max Martin discusses Prince, Taylor Swift, Pharrell (2017)](https://stereogum.com/1926922/max-martin-discusses-prince-taylor-swift-and-pharrell-in-rare-interview/news) | First-party | Max Martin's first-party comments on 'Shake It Off' document the verse/chorus melodic-density contrast in her pop material. | **A** |
| [Sound On Sound — Jack Antonoff (2018)](https://www.soundonsound.com/people/jack-antonoff) | First-party | Jack Antonoff's Sound On Sound interview documents his production work with her and his control-room vocal/room-mic method. | **A** |

### 3. Observable sound signature
- Immediate melodic hooks; intimate confessional vocal foreground; controlled pop polish with occasional room texture

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-01, STEM-18, STEM-20.

### 5. Publicly documented tools / products
- Documented in evidence: Max Martin's first-party comments on 'Shake It Off' document the verse/chorus melodic-density contrast in her pop material.
- Documented in evidence: Jack Antonoff's Sound On Sound interview documents his production work with her and his control-room vocal/room-mic method.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-01, STEM-18, STEM-20
- **Spatial character:** `SPACE-01` — Intimate (design intent, not physical localization)
- **Macro rationale:** Intimate forward center for lead vocal and acoustic/keys elements with very low processing density.
- **Blueprint links:** BP-006, BP-018

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.80 | -0.80 (front/direct) |
| `z` | 0.00 | +0.00 (neutral) |
| `spread` | 0.36 | 0.36 (side gain factor 0.72 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 0.85 | 0.85 (side multiplier) |
| `room` | 0.18 | 0.18 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.04 | 0.04 (tanh drive) |
| `compress` | 0.12 | 0.12 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-017 — D'Angelo

### 1. Identity and context
- **Artist / producer:** D'Angelo — Singer / producer
- **Genre family:** RNB · **Subgenres:** RNB-003, RNB-001
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Rolling Stone — Musicians remember D'Angelo (2025)](https://www.rollingstone.com/music/music-news/dangelo-musicians-celebrities-tribute-reactions-1235446978/) | Secondary | Rolling Stone's 2025 tribute collects first-party recollections from Nile Rodgers, Beyoncé and James Poyser on D'Angelo's musicality, harmony and the Soulquarians collective. | **B** |
| [The New Yorker — Erykah Badu, the Godmother of Soul (2016)](https://www.newyorker.com/magazine/2016/04/25/erykah-badu-the-godmother-of-soul) | Secondary | The New Yorker documents the Soulquarians link between D'Angelo, Erykah Badu and live-in-the-room recording on Mama's Gun. | **B** |

### 3. Observable sound signature
- Dragging, behind-the-beat groove; thick live bass; warm electric piano; layered close vocals; organic tape-like depth

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-01, STEM-02, STEM-15, STEM-18.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-01, STEM-02, STEM-15, STEM-18
- **Spatial character:** `SPACE-07` — Room (design intent, not physical localization)
- **Macro rationale:** Warm, slightly darkened front-low center with a small shared room supports a live band feel without blurring the bass fundamental.
- **Blueprint links:** BP-017, BP-019

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.55 | -0.55 (front/direct) |
| `z` | -0.10 | -0.10 (low / darkened air) |
| `spread` | 0.42 | 0.42 (side gain factor 0.84 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 0.95 | 0.95 (side multiplier) |
| `room` | 0.28 | 0.28 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.10 | 0.10 (tanh drive) |
| `compress` | 0.10 | 0.10 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-018 — Erykah Badu

### 1. Identity and context
- **Artist / producer:** Erykah Badu — Singer / producer
- **Genre family:** RNB · **Subgenres:** RNB-003, RNB-001
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Red Bull Music Academy — Erykah Badu lecture (2015)](https://www.redbullmusicacademy.com/lectures/erykah-badu-frother-of-the-month/) | First-party | In her Red Bull Music Academy lecture Badu says she chose Bob Power to mix Baduizm for his Tribe Called Quest bass/highs balance, and describes recording Mama's Gun live in one room with Questlove, Pino Palladino and James Poyser. | **A** |
| [The New Yorker — Erykah Badu, the Godmother of Soul (2016)](https://www.newyorker.com/magazine/2016/04/25/erykah-badu-the-godmother-of-soul) | First-party | She tells The New Yorker 'the drums come first' and stresses live instrumentation and improvisation. | **A** |

### 3. Observable sound signature
- Live one-room cohesion; round un-overpowering bass; clear high end; conversational vocal with subtle vibrato

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-01, STEM-15, STEM-18, STEM-08.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-01, STEM-15, STEM-18, STEM-08
- **Spatial character:** `SPACE-07` — Room (design intent, not physical localization)
- **Macro rationale:** A shared small-room treatment around a forward vocal and live rhythm section translates the ensemble continuum to stereo.
- **Blueprint links:** BP-017, BP-019

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.60 | -0.60 (front/direct) |
| `z` | -0.05 | -0.05 (neutral) |
| `spread` | 0.44 | 0.44 (side gain factor 0.88 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 0.98 | 0.98 (side multiplier) |
| `room` | 0.26 | 0.26 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.07 | 0.07 (tanh drive) |
| `compress` | 0.10 | 0.10 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-019 — Kaytranada

### 1. Identity and context
- **Artist / producer:** Kaytranada — Producer / DJ
- **Genre family:** RNB · **Subgenres:** RNB-002, RNB-013, CLUB-001
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Rolling Stone — Kaytranada on Timeless (2024)](https://www.rollingstone.com/music/music-features/kaytranada-new-album-timeless-interview-1235019415/) | First-party | In a Rolling Stone interview Kaytranada describes studying J Dilla and Madlib's sample chopping, Haitian compas-inspired stuttering syncopation, and using AI stem separation to isolate bass/keys/drums. | **A** |
| [GRAMMY.com — A Timeline Of House Music (2025)](https://www.grammy.com/news/house-music-timeline-important-artists-songs-moments/) | Secondary | Mixmag documents his edits of Sade and A Tribe Called Quest and his 99.9% sound blending soul, disco, R&B and hip-hop. | **B** |

### 3. Observable sound signature
- Swinging, off-kilter drums; warm round bass; playful lateral movement; clean separation of sampled components

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-13, STEM-08, STEM-18, STEM-01.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-13, STEM-08, STEM-18, STEM-01
- **Spatial character:** `SPACE-07` — Room (design intent, not physical localization)
- **Macro rationale:** Compact stereo with a stable mono low center lets syncopated drums and chops bounce without phase collapse.
- **Blueprint links:** BP-010, BP-019

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.55 | -0.55 (front/direct) |
| `z` | -0.10 | -0.10 (low / darkened air) |
| `spread` | 0.48 | 0.48 (side gain factor 0.96 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.04 | 1.04 (side multiplier) |
| `room` | 0.20 | 0.20 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.12 | 0.12 (tanh drive) |
| `compress` | 0.16 | 0.16 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-020 — Nile Rodgers

### 1. Identity and context
- **Artist / producer:** Nile Rodgers — Guitarist / producer
- **Genre family:** RNB · **Subgenres:** RNB-010, RNB-014
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Rolling Stone — Musicians remember D'Angelo (2025)](https://www.rollingstone.com/music/music-news/dangelo-musicians-celebrities-tribute-reactions-1235446978/) | First-party | Rolling Stone quotes Nile Rodgers' first-party recollection of hearing D'Angelo's demo and telling him 'Put it out. It's perfect!' | **A** |

### 3. Observable sound signature
- Tight interlocking rhythm guitar; crisp funk articulation; disciplined pocket; bright clean highs over a centered groove

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-20, STEM-15, STEM-09.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-20, STEM-15, STEM-09
- **Spatial character:** `SPACE-07` — Room (design intent, not physical localization)
- **Macro rationale:** Slightly bright, evenly spread guitar image with a dry center pocket preserves rhythmic pick attack.
- **Blueprint links:** BP-019

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.45 | -0.45 (front/direct) |
| `z` | 0.10 | +0.10 (elevated / no air LP) |
| `spread` | 0.55 | 0.55 (side gain factor 1.10 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.12 | 1.12 (side multiplier) |
| `room` | 0.18 | 0.18 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.05 | 0.05 (tanh drive) |
| `compress` | 0.10 | 0.10 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-021 — Mike Dean

### 1. Identity and context
- **Artist / producer:** Mike Dean — Producer / engineer
- **Genre family:** RAP · **Subgenres:** RAP-001, RAP-014
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [The FADER — Beat Construction: Mike Dean (2015)](http://www.thefader.com/2015/07/16/beat-construction-mike-dean) | First-party | In The FADER's Beat Construction interview Dean discusses mixing Kanye West and Scarface material in Houston, 808 replacement, and improvised synth outros. | **A** |
| [The FADER — Beat Construction: Mike Dean (2015)](http://www.thefader.com/2015/07/16/beat-construction-mike-dean) | First-party | He states 'A lot of trap music doesn't have any samples at all; it's all keyboard shit' and describes replacing basslines with 808s and trap snares. | **A** |

### 3. Observable sound signature
- Heavy centered 808s; dark sustained synth beds; wide atmospheric top; dramatic synth outro swells

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-13, STEM-16, STEM-22, STEM-24.

### 5. Publicly documented tools / products
- Documented in evidence: In The FADER's Beat Construction interview Dean discusses mixing Kanye West and Scarface material in Houston, 808 replacement, and improvised synth outros.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-13, STEM-16, STEM-22, STEM-24
- **Spatial character:** `SPACE-10` — Underground (design intent, not physical localization)
- **Macro rationale:** Very stable low center with dark Z and restrained width; a slightly longer room supports atmospheric synth layers without widening the 808.
- **Blueprint links:** BP-011

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.65 | -0.65 (front/direct) |
| `z` | -0.25 | -0.25 (low / darkened air) |
| `spread` | 0.30 | 0.30 (side gain factor 0.60 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 0.82 | 0.82 (side multiplier) |
| `room` | 0.24 | 0.24 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.22 | 0.22 (tanh drive) |
| `compress` | 0.18 | 0.18 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-022 — Metro Boomin

### 1. Identity and context
- **Artist / producer:** Metro Boomin — Producer
- **Genre family:** RAP · **Subgenres:** RAP-001, RAP-005
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Yahoo — How Metro Boomin Made Trap Music Sound Like a Symphony (2022)](https://www.yahoo.com/news/metro-boomin-made-trap-music-192101432.html) | Secondary | Yahoo's feature documents HEROES & VILLAINS' 808-dominated soundscape, ominous atmosphere and collaborations with Future, The Weeknd and Mike Dean. | **B** |

### 3. Observable sound signature
- Dark minor-key synth motifs; long-sustain 808s; sparse high-hat movement; ominous negative space

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-13, STEM-16, STEM-10, STEM-22.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-13, STEM-16, STEM-10, STEM-22
- **Spatial character:** `SPACE-10` — Underground (design intent, not physical localization)
- **Macro rationale:** Centered, low-dark profile with minimal side gain keeps 808 and kick solid when summed to mono.
- **Blueprint links:** BP-011

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.70 | -0.70 (front/direct) |
| `z` | -0.30 | -0.30 (low / darkened air) |
| `spread` | 0.28 | 0.28 (side gain factor 0.56 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 0.80 | 0.80 (side multiplier) |
| `room` | 0.20 | 0.20 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.16 | 0.16 (tanh drive) |
| `compress` | 0.18 | 0.18 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-023 — J Dilla

### 1. Identity and context
- **Artist / producer:** J Dilla — Producer / beatmaker
- **Genre family:** RAP · **Subgenres:** RAP-002, RAP-008, RAP-009
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [MusicRadar — How J Dilla and his MPC changed beatmaking (2026)](https://www.musicradar.com/artists/djs-producers/every-producer-bows-down-to-dilla-whether-they-like-it-or-not-how-j-dilla-and-his-mpc-changed-beatmaking-forever) | First-party | MusicRadar documents Dilla's per-note swing on the Akai MPC3000, micro-timing shifts (kick 30 ms early, snare 20 ms late), and his use of an SP-303 and turntable for Donuts. | **A** |
| [HipHopDX — Madlib Describes J Dilla As The Coltrane Of Hip Hop (2013)](https://hiphopdx.com/news/id.26829/title.madlib-describes-j-dilla-as-the-coltrane-of-hip-hop) | First-party | Madlib first-party quote: 'He was the funkiest, just by how he programs loose and not quantized.' | **A** |

### 3. Observable sound signature
- Human, loose micro-timing; warm filtered sample chops; intimate narrow-to-moderate image; unquantized feel

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-08, STEM-07, STEM-13, STEM-18.

### 5. Publicly documented tools / products
- Documented in evidence: MusicRadar documents Dilla's per-note swing on the Akai MPC3000, micro-timing shifts (kick 30 ms early, snare 20 ms late), and his use of an SP-303 and turntable for Donuts.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-08, STEM-07, STEM-13, STEM-18
- **Spatial character:** `SPACE-01` — Intimate (design intent, not physical localization)
- **Macro rationale:** Warm, slightly darkened close drum/sample space with low diffusion preserves the intimate, unpolished feel.
- **Blueprint links:** BP-017

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.50 | -0.50 (front/direct) |
| `z` | -0.20 | -0.20 (low / darkened air) |
| `spread` | 0.34 | 0.34 (side gain factor 0.68 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 0.80 | 0.80 (side multiplier) |
| `room` | 0.16 | 0.16 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.12 | 0.12 (tanh drive) |
| `compress` | 0.08 | 0.08 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-024 — Madlib

### 1. Identity and context
- **Artist / producer:** Madlib — Producer
- **Genre family:** RAP · **Subgenres:** RAP-007, RAP-009
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [HipHopDX — Madlib Describes J Dilla As The Coltrane Of Hip Hop (2013)](https://hiphopdx.com/news/id.26829/title.madlib-describes-j-dilla-as-the-coltrane-of-hip-hop) | First-party | In a Radio France interview reported by HipHopDX, Madlib describes sampling VHS films, staying loose and unquantized, and calls J Dilla the 'Coltrane of Hip Hop'. | **A** |

### 3. Observable sound signature
- Eclectic film/record collage; dusty saturation; unconventional chord loops; deliberately raw drums

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-18, STEM-07, STEM-13, STEM-24.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-18, STEM-07, STEM-13, STEM-24
- **Spatial character:** `SPACE-16` — Experimental (design intent, not physical localization)
- **Macro rationale:** Negative Z and moderate saturation approximate tape-worn top end while a compact center keeps sample drums intact.
- **Blueprint links:** BP-017

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.20 | -0.20 (front/direct) |
| `z` | -0.35 | -0.35 (low / darkened air) |
| `spread` | 0.46 | 0.46 (side gain factor 0.92 at width=1) |
| `center` | 0.98 | 0.98 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 0.98 | 0.98 (side multiplier) |
| `room` | 0.34 | 0.34 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.20 | 0.20 (tanh drive) |
| `compress` | 0.08 | 0.08 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-025 — Kevin Shields (My Bloody Valentine)

### 1. Identity and context
- **Artist / producer:** Kevin Shields (My Bloody Valentine) — Guitarist / producer
- **Genre family:** ROCK · **Subgenres:** ROCK-003, DREAM-002
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Space Echo — My Bloody Valentine: Becoming Loveless (2021)](https://spaceecho.chromewaves.net/2021/02/12/my-bloody-valentine-becoming-loveless/) | First-party | Shields' Sound On Sound and TapeOp interviews, summarized by Space Echo, document glide-guitar tremolo bending, mono-centered guitar recording without chorus, and sampling feedback. | **A** |
| [Wikipedia — Loveless (My Bloody Valentine album)](https://en.m.wikipedia.org/wiki/Loveless_(My_Bloody_Valentine_album)) | First-party | Wikipedia's sourced account notes Loveless was largely recorded in mono with guitar 'smack bang in the middle and no chorus, no modulation effect'. | **A** |
| [Tapetown Studio — How Loveless Was Actually Recorded (2026)](https://www.tapetownstudio.com/post/how-my-bloody-valentine-s-loveless-was-actually-recorded) | Secondary | Tapetown's Loveless history reports most drum parts were built from samples because Colm Ó Cíosóig was unwell. | **B** |

### 3. Observable sound signature
- Mono-centered guitar core that sounds wide via pitch drift; layered feedback; soft breathy vocals inside the wall; sampled drums

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-20, STEM-01, STEM-08, STEM-24.

### 5. Publicly documented tools / products
- Documented in evidence: Shields' Sound On Sound and TapeOp interviews, summarized by Space Echo, document glide-guitar tremolo bending, mono-centered guitar recording without chorus, and sampling feedback.
- Documented in evidence: Wikipedia's sourced account notes Loveless was largely recorded in mono with guitar 'smack bang in the middle and no chorus, no modulation effect'.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-20, STEM-01, STEM-08, STEM-24
- **Spatial character:** `SPACE-05` — Immersive (design intent, not physical localization)
- **Macro rationale:** Starts with a full-level center (center=1, pan=0) and adds rear depth plus controlled surround-like spread to emulate a wall that still folds down cleanly.
- **Blueprint links:** BP-002

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | 0.30 | +0.30 (rear/diffuse) |
| `z` | -0.10 | -0.10 (low / darkened air) |
| `spread` | 0.72 | 0.72 (side gain factor 1.44 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.38 | 1.38 (side multiplier) |
| `room` | 0.46 | 0.46 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.24 | 0.24 (tanh drive) |
| `compress` | 0.18 | 0.18 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-026 — Alan Moulder

### 1. Identity and context
- **Artist / producer:** Alan Moulder — Producer / mixing engineer
- **Genre family:** ROCK · **Subgenres:** ROCK-003, DREAM-002
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Space Echo — My Bloody Valentine: Becoming Loveless (2021)](https://spaceecho.chromewaves.net/2021/02/12/my-bloody-valentine-becoming-loveless/) | Secondary | Space Echo collects Moulder's 2013 reflections on his engineering role on Loveless and notes he mixed 'Soon' from the Glider EP. | **B** |
| [Wikipedia — Loveless (My Bloody Valentine album)](https://en.m.wikipedia.org/wiki/Loveless_(My_Bloody_Valentine_album)) | Secondary | Wikipedia records Moulder as one of the credited engineers who worked with Shields on Loveless. | **B** |

### 3. Observable sound signature
- Guitar-forward balance; preserved amp detail; coherent shared space rather than many competing reverbs

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-20, STEM-07, STEM-08.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-20, STEM-07, STEM-08
- **Spatial character:** `SPACE-07` — Room (design intent, not physical localization)
- **Macro rationale:** Moderate shared room and center-first gain structure keep dense guitar layers defined in a full mix.
- **Blueprint links:** BP-002, BP-007

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | 0.10 | +0.10 (rear/diffuse) |
| `z` | -0.05 | -0.05 (neutral) |
| `spread` | 0.62 | 0.62 (side gain factor 1.24 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.22 | 1.22 (side multiplier) |
| `room` | 0.32 | 0.32 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.14 | 0.14 (tanh drive) |
| `compress` | 0.12 | 0.12 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-027 — Adam Jones (Tool)

### 1. Identity and context
- **Artist / producer:** Adam Jones (Tool) — Guitarist / producer
- **Genre family:** ROCK · **Subgenres:** ROCK-009, ROCK-014, MET-007
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Guitar World — Tool's Adam Jones on Meshuggah and Robert Fripp (2006/2024)](https://www.guitarworld.com/artists/guitarists/adam-jones-tool-10000-days) | First-party | In Guitar World Jones discusses self-producing 10,000 Days with Joe Barresi, polyrhythms, custom tremolo/blend pedals, volume-swelling technique learned from Robert Fripp, and a 'pipe-bomb mic'. | **A** |

### 3. Observable sound signature
- Polyrhythmic architecture; dynamic clean-to-crunch volume control; textural pedal transitions; articulate low midrange

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-20, STEM-07, STEM-15, STEM-24.

### 5. Publicly documented tools / products
- Documented in evidence: In Guitar World Jones discusses self-producing 10,000 Days with Joe Barresi, polyrhythms, custom tremolo/blend pedals, volume-swelling technique learned from Robert Fripp, and a 'pipe-bomb mic'.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-20, STEM-07, STEM-15, STEM-24
- **Spatial character:** `SPACE-07` — Room (design intent, not physical localization)
- **Macro rationale:** Front-mid guitar/drum position with restrained spread protects transients and keeps odd-meter grooves locked.
- **Blueprint links:** BP-007, BP-008

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.20 | -0.20 (front/direct) |
| `z` | -0.10 | -0.10 (low / darkened air) |
| `spread` | 0.50 | 0.50 (side gain factor 1.00 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.06 | 1.06 (side multiplier) |
| `room` | 0.28 | 0.28 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.16 | 0.16 (tanh drive) |
| `compress` | 0.14 | 0.14 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-028 — Thom Yorke (Radiohead)

### 1. Identity and context
- **Artist / producer:** Thom Yorke (Radiohead) — Singer / producer
- **Genre family:** ROCK · **Subgenres:** ROCK-014, ROCK-003
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Yahoo! Music — Radiohead 'Give Radiohead Your Computer' (1999, archived)](https://web.archive.org/web/20070814183856/http:/music.yahoo.com/read/interview/12048024) | First-party | In a 1999 Yahoo! Music interview Yorke says 'Bitches Brew' was the starting point for OK Computer's dense sound and describes self-producing with Nigel Godrich. | **A** |
| [Genius — Thom Yorke Explains How Flying Lotus Changed Radiohead's Songwriting (2019)](https://genius.com/a/thom-yorke-explains-how-flying-lotus-changed-radiohead-s-songwriting-process) | First-party | Genius quotes Yorke on Flying Lotus inspiring a loop/sample-based writing method for The King of Limbs. | **A** |

### 3. Observable sound signature
- Textural electronic/rock hybrid; falsetto foreground; dense atmosphere with deliberate negative space; sample-collage rhythm

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-01, STEM-20, STEM-24, STEM-16.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-01, STEM-20, STEM-24, STEM-16
- **Spatial character:** `SPACE-16` — Experimental (design intent, not physical localization)
- **Macro rationale:** Moderate rear depth and diffused side field support atmospheric textures while the dry vocal core stays forward via center=1.
- **Blueprint links:** BP-008, BP-009

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | 0.15 | +0.15 (rear/diffuse) |
| `z` | 0.15 | +0.15 (elevated / no air LP) |
| `spread` | 0.60 | 0.60 (side gain factor 1.20 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.18 | 1.18 (side multiplier) |
| `room` | 0.42 | 0.42 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.10 | 0.10 (tanh drive) |
| `compress` | 0.10 | 0.10 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-029 — Robin Guthrie (Cocteau Twins)

### 1. Identity and context
- **Artist / producer:** Robin Guthrie (Cocteau Twins) — Guitarist / producer
- **Genre family:** DREAM · **Subgenres:** DREAM-001, DREAM-004
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Under the Radar — Cocteau Twins on Blue Bell Knoll (2014)](https://www.undertheradarmag.com/interviews/cocteau_twins_blue_bell_knoll_robin_guthrie_simon_raymonde/) | First-party | Under the Radar documents Guthrie and Simon Raymonde building their own studio for Blue Bell Knoll, plugging guitars/pianos into unusual processors, and layering reverb-drenched guitars with a delayed drum machine. | **A** |
| [Under the Radar — Cocteau Twins on Blue Bell Knoll (2014)](https://www.undertheradarmag.com/interviews/cocteau_twins_blue_bell_knoll_robin_guthrie_simon_raymonde/) | Secondary | A 1989 Sound On Sound quote reproduced by Space Echo notes drums were kept quiet so Elizabeth Fraser could sing over them. | **C** |

### 3. Observable sound signature
- Reverb-drenched guitar washes; drum machine pulse; airy distant vocal; hazy tape/delay texture

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-20, STEM-01, STEM-22, STEM-24.

### 5. Publicly documented tools / products
- Documented in evidence: Under the Radar documents Guthrie and Simon Raymonde building their own studio for Blue Bell Knoll, plugging guitars/pianos into unusual processors, and layering reverb-drenched guitars with a delayed drum machine.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-20, STEM-01, STEM-22, STEM-24
- **Spatial character:** `SPACE-14` — Ethereal (design intent, not physical localization)
- **Macro rationale:** Deep rear placement, elevated Z and wide side gain deliver an airy diffuse field; low saturation preserves shimmer.
- **Blueprint links:** BP-001

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | 0.65 | +0.65 (rear/diffuse) |
| `z` | 0.35 | +0.35 (elevated / no air LP) |
| `spread` | 0.76 | 0.76 (side gain factor 1.52 at width=1) |
| `center` | 0.95 | 0.95 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.42 | 1.42 (side multiplier) |
| `room` | 0.58 | 0.58 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.06 | 0.06 (tanh drive) |
| `compress` | 0.06 | 0.06 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-030 — Neil Halstead (Slowdive)

### 1. Identity and context
- **Artist / producer:** Neil Halstead (Slowdive) — Singer / guitarist
- **Genre family:** DREAM · **Subgenres:** DREAM-001, DREAM-002
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Reverb — Slowdive: Neil Halstead & Christian Savill interview (2023)](https://reverb.com/news/slowdive-interview) | First-party | In Reverb's interview Halstead says alternate tunings gave him drone notes and weird chords, that 'reverb really was the big thing', and recounts asking for progressively more reverb on vocals and guitars during the second demo. | **A** |
| [Reverb — Slowdive: Neil Halstead & Christian Savill interview (2023)](https://reverb.com/news/slowdive-interview) | First-party | He describes Brian Eno's 10-minute session method during their collaboration. | **A** |

### 3. Observable sound signature
- Drone-tuned shimmer guitar; generous shared reverb; soft vocal inside the wash; slow-moving atmosphere

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-20, STEM-01, STEM-22.

### 5. Publicly documented tools / products
- Documented in evidence: In Reverb's interview Halstead says alternate tunings gave him drone notes and weird chords, that 'reverb really was the big thing', and recounts asking for progressively more reverb on vocals and guitars during the second demo.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-20, STEM-01, STEM-22
- **Spatial character:** `SPACE-14` — Ethereal (design intent, not physical localization)
- **Macro rationale:** Rear diffuse field with strong cross-fed room and moderate side gain; the vocal stem should use a lower room setting to stay legible.
- **Blueprint links:** BP-001, BP-002

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | 0.55 | +0.55 (rear/diffuse) |
| `z` | 0.30 | +0.30 (elevated / no air LP) |
| `spread` | 0.74 | 0.74 (side gain factor 1.48 at width=1) |
| `center` | 0.95 | 0.95 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.40 | 1.40 (side multiplier) |
| `room` | 0.60 | 0.60 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.08 | 0.08 (tanh drive) |
| `compress` | 0.06 | 0.06 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-031 — Beach House (Victoria Legrand & Alex Scally)

### 1. Identity and context
- **Artist / producer:** Beach House (Victoria Legrand & Alex Scally) — Duo / producers
- **Genre family:** DREAM · **Subgenres:** DREAM-001, DREAM-005
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [The Boston Globe — Beach House stays true to its vision (2015)](https://www.bostonglobe.com/arts/music/2015/08/22/beach-house-stays-true-its-vision/o0NQ7Lv2pqlkhaxrsg7mEM/story.html) | First-party | The Boston Globe quotes producer Chris Coady describing recording their textural albums 'like shooting a movie' — one instrument at a time with careful setup — and Legrand on restraint in vocal intensity. | **A** |
| [Cherry Audio — Interview With Chris Coady (2021)](https://cherryaudio.com/news/interview-with-indie-rock-producer-chris-coady-1) | First-party | Coady tells Cherry Audio that Teen Dream was recorded and mixed analog in a residential studio in upstate New York. | **A** |

### 3. Observable sound signature
- Layered organ and silvery slide guitar; restrained soft vocal; programmed pulse; hypnotic slow harmonic wash

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-20, STEM-01, STEM-18, STEM-22.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-20, STEM-01, STEM-18, STEM-22
- **Spatial character:** `SPACE-04` — Floating (design intent, not physical localization)
- **Macro rationale:** Gently suspended rear image with wide but not extreme side gain and moderate room creates a floating bed for vocal and guitar.
- **Blueprint links:** BP-001

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | 0.45 | +0.45 (rear/diffuse) |
| `z` | 0.20 | +0.20 (elevated / no air LP) |
| `spread` | 0.66 | 0.66 (side gain factor 1.32 at width=1) |
| `center` | 0.98 | 0.98 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.28 | 1.28 (side multiplier) |
| `room` | 0.45 | 0.45 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.05 | 0.05 (tanh drive) |
| `compress` | 0.06 | 0.06 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-032 — Brian Wilson (Beach Boys)

### 1. Identity and context
- **Artist / producer:** Brian Wilson (Beach Boys) — Producer / songwriter
- **Genre family:** DREAM · **Subgenres:** POP-010, POP-013, DREAM-001
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Far Out — Kevin Shields' two biggest influences (2026)](https://faroutmagazine.co.uk/kevin-shields-revealed-my-bloody-valentine-two-biggest-influences/) | Secondary | Far Out quotes Kevin Shields on hearing Pet Sounds and how it 'locked in' for him. | **B** |
| [Space Echo — My Bloody Valentine: Becoming Loveless (2021)](https://spaceecho.chromewaves.net/2021/02/12/my-bloody-valentine-becoming-loveless/) | Secondary | Shields also cites Phil Spector's Wall of Sound as a historical influence on layered guitar records; exact Wilson signal chains are outside verified scope. | **C** |

### 3. Observable sound signature
- Multi-layered harmonic stacks; orchestral pop depth; warm center with enveloping room; delicate dynamic contrast

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-02, STEM-18, STEM-19, STEM-01.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-02, STEM-18, STEM-19, STEM-01
- **Spatial character:** `SPACE-06` — Hall (design intent, not physical localization)
- **Macro rationale:** Large shared space with a preserved central stem mirrors a layered ensemble without relying on phase-based widening.
- **Blueprint links:** BP-001, BP-014

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | 0.40 | +0.40 (rear/diffuse) |
| `z` | 0.15 | +0.15 (elevated / no air LP) |
| `spread` | 0.64 | 0.64 (side gain factor 1.28 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.26 | 1.26 (side multiplier) |
| `room` | 0.50 | 0.50 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.04 | 0.04 (tanh drive) |
| `compress` | 0.08 | 0.08 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-033 — Depeche Mode (Alan Wilder / Daniel Miller)

### 1. Identity and context
- **Artist / producer:** Depeche Mode (Alan Wilder / Daniel Miller) — Band / producers
- **Genre family:** SYNTH · **Subgenres:** SYNTH-001, SYNTH-002
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Dream Machines — Daniel Miller on Mute Records and Depeche Mode (2024)](https://dreammachinesinterviews.blogspot.com/2024/09/daniel-miller-mute-records.html) | First-party | Daniel Miller describes sampling field recordings with Gareth Jones for 'Pipeline', avoiding presets, and pushing unusual sounds in a pop context. | **A** |
| [Sound On Sound (1993) — Depeche Mode 'Modus Operandi', reproduced](http://dmremix.pro/threads/modus-operandi-sound-on-sound-1993.1351/) | First-party | Sound On Sound's 1993 'Modus Operandi' interview quotes Alan Wilder on sampling real drums, running a kit through a synth and distortion for 'I Feel You', and sequencing loops in Cubase. | **A** |

### 3. Observable sound signature
- Synthesized yet physical textures; distorted percussion; dark midrange weight; wide but firmly centered

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-16, STEM-15, STEM-08, STEM-22.

### 5. Publicly documented tools / products
- Documented in evidence: Sound On Sound's 1993 'Modus Operandi' interview quotes Alan Wilder on sampling real drums, running a kit through a synth and distortion for 'I Feel You', and sequencing loops in Cubase.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-16, STEM-15, STEM-08, STEM-22
- **Spatial character:** `SPACE-02` — Panoramic (design intent, not physical localization)
- **Macro rationale:** Slightly dark front-mid placement with modest saturation adds weight to synth/percussion layers while preserving a strong center.
- **Blueprint links:** BP-020, BP-006

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.15 | -0.15 (front/direct) |
| `z` | -0.15 | -0.15 (low / darkened air) |
| `spread` | 0.56 | 0.56 (side gain factor 1.12 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.16 | 1.16 (side multiplier) |
| `room` | 0.26 | 0.26 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.18 | 0.18 (tanh drive) |
| `compress` | 0.16 | 0.16 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-034 — Vince Clarke

### 1. Identity and context
- **Artist / producer:** Vince Clarke — Songwriter / synth producer
- **Genre family:** SYNTH · **Subgenres:** SYNTH-001, SYNTH-003, SYNTH-009
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [The Quietus — The Silent Partner Speaks: Vince Clarke (2023)](https://thequietus.com/interviews/vince-clarke-interview-2/) | First-party | The Quietus interview documents Clarke's shift into Eurorack modular synthesis on Songs of Silence and his focus on creating interest without verse/chorus structure. | **A** |
| [The Quietus — The Silent Partner Speaks: Vince Clarke (2023)](https://thequietus.com/interviews/vince-clarke-interview-2/) | First-party | He recalls meeting Ralf Hütter and discussing Eurorack with Martin Gore. | **A** |

### 3. Observable sound signature
- Crisp electronic hooks; clean analog tone; precise stereo synth layers; minimalist rhythmic discipline

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-16, STEM-17, STEM-23.

### 5. Publicly documented tools / products
- Documented in evidence: The Quietus interview documents Clarke's shift into Eurorack modular synthesis on Songs of Silence and his focus on creating interest without verse/chorus structure.
- Documented in evidence: He recalls meeting Ralf Hütter and discussing Eurorack with Martin Gore.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-16, STEM-17, STEM-23
- **Spatial character:** `SPACE-02` — Panoramic (design intent, not physical localization)
- **Macro rationale:** Clean forward synth image with balanced lateral spread and no heavy room keeps arpeggios articulate.
- **Blueprint links:** BP-020, BP-006

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.25 | -0.25 (front/direct) |
| `z` | 0.20 | +0.20 (elevated / no air LP) |
| `spread` | 0.58 | 0.58 (side gain factor 1.16 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.18 | 1.18 (side multiplier) |
| `room` | 0.22 | 0.22 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.05 | 0.05 (tanh drive) |
| `compress` | 0.10 | 0.10 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-035 — Kavinsky

### 1. Identity and context
- **Artist / producer:** Kavinsky — Producer / artist
- **Genre family:** SYNTH · **Subgenres:** SYNTH-005, SYNTH-006
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Express.co.uk — Kavinsky opens up on 10-year hiatus (2022)](https://www.express.co.uk/entertainment/music/1586730/kavinsky-interview-reborn-album-release-synthwave) | Secondary | Express.co.uk quotes Kavinsky discussing OutRun and Reborn, seeking a 'more lush, more soft, less tortured' sound and resisting the synthwave genre label. | **B** |

### 3. Observable sound signature
- Retro-futuristic synth leads; cinematic night-drive depth; glowing arpeggios; wide but controlled low end

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-16, STEM-13, STEM-22, STEM-23.

### 5. Publicly documented tools / products
- Documented in evidence: Express.co.uk quotes Kavinsky discussing OutRun and Reborn, seeking a 'more lush, more soft, less tortured' sound and resisting the synthwave genre label.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-16, STEM-13, STEM-22, STEM-23
- **Spatial character:** `SPACE-15` — Cinematic (design intent, not physical localization)
- **Macro rationale:** Balanced front-to-rear depth with elevated Z and wide side field suits retro lead and pad layers; bass stays centered.
- **Blueprint links:** BP-005

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | 0.10 | +0.10 (rear/diffuse) |
| `z` | 0.25 | +0.25 (elevated / no air LP) |
| `spread` | 0.64 | 0.64 (side gain factor 1.28 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.28 | 1.28 (side multiplier) |
| `room` | 0.40 | 0.40 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.10 | 0.10 (tanh drive) |
| `compress` | 0.12 | 0.12 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-036 — The Midnight (Tim McEwan & Tyler Lyle)

### 1. Identity and context
- **Artist / producer:** The Midnight (Tim McEwan & Tyler Lyle) — Duo / producers
- **Genre family:** SYNTH · **Subgenres:** SYNTH-005, SYNTH-008
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Sound of Life (KEF) — A Conversation on 'Heroes': The Midnight (2022)](https://www.soundoflife.com/blogs/mixtape/synthwave-midnight-heroes-interview) | Secondary | Sound of Life (KEF) quotes Tim McEwan citing Mutt Lange production techniques to build a massive sound, plus Toto, Phil Collins and Glenn Frey's 'You Belong To The City' as influences on their sax writing. | **B** |
| [Sound of Life (KEF) — A Conversation on 'Heroes': The Midnight (2022)](https://www.soundoflife.com/blogs/mixtape/synthwave-midnight-heroes-interview) | Secondary | McEwan describes his role as editorial — cutting ideas to the bone while keeping the original vision. | **B** |

### 3. Observable sound signature
- Warm nostalgic synth pads; saxophone lead lines; big polished choruses; spacious emotive stereo

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-16, STEM-21, STEM-22, STEM-01.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-16, STEM-21, STEM-22, STEM-01
- **Spatial character:** `SPACE-02` — Panoramic (design intent, not physical localization)
- **Macro rationale:** Broad lateral image for pads and sax with a clear center lane for the vocal and stable low end.
- **Blueprint links:** BP-005

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | 0.20 | +0.20 (rear/diffuse) |
| `z` | 0.15 | +0.15 (elevated / no air LP) |
| `spread` | 0.66 | 0.66 (side gain factor 1.32 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.32 | 1.32 (side multiplier) |
| `room` | 0.36 | 0.36 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.06 | 0.06 (tanh drive) |
| `compress` | 0.12 | 0.12 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-037 — Tatsuro Yamashita

### 1. Identity and context
- **Artist / producer:** Tatsuro Yamashita — Singer / producer
- **Genre family:** CITY · **Subgenres:** CITY-001, CITY-004
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Songsheets — Japanese City Pop (2018)](https://www.songsheets.co/packs/japanese-city-pop) | First-party | Songsheets quotes Yamashita's 1994 reissue footnote: he built songs from simple instrument patterns with broken chords, flat 5ths and sharp 9ths so the parts interlocked like an arranger's score. | **A** |
| [Songsheets — Japanese City Pop (2018)](https://www.songsheets.co/packs/japanese-city-pop) | Secondary | The same source documents Circus Town recorded with LA session players and his reputation as a 'sound craftsman' who often tracks vocals, harmonies, guitar, synth and percussion himself. | **B** |
| [VICE — The Guide to Getting Into City Pop (2024)](https://www.vice.com/en/article/city-pop-guide-history-interview/) | Secondary | Vice describes clean electric bass, crisp snare, dry rhythm section and Rhodes/Wurlitzer/DX7/Juno-60/LinnDrum palette. | **B** |

### 3. Observable sound signature
- Immaculate separation; crisp dry snare; clean picked/slapped bass; gleaming electric piano; stacked tight harmonies

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-18, STEM-15, STEM-08, STEM-02.

### 5. Publicly documented tools / products
- Documented in evidence: The same source documents Circus Town recorded with LA session players and his reputation as a 'sound craftsman' who often tracks vocals, harmonies, guitar, synth and percussion himself.
- Documented in evidence: Vice describes clean electric bass, crisp snare, dry rhythm section and Rhodes/Wurlitzer/DX7/Juno-60/LinnDrum palette.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-18, STEM-15, STEM-08, STEM-02
- **Spatial character:** `SPACE-01` — Intimate (design intent, not physical localization)
- **Macro rationale:** Close, dry, high-clarity front-center profile with restrained spread and short room matches polished city-pop tracking.
- **Blueprint links:** BP-003, BP-004, BP-017

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.45 | -0.45 (front/direct) |
| `z` | 0.00 | +0.00 (neutral) |
| `spread` | 0.44 | 0.44 (side gain factor 0.88 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 0.98 | 0.98 (side multiplier) |
| `room` | 0.18 | 0.18 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.04 | 0.04 (tanh drive) |
| `compress` | 0.10 | 0.10 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-038 — Mariya Takeuchi

### 1. Identity and context
- **Artist / producer:** Mariya Takeuchi — Singer / songwriter
- **Genre family:** CITY · **Subgenres:** CITY-001, CITY-008
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [VICE — The Guide to Getting Into City Pop (2024)](https://www.vice.com/en/article/city-pop-guide-history-interview/) | Secondary | Vice identifies 'Plastic Love' among the era's most enduring City Pop recordings produced in the Yamashita/Takeuchi RCA circle. | **B** |
| [Songsheets — Japanese City Pop (2018)](https://www.songsheets.co/packs/japanese-city-pop) | Secondary | Songsheets notes Yamashita produced her 1994 album Impressions. | **B** |

### 3. Observable sound signature
- Smooth, understated lead vocal; glossy yet relaxed groove; tight backing vocals; clean electric piano and bass

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-01, STEM-02, STEM-18, STEM-15.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-01, STEM-02, STEM-18, STEM-15
- **Spatial character:** `SPACE-01` — Intimate (design intent, not physical localization)
- **Macro rationale:** Front-center lead vocal with minimal room and controlled spread keeps the vocal silky and intelligible over a busy rhythm section.
- **Blueprint links:** BP-003, BP-006

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.80 | -0.80 (front/direct) |
| `z` | 0.00 | +0.00 (neutral) |
| `spread` | 0.42 | 0.42 (side gain factor 0.84 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 0.96 | 0.96 (side multiplier) |
| `room` | 0.16 | 0.16 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.03 | 0.03 (tanh drive) |
| `compress` | 0.12 | 0.12 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-039 — Toshiki Kadomatsu

### 1. Identity and context
- **Artist / producer:** Toshiki Kadomatsu — Producer / artist
- **Genre family:** CITY · **Subgenres:** CITY-003, CITY-005
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [VICE — The Guide to Getting Into City Pop (2024)](https://www.vice.com/en/article/city-pop-guide-history-interview/) | Secondary | Vice cites After 5 Clash (1984) as emblematic of late-night City Pop urban optimism and notes Kadomatsu's use of DX-7, Juno-60, ARP Quadra and LinnDrum. | **B** |
| [note.com — Japanese City Pop: Influential Artists (2025)](https://note.com/_takumi_inoue_/n/n4817754b96ce?hl=en) | Secondary | note.com's overview notes Kadomatsu's complex major 7th and diminished harmony and early adoption of new studio technology. | **C** |

### 3. Observable sound signature
- Flashy urban synth brass; crisp drum-machine groove; sophisticated jazzy harmony; bright polished top end

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-16, STEM-18, STEM-07, STEM-21.

### 5. Publicly documented tools / products
- Documented in evidence: Vice cites After 5 Clash (1984) as emblematic of late-night City Pop urban optimism and notes Kadomatsu's use of DX-7, Juno-60, ARP Quadra and LinnDrum.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-16, STEM-18, STEM-07, STEM-21
- **Spatial character:** `SPACE-02` — Panoramic (design intent, not physical localization)
- **Macro rationale:** Bright, slightly forward synth/keys image with controlled width retains drum-machine punch and harmonic clarity.
- **Blueprint links:** BP-003, BP-005

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.35 | -0.35 (front/direct) |
| `z` | 0.15 | +0.15 (elevated / no air LP) |
| `spread` | 0.56 | 0.56 (side gain factor 1.12 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.16 | 1.16 (side multiplier) |
| `room` | 0.24 | 0.24 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.05 | 0.05 (tanh drive) |
| `compress` | 0.12 | 0.12 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-040 — Eiichi Ohtaki

### 1. Identity and context
- **Artist / producer:** Eiichi Ohtaki — Producer / musician
- **Genre family:** CITY · **Subgenres:** CITY-001, CITY-002
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [note.com — Japanese City Pop: Influential Artists (2025)](https://note.com/_takumi_inoue_/n/n4817754b96ce?hl=en) | Secondary | Songsheets and note.com document Ohtaki producing Sugar Babe's 1975 Songs, the blueprint album fusing soft rock, soul and jazz harmony. | **B** |
| [VICE — The Guide to Getting Into City Pop (2024)](https://www.vice.com/en/article/city-pop-guide-history-interview/) | Secondary | Vice notes his use of jazzy major 7th and diminished chords and American soft-rock influence. | **B** |

### 3. Observable sound signature
- Warm soft-rock clarity; melodic bass and acoustic rhythm guitar; restrained drum room; optimistic harmonic color

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-18, STEM-15, STEM-20, STEM-01.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-18, STEM-15, STEM-20, STEM-01
- **Spatial character:** `SPACE-07` — Room (design intent, not physical localization)
- **Macro rationale:** Small shared room around a close center gives acoustic/soft-rock City Pop warmth without clouding the arrangement.
- **Blueprint links:** BP-003, BP-018

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.40 | -0.40 (front/direct) |
| `z` | 0.00 | +0.00 (neutral) |
| `spread` | 0.48 | 0.48 (side gain factor 0.96 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.04 | 1.04 (side multiplier) |
| `room` | 0.22 | 0.22 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.04 | 0.04 (tanh drive) |
| `compress` | 0.08 | 0.08 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-041 — Brian Eno

### 1. Identity and context
- **Artist / producer:** Brian Eno — Composer / producer
- **Genre family:** AMB · **Subgenres:** AMB-001, AMB-003
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Wikipedia — Ambient music (Eno liner notes and history)](https://en.wikipedia.org/wiki/Ambient_music) | First-party | Wikipedia reproduces Eno's Music for Airports liner notes: ambient music must accommodate many levels of listening attention, 'as ignorable as it is interesting'. | **A** |
| [Wikipedia — Ambient music (Eno liner notes and history)](https://en.wikipedia.org/wiki/Ambient_music) | First-party | The same source documents his Discreet Music tape-loop delay systems and his statement that he named rather than invented ambient music. | **A** |
| [PopMatters — An Interview With Jon Hopkins (2018)](https://www.popmatters.com/dark-blue-grey-with-neon-pink-flashes-an-interview-with-jon-hopkins-2495420834.html) | First-party | Jon Hopkins first-party interviews describe Eno's generative methods — whiteboard chords, randomness, spontaneity — and his advice to sketch the big picture first. | **A** |

### 3. Observable sound signature
- Slow-evolving generative texture; long-decay space; low event density; environment as instrument

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-22, STEM-24, STEM-18.

### 5. Publicly documented tools / products
- Documented in evidence: The same source documents his Discreet Music tape-loop delay systems and his statement that he named rather than invented ambient music.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-22, STEM-24, STEM-18
- **Spatial character:** `SPACE-03` — Deep (design intent, not physical localization)
- **Macro rationale:** Deep rear placement with long cross-fed room and gentle elevation yields a non-intrusive diffuse field; low saturation preserves quiet detail.
- **Blueprint links:** BP-015

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | 0.75 | +0.75 (rear/diffuse) |
| `z` | 0.25 | +0.25 (elevated / no air LP) |
| `spread` | 0.72 | 0.72 (side gain factor 1.44 at width=1) |
| `center` | 0.96 | 0.96 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.36 | 1.36 (side multiplier) |
| `room` | 0.62 | 0.62 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -2.00 | -2.0 dB (soft ceiling) |
| `saturation` | 0.02 | 0.02 (tanh drive) |
| `compress` | 0.04 | 0.04 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-042 — Jon Hopkins

### 1. Identity and context
- **Artist / producer:** Jon Hopkins — Composer / producer
- **Genre family:** AMB · **Subgenres:** AMB-001, AMB-005, AMB-006
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [MusicRadar — Jon Hopkins on what he learned from Brian Eno (2025)](https://www.musicradar.com/artists/this-is-a-hideous-name-drop-but-jon-hopkins-reveals-what-he-learned-from-brian-eno-about-making-music) | First-party | MusicRadar quotes Hopkins on learning from Eno to keep the early stage fun and sketch the big picture quickly, and on Ritual being built from 383 layers pared from 440. | **A** |
| [PopMatters — An Interview With Jon Hopkins (2018)](https://www.popmatters.com/dark-blue-grey-with-neon-pink-flashes-an-interview-with-jon-hopkins-2495420834.html) | First-party | PopMatters documents his early Sound Forge/Cubase process, building rhythms from recorded raw audio and markers, and Eno's teaching of spontaneity. | **A** |

### 3. Observable sound signature
- Dense micro-layered detail; gradual build from intimate to overwhelming; piano/bell motifs with sub-bass pulses

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-18, STEM-22, STEM-24, STEM-13.

### 5. Publicly documented tools / products
- Documented in evidence: PopMatters documents his early Sound Forge/Cubase process, building rhythms from recorded raw audio and markers, and Eno's teaching of spontaneity.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-18, STEM-22, STEM-24, STEM-13
- **Spatial character:** `SPACE-05` — Immersive (design intent, not physical localization)
- **Macro rationale:** Wide, enveloping mid-rear field supports many quiet layers; center=0.98 retains a coherent core for piano and sub.
- **Blueprint links:** BP-015, BP-012

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | 0.50 | +0.50 (rear/diffuse) |
| `z` | 0.20 | +0.20 (elevated / no air LP) |
| `spread` | 0.66 | 0.66 (side gain factor 1.32 at width=1) |
| `center` | 0.98 | 0.98 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.30 | 1.30 (side multiplier) |
| `room` | 0.48 | 0.48 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.06 | 0.06 (tanh drive) |
| `compress` | 0.10 | 0.10 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-043 — Autechre (Sean Booth & Rob Brown)

### 1. Identity and context
- **Artist / producer:** Autechre (Sean Booth & Rob Brown) — Electronic duo
- **Genre family:** AMB · **Subgenres:** AMB-006, AMB-010
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [The Irish Times — Autechre: 'Something happens when you listen in the dark' (2018)](https://www.irishtimes.com/culture/music/autechre-something-happens-when-you-listen-to-music-in-the-dark-1.3558048) | First-party | The Irish Times quotes Booth on Eno's influence, incorporating uncertainty and generative processes, treating the eight-hour NTS Sessions like a giant Peel Session, and a frugal approach to equipment. | **A** |

### 3. Observable sound signature
- Algorithmic rhythmic mutation; abstract micro-textures; non-repeating detail; deliberate uncertainty

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-24, STEM-16, STEM-10, STEM-22.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-24, STEM-16, STEM-10, STEM-22
- **Spatial character:** `SPACE-16` — Experimental (design intent, not physical localization)
- **Macro rationale:** Asymmetric X/pan offset and higher side spread create unconventional movement around a still-centered dry core.
- **Blueprint links:** BP-015

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.15 | +0.15 (right) |
| `y` | 0.25 | +0.25 (rear/diffuse) |
| `z` | 0.30 | +0.30 (elevated / no air LP) |
| `spread` | 0.68 | 0.68 (side gain factor 1.36 at width=1) |
| `center` | 0.96 | 0.96 (mid/dry-core gain) |
| `pan` | -0.10 | -0.10 (left) |
| `width` | 1.32 | 1.32 (side multiplier) |
| `room` | 0.42 | 0.42 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.08 | 0.08 (tanh drive) |
| `compress` | 0.06 | 0.06 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-044 — Boards of Canada

### 1. Identity and context
- **Artist / producer:** Boards of Canada — Electronic duo
- **Genre family:** AMB · **Subgenres:** AMB-008, AMB-001
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Cloud Atelier — How to Listen to Ambient Music (Boards of Canada section)](https://www.cloudatelier.live/studio/lesson/g2_12) | Secondary | Cloud Atelier's listening guide characterizes their slightly degraded, nostalgic reverb and faded high frequencies as an inseparable part of the atmosphere. | **C** |
| [Cloud Atelier — How to Listen to Ambient Music (Boards of Canada section)](https://www.cloudatelier.live/studio/lesson/g2_12) | Secondary | The same guide connects their 1970s educational-TV and landscape references to a warm, memory-like texture; private signal chains are unverified. | **C** |

### 3. Observable sound signature
- Warm degraded tape-like highs; dusty melodic loops; subdued percussion; nostalgic diffuse space

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-18, STEM-22, STEM-24, STEM-10.

### 5. Publicly documented tools / products
- Documented in evidence: Cloud Atelier's listening guide characterizes their slightly degraded, nostalgic reverb and faded high frequencies as an inseparable part of the atmosphere.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-18, STEM-22, STEM-24, STEM-10
- **Spatial character:** `SPACE-04` — Floating (design intent, not physical localization)
- **Macro rationale:** Negative Z softly rolls off the top end (Field3D's low-pass) while rear depth and room evoke a faded, distant memory quality.
- **Blueprint links:** BP-015

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | 0.55 | +0.55 (rear/diffuse) |
| `z` | -0.45 | -0.45 (low / darkened air) |
| `spread` | 0.62 | 0.62 (side gain factor 1.24 at width=1) |
| `center` | 0.98 | 0.98 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.20 | 1.20 (side multiplier) |
| `room` | 0.52 | 0.52 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.14 | 0.14 (tanh drive) |
| `compress` | 0.06 | 0.06 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-045 — Herbie Hancock

### 1. Identity and context
- **Artist / producer:** Herbie Hancock — Pianist / composer
- **Genre family:** JAZZ · **Subgenres:** JAZZ-005, JAZZ-004
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Sound On Sound — Herbie Hancock: Creating Future2Future & Touring In Surround (2002)](https://www.soundonsound.com/people/herbie-hancock) | First-party | Sound On Sound's 2002 interview quotes Hancock on Miles handing him a Wurlitzer in 1967, his ARP Odyssey/Clavinet electric period, Pro Tools sectional editing, and his advocacy of 'immersive mixing' / surround. | **A** |
| [Sound On Sound — Herbie Hancock: Creating Future2Future & Touring In Surround (2002)](https://www.soundonsound.com/people/herbie-hancock) | First-party | He describes mostly traditional keyboards (Steinway, Rhodes, Clavinet) on Future2Future and promoting environmental sounds in live performance. | **A** |

### 3. Observable sound signature
- Harmonically sophisticated electric piano; synth-funk weight; dimensional environmental perspective; articulate groove

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-18, STEM-16, STEM-15, STEM-11.

### 5. Publicly documented tools / products
- Documented in evidence: Sound On Sound's 2002 interview quotes Hancock on Miles handing him a Wurlitzer in 1967, his ARP Odyssey/Clavinet electric period, Pro Tools sectional editing, and his advocacy of 'immersive mixing' / surround.
- Documented in evidence: He describes mostly traditional keyboards (Steinway, Rhodes, Clavinet) on Future2Future and promoting environmental sounds in live performance.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-18, STEM-16, STEM-15, STEM-11
- **Spatial character:** `SPACE-02` — Panoramic (design intent, not physical localization)
- **Macro rationale:** Front-mid ensemble placement with natural room depth supports Rhodes/piano attack while allowing controlled synth breadth.
- **Blueprint links:** BP-017

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.15 | -0.15 (front/direct) |
| `z` | 0.05 | +0.05 (neutral) |
| `spread` | 0.54 | 0.54 (side gain factor 1.08 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.14 | 1.14 (side multiplier) |
| `room` | 0.30 | 0.30 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.08 | 0.08 (tanh drive) |
| `compress` | 0.10 | 0.10 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-046 — Robert Glasper

### 1. Identity and context
- **Artist / producer:** Robert Glasper — Pianist / producer
- **Genre family:** JAZZ · **Subgenres:** JAZZ-008, JAZZ-005, RNB-003
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Steinway & Sons Soundboard — Robert Glasper](https://www.steinway.com/soundboard/soundboard-robert-glasper) | First-party | Steinway's Soundboard interview quotes Glasper on playing to his audience's 'standards' including Radiohead and Kendrick Lamar, reharmonizing 'Stella By Starlight', and blending jazz/R&B/hip-hop authentically. | **A** |

### 3. Observable sound signature
- Acoustic piano core with hip-hop/R&B grooves; modern harmonic reframing; live-feel electric keys

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-18, STEM-08, STEM-15, STEM-01.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-18, STEM-08, STEM-15, STEM-01
- **Spatial character:** `SPACE-07` — Room (design intent, not physical localization)
- **Macro rationale:** Close natural room around piano and rhythm section preserves transient clarity for jazz/R&B hybrid arrangements.
- **Blueprint links:** BP-017

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.40 | -0.40 (front/direct) |
| `z` | 0.00 | +0.00 (neutral) |
| `spread` | 0.48 | 0.48 (side gain factor 0.96 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.02 | 1.02 (side multiplier) |
| `room` | 0.24 | 0.24 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.05 | 0.05 (tanh drive) |
| `compress` | 0.10 | 0.10 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-047 — Miles Davis

### 1. Identity and context
- **Artist / producer:** Miles Davis — Trumpeter / bandleader
- **Genre family:** JAZZ · **Subgenres:** JAZZ-004, JAZZ-005
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Sound On Sound — Herbie Hancock: Creating Future2Future & Touring In Surround (2002)](https://www.soundonsound.com/people/herbie-hancock) | First-party | Hancock's Sound On Sound interview first-party quotes Miles telling him to play a Wurlitzer instead of acoustic piano in 1967 and being open to Hendrix and other genres. | **A** |
| [Yahoo! Music — Radiohead 'Give Radiohead Your Computer' (1999, archived)](https://web.archive.org/web/20070814183856/http:/music.yahoo.com/read/interview/12048024) | Secondary | Radiohead's Thom Yorke cites Bitches Brew as a sonic starting point for OK Computer's dense, terrifying sound. | **B** |

### 3. Observable sound signature
- Electric transition and space; sparse or dense modal tension; placed trumpet with dark ambient depth

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-21, STEM-18, STEM-22.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-21, STEM-18, STEM-22
- **Spatial character:** `SPACE-03` — Deep (design intent, not physical localization)
- **Macro rationale:** Front-center soloist with a deeper rear field gives modal space while avoiding excessive side delay on brass transients.
- **Blueprint links:** BP-017, BP-014

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.30 | -0.30 (front/direct) |
| `z` | -0.05 | -0.05 (neutral) |
| `spread` | 0.50 | 0.50 (side gain factor 1.00 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.08 | 1.08 (side multiplier) |
| `room` | 0.36 | 0.36 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.06 | 0.06 (tanh drive) |
| `compress` | 0.08 | 0.08 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-048 — Snarky Puppy (Michael League)

### 1. Identity and context
- **Artist / producer:** Snarky Puppy (Michael League) — Collective / bandleader
- **Genre family:** JAZZ · **Subgenres:** JAZZ-005, JAZZ-009
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [jazz.fm — Michael League on Empire Central (2023)](https://jazz.fm/snarky-puppy-interview-michael-league-empire-central/) | First-party | jazz.fm quotes League on recording Empire Central in a controlled live 'living room' setting optimized for listeners rather than capturing a concert. | **A** |
| [Audio-Technica — Behind the sound of Snarky Puppy's Somni (2025)](https://www.audio-technica.com/en-us/press/behind-the-sound-of-snarky-puppy-s-somni-18-years-of-creativity-with-audio-technica) | First-party | Audio-Technica's Somni case study documents 200+ channels, four synced Pro Tools systems, headphone monitoring for 300 audience members, and Nic Hard's in-the-box/Dolby Atmos mix. | **A** |

### 3. Observable sound signature
- Live ensemble interaction; high channel count with clean isolation; warm acoustic detail; natural room energy

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-15, STEM-18, STEM-19, STEM-11.

### 5. Publicly documented tools / products
- Documented in evidence: Audio-Technica's Somni case study documents 200+ channels, four synced Pro Tools systems, headphone monitoring for 300 audience members, and Nic Hard's in-the-box/Dolby Atmos mix.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-15, STEM-18, STEM-19, STEM-11
- **Spatial character:** `SPACE-07` — Room (design intent, not physical localization)
- **Macro rationale:** Moderate natural room and balanced side gain present a seated ensemble continuum without artificial widening.
- **Blueprint links:** BP-017, BP-014

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.10 | -0.10 (front/direct) |
| `z` | 0.00 | +0.00 (neutral) |
| `spread` | 0.58 | 0.58 (side gain factor 1.16 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.18 | 1.18 (side multiplier) |
| `room` | 0.28 | 0.28 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.04 | 0.04 (tanh drive) |
| `compress` | 0.08 | 0.08 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-049 — Bon Iver (Justin Vernon / Zach Hanson)

### 1. Identity and context
- **Artist / producer:** Bon Iver (Justin Vernon / Zach Hanson) — Artist / engineers
- **Genre family:** ACO · **Subgenres:** ACO-002, ACO-006, POP-015
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Sound On Sound — Inside Track: Bon Iver '22, A Million' (2017)](https://www.soundonsound.com/techniques/inside-track-bon-iver-22-a-million) | First-party | Sound On Sound's Inside Track documents Bus A/B/C grouping (chords, vocals, drums), deliberate tape saturation on drums, panned outside drums creating a ping-pong feel, and clock detuning for subtle formant shift on '22, A Million'. | **A** |

### 3. Observable sound signature
- Bus-level tonal grouping; intentional saturation artifacts; panned drum dialogue; processed but intimate vocal

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-01, STEM-20, STEM-18, STEM-08.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-01, STEM-20, STEM-18, STEM-08
- **Spatial character:** `SPACE-04` — Floating (design intent, not physical localization)
- **Macro rationale:** Balanced near-center vocal with moderate side spread and intentional saturation mirrors an intimate but textural indie-folk mix.
- **Blueprint links:** BP-018, BP-010

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.20 | -0.20 (front/direct) |
| `z` | -0.10 | -0.10 (low / darkened air) |
| `spread` | 0.54 | 0.54 (side gain factor 1.08 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.10 | 1.10 (side multiplier) |
| `room` | 0.34 | 0.34 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.16 | 0.16 (tanh drive) |
| `compress` | 0.10 | 0.10 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-050 — Fleet Foxes

### 1. Identity and context
- **Artist / producer:** Fleet Foxes — Band
- **Genre family:** ACO · **Subgenres:** ACO-002, ACO-005, ROCK-004
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Under the Radar — Fleet Foxes interview (2008)](https://www.undertheradarmag.com/interviews/fleet_foxes_interview_112008) | Secondary | Under the Radar's 2008 interview quotes Robin Pecknold on re-recording the debut, tracking all vocals in one night, and the band's wish to sing in churches for natural reverb. | **B** |

### 3. Observable sound signature
- Close stacked vocal harmonies; natural room/church reverberation; acoustic guitar and warm band interplay

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-02, STEM-20, STEM-01.

### 5. Publicly documented tools / products
- Documented in evidence: Under the Radar's 2008 interview quotes Robin Pecknold on re-recording the debut, tracking all vocals in one night, and the band's wish to sing in churches for natural reverb.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-02, STEM-20, STEM-01
- **Spatial character:** `SPACE-06` — Hall (design intent, not physical localization)
- **Macro rationale:** Rear-biased shared room and moderate spread evoke a natural hall for stacked harmonies while keeping the lead clear.
- **Blueprint links:** BP-018

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | 0.35 | +0.35 (rear/diffuse) |
| `z` | 0.10 | +0.10 (elevated / no air LP) |
| `spread` | 0.60 | 0.60 (side gain factor 1.20 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.20 | 1.20 (side multiplier) |
| `room` | 0.48 | 0.48 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.03 | 0.03 (tanh drive) |
| `compress` | 0.06 | 0.06 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-051 — Sufjan Stevens

### 1. Identity and context
- **Artist / producer:** Sufjan Stevens — Singer / songwriter
- **Genre family:** ACO · **Subgenres:** ACO-004, ACO-006, POP-010
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Tape Op #70 — Sufjan Stevens interview](https://old.tapeop.com/interviews/70/sufjan-stevens/) | First-party | Tape Op #70 documents Stevens mixing Michigan/Illinois on headphones, tracking heavily with SM57 and C 1000 mics at 32 kHz on a Roland VS-880, and integrating recorder/woodwind/orchestral layers. | **A** |

### 3. Observable sound signature
- Intricate acoustic orchestration; close dry-ish vocal; wide but controlled ensemble layers; lo-fi practicality

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-01, STEM-20, STEM-18, STEM-19.

### 5. Publicly documented tools / products
- Documented in evidence: Tape Op #70 documents Stevens mixing Michigan/Illinois on headphones, tracking heavily with SM57 and C 1000 mics at 32 kHz on a Roland VS-880, and integrating recorder/woodwind/orchestral layers.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-01, STEM-20, STEM-18, STEM-19
- **Spatial character:** `SPACE-07` — Room (design intent, not physical localization)
- **Macro rationale:** Close front-center vocal and acoustic bed with a small room and gentle darkening preserves intricate arrangement detail.
- **Blueprint links:** BP-018

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.35 | -0.35 (front/direct) |
| `z` | -0.10 | -0.10 (low / darkened air) |
| `spread` | 0.50 | 0.50 (side gain factor 1.00 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.06 | 1.06 (side multiplier) |
| `room` | 0.28 | 0.28 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.05 | 0.05 (tanh drive) |
| `compress` | 0.06 | 0.06 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-052 — The National (Aaron Dessner)

### 1. Identity and context
- **Artist / producer:** The National (Aaron Dessner) — Band / producers
- **Genre family:** ACO · **Subgenres:** ACO-002, ROCK-004
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Far Out — The National hint work with Phoebe Bridgers and Sufjan Stevens (2023)](https://faroutmagazine.co.uk/the-national-phoebe-bridgers-taylor-swift/) | Secondary | Far Out quotes Aaron Dessner on 'misusing drum machines' to find the beat for 'Weird Goodbyes' with Bon Iver and Phoebe Bridgers. | **B** |

### 3. Observable sound signature
- Baritone vocal foreground; understated percussion and drum-machine textures; restrained guitar/keys depth

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-01, STEM-08, STEM-20, STEM-18.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-01, STEM-08, STEM-20, STEM-18
- **Spatial character:** `SPACE-07` — Room (design intent, not physical localization)
- **Macro rationale:** Close front vocal with low processing density and short room supports intimate, restrained indie arrangements.
- **Blueprint links:** BP-018, BP-007

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.65 | -0.65 (front/direct) |
| `z` | -0.05 | -0.05 (neutral) |
| `spread` | 0.42 | 0.42 (side gain factor 0.84 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 0.96 | 0.96 (side multiplier) |
| `room` | 0.24 | 0.24 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.06 | 0.06 (tanh drive) |
| `compress` | 0.10 | 0.10 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-053 — Hans Zimmer

### 1. Identity and context
- **Artist / producer:** Hans Zimmer — Composer / producer
- **Genre family:** CIN · **Subgenres:** CIN-002, CIN-006, CIN-003
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [IndieWire — Dune Composer Hans Zimmer interview (2021)](https://www.indiewire.com/video/dune-composer-hans-zimmer-interview-1234682292/) | First-party | IndieWire's Dune interview quotes Zimmer on inventing instruments, building a playful work environment, Cubase spectral analysis of a Tibetan war horn, and close collaboration with sound designers. | **A** |
| [Wallpaper* — Dune Part Two: Hans Zimmer designs the sound of sand (2024)](https://www.wallpaper.com/art/dune-part-two-hans-zimmer-designs-the-sound-of-sand-exclusive-interview) | First-party | Wallpaper* quotes Zimmer: 'What's the sonic world we want to create?' and on starting from electronic synthesizer programming. | **A** |
| [IndieWire — Dune Composer Hans Zimmer interview (2021)](https://www.indiewire.com/video/dune-composer-hans-zimmer-interview-1234682292/) | Secondary | MusicTech reports his Vanity Fair comments on compressing chant syllables for dangerous, violent impact. | **B** |

### 3. Observable sound signature
- Vast invented sonic worlds; hybrid synth/orchestra layers; aggressive bass impact; meticulous sound-design integration

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-22, STEM-13, STEM-19, STEM-24.

### 5. Publicly documented tools / products
- Documented in evidence: IndieWire's Dune interview quotes Zimmer on inventing instruments, building a playful work environment, Cubase spectral analysis of a Tibetan war horn, and close collaboration with sound designers.
- Documented in evidence: Wallpaper* quotes Zimmer: 'What's the sonic world we want to create?' and on starting from electronic synthesizer programming.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-22, STEM-13, STEM-19, STEM-24
- **Spatial character:** `SPACE-15` — Cinematic (design intent, not physical localization)
- **Macro rationale:** Large rear field with controlled low-end center and deliberate contrast between dry impact and deep tails.
- **Blueprint links:** BP-014, BP-008

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | 0.45 | +0.45 (rear/diffuse) |
| `z` | -0.15 | -0.15 (low / darkened air) |
| `spread` | 0.66 | 0.66 (side gain factor 1.32 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.30 | 1.30 (side multiplier) |
| `room` | 0.50 | 0.50 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.14 | 0.14 (tanh drive) |
| `compress` | 0.20 | 0.20 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-054 — Ludwig Göransson

### 1. Identity and context
- **Artist / producer:** Ludwig Göransson — Composer / producer
- **Genre family:** CIN · **Subgenres:** CIN-001, CIN-002, CIN-009
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Sound On Sound — Ludwig Göransson](https://www.soundonsound.com/people/ludwig-goransson) | First-party | Sound On Sound documents Göransson 'worldising' — doubling solo violin or string quartet with Minimoog/synth voices, Minimoog live glissando doubling, Oppenheimer's 21 tempo changes in a single live take, and 808 + talking drums in Black Panther. | **A** |

### 3. Observable sound signature
- Organic-instrument core doubled by synths; live-take precision; percussive 808 weight; evolving dynamics

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-19, STEM-16, STEM-13, STEM-11.

### 5. Publicly documented tools / products
- Documented in evidence: Sound On Sound documents Göransson 'worldising' — doubling solo violin or string quartet with Minimoog/synth voices, Minimoog live glissando doubling, Oppenheimer's 21 tempo changes in a single live take, and 808 + talking drums in Black Panther.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-19, STEM-16, STEM-13, STEM-11
- **Spatial character:** `SPACE-06` — Hall (design intent, not physical localization)
- **Macro rationale:** Natural hall depth with a preserved dry orchestral core lets doubled synth/organic layers coexist without phase smear.
- **Blueprint links:** BP-014

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | 0.30 | +0.30 (rear/diffuse) |
| `z` | 0.10 | +0.10 (elevated / no air LP) |
| `spread` | 0.62 | 0.62 (side gain factor 1.24 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.24 | 1.24 (side multiplier) |
| `room` | 0.44 | 0.44 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.08 | 0.08 (tanh drive) |
| `compress` | 0.14 | 0.14 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-055 — Tom Holkenborg (Junkie XL)

### 1. Identity and context
- **Artist / producer:** Tom Holkenborg (Junkie XL) — Composer / producer
- **Genre family:** CIN · **Subgenres:** CIN-002, CIN-003
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Variety — Composer Junkie XL Soars With Superhero Scores (2016)](https://variety.com/2016/artisans/production/composer-junkie-xl-superhero-scores-1201736637/) | Secondary | Variety documents his transition from Dutch New Wave synth player and electronic artist to hybrid electronic/orchestral scores such as Mad Max: Fury Road, Deadpool and Batman v Superman. | **B** |
| [Variety — Composer Junkie XL Soars With Superhero Scores (2016)](https://variety.com/2016/artisans/production/composer-junkie-xl-superhero-scores-1201736637/) | Secondary | Zimmer is quoted praising Holkenborg's specific 'story sense' in aligning a Wonder Woman motif to a frame. | **B** |

### 3. Observable sound signature
- High-energy hybrid drums and synths; aggressive orchestral layering; frame-accurate impact placement

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-16, STEM-07, STEM-19, STEM-24.

### 5. Publicly documented tools / products
- Documented in evidence: Variety documents his transition from Dutch New Wave synth player and electronic artist to hybrid electronic/orchestral scores such as Mad Max: Fury Road, Deadpool and Batman v Superman.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-16, STEM-07, STEM-19, STEM-24
- **Spatial character:** `SPACE-15` — Cinematic (design intent, not physical localization)
- **Macro rationale:** Forward transient core with saturation and compression plus a moderate hall supports trailer-scale impact without losing attack.
- **Blueprint links:** BP-014

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.25 | -0.25 (front/direct) |
| `z` | -0.20 | -0.20 (low / darkened air) |
| `spread` | 0.60 | 0.60 (side gain factor 1.20 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.24 | 1.24 (side multiplier) |
| `room` | 0.34 | 0.34 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.20 | 0.20 (tanh drive) |
| `compress` | 0.24 | 0.24 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-056 — Ramin Djawadi

### 1. Identity and context
- **Artist / producer:** Ramin Djawadi — Composer
- **Genre family:** CIN · **Subgenres:** CIN-001, CIN-008
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Television Academy — Ramin Djawadi Interview Selections](https://www.youtube.com/playlist?list=PLJP_M59vk2Fql2Mxt2mXkhCaxEa_p3uNj) | Secondary | Television Academy's interview series documents Djawadi's scoring career and approach to theme development. | **B** |

### 3. Observable sound signature
- Motif-driven orchestral writing; clear thematic foreground; wide section depth for fantasy/epic contexts

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-19, STEM-18, STEM-21, STEM-22.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-19, STEM-18, STEM-21, STEM-22
- **Spatial character:** `SPACE-06` — Hall (design intent, not physical localization)
- **Macro rationale:** Hall-weighted section depth keeps melodic motifs forward via center=1 while surrounding strings/brass bloom behind.
- **Blueprint links:** BP-014

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | 0.35 | +0.35 (rear/diffuse) |
| `z` | 0.10 | +0.10 (elevated / no air LP) |
| `spread` | 0.60 | 0.60 (side gain factor 1.20 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.22 | 1.22 (side multiplier) |
| `room` | 0.44 | 0.44 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.00 | -1.0 dB (soft ceiling) |
| `saturation` | 0.04 | 0.04 (tanh drive) |
| `compress` | 0.08 | 0.08 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-057 — Meshuggah

### 1. Identity and context
- **Artist / producer:** Meshuggah — Band
- **Genre family:** MET · **Subgenres:** MET-010, MET-007
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Guitar World — Meshuggah Share the Secrets of Their Sound](https://www.guitarworld.com/gear/meshuggah-share-secrets-their-sound) | First-party | Guitar World documents Fredrik Thordendal and Mårten Hagström's seven-string tuning (half-step down), waxed pickups to prevent high-gain feedback, Mesa Dual Rectifiers in studio and stereo chorus in clean paths. | **A** |
| [Nail The Mix — Mixing Meshuggah's guitar tone with Tue Madsen (2026)](https://www.nailthemix.com/meshuggah-guitar-tone-tue-madsen) | First-party | Nail The Mix documents Tue Madsen's surgical high-Q EQ cuts on 'Born in Dissonance', subtle stereo chorus before other processing, and strict level-matched A/B comparisons. | **A** |

### 3. Observable sound signature
- Polyrhythmic precision; djent palm-muted low tuning; surgical upper-mid clarity; subtle modulation depth

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-20, STEM-07, STEM-15.

### 5. Publicly documented tools / products
- Documented in evidence: Guitar World documents Fredrik Thordendal and Mårten Hagström's seven-string tuning (half-step down), waxed pickups to prevent high-gain feedback, Mesa Dual Rectifiers in studio and stereo chorus in clean paths.
- Documented in evidence: Nail The Mix documents Tue Madsen's surgical high-Q EQ cuts on 'Born in Dissonance', subtle stereo chorus before other processing, and strict level-matched A/B comparisons.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-20, STEM-07, STEM-15
- **Spatial character:** `SPACE-07` — Room (design intent, not physical localization)
- **Macro rationale:** Darkened Z and tight controlled width keep seven-string rhythm guitar articulate; center stays intact for kick and bass.
- **Blueprint links:** BP-016

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.30 | -0.30 (front/direct) |
| `z` | -0.25 | -0.25 (low / darkened air) |
| `spread` | 0.54 | 0.54 (side gain factor 1.08 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.10 | 1.10 (side multiplier) |
| `room` | 0.20 | 0.20 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.14 | 0.14 (tanh drive) |
| `compress` | 0.16 | 0.16 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-058 — Gojira

### 1. Identity and context
- **Artist / producer:** Gojira — Band
- **Genre family:** MET · **Subgenres:** MET-003, MET-007
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Wikipedia — Gojira (band)](https://en.wikipedia.org/wiki/Gojira_(band)) | Secondary | Wikipedia's sourced entry documents polyrhythmic patterns, the pick-scrape technique originating on 'Embrace the World', whammy pedal use on Magma, and Joe Duplantier producing/Andy Wallace mixing Fortitude. | **B** |

### 3. Observable sound signature
- Technical rhythmic density; natural pick-scrape texture; dynamic interludes and ambient textures; weighty low midrange

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-20, STEM-08, STEM-15, STEM-24.

### 5. Publicly documented tools / products
- Documented in evidence: Wikipedia's sourced entry documents polyrhythmic patterns, the pick-scrape technique originating on 'Embrace the World', whammy pedal use on Magma, and Joe Duplantier producing/Andy Wallace mixing Fortitude.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-20, STEM-08, STEM-15, STEM-24
- **Spatial character:** `SPACE-07` — Room (design intent, not physical localization)
- **Macro rationale:** Controlled moderate width and slight low-end darkening preserve pick-scrape detail while keeping double-kick transients clear.
- **Blueprint links:** BP-016, BP-008

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.20 | -0.20 (front/direct) |
| `z` | -0.20 | -0.20 (low / darkened air) |
| `spread` | 0.56 | 0.56 (side gain factor 1.12 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.14 | 1.14 (side multiplier) |
| `room` | 0.26 | 0.26 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.18 | 0.18 (tanh drive) |
| `compress` | 0.18 | 0.18 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-059 — Tue Madsen (Meshuggah / Behemoth engineer)

### 1. Identity and context
- **Artist / producer:** Tue Madsen (Meshuggah / Behemoth engineer) — Mixing engineer / producer
- **Genre family:** MET · **Subgenres:** MET-010, MET-003
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [Nail The Mix — Mixing Meshuggah's guitar tone with Tue Madsen (2026)](https://www.nailthemix.com/meshuggah-guitar-tone-tue-madsen) | First-party | Nail The Mix's Meshuggah session documents Madsen's gain staging via guitar volume knob, a stereo chorus/flanger early in the chain for three-dimensional width, and level-matched A/B EQ sweeps. | **A** |

### 3. Observable sound signature
- Surgical tone cleanup; subtle stereo modulation; high headroom; aggressive but non-fatiguing high shelf

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-20, STEM-07, STEM-15.

### 5. Publicly documented tools / products
- Documented in evidence: Nail The Mix's Meshuggah session documents Madsen's gain staging via guitar volume knob, a stereo chorus/flanger early in the chain for three-dimensional width, and level-matched A/B EQ sweeps.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-20, STEM-07, STEM-15
- **Spatial character:** `SPACE-07` — Room (design intent, not physical localization)
- **Macro rationale:** Slight side gain increase emulates subtle chorus width without Haas delay; strict level matching keeps tone comparisons honest.
- **Blueprint links:** BP-016

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | -0.15 | -0.15 (front/direct) |
| `z` | -0.15 | -0.15 (low / darkened air) |
| `spread` | 0.58 | 0.58 (side gain factor 1.16 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.16 | 1.16 (side multiplier) |
| `room` | 0.18 | 0.18 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.10 | 0.10 (tanh drive) |
| `compress` | 0.12 | 0.12 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## AR-060 — Devin Townsend

### 1. Identity and context
- **Artist / producer:** Devin Townsend — Musician / producer
- **Genre family:** MET · **Subgenres:** MET-007, MET-008, CIN-002
- **Research date:** 2026-12-31

### 2. Evidence inventory

| Source | Type | What it confirms | Confidence |
|---|---|---|---|
| [The Rockpit — INTERVIEW: Devin Townsend (2019)](https://www.therockpit.net/2019/interview-devin-townsend-empath/) | First-party | In The Rockpit interview Townsend calls the Empath mix the most difficult part, says he rearranged his studio and changed speakers to mix it himself, and describes 600 tracks in the 5.1 mix. | **A** |
| [Loudwire — Devin Townsend Will Sacrifice Anything 'Not in Line With Truth' (2019)](https://loudwire.com/devin-townsend-empath-interview/) | First-party | Loudwire quotes Townsend on collapsing metal, orchestral, choral and mellow styles into one album and on acoustic performances proving the emotional core survives stripped-back arrangements. | **A** |

### 3. Observable sound signature
- Maximalist wall-of-sound production; wide orchestral/choir layers; abrupt scale contrast; resilient simple emotional core

### 4. Stem observations
Priority stem families in the taxonomy registry: STEM-20, STEM-04, STEM-22, STEM-07.

### 5. Publicly documented tools / products
- No specific plugin/signal chain verified in the consulted sources; do not infer one.
- **Unknown / not verified:** exact private Field3D-style spatial settings, private session stems, and unpublished chains.

### 6. Field3D translation (original design interpretation)
- **Target stem families:** STEM-20, STEM-04, STEM-22, STEM-07
- **Spatial character:** `SPACE-15` — Cinematic (design intent, not physical localization)
- **Macro rationale:** Expansive cinematic width with a protected center for guitars and drums; layered depth rather than phase widening.
- **Blueprint links:** BP-016, BP-014, BP-008

Starting parameter values (a design hypothesis to be auditioned and QA-tested, not an artist preset):

| Parameter | Value | Field3D meaning |
|---|---:|---|
| `x` | 0.00 | centered (0.00) |
| `y` | 0.25 | +0.25 (rear/diffuse) |
| `z` | 0.05 | +0.05 (neutral) |
| `spread` | 0.70 | 0.70 (side gain factor 1.40 at width=1) |
| `center` | 1.00 | 1.00 (mid/dry-core gain) |
| `pan` | 0.00 | centered (0.00) |
| `width` | 1.36 | 1.36 (side multiplier) |
| `room` | 0.46 | 0.46 (cross-fed 9–39 ms L / 11–48 ms R reflections) |
| `ceiling` | -1.50 | -1.5 dB (soft ceiling) |
| `saturation` | 0.14 | 0.14 (tanh drive) |
| `compress` | 0.16 | 0.16 (peak compressor) |

### 7. Boundaries
- **Verified:** the statements in section 2 at the stated confidence grade only.
- **Interpretation:** section 6 (all parameter numbers and spatial mapping) is an original Field3D design, not a reproduction of this artist's chain.
- **Unknown:** private sessions, unpublished presets, exact mic/signal chains where no source confirms them.

---

## Source ledger

All URLs below are public pages consulted during this research pass; each is cited above by key.

1. `antonoff_sos` — Sound On Sound — Jack Antonoff (2018): https://www.soundonsound.com/people/jack-antonoff
2. `autechre_irishtimes` — The Irish Times — Autechre: 'Something happens when you listen in the dark' (2018): https://www.irishtimes.com/culture/music/autechre-something-happens-when-you-listen-to-music-in-the-dark-1.3558048
3. `badu_newyorker` — The New Yorker — Erykah Badu, the Godmother of Soul (2016): https://www.newyorker.com/magazine/2016/04/25/erykah-badu-the-godmother-of-soul
4. `badu_rbma` — Red Bull Music Academy — Erykah Badu lecture (2015): https://www.redbullmusicacademy.com/lectures/erykah-badu-frother-of-the-month/
5. `beachhouse_globe` — The Boston Globe — Beach House stays true to its vision (2015): https://www.bostonglobe.com/arts/music/2015/08/22/beach-house-stays-true-its-vision/o0NQ7Lv2pqlkhaxrsg7mEM/story.html
6. `boc_cloud` — Cloud Atelier — How to Listen to Ambient Music (Boards of Canada section): https://www.cloudatelier.live/studio/lesson/g2_12
7. `boniver_sos` — Sound On Sound — Inside Track: Bon Iver '22, A Million' (2017): https://www.soundonsound.com/techniques/inside-track-bon-iver-22-a-million
8. `carlcox_groove` — Groove — Carl Cox interview (2024): https://groove.de/2024/01/03/carl-cox-das-waere-als-wuerde-man-sich-selbst-grundlos-bestrafen/
9. `charlotte_playground` — The Playground — Five Minutes With Charlotte de Witte (2017): https://playsubdomain.theplayground.co.uk/exclusive-interview-five-minutes-with-charlotte-de-witte/
10. `coady_cherry` — Cherry Audio — Interview With Chris Coady (2021): https://cherryaudio.com/news/interview-with-indie-rock-producer-chris-coady-1
11. `cocteau_utr` — Under the Radar — Cocteau Twins on Blue Bell Knoll (2014): https://www.undertheradarmag.com/interviews/cocteau_twins_blue_bell_knoll_robin_guthrie_simon_raymonde/
12. `dangelo_rollingstone` — Rolling Stone — Musicians remember D'Angelo (2025): https://www.rollingstone.com/music/music-news/dangelo-musicians-celebrities-tribute-reactions-1235446978/
13. `dazed_brostep` — Dazed — What is brostep? (2024): https://www.dazeddigital.com/music/article/64343/1/what-is-brostep-five-key-tracks-skrillex-fred-again-dubstep
14. `deadmau5_spin` — EDM.com / Spin — Carl Cox and deadmau5 Kat Calls (2020): https://edm.com/events/carl-cox-and-deadmau5-interview/
15. `devin_loudwire` — Loudwire — Devin Townsend Will Sacrifice Anything 'Not in Line With Truth' (2019): https://loudwire.com/devin-townsend-empath-interview/
16. `devin_rockpit` — The Rockpit — INTERVIEW: Devin Townsend (2019): https://www.therockpit.net/2019/interview-devin-townsend-empath/
17. `djawadi_tv` — Television Academy — Ramin Djawadi Interview Selections: https://www.youtube.com/playlist?list=PLJP_M59vk2Fql2Mxt2mXkhCaxEa_p3uNj
18. `dm_miller` — Dream Machines — Daniel Miller on Mute Records and Depeche Mode (2024): https://dreammachinesinterviews.blogspot.com/2024/09/daniel-miller-mute-records.html
19. `dm_sos1993` — Sound On Sound (1993) — Depeche Mode 'Modus Operandi', reproduced: http://dmremix.pro/threads/modus-operandi-sound-on-sound-1993.1351/
20. `eno_wiki` — Wikipedia — Ambient music (Eno liner notes and history): https://en.wikipedia.org/wiki/Ambient_music
21. `farout_shields` — Far Out — Kevin Shields' two biggest influences (2026): https://faroutmagazine.co.uk/kevin-shields-revealed-my-bloody-valentine-two-biggest-influences/
22. `fivetet_musicradar` — MusicRadar — Classic interview: Four Tet (2022): https://www.musicradar.com/news/four-tet-in-the-studio-interview
23. `fleetfoxes_utr` — Under the Radar — Fleet Foxes interview (2008): https://www.undertheradarmag.com/interviews/fleet_foxes_interview_112008
24. `fred_musicradar` — MusicRadar — Fred again.. 'Jungle' bass cable sample (2023): https://www.musicradar.com/news/fred-again-jungle-bass-sound-dodgy-audio-cable
25. `glasper_steinway` — Steinway & Sons Soundboard — Robert Glasper: https://www.steinway.com/soundboard/soundboard-robert-glasper
26. `gojira_wiki` — Wikipedia — Gojira (band): https://en.wikipedia.org/wiki/Gojira_(band)
27. `goransson_sos` — Sound On Sound — Ludwig Göransson: https://www.soundonsound.com/people/ludwig-goransson
28. `grammy_house` — GRAMMY.com — A Timeline Of House Music (2025): https://www.grammy.com/news/house-music-timeline-important-artists-songs-moments/
29. `herbie_sos` — Sound On Sound — Herbie Hancock: Creating Future2Future & Touring In Surround (2002): https://www.soundonsound.com/people/herbie-hancock
30. `holkenborg_variety` — Variety — Composer Junkie XL Soars With Superhero Scores (2016): https://variety.com/2016/artisans/production/composer-junkie-xl-superhero-scores-1201736637/
31. `hopkins_musicradar` — MusicRadar — Jon Hopkins on what he learned from Brian Eno (2025): https://www.musicradar.com/artists/this-is-a-hideous-name-drop-but-jon-hopkins-reveals-what-he-learned-from-brian-eno-about-making-music
32. `hopkins_popmatters` — PopMatters — An Interview With Jon Hopkins (2018): https://www.popmatters.com/dark-blue-grey-with-neon-pink-flashes-an-interview-with-jon-hopkins-2495420834.html
33. `jdilla_musicradar` — MusicRadar — How J Dilla and his MPC changed beatmaking (2026): https://www.musicradar.com/artists/djs-producers/every-producer-bows-down-to-dilla-whether-they-like-it-or-not-how-j-dilla-and-his-mpc-changed-beatmaking-forever
34. `kavinsky_express` — Express.co.uk — Kavinsky opens up on 10-year hiatus (2022): https://www.express.co.uk/entertainment/music/1586730/kavinsky-interview-reborn-album-release-synthwave
35. `kaytranada_rs` — Rolling Stone — Kaytranada on Timeless (2024): https://www.rollingstone.com/music/music-features/kaytranada-new-album-timeless-interview-1235019415/
36. `kshmr_1001` — 1001Tracklists — KSHMR: Progressing Into New Worlds (2016): https://www.1001tracklists.com/stories/qq02tl/kshmr-progressing-into-new-worlds/index.html
37. `kshmr_guardian` — The Guardian — producer who found accidental K-pop fame (2023): https://www.theguardian.com/music/2023/oct/23/kshmr-niles-hollowell-dhar-producer-splice
38. `kshmr_waves` — Waves Audio — KSHMR: Giving Dance Music the Human Touch (2017): https://www.waves.com/kshmr-giving-dance-music-the-human-touch
39. `madlib_hiphopdx` — HipHopDX — Madlib Describes J Dilla As The Coltrane Of Hip Hop (2013): https://hiphopdx.com/news/id.26829/title.madlib-describes-j-dilla-as-the-coltrane-of-hip-hop
40. `madsen_nail` — Nail The Mix — Mixing Meshuggah's guitar tone with Tue Madsen (2026): https://www.nailthemix.com/meshuggah-guitar-tone-tue-madsen
41. `maxmartin_fact` — FACT — Max Martin on penning a smash hit (2017): https://www.factmag.com/2017/02/28/max-martin-swedish-di-weekend-rare-interview/
42. `maxmartin_stereogum` — Stereogum — Max Martin discusses Prince, Taylor Swift, Pharrell (2017): https://stereogum.com/1926922/max-martin-discusses-prince-taylor-swift-and-pharrell-in-rare-interview/news
43. `mbv_wikipedia` — Wikipedia — Loveless (My Bloody Valentine album): https://en.m.wikipedia.org/wiki/Loveless_(My_Bloody_Valentine_album)
44. `meshuggah_gw` — Guitar World — Meshuggah Share the Secrets of Their Sound: https://www.guitarworld.com/gear/meshuggah-share-secrets-their-sound
45. `metro_yahoo` — Yahoo — How Metro Boomin Made Trap Music Sound Like a Symphony (2022): https://www.yahoo.com/news/metro-boomin-made-trap-music-192101432.html
46. `midnight_sof` — Sound of Life (KEF) — A Conversation on 'Heroes': The Midnight (2022): https://www.soundoflife.com/blogs/mixtape/synthwave-midnight-heroes-interview
47. `mikeduan_fader` — The FADER — Beat Construction: Mike Dean (2015): http://www.thefader.com/2015/07/16/beat-construction-mike-dean
48. `mixmag_kaytranada` — Mixmag — Kaytranada flips A Tribe Called Quest and Sade (2018): https://mixmag.net/read/kaytranada-flips-a-tribe-called-quest-and-sade-reveals-two-new-singles-news
49. `national_farout` — Far Out — The National hint work with Phoebe Bridgers and Sufjan Stevens (2023): https://faroutmagazine.co.uk/the-national-phoebe-bridgers-taylor-swift/
50. `notes_takumi` — note.com — Japanese City Pop: Influential Artists (2025): https://note.com/_takumi_inoue_/n/n4817754b96ce?hl=en
51. `pharrell_sos` — Sound On Sound — Inside Track: Pharrell Williams 'Happy' (Leslie Brathwaite): https://www.soundonsound.com/techniques/inside-track-pharrell-williams-happy
52. `prydz_ra` — Your EDM — Eric Prydz on RA Exchange (2015): https://www.youredm.com/2015/12/19/resident-advisor-sits-with-eric-prydz-for-45-minute-interview/
53. `prydz_zane` — Your EDM — Eric Prydz with Zane Lowe (2016): https://www.youredm.com/2016/02/08/eric-prydz-sits-down-with-zane-lowe-to-talk-production-swedish-house-mafia-and-call-on-me/
54. `radiohead_genius` — Genius — Thom Yorke Explains How Flying Lotus Changed Radiohead's Songwriting (2019): https://genius.com/a/thom-yorke-explains-how-flying-lotus-changed-radiohead-s-songwriting-process
55. `radiohead_yahoo` — Yahoo! Music — Radiohead 'Give Radiohead Your Computer' (1999, archived): https://web.archive.org/web/20070814183856/http:/music.yahoo.com/read/interview/12048024
56. `shields_spaceecho` — Space Echo — My Bloody Valentine: Becoming Loveless (2021): https://spaceecho.chromewaves.net/2021/02/12/my-bloody-valentine-becoming-loveless/
57. `shoegaze_tapetown` — Tapetown Studio — How to Mix Shoegaze (2026): https://www.tapetownstudio.com/post/how-to-mix-shoegaze-complete-guide
58. `skrillex_musicradar` — MusicRadar / Computer Music — Interview: Skrillex (2011): https://www.musicradar.com/news/tech/interview-skrillex-on-ableton-live-plug-ins-production-and-more-510973
59. `slowdive_reverb` — Reverb — Slowdive: Neil Halstead & Christian Savill interview (2023): https://reverb.com/news/slowdive-interview
60. `snarky_audiotechnica` — Audio-Technica — Behind the sound of Snarky Puppy's Somni (2025): https://www.audio-technica.com/en-us/press/behind-the-sound-of-snarky-puppy-s-somni-18-years-of-creativity-with-audio-technica
61. `snarky_jazzfm` — jazz.fm — Michael League on Empire Central (2023): https://jazz.fm/snarky-puppy-interview-michael-league-empire-central/
62. `sonible_mono` — sonible — Avoiding the Collapse: From Stereo to Mono: https://www.sonible.com/blog/stereo-to-mono/
63. `sos_correlation` — Sound On Sound — Q. What are my phase-correlation meters telling me?: https://www.soundonsound.com/sound-advice/q-what-are-my-phase-correlation-meters-telling-me
64. `sufjan_tapeop` — Tape Op #70 — Sufjan Stevens interview: https://old.tapeop.com/interviews/70/sufjan-stevens/
65. `tapetown_loveless` — Tapetown Studio — How Loveless Was Actually Recorded (2026): https://www.tapetownstudio.com/post/how-my-bloody-valentine-s-loveless-was-actually-recorded
66. `tool_guitarworld` — Guitar World — Tool's Adam Jones on Meshuggah and Robert Fripp (2006/2024): https://www.guitarworld.com/artists/guitarists/adam-jones-tool-10000-days
67. `vice_citypop` — VICE — The Guide to Getting Into City Pop (2024): https://www.vice.com/en/article/city-pop-guide-history-interview/
68. `vince_quietus` — The Quietus — The Silent Partner Speaks: Vince Clarke (2023): https://thequietus.com/interviews/vince-clarke-interview-2/
69. `yahoo_burial` — Yahoo — How Burial produced Untrue on Sound Forge (2024): https://www.yahoo.com/entertainment/burial-produced-21st-century-most-092815366.html
70. `yamashita_songsheets` — Songsheets — Japanese City Pop (2018): https://www.songsheets.co/packs/japanese-city-pop
71. `yamashita_songsheets2` — Songsheets — Tatsuro Yamashita: Ride on Time and Circus Town: https://www.songsheets.co/artists/tatsuro-yamashita
72. `zimmer_indiewire` — IndieWire — Dune Composer Hans Zimmer interview (2021): https://www.indiewire.com/video/dune-composer-hans-zimmer-interview-1234682292/
73. `zimmer_wallpaper` — Wallpaper* — Dune Part Two: Hans Zimmer designs the sound of sand (2024): https://www.wallpaper.com/art/dune-part-two-hans-zimmer-designs-the-sound-of-sand-exclusive-interview

## Companion technical references (stereo / mono QA)

- sonible — Avoiding the Collapse: From Stereo to Mono: https://www.sonible.com/blog/stereo-to-mono/
- Sound On Sound — Q. What are my phase-correlation meters telling me?: https://www.soundonsound.com/sound-advice/q-what-are-my-phase-correlation-meters-telling-me
