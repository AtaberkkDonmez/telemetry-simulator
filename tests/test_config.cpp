#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Config.h"

bool isRejected(const std::string& text) {
    std::istringstream input(text);

    try {
        loadConfig(input);
    }
    catch (const std::invalid_argument&) {
        return true;
    }

    return false;
}

int main() {
    std::istringstream input(
        "# comment\r\n"
        "simulation_steps=8\r\n"
        "\r\n"
        "speed.max=120.5\r\n"
    );
    const Config config = loadConfig(input);

    if (config.simulationSteps != 8 || config.speed.max != 120.5) {
        std::cerr << "FAIL: Values were not read.\n";
        return 1;
    }

    if (config.speed.min != 0.0 || config.temperature.max != 125.0) {
        std::cerr << "FAIL: Defaults were not kept.\n";
        return 1;
    }

    for (const char* text : {
        "simulation_steps=8abc", "simulation_steps=0",
        "speed.max=fast", "speed.max=nan", "speed.max=",
        "speed.maks=100", "speed.max"
    }) {
        if (!isRejected(text)) {
            std::cerr << "FAIL: Accepted: " << text << '\n';
            return 1;
        }
    }

    std::cout << "All Config tests passed.\n";
    return 0;
}
