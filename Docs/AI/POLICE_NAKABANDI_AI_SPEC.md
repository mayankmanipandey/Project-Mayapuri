# Project Mayapuri: Police AI & Nakabandi Interceptor Specification
**Law Enforcement Behavior Tree & Tactical Dispatch Matrix**  
**Target Engine:** Unreal Engine 5.4+ (State Tree, Mass Entity AI, Environmental Query System - EQS)

---

## 1. Tactical Philosophy: The "Nakabandi" Doctrine

In western open-world games, police cruisers primarily trail behind the player in tail pursuits. In Indian urban reality, police utilize **Nakabandi (Chokepoint Cordon)**:
- Police wireless control rooms relay direction of travel across sectors.
- PCR vans and local stations ahead of the suspect immediately drag **yellow iron barricades** across the street in a zig-zag formation.
- Traffic constables deploy **spiked tire-deflator strips** and stand with bamboo lathis and batons to channel and bottle up vehicles.

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                       NAKABANDI SLALOM CHOKEPOINT GEOMETRY                  │
│                                                                             │
│   ROAD CURB                                                                 │
│   ═══════════════════════════════════════════════════════════════════════   │
│                 [ BARRICADE A ]                                             │
│                 ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓                                             │
│                                   (Bottleneck: 2.2m)                        │
│                                   ══════════════════► Suspect Path          │
│                                       [ BARRICADE B ]                       │
│                                       ▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓                       │
│                                                     [ SPIKE STRIP ]         │
│                                                     ^^^^^^^^^^^^^^^         │
│                                                        [ PCR BOLERO ]       │
│                                                        ████████████         │
│   ═══════════════════════════════════════════════════════════════════════   │
│   MEDIAN DIVIDER                                                            │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 2. Escalation & Unit Hierarchy

| Heat Level | Units Dispatched | Weapons & Tactics | Authentic Dialogue / Radio Audio |
| :--- | :--- | :--- | :--- |
| **★☆☆☆☆ (1 Star)** | 2x Beat Constables on 125cc motorcycles or foot | Whistle, Bamboo Lathi, wireless handset. Try to hit vehicle fender and demand fine. | *"Ae gaadi rok! License dikha pehle!"* (Hey stop the vehicle! Show license first!) |
| **★★☆☆☆ (2 Stars)** | 2x PCR Bolero Patrol Vans | IOF .38 Revolver, 12-gauge pump shotguns. Aggressive blocking, siren announcements. | *"Control Room se PCR 7! Gaadi baaju mein laga nahi toh thok denge!"* (Pull over or we ram you!) |
| **★★★☆☆ (3 Stars)** | Full Nakabandi + 4x PCR Vans + Spike Strips | Spiked road barriers, INSAS 5.56mm rifles. Roadblocks set up at flyover exits and bridges. | *"Nakabandi lagao Bandra exit pe! Barricade khada karo fatak se!"* (Erect nakabandi at Bandra exit immediately!) |
| **★★★★☆ (4 Stars)** | ATS / Special Tactical Force in Armored SUVs | Snipers on pedestrian skywalks, tear gas, PIT maneuvers, heavy tactical armor. | *"Target armed and dangerous. Free fire authorized!"* |
| **★★★★★ (5 Stars)** | Paramilitary & State Security Interceptors | Armored Kalyani M4 / Marksman carriers, aerial drone tracking, EMP/spike cordons. | *"Total curfew protocol active. Suspect neutralized on sight."* |

---

## 3. Vehicle Breakthrough Mechanics

When the player encounters a Nakabandi, they have three tactical choices:
1. **The Heavy Ram (SUV / Truck Required):**
   - High-inertia vehicles (Scorpio, Tata Truck) can smash through yellow iron barricades at speed > 70 km/h.
   - Light vehicles (Auto-rickshaws, bikes, hatchbacks) will suffer catastrophic chassis crumple and instant rollover if attempting a frontal ram.
2. **The Slalom Weave (Bike / Auto Required):**
   - Bikes and auto-rickshaws can weave through the 2.2m gap between Barricade A and Barricade B if brake-timing is executed cleanly.
3. **The Divider Hop:**
   - Utilizing 4x4 high ground clearance to mount the median divider and cross into opposing traffic lanes.
