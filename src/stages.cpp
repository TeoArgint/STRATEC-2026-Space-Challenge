#include "stages.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <stdexcept>

// ── Helpers ────────────────────────────────────────────────────────────────

static void print_separator(char c = '-', int w = 60) {
    std::cout << std::string(w, c) << "\n";
}

static void format_duration(double total_seconds) {
    long long s = static_cast<long long>(total_seconds);
    int days    = s / 86400; s %= 86400;
    int hours   = s / 3600;  s %= 3600;
    int minutes = s / 60;    s %= 60;
    std::cout << days << "d " << hours << "h " << minutes << "m " << s << "s";
}

// Find planet by name (case-insensitive)
static const OrbitalPlanet* find_planet(const std::vector<OrbitalPlanet>& planets,
                                        const std::string& name) {
    for (auto& p : planets)
        if (p.name == name) return &p;
    return nullptr;
}

// Angular distance between two angles (0-180 degrees)
static double angular_distance(double a1, double a2) {
    double diff = std::abs(a1 - a2);
    return diff > 180.0 ? 360.0 - diff : diff;
}

// Straight-line distance between two planets at given angles (same plane, km)
static double distance_between(const OrbitalPlanet& a, const OrbitalPlanet& b,
                                double angle_a_deg, double angle_b_deg) {
    double a_rad = angle_a_deg * M_PI / 180.0;
    double b_rad = angle_b_deg * M_PI / 180.0;
    double ra = a.orbital_radius_km();
    double rb = b.orbital_radius_km();
    // Law of cosines
    return std::sqrt(ra*ra + rb*rb - 2.0*ra*rb*std::cos(b_rad - a_rad));
}

// Check if a planet 'obstacle' lies within radius_km of the straight line
// from point A to point B (all in AU converted to km, same plane)
static bool blocks_path(const OrbitalPlanet& from, double angle_from,
                        const OrbitalPlanet& to,   double angle_to,
                        const OrbitalPlanet& obs,  double angle_obs) {
    // Convert polar to cartesian (km)
    auto polar_to_cart = [](double r, double deg) -> std::pair<double,double> {
        double rad = deg * M_PI / 180.0;
        return {r * std::cos(rad), r * std::sin(rad)};
    };

    auto [ax, ay] = polar_to_cart(from.orbital_radius_km(), angle_from);
    auto [bx, by] = polar_to_cart(to.orbital_radius_km(),   angle_to);
    auto [ox, oy] = polar_to_cart(obs.orbital_radius_km(),  angle_obs);

    // Point-to-segment distance
    double dx = bx - ax, dy = by - ay;
    double len2 = dx*dx + dy*dy;
    if (len2 == 0) return false;
    double t = std::max(0.0, std::min(1.0, ((ox-ax)*dx + (oy-ay)*dy) / len2));
    double closest_x = ax + t*dx;
    double closest_y = ay + t*dy;
    double dist = std::sqrt((ox-closest_x)*(ox-closest_x) + (oy-closest_y)*(oy-closest_y));
    return dist < (obs.diameter_km / 2.0); // within planet radius
}

// Compute journey parameters given distance and cruising velocity
struct JourneyResult {
    double accel_time_s;
    double accel_distance_km;
    double cruise_distance_km;
    double cruise_time_s;
    double decel_start_dist_from_dest_km; // = accel_distance (symmetric)
    double decel_time_s;
    double total_time_s;
};

