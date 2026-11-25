#pragma once

#include <chrono>
#include <limits>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

// Speichert zusammengefasste Statistiken für einen Messpunkt (z. B. eine Funktion)
struct ProfileStat
{
    size_t callCount{0};
    double totalTimeMs{0.0};
    double minTimeMs{std::numeric_limits<double>::max()};
    double maxTimeMs{0.0};

    double getAverageMs() const
    {
        return callCount > 0 ? (totalTimeMs / static_cast<double>(callCount)) : 0.0;
    }
};

// Speichert ein einzelnes Ereignis für die Zeitachsen-Ansicht (Chrome Tracing)
struct TraceEvent
{
    std::string name;
    long long startMicroseconds;
    long long durationMicroseconds;
    std::thread::id threadId;
};

class PerfLogger
{
public:
    // Singleton-Zugriff (global erreichbar)
    static PerfLogger &getInstance();

    // Kopieren und Verschieben verhindern
    PerfLogger(const PerfLogger &) = delete;
    PerfLogger &operator=(const PerfLogger &) = delete;

    // Zeichnet eine einzelne Messung auf (Thread-sicher)
    void record(const std::string &name, long long startUs, long long durationUs);

    // Gibt eine formatierte Tabelle mit Min/Max/Avg auf der Konsole aus
    void printSummary() const;

    // Exportiert die Statistiken als CSV-Datei (für Excel / Python / etc.)
    bool exportCSV(const std::string &filepath) const;

    // Exportiert die Zeitachse als JSON (für chrome://tracing oder ui.perfetto.dev)
    bool exportChromeTracingJSON(const std::string &filepath) const;

    // Setzt alle gesammelten Daten zurück
    void clear();

    // Hilfsfunktion: Aktueller Zeitstempel in Mikrosekunden seit Programmstart
    long long getCurrentTimestampUs() const;

private:
    PerfLogger();
    ~PerfLogger() = default;

    mutable std::mutex m_mutex;
    std::chrono::steady_clock::time_point m_sessionStart;
    std::unordered_map<std::string, ProfileStat> m_stats;
    std::vector<TraceEvent> m_traceEvents;
};