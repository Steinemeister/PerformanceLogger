#pragma once

#include "Timer.hpp"

class FrameCounter {
public:
    // updateIntervalSeconds: Wie oft der FPS-Wert neu berechnet wird (Standard: alle 0.5s)
    explicit FrameCounter(double updateIntervalSeconds = 0.5);

    // Muss einmal pro Frame im Render-Loop aufgerufen werden
    void tick();

    // Gibt die geglätteten Frames Per Second zurück
    double getFPS() const;

    // Gibt die Dauer des letzten einzelnen Frames in Millisekunden zurück (wichtig für Physik/Bewegung)
    double getDeltaTimeMs() const;

    // Gibt die Dauer des letzten Frames in Sekunden zurück
    double getDeltaTimeSeconds() const;

private:
    double m_updateInterval;
    double m_currentFPS{0.0};
    double m_deltaTimeSeconds{0.0};
    int m_frameCount{0};

    Timer m_fpsTimer;   // Misst das Intervall für den FPS-Durchschnitt
    Timer m_frameTimer; // Misst die exakte Zeit zwischen zwei Frames
};