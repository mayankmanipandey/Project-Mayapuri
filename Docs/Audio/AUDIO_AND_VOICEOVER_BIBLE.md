# Project Mayapuri: Master Audio Architecture & Voiceover Screenplay
**Lead Sound Designer & Dialogue Director:** Project Mayapuri Audio Team  
**Target Engine:** Unreal Engine 5.4+ (MetaSounds Dynamic Graphs, Binaural Spatialization, Submix Reverb Zones)

---

## 1. Sonic Identity & The Indian Soundscape

Sound in an Indian metropolis is not ambient background—it is a living, multi-layered acoustic wall. To achieve AAA realism, the audio pipeline moves away from repetitive static WAV loops to **procedural, context-aware MetaSounds graphs**.

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                       METASOUNDS MULTI-TIER AUDIO GRAPH                     │
│                                                                             │
│   [LAYER 1: GEOGRAPHIC & TEMPORAL AMBIENCE]                                 │
│    • Dawn: Temple bells, distant Azan, whistling milk cookers, cawing crows │
│    • Noon: Ceiling fan hums, street hawker chants, diesel generator buzz   │
│    • Monsoon: Torrential rain on corrugated tin roofs, gushing storm drains │
│                                                                             │
│   [LAYER 2: ACOUSTIC TRAFFIC RADAR]                                         │
│    • Sub-lane horn Doppler shifts (short blind-spot taps vs pressure blares)│
│    • Heavy Tata truck air-brake pneumatic release hisses                    │
│    • 2-stroke Bajaj auto-rickshaw tin-can exhaust flutter                   │
│                                                                             │
│   [LAYER 3: DYNAMIC BILINGUAL CROWD & DIALOGUE]                             │
│    • Mumbai/Maharashtra street dialects (Hindi, Marathi, Bambaiya Slang)    │
│    • Real-time reactive pedestrian panic, road-rage, and police talkies     │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 2. MetaSounds Engine Audio Synthesizer Profiles

### A. The 2-Stroke Bajaj Auto-Rickshaw Engine (`MS_Engine_AutoRickshaw`)
- **Idle Dynamics (800 – 1100 RPM):** Irregular mechanical vibration with periodic cylinder skips; engine casing rattles against sheet metal mounts.
- **Acceleration (1200 – 4800 RPM):** High-frequency 2-stroke metallic buzz with characteristic resonant ring from the expansion chamber.
- **Deceleration Overrun:** Unburnt fuel pop-backfires when letting off throttle after a high-speed sprint.
- **Chassis Acoustic Additions:** Flapping sound of loose canvas tarpaulin side-doors beginning at 42 km/h; loose metal coin change rattling in the dashboard tray.

### B. The 350cc Royal Enfield "Thumper" (`MS_Engine_Bullet350`)
- **Combustion Signature:** Low-frequency 4-stroke single-cylinder power stroke with heavy cast-iron crank inertia. Sub-bass thump (45 Hz – 90 Hz) that physically rattles nearby vehicle windows.
- **Mechanical Texture:** Mechanical pushrod and rocker tappet clicks layered above the exhaust pulse.
- **Gear Shift Impact:** Heavy, visceral mechanical clunk when dropping into 1st gear.

---

## 3. Dynamic Voiceover Screenplay & Dialect Matrix

### Category A: Protagonist (Vikram "Vicky" Gaikwad)

| Context / Trigger | Voice Line (Hindi / Marathi / Slang) | English Subtitle Translation |
| :--- | :--- | :--- |
| **Two-Wheel Auto Stunt** | *"Dharavi ka Formula 1 hai yeh, sambhal ke baith!"* | *"This is Dharavi's Formula 1, hold on tight!"* |
| **Escaping 3-Star Police** | *"Control room ko bol do, Vicky Gaikwad haath nahi aane wala."* | *"Tell your control room, Vicky Gaikwad isn't getting caught."* |
| **Gun Jam (Desi Katta)** | *"Saala chor bazaar ka maal... aisi time pe dhoka deta hai!"* | *"Damn black market scrap... always jams at the worst time!"* |
| **Monsoon Rain Downpour** | *"Mausam badal gaya... ab road pe gaadi nahi, naav chalegi."* | *"Weather turned... now we're driving boats, not cars."* |

---

### Category B: Pedestrian Crowd & Ambient Reactions

| Trigger | Dialogue Variant 1 (Bambaiya Hindi) | Dialogue Variant 2 (Marathi) |
| :--- | :--- | :--- |
| **Near-Miss Vehicle Swerve** | *"Ae andha hai kya re?! Ghar pe maa-baap nahi hain tere?!"* | *"Arre baghoon chal na re bhadya! Jiv dyaycha aahe ka?!"* |
| **Weapon Brandished in Market** | *"Bhaago re! Bandook nikala usne! Bhagwaan bachaye!"* | *"Paha re paha, bandooq ahe tyachya hatat! Pala sagle!"* |
| **Street Hawker Ambient Chants** | *"Kanda batata ek number! Sasta maal, taza maal!"* | *"Chai garma-garam! Cutting chai, adrak wali!"* |

---

### Category C: Police Wireless Dispatch Protocols

| Situation | Radio Broadcast Screenplay | Audio Processing Profile |
| :--- | :--- | :--- |
| **1-Star Beat Alert** | *"Control to Beat 4. Worli Naka var motorcycle driver ne traffic signal todla ahe. Intercept kara."* | Heavy bandpass filter (300Hz–3kHz), static squelch clicks. |
| **3-Star Nakabandi Call** | *"All PCR units, priority alert! Black Scorpio heading towards Sea Link at 120 km/h. Lay spikes and erect yellow barricades immediately!"* | Double-chirp emergency tone, siren howling in background. |
| **Suspect Evaded** | *"Target visual lost near Mahim mangrove bridge. All units commence grid cordon."* | Lowered vocal cadence, intermittent crackle. |

---

## 4. Satirical Radio Broadcast Scripts & Commercials

### Commercial 1: "Shree Balaji TMT Sariya" (Mayapuri Mirchi 98.3 FM)
> **ANNOUNCER (Hyper-enthusiastic):**  
> *"Ghar ek baar banta hai, bar bar nahi! Toh lagaiye Shree Balaji TMT Steel Sariya! Bhukamp aaye ya CID ki raid, deewar kabhi nahi tutegi! Balaji Steel—asli mard ki pasand!"*  
> *(You build a home once, not every day! So install Shree Balaji TMT Steel Rebar! Whether it's an earthquake or a CID raid, your walls will never break!)*

### Commercial 2: "Babu Super Real Estate" (Pradesh News 24 AM)
> **ANNOUNCER (Greasy salesman tone):**  
> *"Mayapuri ke dil mein paaiye apna sapno ka 1-BHK! Sea-view breeze, 24-ghante paani (jab tanker aaye), aur station se sirf do minute... agar aap local train ki chhat se kood sakein! Call karein: 9988-BABU!"*  
> *(Get your dream 1-BHK in the heart of Mayapuri! Sea-view breeze, 24-hour water [whenever the tanker arrives], and just 2 minutes from the station... if you jump from a local train roof!)*
