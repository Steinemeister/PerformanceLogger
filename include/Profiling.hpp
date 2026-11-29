#pragma once

// Alle Komponenten des Performance-Loggers gebündelt einbinden
#include "Timer.hpp"
#include "ScopedTimer.hpp"
#include "FrameCounter.hpp"
#include "PerfLogger.hpp"
#include "MemoryTracker.hpp"

// Standardmäßig aktiviert, falls nicht über CMake anders definiert
#ifndef ENABLE_PROFILING
#ifdef NDEBUG
#define ENABLE_PROFILING 0
#else
#define ENABLE_PROFILING 1
#endif
#endif

// Hilfsmakros für eindeutige Variablennamen pro Zeile
#define PROFILING_CONCAT_IMPL(x, y) x##y
#define PROFILING_CONCAT(x, y) PROFILING_CONCAT_IMPL(x, y)

#if ENABLE_PROFILING
#define PROFILE_SCOPE(name) \
    ScopedTimer PROFILING_CONCAT(perfTimer_, __LINE__)(name)

#define PROFILE_FUNCTION() \
    PROFILE_SCOPE(__FUNCTION__)

#define PROFILE_PRINT_SUMMARY() \
    PerfLogger::getInstance().printSummary()

#define PROFILE_EXPORT_CSV(filepath) \
    PerfLogger::getInstance().exportCSV(filepath)

#define PROFILE_EXPORT_JSON(filepath) \
    PerfLogger::getInstance().exportChromeTracingJSON(filepath)

#define PROFILE_CLEAR() \
    PerfLogger::getInstance().clear()

#define PROFILE_FRAME_COUNTER(name, interval) FrameCounter name(interval)
#define PROFILE_FRAME_TICK(counter) counter.tick()
#define PROFILE_GET_FPS(counter) counter.getFPS()
#define PROFILE_GET_DELTA_MS(counter) counter.getDeltaTimeMs()
#define PROFILE_PRINT_MEMORY() MemoryTracker::getInstance().printSummary()
#define PROFILE_RESET_MEMORY() MemoryTracker::getInstance().reset()
#else
#define PROFILE_SCOPE(name) ((void)0)
#define PROFILE_FUNCTION() ((void)0)
#define PROFILE_PRINT_SUMMARY() ((void)0)
#define PROFILE_EXPORT_CSV(filepath) ((void)0)
#define PROFILE_EXPORT_JSON(filepath) ((void)0)
#define PROFILE_CLEAR() ((void)0)
#define PROFILE_FRAME_COUNTER(name, interval) ((void)0)
#define PROFILE_FRAME_TICK(counter) ((void)0)
#define PROFILE_GET_FPS(counter) 0.0
#define PROFILE_GET_DELTA_MS(counter) 0.0
#define PROFILE_PRINT_MEMORY() ((void)0)
#define PROFILE_RESET_MEMORY() ((void)0)
#endif