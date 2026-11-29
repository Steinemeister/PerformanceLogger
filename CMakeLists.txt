cmake_minimum_required(VERSION 3.16)
project(PerfLogger VERSION 0.1.0 LANGUAGES CXX)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(PERFLOGGER_IS_MAIN_PROJECT ON)
else()
    set(PERFLOGGER_IS_MAIN_PROJECT OFF)
endif()

option(PERFLOGGER_BUILD_EXAMPLES "Build PerfLogger example application" ${PERFLOGGER_IS_MAIN_PROJECT})

if(NOT DEFINED PERF_PROFILING_MODE)
    set(PERF_PROFILING_MODE "AUTO")
endif()

add_library(PerfLogger STATIC
    src/Timer.cpp
    src/ScopedTimer.cpp
    src/FrameCounter.cpp
    src/PerfLogger.cpp
    src/MemoryTracker.cpp
)

add_library(PerfLogger::PerfLogger ALIAS PerfLogger)

target_compile_features(PerfLogger PUBLIC cxx_std_20)

target_include_directories(PerfLogger PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

if(PERF_PROFILING_MODE STREQUAL "ON")
    target_compile_definitions(PerfLogger PUBLIC ENABLE_PROFILING=1)
elseif(PERF_PROFILING_MODE STREQUAL "OFF")
    target_compile_definitions(PerfLogger PUBLIC ENABLE_PROFILING=0)
endif()

if(PERFLOGGER_BUILD_EXAMPLES)
    add_executable(PerfLoggerExample examples/main.cpp)
    target_link_libraries(PerfLoggerExample PRIVATE PerfLogger::PerfLogger)
endif()
