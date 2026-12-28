"""
Project Mayapuri - Indian Traffic Simulation Engine (Prototype v1.0)
Simulates continuous sub-lane vehicle filtering, dynamic acoustic honking,
and emergent obstacle avoidance (cows, potholes, slow trucks).
"""

import time
import random
import math
from dataclasses import dataclass
from typing import List, Optional

ROAD_LENGTH_M = 300.0  # 300-meter road segment
ROAD_WIDTH_M = 10.5    # 3 standard lanes (~3.5m each), but treated as continuous sub-lane space
DT = 0.2               # Simulation time step in seconds

@dataclass
class Vehicle:
    id: str
    vtype: str          # 'TRUCK', 'SCORPIO', 'AUTO', 'BIKE', 'COW'
    x: float            # Longitudinal position along the road (0 to ROAD_LENGTH_M)
    y: float            # Lateral position across the road (0 = left curb, 10.5 = right divider)
    length: float       # Vehicle length in meters
    width: float        # Vehicle width in meters
    speed: float        # Current speed in m/s
    target_speed: float # Desired cruising speed in m/s
    max_accel: float    # Max acceleration m/s^2
    max_decel: float    # Max braking m/s^2
    aggression: float   # 0.0 (timid) to 1.0 (reckless)
    honk_cooldown: float = 0.0
    is_honking: bool = False

def create_vehicle(vid: str, vtype: str, x: float, y: float) -> Vehicle:
    if vtype == 'TRUCK':
        return Vehicle(vid, vtype, x, y, length=8.5, width=2.5, speed=10.0, target_speed=11.0, max_accel=1.2, max_decel=3.0, aggression=0.85)
    elif vtype == 'SCORPIO':
        return Vehicle(vid, vtype, x, y, length=4.5, width=1.8, speed=18.0, target_speed=24.0, max_accel=3.5, max_decel=6.5, aggression=0.90)
    elif vtype == 'AUTO':
        return Vehicle(vid, vtype, x, y, length=2.6, width=1.3, speed=9.0, target_speed=12.5, max_accel=2.0, max_decel=4.5, aggression=0.60)
    elif vtype == 'BIKE':
        return Vehicle(vid, vtype, x, y, length=2.0, width=0.8, speed=12.0, target_speed=16.0, max_accel=4.0, max_decel=6.0, aggression=0.75)
    elif vtype == 'COW':
        return Vehicle(vid, vtype, x, y, length=2.2, width=1.0, speed=0.2, target_speed=0.3, max_accel=0.2, max_decel=1.0, aggression=0.0)
    else:
        return Vehicle(vid, 'CAR', x, y, length=4.0, width=1.7, speed=12.0, target_speed=15.0, max_accel=2.5, max_decel=5.0, aggression=0.5)

