#pragma once
#include "planet.h"
#include "rocket.h"
#include <vector>
#include <string>

// Returns false and prints error if file can't be parsed
bool parse_planetary_data(const std::string& filepath, std::vector<Planet>& out_planets);
bool parse_rocket_data(const std::string& filepath, Rocket& out_rocket);
bool parse_solar_system_data(const std::string& filepath, std::vector<OrbitalPlanet>& out_planets);

// Load defaults (hardcoded) when no file provided
void load_default_planets(std::vector<Planet>& out);
void load_default_rocket(Rocket& out);
void load_default_solar_system(std::vector<OrbitalPlanet>& out);