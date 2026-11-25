#include "FrameCounter.hpp"

FrameCounter::FrameCounter(double updateIntervalSeconds)
    : m_updateInterval(updateIntervalSeconds), m_fpsTimer(true), m_frameTimer(true) {}

void FrameCounter::tick() {
    // 1. Exakte Zeit für den gerade abgeschlossenen Frame messen
    m_deltaTimeSeconds = m_frameTimer.elapsedSeconds();
    m_frameTimer.start(); // Timer für den nächsten Frame neu starten

    // 2. Frames im aktuellen Zeitfenster zählen
    m_frameCount++;

    double elapsed = m_fpsTimer.elapsedSeconds();
    if (elapsed >= m_updateInterval) {
        m_currentFPS = static_cast<double>(m_frameCount) / elapsed;
        m_frameCount = 0;
        m_fpsTimer.start(); // Intervall-Timer zurücksetzen
    }
}

double FrameCounter::getFPS() const {
    return m_currentFPS;
}

double FrameCounter::getDeltaTimeMs() const {
    return m_deltaTimeSeconds * 1000.0;
}

double FrameCounter::getDeltaTimeSeconds() const {
    return m_deltaTimeSeconds;
}