class IndianRoadSimulator:
    def __init__(self):
        self.vehicles: List[Vehicle] = []
        self.potholes = [(80.0, 3.2), (150.0, 7.5), (220.0, 1.5)] # (x, y) coordinates
        self.time_elapsed = 0.0

    def populate(self):
        # Spawn an iconic Indian traffic snapshot
        self.vehicles.append(create_vehicle("Cow_1", "COW", x=120.0, y=5.2))
        self.vehicles.append(create_vehicle("Truck_Heavy", "TRUCK", x=70.0, y=4.5))
        self.vehicles.append(create_vehicle("Rickshaw_1", "AUTO", x=40.0, y=2.0))
        self.vehicles.append(create_vehicle("Splendor_1", "BIKE", x=25.0, y=1.2))
        self.vehicles.append(create_vehicle("Bullet_350", "BIKE", x=10.0, y=4.0))
        self.vehicles.append(create_vehicle("Gang_Scorpio", "SCORPIO", x=5.0, y=8.0))

    def step(self):
        self.time_elapsed += DT

        for v in self.vehicles:
            if v.vtype == 'COW':
                v.x += v.speed * DT
                continue

            # 1. Look ahead for direct obstacles
            closest_dist = 999.0
            obstacle_in_path: Optional[Vehicle] = None

            for other in self.vehicles:
                if other.id == v.id:
                    continue
                # Ahead of us?
                dx = other.x - v.x
                dy = abs(other.y - v.y)
                # Overlap in width
                combined_half_width = (v.width + other.width) * 0.55
                if 0 < dx < closest_dist and dy < combined_half_width:
                    closest_dist = dx
                    obstacle_in_path = other

            # Check potholes
            for px, py in self.potholes:
                dx = px - v.x
                dy = abs(py - v.y)
                if 0 < dx < closest_dist and dy < (v.width * 0.6):
                    if dx < 15.0:
                        closest_dist = dx

            # 2. Sub-Lane Gap Finding (Lateral Filtering)
            # Two-wheelers & autos aggressively search for lateral gaps
            if obstacle_in_path or closest_dist < 20.0:
                # Decide to swerve left or right into open sub-lane space
                can_go_left = v.y - 1.2 >= (v.width * 0.5)
                can_go_right = v.y + 1.2 <= (ROAD_WIDTH_M - v.width * 0.5)

                lateral_nudge = 0.0
                if v.vtype in ['BIKE', 'AUTO']:
                    # Bikes and autos filter effortlessly through tight margins
                    lateral_nudge = 1.8 * DT * (1 if can_go_right else -1)
                else:
                    # Cars and trucks need wider clearance
                    if can_go_right:
                        lateral_nudge = 0.9 * DT
                    elif can_go_left:
                        lateral_nudge = -0.9 * DT

                v.y = max(v.width * 0.5, min(ROAD_WIDTH_M - v.width * 0.5, v.y + lateral_nudge))

            # 3. Dynamic Acoustic Honking Logic
            v.honk_cooldown -= DT
            v.is_honking = False
            if obstacle_in_path and closest_dist < 25.0:
                if v.honk_cooldown <= 0.0 and random.random() < (v.aggression * 0.8):
                    v.is_honking = True
                    v.honk_cooldown = random.uniform(1.5, 4.0)
                    # Acoustic influence: obstacle driver gets alert and nudges slightly aside
                    if obstacle_in_path.vtype not in ['COW', 'TRUCK']:
                        shift = 0.3 if obstacle_in_path.y < 5.0 else -0.3
                        obstacle_in_path.y = max(1.0, min(ROAD_WIDTH_M - 1.0, obstacle_in_path.y + shift))

            # 4. Longitudinal Speed Control (Intelligent Driver Model adapted for aggressive traffic)
            safe_margin = 2.0 + (v.speed * 0.5) * (1.1 - v.aggression * 0.4)
            if closest_dist < safe_margin:
                # Emergency or tailgating brake
                decel = min(v.max_decel, (safe_margin - closest_dist) * 2.5)
                v.speed = max(0.0, v.speed - decel * DT)
            elif v.speed < v.target_speed:
                accel = min(v.max_accel, (v.target_speed - v.speed) * 0.8)
                v.speed += accel * DT

            # Update X
            v.x += v.speed * DT

    def render_ascii(self):
        lanes = 7  # Visual grid lines
        grid = [['.' for _ in range(60)] for _ in range(lanes)]

        # Draw potholes
        for px, py in self.potholes:
            col = int((px / ROAD_LENGTH_M) * 59)
            row = min(lanes - 1, int((py / ROAD_WIDTH_M) * lanes))
            if 0 <= col < 60:
                grid[row][col] = 'O'

        # Draw vehicles
        symbols = {'TRUCK': 'T', 'SCORPIO': 'S', 'AUTO': 'A', 'BIKE': 'B', 'COW': 'M'}
        for v in self.vehicles:
            col = int((v.x / ROAD_LENGTH_M) * 59)
            row = min(lanes - 1, int((v.y / ROAD_WIDTH_M) * lanes))
            if 0 <= col < 60:
                sym = symbols.get(v.vtype, 'C')
                if v.is_honking:
                    sym = '!'
                grid[row][col] = sym

        print(f"\n--- TIME: {self.time_elapsed:.1f}s | [T=Truck, S=Scorpio, A=Auto, B=Bike, M=Moo Cow, O=Pothole, !=HONK] ---")
        print("+" + "-"*60 + "+ (Divider)")
        for r in range(lanes):
            print("|" + "".join(grid[r]) + "|")
        print("+" + "-"*60 + "+ (Shoulder/Curb)")

        # Print live telemetry
        status_lines = []
        for v in self.vehicles:
            honk_str = " [HONKING!]" if v.is_honking else ""
            status_lines.append(f"{v.id:12} | X:{v.x:5.1f}m | Y:{v.y:4.1f}m | Spd:{v.speed*3.6:4.1f} km/h{honk_str}")
        print("\n".join(status_lines))

if __name__ == "__main__":
    sim = IndianRoadSimulator()
    sim.populate()
    print("Starting Indian Traffic Simulation Prototype...")
    for step_num in range(15):
        sim.step()
        sim.render_ascii()
        time.sleep(0.1)
