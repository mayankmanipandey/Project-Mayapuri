# Project Mayapuri: Photogrammetry & 3D Asset Technical Specification
**Technical Art & Environment Pipeline Guide**  
**Target Engine:** Unreal Engine 5.4+ (Nanite Virtualized Geometry + Lumen GI + Substrate Materials)

---

## 1. Photogrammetry Acquisition Standards (On-Location in India)

To achieve peak visual authenticity, all primary street props and architectural modular assets must be derived from high-resolution on-location photogrammetry scans.

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                       PHOTOGRAMMETRY WORKFLOW PIPELINE                      │
│                                                                             │
│  [Field Capture]          [Reconstruction]         [Engine Integration]     │
│   • Sony A7R V / 61MP       • RealityCapture         • UE5 Nanite Import    │
│   • Circular Polarizer      • 8K RAW Albedo          • 1:1 Scale Calibration│
│   • ColorChecker Passport   • Delight Shadows        • Lumen Micro-Roughness│
│   • Overcast / Diffuse Day  • High-poly Bake         • Custom Collision     │
└─────────────────────────────────────────────────────────────────────────────┘
```

### Camera & Capture Rig Requirements
- **Camera Sensor:** Full-frame 35mm sensor (Min. 45 MP, recommended 61 MP Sony α7R V or Nikon Z8).
- **Lenses:** 35mm & 50mm Prime Lenses with zero distortion calibration; 85mm for high-elevation chawl facade details.
- **Cross-Polarization:** Essential for wet streets, reflective metal roofs, and oily asphalt. Use a linear polarizing filter on flash sources and a circular polarizing filter on the lens to eliminate specular hotspots during albedo reconstruction.
- **Lighting Window:** Capture during **diffuse overcast conditions** (monsoon cloud cover) or early twilight dawn (05:30 AM – 06:30 AM) to bake out harsh directional shadows.
- **Color Calibration:** Every capture sequence must include an X-Rite ColorChecker Classic in frame for automated white balance and D65 color profile calibration.

---

## 2. Nanite Geometry & Polycount Standards

Unreal Engine 5’s Nanite eliminates traditional hand-authored LODs, allowing cinematic micro-geometry directly in real-time.

| Asset Tier | Target Raw Polycount (Bake Source) | Nanite In-Engine Triangles | Collision Strategy |
| :--- | :--- | :--- | :--- |
| **Hero Props (Auto-Rickshaw, Royal Enfield, Scorpio)** | 15 – 25 Million Polygons | 800,000 – 1,500,000 Tris | Custom PhysX/Chaos Simplified Convex Hulls |
| **Street Furniture (Paan Kiosk, Chai Stall, Bus Stop)** | 8 – 15 Million Polygons | 300,000 – 600,000 Tris | Simplified Box/Capsule Aggregates |
| **Architectural Modules (Chawl Facades, Pillars)** | 10 – 30 Million Polygons | 500,000 – 1,200,000 Tris | Nanite Ray-Tracing Mesh / Custom Blocking |
| **Ground Debris & Scatter (Bricks, Potholes, Sariya)** | 1 – 3 Million Polygons | 30,000 – 80,000 Tris | Query-Only Simplified ConVex or None (PCG) |

---

## 3. PBR Material Architecture & Shading Logic

Indian urban environments possess distinct wear patterns: extreme UV bleaching, heavy monsoon fungal growth, paan spit stains, and oily diesel residue.

```mermaid
graph TD
    A[Base Albedo & Normal Map] --> M[Master Street Material]
    B[Wetness / Puddle Mask (Weather Driven)] --> M
    C[Paan Stain & Spit Decal Buffer] --> M
    D[Dust & Concrete Efflorescence] --> M
    
    M --> Out[Lumen Lit Nanite Output]
```

### A. Dynamic Monsoon Wetness Shader (`M_Mayapuri_Pavement_Master`)
- **Puddle Accumulation:** Driven by global `Weather_Wetness` float (0.0 = Dry Summer, 1.0 = Torrential Monsoon).
- **Normal Flattening:** Puddle centers flatten surface normal to (0, 0, 1), forcing roughness to 0.02 and specular reflectance to 0.85 (water IOR 1.33).
- **Puddle Edge Porosity:** Darkens the albedo around puddle perimeters to simulate capillary water absorption in cracked concrete and paver blocks.

### B. Paan / Betel Nut Subsurface Scattering Layer
- Paan stains exhibit a deep translucent red/brown hue with distinct organic edge thickness.
- **Subsurface Profile:** Subsurface Scattering enabled on decal channels with a mean free path color of `RGB(0.42, 0.05, 0.02)` and dual-specular sheen to mimic dried saliva and lime paste.

### C. Cable Mesh & Overhead Clutter (PCG Spline Tool)
- Procedural spline tools generate heavy clusters of sagging black electrical cables, television coax cords, and spliced fiber lines stretching between utility poles and rusty window balconies.
- High wind and monsoon storms trigger vertex shader physics oscillations using world position offset.

---

## 4. Comprehensive Indian Street Asset Taxonomy

The following asset catalogue covers the 40 essential scans required to construct the Mayapuri vertical slice:

```
[CATEGORY A: ROADWAYS & HARD SURFACES]
├── 01. Interlocking Paver Blocks (Red & Yellow, cracked, missing chunks)
├── 02. Blacktop Asphalt with Exposed Gravel & Deep Potholes
├── 03. Heavy Concrete Road Dividers (Yellow/Black striped with paint chips)
├── 04. Yellow Iron Police Barricade ("MAYAPURI POLICE - STOP & CHECK")
├── 05. Cast Iron Circular Storm Drain / Manhole Cover
└── 06. Concrete Speed Breakers (Faded white zebra markings)

[CATEGORY B: STREET STALLS & MICRO-COMMERCE]
├── 07. Wooden Paan & Cigarette Kiosk (Glass jars with supari, hanging sachets)
├── 08. Street Chai Stall (Brass kettle, wire glass rack, cutting tea glasses)
├── 09. Sugarcane Juice Crusher (Heavy cast-iron gears, fresh lime basket)
├── 10. Vada Pav / Samosa Frying Cart (Cast iron wok/kadhai, paper bags)
├── 11. Roadside Puncture Repair Station (Water tub with tire bubbles, foot pump)
└── 12. Fruit Handcart (Wooden 4-wheel cart with bananas, mangoes, scale)

[CATEGORY C: ARCHITECTURE & CHAWL MODULES]
├── 13. Rusted Corrugated Galvanized Iron Sheets (Roofing & fences)
├── 14. Blue Tarpaulin Sheets (Tied with nylon ropes across balconies)
├── 15. Balcony Ornamental Wrought-Iron Grills (Faded green/black paint)
├── 16. Concrete Pillars with Peeling Political Flex Banners & Wheat Paste
├── 17. Overhead PVC Water Tanks (Sintex black & white cylinders)
└── 18. Wooden Window Shutters with Brass Tower Bolts & Slats

[CATEGORY D: UTILITIES & CLUTTER]
├── 19. Concrete Electrical Utility Pole with Multi-Tap Fuse Box
├── 20. Hand-Painted Wooden Signboards (Devanagari, Marathi, Urdu typography)
├── 21. Plastic Milk Crates (Amul / Aarey blue and red stacked crates)
├── 22. Discarded Coconut Shells & Sugarcane Husk Piles
├── 23. Cast Iron Public Hand Pump (Green enamel with rust)
└── 24. Heavy Brass Temple Bells & Marigold Garland Offerings
```
