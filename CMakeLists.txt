
cmake_minimum_required(VERSION 3.20)

project(TelemetrySimulator
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Code shared by the application and the tests.
add_library(telemetry_core STATIC
    src/Config.cpp
    src/Sensor.cpp
    src/DataValidator.cpp
    src/DataLogger.cpp
)

# PUBLIC: everything that links the library gets these settings too.
target_include_directories(telemetry_core PUBLIC include)

if(MSVC)
    target_compile_options(telemetry_core PUBLIC /W4)
else()
    target_compile_options(telemetry_core PUBLIC
        -Wall -Wextra -pedantic
    )
endif()

add_executable(telemetry src/main.cpp)
target_link_libraries(telemetry PRIVATE telemetry_core)

enable_testing()

add_executable(test_validator tests/test_validator.cpp)
target_link_libraries(test_validator PRIVATE telemetry_core)
add_test(NAME DataValidatorTest COMMAND test_validator)

add_executable(test_logger tests/test_logger.cpp)
target_link_libraries(test_logger PRIVATE telemetry_core)
add_test(NAME DataLoggerTest COMMAND test_logger)

add_executable(test_config tests/test_config.cpp)
target_link_libraries(test_config PRIVATE telemetry_core)
add_test(NAME ConfigTest COMMAND test_config)
