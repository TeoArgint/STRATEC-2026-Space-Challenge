#pragma once
#include <string>
#include <cmath>

// SI constants
constexpr double G = 6.67e-11;          // m^3 kg^-1 s^-2
constexpr double EARTH_MASS = 5.972e24; // kg
constexpr double AU_TO_KM = 149597870.7;
constexpr double KM_TO_M = 1000.0;

struct Planet {
    std::string name;
    double diameter_km;   // diameter in km
    double mass_relative; // relative to Earth's mass

    // Derived
    double radius_m() const { return (diameter_km / 2.0) * KM_TO_M; }
    double mass_kg()  const { return mass_relative * EARTH_MASS; }

    double escape_velocity() const {
        return std::sqrt(2.0 * G * mass_kg() / radius_m()); // m/s
    }
};

struct OrbitalPlanet : Planet {
    double orbital_radius_au; // distance from Sun in AU
    double orbital_period_days;

    double orbital_radius_km() const { return orbital_radius_au * AU_TO_KM; }

    // Angular velocity in degrees/day
    double angular_velocity() const { return 360.0 / orbital_period_days; }

    // Angle at day t (starting from 0 degrees)
    double angle_at_day(double day) const {
        double angle = std::fmod(angular_velocity() * day, 360.0);
        return angle < 0 ? angle + 360.0 : angle;
    }
};