# 🚀 STRATEC 2026 Internship — Space Challenge (C++)

A simplified solar system simulation and rocket travel calculator, developed as part of the **STRATEC 2026 Software Internship Challenge**. The application is built entirely in C++17 and runs as an interactive console tool that models real physics concepts — from planetary escape velocities to optimal interplanetary transfer windows.

> Stages 1–5 completed. Stages 6–7 in progress.

---

## Table of Contents

- [Overview](#overview)
- [Project Structure](#project-structure)
- [Build & Run](#build--run)
- [Input File Formats](#input-file-formats)
- [Stages](#stages)
  - [Stage 1 — Escape Velocities](#stage-1--escape-velocities)
  - [Stage 2 — Time & Distance to Escape Velocity](#stage-2--time--distance-to-escape-velocity)
  - [Stage 3 — Straight-Line Journey](#stage-3--straight-line-journey)
  - [Stage 4 — Orbital Simulation](#stage-4--orbital-simulation)
  - [Stage 5 — Optimal Transfer Window](#stage-5--optimal-transfer-window)
  - [Stage 6 — Moving Planets During Flight *(in progress)*](#stage-6--moving-planets-during-flight-in-progress)
  - [Stage 7 — Graphical Interface *(in progress)*](#stage-7--graphical-interface-in-progress)
- [Physics Constants & Assumptions](#physics-constants--assumptions)
- [Example Output](#example-output)

---

## Overview

The challenge asks us to model a simplified solar system and simulate rocket journeys between planets. The data and formulas are loosely based on real physics, but simplified — no relativistic effects, no elliptical orbits, no atmospheric drag.

The application accepts external data files for planetary and rocket parameters, falls back to built-in defaults if none are provided, and handles malformed input gracefully without crashing.

---

## Project Structure

```
space_challenge/
├── include/
│   ├── planet.h          # Planet & OrbitalPlanet structs; escape velocity and orbital formulas
│   ├── rocket.h          # Rocket struct and BurnResult; engine thrust model
│   ├── file_parser.h     # File parsing declarations and built-in fallback data
│   └── stages.h          # Function declarations for all challenge stages
├── src/
│   ├── main.cpp          # Entry point: interactive menu and file loading
│   ├── rocket.cpp        # compute_burn(): calculates time and distance for a burn
│   ├── file_parser.cpp   # Parses Planetary, Rocket and Solar System input files
│   └── stages.cpp        # Full implementation of Stages 1–5
├── CMakeLists.txt
└── README.md
```

### Key design decisions

- **`planet.h` is header-only** — `Planet` and `OrbitalPlanet` are simple structs with inline methods for derived values (radius in meters, mass in kg, escape velocity, angular velocity). No separate `.cpp` needed.
- **All stage logic lives in `stages.cpp`** — each stage is a standalone function, making it easy to test or extend independently.
- **File parsing is decoupled from stage logic** — `file_parser.cpp` handles I/O and validation; stages only receive clean, validated data.
- **Built-in defaults** — if no input files are provided, the application loads hardcoded data for all 9 planets (including Pluto) with real orbital parameters.

---

## Build & Run

### Requirements
- C++17 or later
- g++ or clang++ (or any C++17-compatible compiler)

### Option 1 — CMake (recommended)
```bash
mkdir build && cd build
cmake ..
make
```

### Option 2 — Direct g++
```bash
g++ -std=c++17 -O2 -Iinclude \
    src/main.cpp src/rocket.cpp src/file_parser.cpp src/stages.cpp \
    -o space_challenge
```

### Run
```bash
./space_challenge
```

On startup you will be prompted for paths to three input files. Press **Enter** to skip any of them and use the built-in default data instead.

---

## Input File Formats

All files support `#` comment lines. Malformed or missing lines are skipped with a warning — the application will never crash on bad input.

### Planetary_Data.txt
Used by Stages 1 and 2. One planet per line:
```
# Name     DiameterKm   MassRelativeToEarth
Earth       12800        1.0
Mars        6779         0.107
Jupiter     139820       317.8
```

### Rocket_Data.txt
Used by Stages 2, 3 and 5. Single data line:
```
# NumEngines   ThrustPerEngine(m/s²)
4   10
```

### Solar_System_Data.txt
Used by Stages 3, 4 and 5. One planet per line:
```
# Name     DiameterKm   MassRelative   OrbitalRadiusAU   PeriodDays
Earth       12800        1.0            1.000             365.25
Mars        6779         0.107          1.524             686.97
Jupiter     139820       317.8          5.203             4332.59
```

---

## Stages

### Stage 1 — Escape Velocities

**What it does:** Reads the planetary data file and computes the minimum velocity a rocket needs to escape each planet's gravitational pull.

**Formula used:**
```
v = sqrt(2 * G * M / r)
```
where `G = 6.67 × 10⁻¹¹ m³kg⁻¹s⁻²`, `M` is the planet's mass in kg, and `r` is its radius in meters. Planetary mass is given relative to Earth, so it is converted using `M = mass_relative × 5.972 × 10²⁴ kg`. Diameters are converted from km to meters before use.

**Output:** A table of escape velocities for all planets, displayed in both m/s and km/s.

---

### Stage 2 — Time & Distance to Escape Velocity

**What it does:** Using the rocket's engine configuration, calculates how long it takes to accelerate from rest to each planet's escape velocity, and how far the rocket travels during that burn.

**Formulas used:**
```
t = v_escape / a        (time to reach escape velocity)
d = 0.5 * a * t²        (distance covered from rest)
```
where `a = num_engines × thrust_per_engine` is the rocket's total acceleration.

**Output:** A table with burn time (seconds) and burn distance (km) for each planet.

---

### Stage 3 — Straight-Line Journey

**What it does:** Given two planets chosen by the user, computes the full profile of a one-way rocket journey between them. The planets are assumed to be at their closest possible alignment (opposition), so the travel distance is `|orbital_radius_from - orbital_radius_to|`. The rocket accelerates to cruising speed, coasts, then decelerates symmetrically to land at the destination.

**Cruising velocity** is capped at the higher of the two planets' escape velocities to conserve fuel.

**Output includes:**
- Acceleration burn time and distance from the departure surface
- Cruise distance and duration
- Distance from the destination surface at which deceleration begins
- Deceleration burn time
- Total travel time formatted as `Xd Xh Xm Xs`

---

### Stage 4 — Orbital Simulation

**What it does:** Simulates the positions of all planets at any given day `t`, assuming all planets start perfectly aligned at day 0 and orbit clockwise in circular, coplanar paths.

**Formula used:**
```
angle = (360 / orbital_period_days) × t   (mod 360)
```

**Output:** Angular position in degrees (0–360) for each planet at the requested day.

---

### Stage 5 — Optimal Transfer Window

**What it does:** Starting from T0 + 100 years after the initial alignment, searches up to 10 years ahead to find the best moment to launch a rocket between two user-chosen planets. The search runs at 1-day resolution.

**A window is optimal when:**
1. The two planets are as close together as possible at that moment
2. The straight-line flight path does not pass through any other planet's body

Obstruction detection uses **point-to-segment distance geometry** — for each candidate day, the straight line between the two planets is checked against every other planet's position and radius.

**Output includes:**
- The wait time from T0 + 100 years until the optimal window
- Angular positions of all planets at that moment
- Full journey breakdown (same as Stage 3) for that window

---

### Stage 6 — Moving Planets During Flight *(in progress)*

Same as Stage 5, but the solar system does **not** freeze once the rocket launches. Planets continue moving while the rocket is in transit, meaning the destination planet's position at arrival must be predicted, and the path must remain clear for the entire duration of the flight.

---

### Stage 7 — Graphical Interface *(in progress)*

A visual GUI displaying the solar system simulation — planet orbits, rocket trajectories, burn phases, and transfer window visualisation.

---

## Physics Constants & Assumptions

| Constant | Value |
|----------|-------|
| Gravitational constant G | 6.67 × 10⁻¹¹ m³kg⁻¹s⁻² |
| Earth mass | 5.972 × 10²⁴ kg |
| 1 AU | 149,597,870.7 km |
| Default rocket | 4 engines × 10 m/s² = 40 m/s² total |

**Simplifications applied throughout:**
- Planets are perfect spheres
- Gravity is constant from the surface up to the escape point (linear model)
- Orbits are perfectly circular, coplanar, and clockwise
- The Sun has no mass and no radius — it is only an anchor point for orbits
- Non-travelling planets exert no gravitational influence on the rocket
- The solar system freezes once a journey begins (Stages 3–5; lifted in Stage 6)
- Rocket mass, fuel mass, friction and G-forces on crew are all ignored

---

## Example Output

### Stage 1
```
============================================================
  STAGE 1 — Planetary Escape Velocities
============================================================
Planet        Escape Vel (m/s)   Escape Vel (km/s)
------------------------------------------------------------
Mercury                 4249.6               4.250
Venus                  10357.8              10.358
Earth                  11157.0              11.157
Mars                    5014.9               5.015
Jupiter                60179.0              60.179
Saturn                 36089.7              36.090
Uranus                 21341.8              21.342
Neptune                23522.0              23.522
Pluto                   1214.6               1.215
------------------------------------------------------------
```

### Stage 3 — Earth → Mars
```
============================================================
  STAGE 3 — Journey: Earth → Mars
  Closest distance: 78,389,284 km
============================================================
  Acceleration burn time      : 278.93 s
  Distance covered during burn: 1555.99 km
  Cruise distance             : 78,376,382.77 km
  Cruise time                 : 81d 7h 20m 55s
  Deceleration starts at      : 4945.49 km from dest surface
  Deceleration burn time      : 278.93 s
  Total travel time           : 81d 7h 30m 13s
------------------------------------------------------------
```

### Stage 5 — Optimal Window: Earth → Mars
```
============================================================
  STAGE 5 — Optimal Transfer Window: Earth → Mars
  Starting search from T0 + 100 years
============================================================
  Optimal window at T0 + 100y + 2471.0 days
  Distance at window: 78,389,285.9 km

  Planet positions at transfer window:
    Mercury      103.49 deg
    Venus        196.90 deg
    Earth        275.48 deg
    Mars         275.48 deg
    Jupiter        0.22 deg
    Saturn       224.79 deg
    Uranus        97.45 deg
    Neptune      233.27 deg
    Pluto        155.02 deg

  Acceleration burn time      : 278.93 s
  ...
  Total travel time           : 81d 7h 30m 13s
------------------------------------------------------------
```
