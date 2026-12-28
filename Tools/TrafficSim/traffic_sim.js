/**
 * Project Mayapuri - Indian Traffic Simulation Engine (Node.js Engine)
 * Replicates continuous sub-lane vehicle filtering, dynamic acoustic honking,
 * and emergent obstacle avoidance (cows, potholes, slow trucks).
 */

const ROAD_LENGTH_M = 300.0;
const ROAD_WIDTH_M = 10.5;
const DT = 0.2;

class Vehicle {
    constructor(id, vtype, x, y, length, width, speed, target_speed, max_accel, max_decel, aggression) {
        this.id = id;
        this.vtype = vtype;
        this.x = x;
        this.y = y;
        this.length = length;
        this.width = width;
        this.speed = speed;
        this.target_speed = target_speed;
        this.max_accel = max_accel;
        this.max_decel = max_decel;
        this.aggression = aggression;
        this.honk_cooldown = 0.0;
        this.is_honking = false;
    }
}

function createVehicle(id, vtype, x, y) {
    switch (vtype) {
        case 'TRUCK':
            return new Vehicle(id, vtype, x, y, 8.5, 2.5, 10.0, 11.0, 1.2, 3.0, 0.85);
        case 'SCORPIO':
            return new Vehicle(id, vtype, x, y, 4.5, 1.8, 18.0, 24.0, 3.5, 6.5, 0.90);
        case 'AUTO':
            return new Vehicle(id, vtype, x, y, 2.6, 1.3, 9.0, 12.5, 2.0, 4.5, 0.60);
        case 'BIKE':
            return new Vehicle(id, vtype, x, y, 2.0, 0.8, 12.0, 16.0, 4.0, 6.0, 0.75);
        case 'COW':
            return new Vehicle(id, vtype, x, y, 2.2, 1.0, 0.2, 0.3, 0.2, 1.0, 0.0);
        default:
            return new Vehicle(id, 'CAR', x, y, 4.0, 1.7, 12.0, 15.0, 2.5, 5.0, 0.50);
    }
}

class IndianRoadSimulator {
    constructor() {
        this.vehicles = [];
        this.potholes = [[80.0, 3.2], [150.0, 7.5], [220.0, 1.5]];
        this.time_elapsed = 0.0;
    }

    populate() {
        this.vehicles.push(createVehicle("Cow_Nandi", "COW", 120.0, 5.2));
        this.vehicles.push(createVehicle("Tata_Truck", "TRUCK", 70.0, 4.5));
        this.vehicles.push(createVehicle("Bajaj_Auto", "AUTO", 40.0, 2.0));
        this.vehicles.push(createVehicle("SplendorPlus", "BIKE", 25.0, 1.2));
        this.vehicles.push(createVehicle("Bullet_350", "BIKE", 10.0, 4.0));
        this.vehicles.push(createVehicle("Mafia_Scorpio", "SCORPIO", 5.0, 8.0));
    }

