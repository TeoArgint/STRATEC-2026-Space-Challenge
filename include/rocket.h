#pragma once

struct Rocket {
    int num_engines;
    double engine_thrust; // m/s^2 per engine

    double total_acceleration() const { return num_engines * engine_thrust; }
};

struct BurnResult {
    double time_s;       // time to reach target velocity
    double distance_m;   // distance covered during burn
};

// Compute burn: time + distance to reach target_velocity from rest
BurnResult compute_burn(const Rocket& rocket, double target_velocity_ms);