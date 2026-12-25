
#include <iostream>
#include <iomanip>
#include <vector>
#include <fstream>
#include <string>
#include <stdexcept>

#include "Sensor.h"
#include "DataValidator.h"
#include "DataLogger.h"

int main() {
    
    int simulationSteps = 5;
    std::ifstream configFile("config.txt");

    if (!configFile.is_open()) {
        std::cerr << "Error: Could not open config.txt\n";
        return 1;
    }

    std::string line;

    while (std::getline(configFile, line)) {
        const std::string key = "simulation_steps=";

        if (line.find(key) == 0) {
            try {
                std::string text = line.substr(key.length());

                // Ignore trailing spaces and the '\r' of Windows line endings.
                text.erase(text.find_last_not_of(" \t\r") + 1);

                std::size_t used = 0;
                simulationSteps = std::stoi(text, &used);

                // stoi stops at the first non-digit, so reject leftovers.
                if (used != text.size()) {
                    throw std::invalid_argument("Unexpected characters.");
                }
            }
            catch (const std::exception&) {
                std::cerr << "Error: Invalid simulation_steps value.\n";
                return 1;
            }
        }
    }

    configFile.close();

    if (simulationSteps <= 0) {
        std::cerr << "Error: simulation_steps must be greater than zero.\n";
        return 1;
    }

    std::cout << "Simulation steps: " << simulationSteps << '\n';




    std::vector<Sensor> sensors;

    sensors.emplace_back(
        "Temperature", "Celsius", 24.5, -0.3, 0.3, -40.0, 125.0
    );

    sensors.emplace_back(
        "Speed", "km/h", 80.0, -2.0, 2.0, 0.0, 300.0
    );

    sensors.emplace_back(
        "Altitude", "m", 120.0, -1.0, 1.0, 0.0, 10000.0
    );

    DataValidator validator;

   DataLogger logger("data/telemetry.csv");


if (!logger.isOpen()) {
    std::cerr << "Error: Could not open CSV file.\n";
    return 1;
}

   for (int step = 1; step <= simulationSteps; ++step) {
        std::cout << "\n--- Simulation Step "
                  << step << " ---\n";

    

        for (Sensor& sensor : sensors) {
            sensor.simulateMeasurement();

            bool valid = validator.isValid(sensor);
            logger.logMeasurement(step, sensor, valid);

            std::cout << std::fixed << std::setprecision(2)
                      << sensor.getName() << ": "
                      << sensor.getValue() << " "
                      << sensor.getUnit()
                      << " | Status: "
                      << (valid ? "VALID" : "INVALID")
                      << '\n';
        }
    }


    std::cout << "\n--- Validation Test ---\n";

    // Starts just below the limit, so one step always exceeds it.
    Sensor testSensor(
        "TestSpeed", "km/h", 299.0, 5.0, 6.0, 0.0, 300.0
    );

    for (int reading = 1; reading <= 2; ++reading) {
        std::cout << testSensor.getName() << ": "
                  << testSensor.getValue() << " "
                  << testSensor.getUnit()
                  << " | Status: "
                  << (validator.isValid(testSensor) ? "VALID" : "INVALID")
                  << '\n';

        testSensor.simulateMeasurement();
    }

    return 0;
}
