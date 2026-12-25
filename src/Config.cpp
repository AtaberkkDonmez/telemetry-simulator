#include "Config.h"

#include <cmath>
#include <stdexcept>
#include <string>

namespace {
    double parseNumber(const std::string& text) {
        std::size_t used = 0;
        const double number = std::stod(text, &used);

        if (used != text.size() || !std::isfinite(number)) {
            throw std::invalid_argument("Not a number: " + text);
        }

        return number;
    }

    int parseSteps(const std::string& text) {
        std::size_t used = 0;
        const int steps = std::stoi(text, &used);

        if (used != text.size() || steps <= 0) {
            throw std::invalid_argument("Invalid step count: " + text);
        }

        return steps;
    }
}

Config loadConfig(std::istream& input) {
    Config config;
    std::string line;

    while (std::getline(input, line)) {
        // Ignore trailing spaces and the '\r' of Windows line endings.
        line.erase(line.find_last_not_of(" \t\r") + 1);

        if (line.empty() || line[0] == '#') {
            continue;
        }

        const std::size_t separator = line.find('=');

        if (separator == std::string::npos) {
            throw std::invalid_argument("Missing '=' in line: " + line);
        }

        const std::string key = line.substr(0, separator);
        const std::string value = line.substr(separator + 1);

        try {
            if (key == "simulation_steps") {
                config.simulationSteps = parseSteps(value);
            }
            else if (key == "temperature.min") {
                config.temperature.min = parseNumber(value);
            }
            else if (key == "temperature.max") {
                config.temperature.max = parseNumber(value);
            }
            else if (key == "speed.min") {
                config.speed.min = parseNumber(value);
            }
            else if (key == "speed.max") {
                config.speed.max = parseNumber(value);
            }
            else if (key == "altitude.min") {
                config.altitude.min = parseNumber(value);
            }
            else if (key == "altitude.max") {
                config.altitude.max = parseNumber(value);
            }
            else {
                throw std::invalid_argument("Unknown key: " + key);
            }
        }
        catch (const std::logic_error&) {
            // stoi and stod errors are logic errors too.
            throw std::invalid_argument("Invalid line: " + line);
        }
    }

    return config;
}
