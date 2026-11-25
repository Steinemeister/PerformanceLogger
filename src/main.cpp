#include "FrameCounter.hpp"
#include "ScopedTimer.hpp"
#include <iostream>
#include <thread>

// Praktisches Makro: Misst automatisch die aktuelle Funktion
#define PROFILE_SCOPE(name) ScopedTimer timer##__LINE__(name)
#define PROFILE_FUNCTION() PROFILE_SCOPE(__FUNCTION__)

void loadAssets()
{
    PROFILE_FUNCTION(); // Misst automatisch die gesamte Funktion "loadAssets"
    std::this_thread::sleep_for(std::chrono::milliseconds(80));
}

int main()
{
    // 1. Test des ScopedTimers
    loadAssets();

    {
        PROFILE_SCOPE("Physik-Berechnung");
        std::this_thread::sleep_for(std::chrono::milliseconds(15));
    }

    // 2. Test des FrameCounters in einem simulierten Render-Loop (~60 FPS)
    std::cout << "\nStarte Render-Loop Simulation...\n";
    FrameCounter fpsCounter(0.5); // FPS alle 0.5 Sekunden aktualisieren

    for (int frame = 0; frame < 900; ++frame)
    {
        Timer targetFrameTimer; // Misst die Zeit für diesen einen Frame

        // 1. Grobes Schlafen für den Großteil der Zeit (spart CPU-Last)
        std::this_thread::sleep_for(std::chrono::milliseconds(10));

        // 2. Exaktes Abwarten bis 16.666 ms (60 FPS) erreicht sind (Busy-Wait)
        while (targetFrameTimer.elapsedMilliseconds() < 16.666)
        {
            // Aktiv warten, bis die exakte Mikrosekunde erreicht ist
        }

        fpsCounter.tick();

        if (frame > 0 && frame % 30 == 0)
        {
            std::cout << "Frame " << frame
                      << " | FPS: " << fpsCounter.getFPS()
                      << " | Frame-Time: " << fpsCounter.getDeltaTimeMs() << " ms\n";
        }
    }

    return 0;
}