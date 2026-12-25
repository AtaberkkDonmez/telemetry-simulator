#pragma once

#include <istream>

struct Limits {
    double min;
    double max;
};

// Default values are used for keys that are not in the file.
struct Config {
    int simulationSteps = 5;
    Limits temperature{-40.0, 125.0};
    Limits speed{0.0, 300.0};
    Limits altitude{0.0, 10000.0};
};

// Throws std::invalid_argument if a line cannot be understood.
Config loadConfig(std::istream& input);