static JourneyResult compute_journey(const OrbitalPlanet& from, const OrbitalPlanet& to,
                                     double dist_km, const Rocket& rocket) {
    double v_from = from.escape_velocity(); // m/s
    double v_to   = to.escape_velocity();   // m/s
    double cruise_velocity_ms = std::max(v_from, v_to);

    BurnResult burn = compute_burn(rocket, cruise_velocity_ms);

    double accel_dist_km = burn.distance_m / 1000.0;
    double radius_from_km = from.diameter_km / 2.0;
    double radius_to_km   = to.diameter_km / 2.0;

    // Cruise = total distance - planet radii - both burn distances
    double cruise_dist_km = dist_km - radius_from_km - radius_to_km
                          - accel_dist_km - accel_dist_km;

    if (cruise_dist_km < 0) cruise_dist_km = 0;
    double cruise_time_s = (cruise_dist_km * 1000.0) / cruise_velocity_ms;

    JourneyResult r;
    r.accel_time_s               = burn.time_s;
    r.accel_distance_km          = accel_dist_km;
    r.cruise_distance_km         = cruise_dist_km;
    r.cruise_time_s              = cruise_time_s;
    r.decel_start_dist_from_dest_km = accel_dist_km + radius_to_km;
    r.decel_time_s               = burn.time_s;
    r.total_time_s               = burn.time_s + cruise_time_s + burn.time_s;
    return r;
}

static void print_journey(const JourneyResult& j) {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  Acceleration burn time      : " << j.accel_time_s << " s\n";
    std::cout << "  Distance covered during burn: " << j.accel_distance_km << " km\n";
    std::cout << "  Cruise distance             : " << j.cruise_distance_km << " km\n";
    std::cout << "  Cruise time                 : "; format_duration(j.cruise_time_s); std::cout << "\n";
    std::cout << "  Deceleration starts at      : " << j.decel_start_dist_from_dest_km << " km from dest surface\n";
    std::cout << "  Deceleration burn time      : " << j.decel_time_s << " s\n";
    std::cout << "  Total travel time           : "; format_duration(j.total_time_s); std::cout << "\n";
}

// ── Stage 1 ────────────────────────────────────────────────────────────────

void stage1(const std::vector<Planet>& planets) {
    print_separator('=');
    std::cout << "  STAGE 1 — Planetary Escape Velocities\n";
    print_separator('=');
    std::cout << std::left << std::setw(12) << "Planet"
              << std::right << std::setw(16) << "Escape Vel (m/s)"
              << std::setw(16) << "Escape Vel (km/s)" << "\n";
    print_separator();
    for (auto& p : planets) {
        double ev = p.escape_velocity();
        std::cout << std::left  << std::setw(12) << p.name
                  << std::right << std::setw(16) << std::fixed << std::setprecision(1) << ev
                  << std::setw(16) << std::setprecision(3) << ev / 1000.0 << "\n";
    }
    print_separator();
}

// ── Stage 2 ────────────────────────────────────────────────────────────────

void stage2(const std::vector<Planet>& planets, const Rocket& rocket) {
    print_separator('=');
    std::cout << "  STAGE 2 — Time & Distance to Escape Velocity\n";
    std::cout << "  Rocket: " << rocket.num_engines << " engines x "
              << rocket.engine_thrust << " m/s² = "
              << rocket.total_acceleration() << " m/s² total\n";
    print_separator('=');
    std::cout << std::left  << std::setw(12) << "Planet"
              << std::right << std::setw(18) << "Time (s)"
              << std::setw(18) << "Distance (km)" << "\n";
    print_separator();
    for (auto& p : planets) {
        BurnResult burn = compute_burn(rocket, p.escape_velocity());
        std::cout << std::left  << std::setw(12) << p.name
                  << std::right << std::setw(18) << std::fixed << std::setprecision(1) << burn.time_s
                  << std::setw(18) << std::setprecision(2) << burn.distance_m / 1000.0 << "\n";
    }
    print_separator();
}

// ── Stage 3 ────────────────────────────────────────────────────────────────

void stage3(const std::vector<OrbitalPlanet>& planets, const Rocket& rocket,
            const std::string& from_name, const std::string& to_name) {
    auto* from = find_planet(planets, from_name);
    auto* to   = find_planet(planets, to_name);
    if (!from) { std::cerr << "[Error] Planet not found: " << from_name << "\n"; return; }
    if (!to)   { std::cerr << "[Error] Planet not found: " << to_name   << "\n"; return; }

    // Optimal alignment: planets on same side, distance = |r_from - r_to|
    double dist_km = std::abs(from->orbital_radius_km() - to->orbital_radius_km());

    print_separator('=');
    std::cout << "  STAGE 3 — Journey: " << from_name << " → " << to_name << "\n";
    std::cout << "  Closest distance: " << std::fixed << std::setprecision(2)
              << dist_km << " km\n";
    print_separator('=');

    JourneyResult j = compute_journey(*from, *to, dist_km, rocket);
    print_journey(j);
    print_separator();
}

