
cmake_minimum_required(VERSION 3.20)

project(TelemetrySimulator
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(telemetry
    src/main.cpp
    src/Config.cpp
    src/Sensor.cpp
    src/DataValidator.cpp
    src/DataLogger.cpp
)

target_include_directories(telemetry PRIVATE include)

if(MSVC)
    target_compile_options(telemetry PRIVATE /W4)
else()
    target_compile_options(telemetry PRIVATE
        -Wall -Wextra -pedantic
    )
endif()

add_executable(test_validator
    tests/test_validator.cpp
    src/Sensor.cpp
    src/DataValidator.cpp
)

add_executable(test_logger
    tests/test_logger.cpp
    src/Sensor.cpp
    src/DataLogger.cpp
)

target_include_directories(test_logger PRIVATE include)

if(MSVC)
    target_compile_options(test_logger PRIVATE /W4)
else()
    target_compile_options(test_logger PRIVATE
        -Wall -Wextra -pedantic
    )
endif()


target_include_directories(test_validator PRIVATE include)

if(MSVC)
    target_compile_options(test_validator PRIVATE /W4)
else()
    target_compile_options(test_validator PRIVATE
        -Wall -Wextra -pedantic
    )
endif()


add_executable(test_config
    tests/test_config.cpp
    src/Config.cpp
)

target_include_directories(test_config PRIVATE include)

if(MSVC)
    target_compile_options(test_config PRIVATE /W4)
else()
    target_compile_options(test_config PRIVATE
        -Wall -Wextra -pedantic
    )
endif()

enable_testing()

add_test(
    NAME ConfigTest
    COMMAND test_config
)

add_test(
    NAME DataValidatorTest
    COMMAND test_validator
)

add_test(
    NAME DataLoggerTest
    COMMAND test_logger
)

