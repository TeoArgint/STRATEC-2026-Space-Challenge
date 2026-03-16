#include "rocket.h"

BurnResult compute_burn(const Rocket& rocket, double target_velocity_ms) {
    double a = rocket.total_acceleration(); // m/s^2
    double t = target_velocity_ms / a;      // v = a*t => t = v/a
    double d = 0.5 * a * t * t;            // d = v0*t + 0.5*a*t^2, v0=0
    return {t, d};
}