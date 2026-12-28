<div align="center">

# 🚕 PROJECT MAYAPURI

### *A GTA-Inspired Indian Open-World 3D Sandbox in Your Browser*

[![Play Live](https://img.shields.io/badge/▶_PLAY_LIVE-GitHub_Pages-f59e0b?style=for-the-badge)](https://mayankmanipandey.github.io/Project-Mayapuri/)
[![Vibe Coded](https://img.shields.io/badge/✨_Vibe_Coded-Zero_External_Assets-a855f7?style=for-the-badge)](#vibe-coded-ethos)
[![Engine](https://img.shields.io/badge/Engine-Three.js_WebGL_%2B_WebAudio-0ea5e9?style=for-the-badge)](#tech-stack)
[![Zero Build](https://img.shields.io/badge/Deploy-Static_Single_Page-22c55e?style=for-the-badge)](#run-locally)

**Cruise Marine Drive, rip 2-wheel auto-rickshaw drifts, outrun Mumbai Police PCR squads & Chetak-1 choppers, customize outfits/rides/gun wraps in a 3D studio, and hustle syndicate contracts across Dharavi, Bandra Sea Link, and Mazagon Docks.**

</div>

---

## ✨ Vibe-Coded Ethos

> **This is a 100% Vibe-Coded Project.**
>
> Project Mayapuri was built through rapid, iterative, prompt-driven creative coding — sculpting an entire procedural 3D Mumbai metropolis, custom vehicles, audio synthesis, police AI, HUD, and gameplay loops directly in WebGL without prebuilt 3D `.glb` models, external sound packs, or heavy frameworks.

Every car, pedestrian, skyscraper, chai stall, firearm, gunshot, siren, and synth radio track inside [`PlayableSandbox/index.html`](PlayableSandbox/index.html) is **generated procedurally in code**.

---

## 🎮 Play Now

- **Live Web Build:** https://mayankmanipandey.github.io/Project-Mayapuri/
- **Direct Launch:** Click **`⚡ DIRECT 3D FREEROAM`** on the title screen to drop straight into Marine Drive, or sign in through the **Syndicate Terminal** to pick your operative (`Vicky`, `Anna`, or `Bunty`) and starting sector.

---

## 🔥 Core Features

### 🌆 Open-World Mumbai Sectors & Landmarks
- **Coastal Marine Drive:** Open Arabian Sea skyline with seawall tetrapods, coastal palms, Queen's Necklace amber globes, and offshore vessels.
- **Bandra-Worli Sea Link:** 75m cable-stayed suspension pylon spanning the expressway (`Z = 520`).
- **Mazagon Container Port:** Industrial cargo wharf with gantry cranes and stacked shipping containers (`Z = -470..-310`).
- **Interactive Approach Forecourts:**
  - 🏠 **Vicky's Safehouse** — Heal, restore armor, restock all ammo, and cool up to 2★ heat (`E`).
  - 🚗 **Bunty's Chop Shop (Pay 'n' Spray)** — Open East-facing drive-in garage bay for instant vehicle overhaul, armor restore, and clearing ≤3★ heat.
  - 🍵 **Raju's Cutting Chai Stalls** — Roadside stops for instant 100% HP (`E`), plus pocket Chai Heal anywhere (`Q`, -₹50).
  - 🔫 **Mazagon Arms Cache** — Bunker forecourt for full armor & arsenal restock (`E`).
  - ⭐ **Maharashtra Police HQ** — Precinct headquarters & roadblock dispatches.

### 🚔 Police Pursuit & Witness AI
- **Witness-Driven Heat:** Gunfire alerts cops when witnesses are nearby or targets are hit.
- **Smart Cruiser + Foot Constable AI:** Police Bolero PCR units stay road-constrained, brake at perimeter distance instead of endlessly ramming on-foot players, and deploy an animated lathi-wielding **Mumbai Police Foot Constable** to chase you on foot.
- **3★+ Air Support & Evasion:** **Chetak-1** police helicopter sweeps with an active searchlight; sprint off-road/alleys or duck past the pursuit radius to watch stars flash and collect evasion cash.

### 👕 Split-View 3D Customs & Armory Studio (`G`)
Real-time drag-to-orbit 3D studio + offscreen-rendered **3D thumbnails** across Garage cards, Wardrobe grids, and the Radial Weapon Wheel:
- **6 Outfits:** *Vicky Street Syndicate*, *Don Shakeel Royal Kurta*, *Mumbai Encounter SWAT*, *Bollywood Neon Cyber*, *Dharavi Tapori King*, *24K Kingpin Suit*
- **6 Vehicle Finishes:** *Factory Mumbai Livery*, *24K Underworld Gold*, *Stealth Carbon Obsidian*, *Marine Neon Cyan*, *Maratha Saffron Blaze*, *Crimson Syndicate Red*
- **4 Gun Finishes:** *Tactical Steel*, *24K Cartel Gold*, *Cyber Plasma Neon*, *Blood Tiger Camo*

### 🚗 6 Drivable Rides & Stunts
| Vehicle | Highlights |
| :--- | :--- |
| 🛺 **Auto-Rickshaw** | Iconic Kaali-Peeli 3-wheeler with live digital fare meter & 2-wheel handbrake tilt stunts |
| 🚕 **Kaali Peeli Taxi** | Classic Premier Padmini sedan with roof carrier & balanced street handling |
| 🏍️ **Bullet 350** | High-agility motorcycle with corner lean physics & stunt cash bonuses |
| 🚙 **Scorpio 4x4** | Heavy SUV capable of smashing straight through Police Nakabandi barricades at speed |
| 🚨 **Police Interceptor** | Bolero PCR cruiser with strobing red/blue roof beacons (carjackable in the wild!) |
| 🚛 **Tata Highway Truck** | Heavy 6-wheel cargo hauler with authentic Indian highway striping |

### 🔫 8-Weapon Arsenal & Combat
- **Hotkeys `1–8` or Radial Wheel (`TAB`):** Bare Fists, Police Lathi, Cricket Bat, Desi Katta `.315`, MP5 Tactical SMG, Type 56 (`AK-47`), 12G Sawed-Off Shotgun, Molotov Launcher
- **Tactical Mechanics:** Camera-relative movement, `Z` / `RMB` over-the-shoulder precision aim, `Space` jump & aimed combat evade roll, **Drive-By shooting** from inside vehicles, crosshair hitmarkers, and `70%` armor damage absorption.

### 🗺️ True-Scale Satellite GPS Map (`M`) & Minimap
- Live rotating minimap radar with North compass badge, traffic/pedestrian/police/pickup/landmark blips, and GPS route rings.
- Fullscreen satellite map supporting **Left-Click** GPS waypoints and **Right-Click / Shift+Click** instant fast travel anywhere—plus one-click landmark fast-travel buttons.

### 🌦️ Dynamic Weather, Radio & Smartphone (`P`)
- **4 Atmospheres (`T`):** *Tropical Noon*, *Golden Sunset*, *Midnight Neon*, and *Mumbai Monsoon* (3D rain, dynamic sky dome, wet reflective asphalt).
- **Procedural WebAudio:** Filtered engine synth, dual-tone Indian horn (`H`), gunshots, explosions, sirens, helicopter blades, and **4 playable FM synth radio stations (`R`)**.

---

## 🕹️ Controls

| Key / Input | Action |
| :--- | :--- |
| `W A S D` | Move (camera-relative on foot) / Drive |
| `Z` / `RMB` + Mouse | Precision over-the-shoulder Aim & Free-Look (right-drag orbits camera in vehicles) |
| `LMB` | Shoot / Melee Swing / Drive-By Fire |
| `Space` | Jump / Aimed Combat Roll (on foot) &bull; Handbrake Drift / 2-Wheel Stunt (in vehicle) |
| `Shift` | Sprint (on foot) &bull; NOS Nitrous Boost (in vehicle) |
| `F` | Enter / Exit / Carjack nearby traffic or Police PCR |
| `1–8` / `TAB` / `X` | Quick Equip Weapon / Radial Weapon Wheel / Reload |
| `G` | Open Split-View 3D Wardrobe, Vehicle Paint & Gun Skins Studio |
| `M` | Fullscreen Satellite GPS Map & Fast Travel |
| `E` / `Q` | Interact at Safehouse, Chop Shop, Chai Stall, Arms Cache / Quick Chai Heal (-₹50) |
| `J` / `P` | Syndicate Contracts (Missions) / Smartphone |
| `H` / `L` / `U` / `R` / `T` | Dual-Tone Horn / Headlights / Neon Underglow / FM Radio / Time & Weather |
| `C` or `K` / `N` | Clear Police Heat / Cycle Wanted Stars |

---

## 🧰 Tech Stack

- **Playable Web Build:** [`PlayableSandbox/index.html`](PlayableSandbox/index.html) + [`PlayableSandbox/three.min.js`](PlayableSandbox/three.min.js) (Three.js r128 UMD + procedural Canvas textures, HTML5 2D GPS/Radar, and Web Audio API)
- **Local Dev Server:** [`PlayableSandbox/server.js`](PlayableSandbox/server.js) (zero-dependency Node HTTP server)
- **Architecture & UE5 Spec Companion:** [`Docs/`](Docs) & [`Source/`](Source) contain C++ gameplay/AI design prototypes and technical specifications created during ideation.

---

## 🚀 Run Locally

```bash
git clone https://github.com/mayankmanipandey/Project-Mayapuri.git
cd Project-Mayapuri
node PlayableSandbox/server.js
```

Then open **http://localhost:8090/** in any modern browser.

---

## 📦 Deployment

Pushes to `main` automatically deploy [`PlayableSandbox/`](PlayableSandbox) via [`.github/workflows/deploy.yml`](.github/workflows/deploy.yml) to GitHub Pages:

👉 **https://mayankmanipandey.github.io/Project-Mayapuri/**
