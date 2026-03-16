#include <iostream>
#include <string>
#include <limits>
#include "file_parser.h"
#include "stages.h"

// ── Helpers ────────────────────────────────────────────────────────────────

static void clear_input() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static int get_int_input(const std::string& prompt) {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) { clear_input(); return val; }
        std::cout << "[Error] Invalid input. Please enter a number.\n";
        clear_input();
    }
}

static double get_double_input(const std::string& prompt) {
    double val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) { clear_input(); return val; }
        std::cout << "[Error] Invalid input. Please enter a number.\n";
        clear_input();
    }
}

static std::string get_string_input(const std::string& prompt) {
    std::string val;
    std::cout << prompt;
    std::cin >> val;
    clear_input();
    return val;
}

// ── Main ───────────────────────────────────────────────────────────────────

int main() {
    std::cout << "============================================\n";
    std::cout << "  STRATEC 2026 Internship — Space Challenge \n";
    std::cout << "============================================\n\n";

    // ── Load planetary data ──
    std::vector<Planet> basic_planets;
    std::cout << "Enter path to Planetary_Data.txt (or press Enter for built-in data): ";
    std::string planet_path;
    std::getline(std::cin, planet_path);
    if (planet_path.empty() || !parse_planetary_data(planet_path, basic_planets)) {
        std::cout << "[Info] Using built-in planet data.\n";
        load_default_planets(basic_planets);
    }

    // ── Load rocket data ──
    Rocket rocket;
    std::cout << "Enter path to Rocket_Data.txt (or press Enter for built-in data): ";
    std::string rocket_path;
    std::getline(std::cin, rocket_path);
    if (rocket_path.empty() || !parse_rocket_data(rocket_path, rocket)) {
        std::cout << "[Info] Using built-in rocket data (4 engines, 10 m/s² each).\n";
        load_default_rocket(rocket);
    }

    // ── Load solar system data ──
    std::vector<OrbitalPlanet> solar_planets;
    std::cout << "Enter path to Solar_System_Data.txt (or press Enter for built-in data): ";
    std::string solar_path;
    std::getline(std::cin, solar_path);
    if (solar_path.empty() || !parse_solar_system_data(solar_path, solar_planets)) {
        std::cout << "[Info] Using built-in solar system data.\n";
        load_default_solar_system(solar_planets);
    }

    std::cout << "\n";

    // ── Menu loop ──
    while (true) {
        std::cout << "\n--- MENU ---\n";
        std::cout << "  1. Stage 1 — Escape velocities\n";
        std::cout << "  2. Stage 2 — Time & distance to escape velocity\n";
        std::cout << "  3. Stage 3 — Journey between two planets\n";
        std::cout << "  4. Stage 4 — Planet positions at day T\n";
        std::cout << "  5. Stage 5 — Optimal transfer window\n";
        std::cout << "  0. Exit\n";

        int choice = get_int_input("Choose: ");

        switch (choice) {
        case 1:
            stage1(basic_planets);
            break;

        case 2:
            stage2(basic_planets, rocket);
            break;

        case 3: {
            // Print available planets
            std::cout << "Available planets: ";
            for (auto& p : solar_planets) std::cout << p.name << " ";
            std::cout << "\n";
            std::string from = get_string_input("From planet: ");
            std::string to   = get_string_input("To planet  : ");
            stage3(solar_planets, rocket, from, to);
            break;
        }

        case 4: {
            double day = get_double_input("Enter day: ");
            stage4(solar_planets, day);
            break;
        }

        case 5: {
            std::cout << "Available planets: ";
            for (auto& p : solar_planets) std::cout << p.name << " ";
            std::cout << "\n";
            std::string from = get_string_input("From planet: ");
            std::string to   = get_string_input("To planet  : ");
            std::cout << "[Info] Searching transfer windows... this may take a moment.\n";
            stage5(solar_planets, rocket, from, to);
            break;
        }

        case 0:
            std::cout << "Goodbye!\n";
            return 0;

        default:
            std::cout << "[Error] Invalid option.\n";
        }
    }
}