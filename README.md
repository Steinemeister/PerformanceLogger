# PerfLogger

A lightweight, thread-safe C++20 performance and memory profiling library with zero release overhead, FPS tracking, and export support for CSV and Chrome Tracing (`chrome://tracing` / Perfetto).

## Features

- **High-Precision Timing (`Timer`)**: Monotonic clock (`std::chrono::steady_clock`) with templated unit conversion (seconds, milliseconds, microseconds, nanoseconds).
- **RAII Scope Profiling (`ScopedTimer`)**: Automatic block and function timing plus per-scope memory allocation tracking via `PROFILE_SCOPE` and `PROFILE_FUNCTION`.
- **Global Memory Tracking (`MemoryTracker`)**: Thread-safe tracking of current usage, peak memory usage, total allocations/frees, and automatic memory leak detection via global `new`/`delete` overrides.
- **Render Loop Metrics (`FrameCounter`)**: Smoothed FPS calculation and frame delta-time tracking.
- **Thread-Safe Aggregation (`PerfLogger`)**: Collects call counts, execution times (avg, min, max, total), and memory deltas across multiple threads.
- **Multiple Export Formats**:
  - Formatted console summary tables (Performance & Memory)
  - **CSV** export for spreadsheets and data analysis
  - **Chrome Tracing JSON** export for timeline visualization in `chrome://tracing` or [Perfetto UI](https://perfetto.dev) (including per-slice allocation arguments)
- **Zero-Overhead Release Builds**: Automatically strips out all profiling code and `new`/`delete` overrides when `NDEBUG` is defined, with manual override options via CMake.
- **Single-Header Include**: Just `#include "Profiling.hpp"` to access the entire API.

---

## Integration via CMake (`FetchContent`)

Include `PerfLogger` in any C++20 CMake project using `FetchContent`:

```cmake
cmake_minimum_required(VERSION 3.16)
project(MyApplication LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# Optional: Force profiling ON or OFF regardless of Debug/Release build type
# set(PERF_PROFILING_MODE "ON") # Options: "AUTO" (default), "ON", "OFF"

FetchContent_Declare(
    PerfLogger
    GIT_REPOSITORY https://github.com
    GIT_TAG        main
)
FetchContent_MakeAvailable(PerfLogger)

add_executable(MyApplication src/main.cpp)
target_link_libraries(MyApplication PRIVATE PerfLogger::PerfLogger)
```

---

## Quick Start

Include the umbrella header `Profiling.hpp` and instrument your code using the provided macros:

```cpp
#include "Profiling.hpp"
#include <iostream>
#include <thread>
#include <vector>

void temporaryWork() {
    PROFILE_FUNCTION(); // Tracks execution time AND memory allocated inside this scope
    std::vector<int> tempBuffer(25000, 1); // Allocated and freed automatically
    std::this_thread::sleep_for(std::chrono::milliseconds(5));
}

void renderScene() {
    PROFILE_SCOPE("Render::DrawScene");
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
}

int main() {
    PROFILE_FRAME_COUNTER(fpsCounter, 0.5); // Update FPS every 0.5 seconds

    for (int frame = 0; frame < 60; ++frame) {
        {
            PROFILE_SCOPE("MainLoop::Frame");
            temporaryWork();
            renderScene();
        }
        PROFILE_FRAME_TICK(fpsCounter);
    }

#if ENABLE_PROFILING
    std::cout << "Final FPS: " << PROFILE_GET_FPS(fpsCounter) << "\n";
#endif

    // Print performance & per-scope memory table
    PROFILE_PRINT_SUMMARY();

    // Export data for external analysis
    PROFILE_EXPORT_CSV("perf_stats.csv");
    PROFILE_EXPORT_JSON("perf_trace.json");

    // Free internal logger buffers before final leak check
    PROFILE_CLEAR();

    // Print global memory statistics and check for memory leaks
    PROFILE_PRINT_MEMORY();

    return 0;
}
```

### Example Console Output

```text
======================================== PERFORMANCE SUMMARY ========================================
Measurement Point           Calls   Avg (ms)   Min (ms)   Max (ms)  Total (ms) Avg Alloc(KB)  Net Mem(KB)
---------------------------------------------------------------------------------------------------------
Render::DrawScene              60     10.120     10.015     10.450     607.200          0.00         0.00
temporaryWork                  60      5.150      5.020      5.410     309.000         97.66         0.00
MainLoop::Frame                60     15.310     15.080     15.890     918.600         97.66         0.00
=====================================================================================================

====================== MEMORY SUMMARY =======================
Current Usage:    0 B (0 B)
Peak Usage:       98.12 KB
Total Allocated:  5.72 MB (64 allocs)
Total Freed:      5.72 MB (64 frees)
=============================================================
```

*(Note: If `Current Usage` is greater than `0 B` when `PROFILE_PRINT_MEMORY()` is called, a `[WARNING] Potential memory leak detected` message is printed automatically.)*

---

## Macro Reference

| Macro | Description |
| :--- | :--- |
| `PROFILE_FUNCTION()` | Measures execution time and memory allocations of the enclosing function. |
| `PROFILE_SCOPE(name)` | Measures execution time and memory allocations of the enclosing block with a custom name. |
| `PROFILE_FRAME_COUNTER(var, interval)` | Creates a `FrameCounter` updating every `interval` seconds. |
| `PROFILE_FRAME_TICK(var)` | Advances the frame counter by one frame. |
| `PROFILE_GET_FPS(var)` | Returns the current smoothed FPS (`0.0` when profiling is disabled). |
| `PROFILE_PRINT_SUMMARY()` | Prints the performance and per-scope memory summary table to `stdout`. |
| `PROFILE_PRINT_MEMORY()` | Prints global memory usage, peak memory, and potential leak warnings. |
| `PROFILE_RESET_MEMORY()` | Resets global memory tracking counters. |
| `PROFILE_EXPORT_CSV(filepath)` | Exports aggregated timing and memory stats to a CSV file. |
| `PROFILE_EXPORT_JSON(filepath)` | Exports timeline events in Chrome Tracing JSON format. |
| `PROFILE_CLEAR()` | Clears all recorded trace events and frees internal logger memory. |

---

## Build Configuration

Control profiling behavior via `PERF_PROFILING_MODE` in CMake before `FetchContent_MakeAvailable(PerfLogger)`:

| `PERF_PROFILING_MODE` | Behavior |
| :--- | :--- |
| `"AUTO"` *(Default)* | Enabled in `Debug` builds; completely compiled out (`((void)0)`) when `NDEBUG` is defined (`Release`). |
| `"ON"` | Always enabled, even in `Release` builds (useful for benchmarking optimized code). |
| `"OFF"` | Always disabled across all build types (zero runtime overhead). |

---

## Visualizing Traces

1. Run your instrumented application with `PROFILE_EXPORT_JSON("perf_trace.json")`.
2. Open [ui.perfetto.dev](https://perfetto.dev) or navigate to `chrome://tracing` in Google Chrome / Microsoft Edge.
3. Click **Open trace file** / **Load** and select `perf_trace.json` to inspect nested function calls, multi-threaded execution timelines, and per-slice memory allocations.
