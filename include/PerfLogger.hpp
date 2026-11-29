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

    size_t totalAllocatedBytes{0};
    long long netMemoryBytes{0};

    double getAverageMs() const
    {
        return callCount > 0 ? (totalTimeMs / static_cast<double>(callCount)) : 0.0;
    }

    double getAverageAllocatedKB() const
    {
        return callCount > 0 ? (static_cast<double>(totalAllocatedBytes) / 1024.0 / static_cast<double>(callCount)) : 0.0;
    }

    double getNetMemoryKB() const
    {
        return static_cast<double>(netMemoryBytes) / 1024.0;
    }
};

// Speichert ein einzelnes Ereignis für die Zeitachsen-Ansicht (Chrome Tracing)
struct TraceEvent
{
    std::string name;
    long long startMicroseconds;
    long long durationMicroseconds;
    std::thread::id threadId;
    size_t allocatedBytes{0};
};

class PerfLogger
{
public:
    static PerfLogger &getInstance();

    PerfLogger(const PerfLogger &) = delete;
    PerfLogger &operator=(const PerfLogger &) = delete;

    void record(const std::string &name, long long startUs, long long durationUs,
                size_t allocatedBytes = 0, long long netBytes = 0);

    void printSummary() const;
    bool exportCSV(const std::string &filepath) const;
    bool exportChromeTracingJSON(const std::string &filepath) const;
    void clear();
    long long getCurrentTimestampUs() const;

private:
    PerfLogger();
    ~PerfLogger() = default;

    mutable std::mutex m_mutex;
    std::chrono::steady_clock::time_point m_sessionStart;
    std::unordered_map<std::string, ProfileStat> m_stats;
    std::vector<TraceEvent> m_traceEvents;
};