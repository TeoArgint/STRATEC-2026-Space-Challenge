#pragma once
#include "planet.h"
#include "rocket.h"
#include <vector>
#include <string>

// Stage 1: Print escape velocities for all planets
void stage1(const std::vector<Planet>& planets);

// Stage 2: Print time + distance to escape velocity for each planet
void stage2(const std::vector<Planet>& planets, const Rocket& rocket);

// Stage 3: Straight-line journey between two planets (by name)
void stage3(const std::vector<OrbitalPlanet>& planets, const Rocket& rocket,
            const std::string& from, const std::string& to);

// Stage 4: Angular positions of all planets at a given day
void stage4(const std::vector<OrbitalPlanet>& planets, double day);

// Stage 5: Optimal transfer window starting from t0 + 100 years
void stage5(const std::vector<OrbitalPlanet>& planets, const Rocket& rocket,
            const std::string& from, const std::string& to);