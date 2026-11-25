cmake_minimum_required(VERSION 3.16)
project(PerfLogger VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Header-Verzeichnis einbinden
include_directories(include)

# Ausführbare Datei erstellen
add_executable(PerfLogger src/main.cpp)