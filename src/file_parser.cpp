#include "file_parser.h"
#include <fstream>
#include <sstream>
#include <iostream>

// ── Default data (used as fallback or when no file given) ──────────────────

void load_default_planets(std::vector<Planet>& out) {
    // name, diameter_km, mass_relative_to_earth
    out = {
        {"Mercury", 4879.0,   0.0553},
        {"Venus",   12104.0,  0.815},
        {"Earth",   12800.0,  1.0},
        {"Mars",    6779.0,   0.107},
        {"Jupiter", 139820.0, 317.8},
        {"Saturn",  116460.0, 95.2},
        {"Uranus",  50724.0,  14.5},
        {"Neptune", 49244.0,  17.1},
        {"Pluto",   2376.0,   0.0022}
    };
}

void load_default_rocket(Rocket& out) {
    out.num_engines   = 4;
    out.engine_thrust = 10.0; // m/s^2 per engine
}

void load_default_solar_system(std::vector<OrbitalPlanet>& out) {
    // name, diameter_km, mass_relative, orbital_radius_au, orbital_period_days
    out = {
        {"Mercury", 4879.0,   0.0553,  0.387,  87.97},
        {"Venus",   12104.0,  0.815,   0.723,  224.70},
        {"Earth",   12800.0,  1.0,     1.000,  365.25},
        {"Mars",    6779.0,   0.107,   1.524,  686.97},
        {"Jupiter", 139820.0, 317.8,   5.203,  4332.59},
        {"Saturn",  116460.0, 95.2,    9.537,  10759.22},
        {"Uranus",  50724.0,  14.5,    19.191, 30688.50},
        {"Neptune", 49244.0,  17.1,    30.069, 60182.00},
        {"Pluto",   2376.0,   0.0022,  39.482, 90560.00}
    };
}

// ── File parsers ───────────────────────────────────────────────────────────
// Expected format: one planet per line: Name DiameterKm MassRelative
bool parse_planetary_data(const std::string& filepath, std::vector<Planet>& out_planets) {
    std::ifstream f(filepath);
    if (!f.is_open()) {
        std::cerr << "[Error] Cannot open file: " << filepath << "\n";
        return false;
    }
    std::string line;
    int line_num = 0;
    while (std::getline(f, line)) {
        ++line_num;
        if (line.empty() || line[0] == '#') continue;
        std::istringstream ss(line);
        Planet p;
        if (!(ss >> p.name >> p.diameter_km >> p.mass_relative)) {
            std::cerr << "[Warning] Skipping malformed line " << line_num << ": " << line << "\n";
            continue;
        }
        out_planets.push_back(p);
    }
    if (out_planets.empty()) {
        std::cerr << "[Error] No valid planet data found in: " << filepath << "\n";
        return false;
    }
    return true;
}

// Expected format: NumEngines EngineThrust
bool parse_rocket_data(const std::string& filepath, Rocket& out_rocket) {
    std::ifstream f(filepath);
    if (!f.is_open()) {
        std::cerr << "[Error] Cannot open file: " << filepath << "\n";
        return false;
    }
    std::string line;
    while (std::getline(f, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream ss(line);
        if (!(ss >> out_rocket.num_engines >> out_rocket.engine_thrust)) {
            std::cerr << "[Error] Malformed rocket data in: " << filepath << "\n";
            return false;
        }
        return true;
    }
    std::cerr << "[Error] No valid rocket data in: " << filepath << "\n";
    return false;
}

// Expected format: Name DiameterKm MassRelative OrbitalRadiusAU PeriodDays
bool parse_solar_system_data(const std::string& filepath, std::vector<OrbitalPlanet>& out_planets) {
    std::ifstream f(filepath);
    if (!f.is_open()) {
        std::cerr << "[Error] Cannot open file: " << filepath << "\n";
        return false;
    }
    std::string line;
    int line_num = 0;
    while (std::getline(f, line)) {
        ++line_num;
        if (line.empty() || line[0] == '#') continue;
        std::istringstream ss(line);
        OrbitalPlanet p;
        if (!(ss >> p.name >> p.diameter_km >> p.mass_relative
                 >> p.orbital_radius_au >> p.orbital_period_days)) {
            std::cerr << "[Warning] Skipping malformed line " << line_num << ": " << line << "\n";
            continue;
        }
        out_planets.push_back(p);
    }
    if (out_planets.empty()) {
        std::cerr << "[Error] No valid solar system data in: " << filepath << "\n";
        return false;
    }
    return true;
}