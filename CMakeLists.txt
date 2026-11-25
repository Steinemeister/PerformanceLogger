cmake_minimum_required(VERSION 3.16)
project(PerfLogger VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(PERF_PROFILING_MODE "OFF")

# Header-Verzeichnis einbinden
include_directories(include)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "src/*.cpp")

# Ausführbare Datei erstellen
add_executable(PerfLogger ${SOURCES})

if(PERF_PROFILING_MODE STREQUAL "ON")
    target_compile_definitions(PerfLogger PRIVATE ENABLE_PROFILING=1)
elseif(PERF_PROFILING_MODE STREQUAL "OFF")
    target_compile_definitions(PerfLogger PRIVATE ENABLE_PROFILING=0)
endif()
