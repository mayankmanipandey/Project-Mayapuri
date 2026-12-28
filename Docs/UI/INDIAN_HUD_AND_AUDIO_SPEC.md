# Project Mayapuri: Indian HUD & Audio System Specification
**UI/UX & Sound Architecture Guide**  
**Target Engine:** Unreal Engine 5.4+ (CommonUI, Slate, MetaSounds Audio Graph)

---

## 1. Visual HUD Aesthetic & Philosophy

Unlike generic high-tech neon UI, Project Mayapuri’s visual interface reflects authentic Indian utilitarian machinery: retro mechanical meters, weathered police stencils, Devanagari numerals, and vibrant local typography.

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                            IN-GAME SCREEN OVERLAY                           │
│                                                                             │
│  [TOP RIGHT: WANTED LEVEL & WEAPON]                                         │
│   ★ ★ ★ ☆ ☆   (Flashing Red/Blue during pursuit)                           │
│   [ DESI KATTA .315 | 1/12 AMMO | ₹45,200 CASH ]                            │
│                                                                             │
│                                                                             │
│                                                                             │
│  [BOTTOM LEFT: GPS RADAR]           [BOTTOM RIGHT: AUTO / TAXI TELEMETRY]   │
│   ┌───────────────┐                  ┌───────────────────────────────────┐  │
│   │   [N] 50m     │                  │  [ FARE: ₹ 142.50 ] [ NIGHT 25% ] │  │
│   │   / \  (▲)    │                  │  SPEED: 64 KM/H  | GEAR: 3        │  │
│   │  /===\        │                  │  FUEL: [||||||||..] CNG 200 BAR   │  │
│   │ [NAKABANDI!]  │                  │  STATION: 98.3 MAYAPURI MIRCHI    │  │
│   └───────────────┘                  └───────────────────────────────────┘  │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 2. The Taxi & Auto-Rickshaw Digital Fare Meter

When the player enters any licensed commercial vehicle (black-and-yellow Premier Padmini taxi or Bajaj auto-rickshaw), the meter UI docks dynamically in the lower right corner:

- **Day Tariff:** Base fare ₹23 for the first 1.5 km, ₹15.33 per subsequent km.
- **Night Tariff Indicator:** From 12:00 AM to 05:00 AM, a small red "NIGHT 25%" LED illuminates, increasing all rates by 25%.
- **Waiting Time Accumulation:** When stationary in traffic jams, meter clicks up ₹1.50 per 2 minutes.
- **Tampered Meter Toggle (Crime Perk):** Players can rig the meter to fast-tick when chauffeuring NPC clients or syndicate couriers to extract extra extortion money.

---

## 3. Dynamic FM Radio & MetaSounds System

The in-vehicle radio system features procedural station commentary, authentic advertisements, and dynamic news bulletins reflecting player actions.

### Station Lineup

| Station Identifier | Frequency | Genre & Vibe | In-Game Example Content |
| :--- | :--- | :--- | :--- |
| **Mayapuri Mirchi** | 98.3 FM | High-energy Bollywood, Punjabi pop, wedding party beats. | RJ Rohit cracking fast jokes, fake ads for "Shree Balaji TMT Steel Sariya" and local herbal hair oils. |
| **Aakashwani Local** | 102.4 FM | 1970s–80s Golden Era retro, Kishore Kumar, RD Burman, ghazals. | Soft-spoken announcer reciting classical poetry, intercut with live Ranji Trophy / IPL cricket commentary. |
| **Dharavi Underground**| 92.7 FM | Raw Indian Gully Rap, bilingual street rhymes, protest beats. | Hard-hitting basslines from independent underground artists rapping about chawl struggles, corruption, and hustle. |
| **Pradesh News 24** | AM Band | 24/7 breaking news and police wire radio. | Procedurally reports on player crimes (e.g. *"Breaking news: Massive explosion reported at Worli Sea Link toll gate; eyewitnesses report a black Scorpio fleeing towards Bandra"*). |

---

## 4. Police Heat & Wanted Interface

```
★☆☆☆☆ (1 Star): Local Beat Alert
  - 1 Yellow Star. Beat constables on motorcycles whistle and attempt to intercept.

★★☆☆☆ (2 Stars): Mobile PCR Intercept
  - 2 Orange Stars. PCR Boleros join pursuit. Cops draw sidearms.

★★★☆☆ (3 Stars): Tactical Roadblock ("Nakabandi")
  - 3 Red Stars. Flashing red & blue screen borders. Roadblocks with iron barricades erected ahead.

★★★★☆ (4 Stars): ATS / Special Forces Mobilization
  - 4 Pulsing Crimson Stars. Armored vehicles and sharpshooters on pedestrian overpasses.

★★★★★ (5 Stars): State Security Emergency
  - 5 Blazing Stars. Military checkpoints, roadblocks on all bridges/tunnels, helicopter spotlights.
```
