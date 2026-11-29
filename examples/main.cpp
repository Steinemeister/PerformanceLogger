#include "Profiling.hpp"
#include <iostream>
#include <thread>

void simulatePhysics()
{
    PROFILE_FUNCTION();
    Timer t;
    while (t.elapsedMilliseconds() < 4.5)
    {
    }
}

void simulateRendering()
{
    PROFILE_FUNCTION();
    Timer t;
    while (t.elapsedMilliseconds() < 8.0)
    {
    }
}

void backgroundWorker()
{
    for (int i = 0; i < 5; ++i)
    {
        PROFILE_SCOPE("WorkerThread::AssetStreaming");
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
}

int main()
{
    std::thread worker(backgroundWorker);

    FrameCounter fpsCounter(0.5);

    for (int frame = 0; frame < 60; ++frame)
    {
        Timer frameLimitTimer;

        {
            PROFILE_SCOPE("MainLoop::Frame");
            simulatePhysics();
            simulateRendering();
        }

        while (frameLimitTimer.elapsedMilliseconds() < 16.666)
        {
        }
        fpsCounter.tick();
    }

    worker.join();

    std::cout << "Finale FPS: " << fpsCounter.getFPS() << "\n";

    // Diese Zeilen werden bei ENABLE_PROFILING=OFF komplett ignoriert
    PROFILE_PRINT_SUMMARY();
    PROFILE_EXPORT_CSV("perf_stats.csv");
    PROFILE_EXPORT_JSON("perf_trace.json");

    return 0;
}