    step() {
        this.time_elapsed += DT;

        for (const v of this.vehicles) {
            if (v.vtype === 'COW') {
                v.x += v.speed * DT;
                continue;
            }

            // 1. Scan ahead for obstacles
            let closest_dist = 999.0;
            let obstacle_in_path = null;

            for (const other of this.vehicles) {
                if (other.id === v.id) continue;
                const dx = other.x - v.x;
                const dy = Math.abs(other.y - v.y);
                const combined_half_width = (v.width + other.width) * 0.55;

                if (dx > 0 && dx < closest_dist && dy < combined_half_width) {
                    closest_dist = dx;
                    obstacle_in_path = other;
                }
            }

            // Potholes
            for (const [px, py] of this.potholes) {
                const dx = px - v.x;
                const dy = Math.abs(py - v.y);
                if (dx > 0 && dx < closest_dist && dy < (v.width * 0.6)) {
                    if (dx < 15.0) closest_dist = dx;
                }
            }

            // 2. Sub-lane Filtering
            if (obstacle_in_path || closest_dist < 20.0) {
                const can_go_left = (v.y - 1.2) >= (v.width * 0.5);
                const can_go_right = (v.y + 1.2) <= (ROAD_WIDTH_M - v.width * 0.5);

                let lateral_nudge = 0.0;
                if (v.vtype === 'BIKE' || v.vtype === 'AUTO') {
                    lateral_nudge = 1.8 * DT * (can_go_right ? 1 : -1);
                } else {
                    if (can_go_right) lateral_nudge = 0.9 * DT;
                    else if (can_go_left) lateral_nudge = -0.9 * DT;
                }

                v.y = Math.max(v.width * 0.5, Math.min(ROAD_WIDTH_M - v.width * 0.5, v.y + lateral_nudge));
            }

            // 3. Acoustic Honking & Reaction
            v.honk_cooldown -= DT;
            v.is_honking = false;
            if (obstacle_in_path && closest_dist < 25.0) {
                if (v.honk_cooldown <= 0.0 && Math.random() < (v.aggression * 0.8)) {
                    v.is_honking = true;
                    v.honk_cooldown = 1.5 + Math.random() * 2.5;
                    if (obstacle_in_path.vtype !== 'COW' && obstacle_in_path.vtype !== 'TRUCK') {
                        const shift = obstacle_in_path.y < 5.0 ? 0.3 : -0.3;
                        obstacle_in_path.y = Math.max(1.0, Math.min(ROAD_WIDTH_M - 1.0, obstacle_in_path.y + shift));
                    }
                }
            }

            // 4. Longitudinal Speed Control
            const safe_margin = 2.0 + (v.speed * 0.5) * (1.1 - v.aggression * 0.4);
            if (closest_dist < safe_margin) {
                const decel = Math.min(v.max_decel, (safe_margin - closest_dist) * 2.5);
                v.speed = Math.max(0.0, v.speed - decel * DT);
            } else if (v.speed < v.target_speed) {
                const accel = Math.min(v.max_accel, (v.target_speed - v.speed) * 0.8);
                v.speed += accel * DT;
            }

            v.x += v.speed * DT;
        }
    }

    renderAscii() {
        const lanes = 7;
        const cols = 60;
        const grid = Array.from({ length: lanes }, () => Array(cols).fill('.'));

        for (const [px, py] of this.potholes) {
            const col = Math.floor((px / ROAD_LENGTH_M) * (cols - 1));
            const row = Math.min(lanes - 1, Math.floor((py / ROAD_WIDTH_M) * lanes));
            if (col >= 0 && col < cols) grid[row][col] = 'O';
        }

        const symbols = { TRUCK: 'T', SCORPIO: 'S', AUTO: 'A', BIKE: 'B', COW: 'M' };
        for (const v of this.vehicles) {
            const col = Math.floor((v.x / ROAD_LENGTH_M) * (cols - 1));
            const row = Math.min(lanes - 1, Math.floor((v.y / ROAD_WIDTH_M) * lanes));
            if (col >= 0 && col < cols) {
                let sym = symbols[v.vtype] || 'C';
                if (v.is_honking) sym = '!';
                grid[row][col] = sym;
            }
        }

        console.log(`\n--- TIME: ${this.time_elapsed.toFixed(1)}s | [T=Truck, S=Scorpio, A=Auto, B=Bike, M=Moo Cow, O=Pothole, !=HONK] ---`);
        console.log("+" + "-".repeat(cols) + "+ (Median Divider)");
        for (let r = 0; r < lanes; r++) {
            console.log("|" + grid[r].join('') + "|");
        }
        console.log("+" + "-".repeat(cols) + "+ (Left Curb / Footpath)");

        for (const v of this.vehicles) {
            const honkStr = v.is_honking ? " [HONKING!]" : "";
            console.log(`${v.id.padEnd(14)} | X:${v.x.toFixed(1).padStart(5)}m | Y:${v.y.toFixed(1).padStart(4)}m | Spd:${(v.speed * 3.6).toFixed(1).padStart(5)} km/h${honkStr}`);
        }
    }
}

const sim = new IndianRoadSimulator();
sim.populate();
console.log("=== PROJECT MAYAPURI: INDIAN ROAD EMERGENCE SIMULATOR ===");
for (let i = 0; i < 10; i++) {
    sim.step();
    sim.renderAscii();
}