// ── Stage 4 ────────────────────────────────────────────────────────────────

void stage4(const std::vector<OrbitalPlanet>& planets, double day) {
    print_separator('=');
    std::cout << "  STAGE 4 — Planet Positions at Day " << day << "\n";
    print_separator('=');
    std::cout << std::left << std::setw(12) << "Planet"
              << std::right << std::setw(16) << "Angle (degrees)" << "\n";
    print_separator();
    for (auto& p : planets) {
        double angle = p.angle_at_day(day);
        std::cout << std::left  << std::setw(12) << p.name
                  << std::right << std::setw(16) << std::fixed << std::setprecision(2) << angle << "\n";
    }
    print_separator();
}

// ── Stage 5 ────────────────────────────────────────────────────────────────

void stage5(const std::vector<OrbitalPlanet>& planets, const Rocket& rocket,
            const std::string& from_name, const std::string& to_name) {
    auto* from = find_planet(planets, from_name);
    auto* to   = find_planet(planets, to_name);
    if (!from) { std::cerr << "[Error] Planet not found: " << from_name << "\n"; return; }
    if (!to)   { std::cerr << "[Error] Planet not found: " << to_name   << "\n"; return; }

    constexpr double T0_DAYS    = 100.0 * 365.25; // 100 years in days
    constexpr double MAX_WAIT   = 10.0  * 365.25; // 10 year search window
    constexpr double STEP_DAYS  = 1.0;             // 1 day resolution

    print_separator('=');
    std::cout << "  STAGE 5 — Optimal Transfer Window: " << from_name << " → " << to_name << "\n";
    std::cout << "  Starting search from T0 + 100 years\n";
    print_separator('=');

    double best_day = -1;
    double best_dist = std::numeric_limits<double>::max();

    for (double dt = 0; dt <= MAX_WAIT; dt += STEP_DAYS) {
        double current_day = T0_DAYS + dt;

        double angle_from = from->angle_at_day(current_day);
        double angle_to   = to->angle_at_day(current_day);

        // Candidate distance
        double dist_km = distance_between(*from, *to, angle_from, angle_to);

        // Check no other planet blocks the path
        bool blocked = false;
        for (auto& obs : planets) {
            if (obs.name == from->name || obs.name == to->name) continue;
            double angle_obs = obs.angle_at_day(current_day);
            if (blocks_path(*from, angle_from, *to, angle_to, obs, angle_obs)) {
                blocked = true;
                break;
            }
        }
        if (blocked) continue;

        if (dist_km < best_dist) {
            best_dist = dist_km;
            best_day  = current_day;
        }
    }

    if (best_day < 0) {
        std::cout << "[Result] No unobstructed transfer window found within 10 years.\n";
        print_separator();
        return;
    }

    double wait_days = best_day - T0_DAYS;
    std::cout << "  Optimal window at T0 + 100y + " << std::fixed << std::setprecision(1)
              << wait_days << " days\n";
    std::cout << "  Distance at window: " << best_dist << " km\n\n";

    // Print all planet positions at that day
    std::cout << "  Planet positions at transfer window:\n";
    for (auto& p : planets)
        std::cout << "    " << std::left << std::setw(10) << p.name
                  << std::right << std::setw(10) << std::fixed << std::setprecision(2)
                  << p.angle_at_day(best_day) << " deg\n";
    std::cout << "\n";

    // Journey parameters
    JourneyResult j = compute_journey(*from, *to, best_dist, rocket);
    print_journey(j);
    print_separator();
}