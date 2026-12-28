# Project Mayapuri: PCG World Clutter & Wiring Rules
**Procedural Content Generation Blueprint Specification**  
**Target Engine:** Unreal Engine 5.4+ (PCG Graph Framework + Spline Geometry Script)

---

## 1. Overview & Purpose

In Mayapuri, street realism is directly tied to micro-clutter density: no sidewalk in India is completely sterile or uniform. The PCG framework dynamically populates:
1. **Overhead Electrical & Utility Wiring Webs (Catenary Splines)**
2. **Roadside Drainage Debris & Micro-Scatter**
3. **Paan Spit, Betel Nut Stains, and Monsoon Puddle Decals**
4. **Temporary Political Banners & Shop Signboard Clusters**

```mermaid
graph TD
    A[Road / Sidewalk Spline] --> B{PCG Surface Sampler}
    B -->|Curb Proximity 15-90cm| C[Spawn Gutter Scatter: Plastic cups, coconut shells, gravel]
    B -->|Corner & Wall Intersections| D[Project Paan Spit Decals & Monsoon Mold]
    B -->|Building Facade Sockets| E[Calculate Catenary Sag Curve]
    E --> F[Generate Dense Overhead Cable Clusters]
```

---

## 2. Overhead Cable Generation (Catenary Rules)

- **Input Sockets:** Utility poles, building rooftop corners, and balcony brackets (`Socket_Cable_Attach_01..04`).
- **Algorithm:** Inverted hyperbolic/parabolic catenary sag:
  $$Z(x) = Z_{lerp}(x) - 4 \cdot Sag_{factor} \cdot \alpha \cdot (1 - \alpha)$$
- **Sag Variation:**
  - High Voltage Power Cables: Heavy gauge, low sag (30 cm to 45 cm droop).
  - Fiber Optic & Cable TV Bundles: Light gauge, severe loose sag (60 cm to 110 cm droop).
  - Taped Splices & Loops: 15% probability of an oversized circular wire loop tied with black vinyl tape hanging midway.

---

## 3. Roadside Scatter Density Profiles

| Zone Type | Debris Density (Items / 100m) | Primary Scatter Meshes | Decal Frequency |
| :--- | :--- | :--- | :--- |
| **Wholesale Mandi & Docks** | 80 – 120 items | Crushed wooden crates, onion husks, burlap sack scraps, loose nails, oily mud puddles. | High (Paan, grease, engine oil). |
| **Chawl / Gully Alleys** | 60 – 90 items | Discarded plastic chai cups, gutkha sachets, marigold flowers, broken paver chips, stray bricks. | Extreme (Paan spit on every corner). |
| **Ocean Sea Link & Highway** | 5 – 15 items | Blown truck tire treads (retread rubber), plastic water bottles, highway gravel. | Very Low (Windblown dust only). |
| **Corporate Glass Oasis** | 2 – 5 items | Fallen dry leaves, polished stone drainage grates. | Zero Paan (Strictly maintained). |

---

## 4. Substrate Decal Integration

- Decals are projected via **PCG Decal Spawner** using volume bounds clipped against `ECC_WorldStatic`.
- Normal map blending ensures paan stains follow the underlying roughness of stone pavers and concrete bricks without appearing like flat floating stickers.
