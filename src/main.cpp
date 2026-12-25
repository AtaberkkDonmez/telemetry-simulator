
#include <iostream>
#include <iomanip>
#include <vector>
#include <fstream>
#include <stdexcept>

#include "Config.h"
#include "Sensor.h"
#include "DataValidator.h"
#include "DataLogger.h"

int main() {
    
    std::ifstream configFile("config.txt");

    if (!configFile.is_open()) {
        std::cerr << "Error: Could not open config.txt\n";
        return 1;
    }

    Config config;
    std::vector<Sensor> sensors;

    try {
        config = loadConfig(configFile);

        // The Sensor constructor rejects limits that make no sense.
        sensors.emplace_back(
            "Temperature", "Celsius", 24.5, -0.3, 0.3,
            config.temperature.min, config.temperature.max
        );

        sensors.emplace_back(
            "Speed", "km/h", 80.0, -2.0, 2.0,
            config.speed.min, config.speed.max
        );

        sensors.emplace_back(
            "Altitude", "m", 120.0, -1.0, 1.0,
            config.altitude.min, config.altitude.max
        );
    }
    catch (const std::invalid_argument& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    const int simulationSteps = config.simulationSteps;

    std::cout << "Simulation steps: " << simulationSteps << '\n';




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
