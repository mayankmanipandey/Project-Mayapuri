/**
 * Project Mayapuri - Weapon Ballistics & Combat Simulation Engine
 * Verifies weapon recoil, kinetic stopping power drop-off, misfire probabilities,
 * and melee knockdown thresholds across authentic Indian street weaponry.
 */

const WEAPONS = {
    DESI_KATTA: {
        name: "Country-Made .315 Desi Katta",
        type: "FIREARM",
        caliber: ".315 Indian (8x50mmR repurposed)",
        muzzle_velocity_ms: 290.0,
        base_damage: 95.0,
        recoil_kick_degrees: 5.5,
        effective_range_m: 15.0,
        misfire_rate: 0.08,
        mag_capacity: 1
    },
    IOF_38_REVOLVER: {
        name: "IOF .38 Police Service Revolver",
        type: "FIREARM",
        caliber: ".38 S&W",
        muzzle_velocity_ms: 220.0,
        base_damage: 42.0,
        recoil_kick_degrees: 2.2,
        effective_range_m: 35.0,
        misfire_rate: 0.005,
        mag_capacity: 6
    },
    INSAS_556: {
        name: "1B1 INSAS 5.56mm Assault Rifle",
        type: "FIREARM",
        caliber: "5.56x45mm NATO",
        muzzle_velocity_ms: 900.0,
        base_damage: 52.0,
        recoil_kick_degrees: 1.6,
        effective_range_m: 120.0,
        misfire_rate: 0.015,
        mag_capacity: 20
    },
    POLICE_LATHI: {
        name: "Seasoned Bamboo Police Lathi",
        type: "MELEE",
        swing_time_s: 0.35,
        base_damage: 35.0,
        stamina_drain: 40.0,
        knockdown_chance: 0.45,
        reach_m: 2.4
    },
    CRICKET_BAT: {
        name: "Kashmir Willow Cricket Bat",
        type: "MELEE",
        swing_time_s: 0.55,
        base_damage: 45.0,
        stamina_drain: 30.0,
        knockdown_chance: 0.70,
        reach_m: 2.1
    }
};

function calculateFirearmImpact(weapon, distance_m, target_armor_level = 0) {
    // Check misfire
    const isMisfire = Math.random() < weapon.misfire_rate;
    if (isMisfire) {
        return { success: false, reason: "MISFIRE / CHAMBER JAM", damage: 0, recoil: 0 };
    }

    // Ballistic drop-off curve: D(x) = Base * exp(-0.02 * (distance / effective_range)^1.8)
    const normalized_dist = distance_m / weapon.effective_range_m;
    let kinetic_multiplier = Math.max(0.1, Math.exp(-0.8 * Math.pow(normalized_dist, 1.5)));
    
    // Country katta drops off much faster due to unrifled smoothbore barrel
    if (weapon === WEAPONS.DESI_KATTA && distance_m > 8.0) {
        kinetic_multiplier *= 0.5;
    }

    let raw_damage = weapon.base_damage * kinetic_multiplier;

    // Armor mitigation (0 = civilian shirt, 1 = leather jacket, 2 = police kevlar vest)
    let final_damage = raw_damage;
    if (target_armor_level === 1) final_damage *= 0.85;
    else if (target_armor_level === 2) {
        // High caliber / rifle punch through armor; low velocity pistol rounds get absorbed
        if (weapon.muzzle_velocity_ms > 500) {
            final_damage *= 0.70; // 5.56 penetrates
        } else {
            final_damage *= 0.25; // Kevlar stops pistol round
        }
    }

    return {
        success: true,
        distance: distance_m,
        damage: Math.round(final_damage * 10) / 10,
        recoil_kick: weapon.recoil_kick_degrees,
        kinetic_retention_pct: Math.round(kinetic_multiplier * 100)
    };
}

function simulateCombatScenarios() {
    console.log("===============================================================================");
    console.log("            PROJECT MAYAPURI: COMBAT & BALLISTICS TELEMETRY                    ");
    console.log("===============================================================================\n");

    const test_distances = [2.0, 10.0, 25.0, 50.0];

    console.log("--- TEST 1: DESI KATTA (.315 Smoothbore) vs Civilian Target ---");
    for (const d of test_distances) {
        let misfires = 0;
        let totalDmg = 0;
        const trials = 1000;
        for (let i = 0; i < trials; i++) {
            const res = calculateFirearmImpact(WEAPONS.DESI_KATTA, d, 0);
            if (!res.success) misfires++;
            else totalDmg += res.damage;
        }
        const avgDmg = (totalDmg / (trials - misfires)).toFixed(1);
        const misfirePct = ((misfires / trials) * 100).toFixed(1);
        console.log(`  Distance: ${d.toFixed(1).padStart(4)}m | Avg Damage: ${avgDmg.padStart(5)} HP | Recoil: +${WEAPONS.DESI_KATTA.recoil_kick_degrees}° | Misfire Rate: ${misfirePct}%`);
    }

    console.log("\n--- TEST 2: IOF .38 SERVICE REVOLVER vs Police Vest (Armor Level 2) ---");
    for (const d of test_distances) {
        const res = calculateFirearmImpact(WEAPONS.IOF_38_REVOLVER, d, 2);
        console.log(`  Distance: ${d.toFixed(1).padStart(4)}m | Armor Mitigated Damage: ${res.damage.toFixed(1).padStart(5)} HP | Velocity: ${WEAPONS.IOF_38_REVOLVER.muzzle_velocity_ms} m/s`);
    }

    console.log("\n--- TEST 3: 1B1 INSAS 5.56mm RIFLE vs Police Vest (Armor Level 2) ---");
    for (const d of test_distances) {
        const res = calculateFirearmImpact(WEAPONS.INSAS_556, d, 2);
        console.log(`  Distance: ${d.toFixed(1).padStart(4)}m | Armor Piercing Damage:  ${res.damage.toFixed(1).padStart(5)} HP | Kinetic Retention: ${res.kinetic_retention_pct}%`);
    }

    console.log("\n--- TEST 4: STREET MELEE (Police Lathi vs Cricket Bat) ---");
    console.log(`  ${WEAPONS.POLICE_LATHI.name}: Reach ${WEAPONS.POLICE_LATHI.reach_m}m | Base Damage: ${WEAPONS.POLICE_LATHI.base_damage} | Knockdown Chance: ${(WEAPONS.POLICE_LATHI.knockdown_chance * 100)}% | Speed: Fast (${WEAPONS.POLICE_LATHI.swing_time_s}s)`);
    console.log(`  ${WEAPONS.CRICKET_BAT.name}: Reach ${WEAPONS.CRICKET_BAT.reach_m}m | Base Damage: ${WEAPONS.CRICKET_BAT.base_damage} | Knockdown Chance: ${(WEAPONS.CRICKET_BAT.knockdown_chance * 100)}% | Speed: Heavy (${WEAPONS.CRICKET_BAT.swing_time_s}s)`);
}

simulateCombatScenarios();
