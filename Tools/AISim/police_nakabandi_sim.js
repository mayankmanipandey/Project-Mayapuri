/**
 * Project Mayapuri - Police Dispatch & Nakabandi Intercept Simulation
 * Simulates predictive choke-point calculation, barricade geometry deployment,
 * and vehicle breakthrough / collision dynamics.
 */

class NakabandiSimulator {
    constructor() {
        this.road_chokepoints = [
            { id: "CP_WORLI_TOLL", name: "Worli Sea Link Toll Plaza", x: 450.0, width_m: 14.0 },
            { id: "CP_BANDRA_RECL", name: "Bandra Reclamation Flyover", x: 900.0, width_m: 10.5 },
            { id: "CP_DHARAVI_JUNCT", name: "Dharavi 90-Feet Junction", x: 1400.0, width_m: 8.0 }
        ];
    }

    findOptimalChokepoint(suspect_x, suspect_speed_kmh) {
        const suspect_speed_ms = suspect_speed_kmh / 3.6;
        for (const cp of this.road_chokepoints) {
            const distance = cp.x - suspect_x;
            if (distance > 0) {
                const time_to_reach_s = distance / suspect_speed_ms;
                // Police need at least 6 seconds to radio ahead and drag iron barricades into place
                if (time_to_reach_s >= 5.5) {
                    return { chokepoint: cp, eta_seconds: time_to_reach_s };
                }
            }
        }
        return null;
    }

    testVehicleBreakthrough(vehicle_name, mass_kg, speed_kmh, has_steel_bullbar, agility_rating, tactic) {
        console.log(`\n>>> TESTING: ${vehicle_name} (${mass_kg} kg @ ${speed_kmh} km/h) -> Tactic: [${tactic}]`);

        if (tactic === "DIRECT_RAM") {
            const kinetic_energy_kj = 0.5 * mass_kg * Math.pow(speed_kmh / 3.6, 2) / 1000.0;
            const required_energy_kj = 85.0; // Energy required to bend and toss yellow iron barricade aside

            if (kinetic_energy_kj > required_energy_kj && has_steel_bullbar) {
                const speed_loss = 28.0;
                const vehicle_damage = 22.0;
                console.log(`  [SUCCESS] Smashed through yellow barricades!`);
                console.log(`  Telemetry: Kinetic Energy: ${kinetic_energy_kj.toFixed(1)} kJ | Exit Speed: ${(speed_kmh - speed_loss).toFixed(1)} km/h | Chassis Damage: ${vehicle_damage}%`);
                return true;
            } else {
                console.log(`  [FAILED] Insufficient momentum or lack of bull-bar! Vehicle crumpled against iron barrier.`);
                console.log(`  Telemetry: Kinetic Energy: ${kinetic_energy_kj.toFixed(1)} kJ (Required: ${required_energy_kj} kJ) | Result: CATASTROPHIC ROLLOVER / ARREST`);
                return false;
            }
        } else if (tactic === "SLALOM_WEAVE") {
            // Agile vehicles (autos, bikes) can squeeze through the 2.2m slalom gap if speed is controlled
            const max_safe_weave_speed = 35.0 + (agility_rating * 20.0);
            if (speed_kmh <= max_safe_weave_speed) {
                console.log(`  [SUCCESS] Slid through narrow 2.2m bottleneck gap between Barricade A and B!`);
                console.log(`  Telemetry: Agility: ${agility_rating} | Weave Speed: ${speed_kmh} km/h | Damage: 0%`);
                return true;
            } else {
                console.log(`  [FAILED] Approached too fast for slalom geometry! Clipped rear bumper on iron corner.`);
                console.log(`  Telemetry: Weave Speed: ${speed_kmh} km/h exceeded safe limit (${max_safe_weave_speed.toFixed(1)} km/h) | Result: 2-Wheel Tip & Spin-out`);
                return false;
            }
        }
    }
}

function runSimulation() {
    console.log("===============================================================================");
    console.log("       PROJECT MAYAPURI: POLICE DISPATCH & NAKABANDI INTERCEPT SIM             ");
    console.log("===============================================================================");

    const sim = new NakabandiSimulator();
    const suspect_start_x = 100.0; // meters
    const suspect_speed_kmh = 95.0;

    console.log(`\n[DISPATCH] Suspect tracked at X=${suspect_start_x}m traveling at ${suspect_speed_kmh} km/h.`);
    const intercept = sim.findOptimalChokepoint(suspect_start_x, suspect_speed_kmh);

    if (intercept) {
        console.log(`[DISPATCH] Target chokepoint designated: "${intercept.chokepoint.name}" (X=${intercept.chokepoint.x}m).`);
        console.log(`[DISPATCH] Estimated suspect arrival: in ${intercept.eta_seconds.toFixed(1)}s.`);
        console.log(`[POLICE WIRELESS] "All units at ${intercept.chokepoint.id}: Erect yellow barricades and lay spikes NOW!"`);
    }

    // Run breakthrough vehicle test trials
    // 1. Scorpio SUV ramming
    sim.testVehicleBreakthrough("Mahindra Scorpio Classic 4x4", mass_kg=2200, speed_kmh=85.0, has_steel_bullbar=true, agility_rating=0.4, tactic="DIRECT_RAM");

    // 2. Auto-Rickshaw foolishly ramming
    sim.testVehicleBreakthrough("Bajaj RE Auto-Rickshaw", mass_kg=350, speed_kmh=55.0, has_steel_bullbar=false, agility_rating=0.9, tactic="DIRECT_RAM");

    // 3. Auto-Rickshaw performing an agile slalom weave
    sim.testVehicleBreakthrough("Bajaj RE Auto-Rickshaw", mass_kg=350, speed_kmh=42.0, has_steel_bullbar=false, agility_rating=0.9, tactic="SLALOM_WEAVE");
}

runSimulation();
