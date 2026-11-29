#include "PerfLogger.hpp"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

PerfLogger::PerfLogger() : m_sessionStart(std::chrono::steady_clock::now()) {}

PerfLogger &PerfLogger::getInstance()
{
    static PerfLogger instance;
    return instance;
}

long long PerfLogger::getCurrentTimestampUs() const
{
    auto now = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(now - m_sessionStart).count();
}

void PerfLogger::record(const std::string &name, long long startUs, long long durationUs)
{
    // Sperrt den Zugriff für andere Threads, bis diese Funktion endet
    std::lock_guard<std::mutex> lock(m_mutex);

    double durationMs = static_cast<double>(durationUs) / 1000.0;

    // 1. Statistiken aktualisieren
    auto &stat = m_stats[name];
    stat.callCount++;
    stat.totalTimeMs += durationMs;
    stat.minTimeMs = std::min(stat.minTimeMs, durationMs);
    stat.maxTimeMs = std::max(stat.maxTimeMs, durationMs);

    // 2. Einzel-Event für die Zeitachse speichern
    m_traceEvents.push_back({name, startUs, durationUs, std::this_thread::get_id()});
}

void PerfLogger::printSummary() const
{
    std::lock_guard<std::mutex> lock(m_mutex);

    std::cout << "\n==================== PERFORMANCE SUMMARY ====================\n";
    std::cout << std::left << std::setw(28) << "Measurement Point"
              << std::right << std::setw(8) << "Calls"
              << std::setw(12) << "Avg (ms)"
              << std::setw(12) << "Min (ms)"
              << std::setw(12) << "Max (ms)"
              << std::setw(12) << "Total (ms)" << "\n";
    std::cout << std::string(84, '-') << "\n";

    std::cout << std::fixed << std::setprecision(3);
    for (const auto &[name, stat] : m_stats)
    {
        std::cout << std::left << std::setw(28) << name
                  << std::right << std::setw(8) << stat.callCount
                  << std::setw(12) << stat.getAverageMs()
                  << std::setw(12) << stat.minTimeMs
                  << std::setw(12) << stat.maxTimeMs
                  << std::setw(12) << stat.totalTimeMs << "\n";
    }
    std::cout << "=============================================================\n\n";
}

bool PerfLogger::exportCSV(const std::string &filepath) const
{
    std::lock_guard<std::mutex> lock(m_mutex);

    std::ofstream file(filepath);
    if (!file.is_open())
        return false;

    file << "Name,Calls,Average_ms,Min_ms,Max_ms,Total_ms\n";
    file << std::fixed << std::setprecision(4);

    for (const auto &[name, stat] : m_stats)
    {
        file << "\"" << name << "\","
             << stat.callCount << ","
             << stat.getAverageMs() << ","
             << stat.minTimeMs << ","
             << stat.maxTimeMs << ","
             << stat.totalTimeMs << "\n";
    }
    return true;
}

bool PerfLogger::exportChromeTracingJSON(const std::string &filepath) const
{
    std::lock_guard<std::mutex> lock(m_mutex);

    std::ofstream file(filepath);
    if (!file.is_open())
        return false;

    // Kopie erstellen und streng nach Startzeitpunkt (ts) sortieren.
    // Bei gleicher Startzeit kommt das längere Event zuerst (sauberes Nesting).
    std::vector<TraceEvent> sortedEvents = m_traceEvents;
    std::sort(sortedEvents.begin(), sortedEvents.end(), [](const TraceEvent &a, const TraceEvent &b)
              {
        if (a.startMicroseconds != b.startMicroseconds) {
            return a.startMicroseconds < b.startMicroseconds;
        }
        return a.durationMicroseconds > b.durationMicroseconds; });

    file << "{\"otherData\": {},\"traceEvents\":[\n";

    for (size_t i = 0; i < sortedEvents.size(); ++i)
    {
        const auto &ev = sortedEvents[i];

        std::stringstream ss;
        ss << ev.threadId;
        size_t threadHash = std::hash<std::string>{}(ss.str()) % 100000;

        if (i > 0)
            file << ",\n";

        file << "  {"
             << "\"cat\":\"function\","
             << "\"dur\":" << ev.durationMicroseconds << ","
             << "\"name\":\"" << ev.name << "\","
             << "\"ph\":\"X\","
             << "\"pid\":0,"
             << "\"tid\":" << threadHash << ","
             << "\"ts\":" << ev.startMicroseconds
             << "}";
    }

    file << "\n]}\n";
    return true;
}

void PerfLogger::clear()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_stats.clear();
    m_traceEvents.clear();
}