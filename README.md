# PerfLogger

A lightweight, thread-safe C++20 performance profiling and benchmarking library with zero release overhead, FPS tracking, and export support for CSV and Chrome Tracing (`chrome://tracing` / Perfetto).

## Features

- **High-Precision Timing (`Timer`)**: Monotonic clock (`std::chrono::steady_clock`) with templated unit conversion (seconds, milliseconds, microseconds, nanoseconds).
- **RAII Scope Profiling (`ScopedTimer`)**: Automatic block and function timing via `PROFILE_SCOPE` and `PROFILE_FUNCTION` macros.
- **Render Loop Metrics (`FrameCounter`)**: Smoothed FPS calculation and frame delta-time tracking.
- **Thread-Safe Aggregation (`PerfLogger`)**: Collects call counts, average, min, max, and total execution times across multiple threads.
- **Multiple Export Formats**:
  - Formatted console summary table
  - **CSV** export for spreadsheets and data analysis
  - **Chrome Tracing JSON** export for timeline visualization in `chrome://tracing` or [Perfetto UI](https://perfetto.dev)
- **Zero-Overhead Release Builds**: Automatically strips out all profiling calls when `NDEBUG` is defined, with manual override options via CMake.
- **Single-Header Include**: Just `#include "Profiling.hpp"` to access the entire API.

---

## Integration via CMake (`FetchContent`)

You can easily include `PerfLogger` in any C++20 CMake project using `FetchContent`:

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

void updatePhysics() {
    PROFILE_FUNCTION(); // Automatically uses the function name
    std::this_thread::sleep_for(std::chrono::milliseconds(5));
}

void renderScene() {
    PROFILE_SCOPE("Render::DrawScene"); // Custom scope name
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
}

int main() {
    PROFILE_FRAME_COUNTER(fpsCounter, 0.5); // Update FPS every 0.5 seconds

    for (int frame = 0; frame < 60; ++frame) {
        {
            PROFILE_SCOPE("MainLoop::Frame");
            updatePhysics();
            renderScene();
        }
        PROFILE_FRAME_TICK(fpsCounter);
    }

#if ENABLE_PROFILING
    std::cout << "Final FPS: " << PROFILE_GET_FPS(fpsCounter) << "\n";
#endif

    // Print summary table to console
    PROFILE_PRINT_SUMMARY();

    // Export data for external analysis
    PROFILE_EXPORT_CSV("perf_stats.csv");
    PROFILE_EXPORT_JSON("perf_trace.json");

    return 0;
}
```

### Example Console Output

```text
==================== PERFORMANCE SUMMARY ====================
Measurement Point              Calls    Avg (ms)    Min (ms)    Max (ms)  Total (ms)
------------------------------------------------------------------------------------
Render::DrawScene                 60      10.120      10.015      10.450     607.200
updatePhysics                     60       5.080       5.010       5.310     304.800
MainLoop::Frame                   60      15.230      15.050      15.780     913.800
=============================================================
```

---

## Build Configuration

Control profiling behavior via `PERF_PROFILING_MODE` in CMake before `FetchContent_MakeAvailable(PerfLogger)`:

| `PERF_PROFILING_MODE` | Behavior |
| :--- | :--- |
| `"AUTO"` *(Default)* | Enabled in `Debug` builds; completely compiled out (`((void)0)`) when `NDEBUG` is defined (`Release`). |
| `"ON"` | Always enabled, even in `Release` builds (useful for benchmarking optimized code). |
| `"OFF"` | Always disabled across all build types. |

---

## Visualizing Traces

1. Run your instrumented application with `PROFILE_EXPORT_JSON("perf_trace.json")`.
2. Open [ui.perfetto.dev](https://perfetto.dev) or navigate to `chrome://tracing` in Google Chrome / Microsoft Edge.
3. Click **Open trace file** / **Load** and select `perf_trace.json` to inspect nested function calls and multi-threaded execution timelines.
