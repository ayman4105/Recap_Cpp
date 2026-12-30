cmake_minimum_required(VERSION 3.16)

project(TelemetryLoggingSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(telemetry
    main.cpp
    src/LogMessage.cpp
    src/sinks/ConsoleSinkImpl.cpp
    src/sinks/FileSinkImpl.cpp
    src/LogManager.cpp
)

target_include_directories(telemetry PRIVATE
    include
    include/sinks
)

target_compile_options(telemetry PRIVATE
    -Wall
    -Wextra
)