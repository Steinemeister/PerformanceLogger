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

void PerfLogger::record(const std::string &name, long long startUs, long long durationUs,
                        size_t allocatedBytes, long long netBytes)
{
    std::lock_guard<std::mutex> lock(m_mutex);

    double durationMs = static_cast<double>(durationUs) / 1000.0;

    auto &stat = m_stats[name];
    stat.callCount++;
    stat.totalTimeMs += durationMs;
    stat.minTimeMs = std::min(stat.minTimeMs, durationMs);
    stat.maxTimeMs = std::max(stat.maxTimeMs, durationMs);
    stat.totalAllocatedBytes += allocatedBytes;
    stat.netMemoryBytes += netBytes;

    m_traceEvents.push_back({name, startUs, durationUs, std::this_thread::get_id(), allocatedBytes});
}

void PerfLogger::printSummary() const
{
    std::lock_guard<std::mutex> lock(m_mutex);

    std::cout << "\n======================================== PERFORMANCE SUMMARY ========================================\n";
    std::cout << std::left << std::setw(26) << "Measurement Point"
              << std::right << std::setw(7) << "Calls"
              << std::setw(11) << "Avg (ms)"
              << std::setw(11) << "Min (ms)"
              << std::setw(11) << "Max (ms)"
              << std::setw(12) << "Total (ms)"
              << std::setw(14) << "Avg Alloc(KB)"
              << std::setw(13) << "Net Mem(KB)" << "\n";
    std::cout << std::string(105, '-') << "\n";

    std::cout << std::fixed << std::setprecision(3);
    for (const auto &[name, stat] : m_stats)
    {
        std::cout << std::left << std::setw(26) << name
                  << std::right << std::setw(7) << stat.callCount
                  << std::setw(11) << stat.getAverageMs()
                  << std::setw(11) << stat.minTimeMs
                  << std::setw(11) << stat.maxTimeMs
                  << std::setw(12) << stat.totalTimeMs
                  << std::setprecision(2)
                  << std::setw(14) << stat.getAverageAllocatedKB()
                  << std::setw(13) << stat.getNetMemoryKB()
                  << std::setprecision(3) << "\n";
    }
    std::cout << "=====================================================================================================\n\n";
}

bool PerfLogger::exportCSV(const std::string &filepath) const
{
    std::lock_guard<std::mutex> lock(m_mutex);

    std::ofstream file(filepath);
    if (!file.is_open())
        return false;

    file << "Name,Calls,Average_ms,Min_ms,Max_ms,Total_ms,AvgAlloc_KB,NetMem_KB\n";
    file << std::fixed << std::setprecision(4);

    for (const auto &[name, stat] : m_stats)
    {
        file << "\"" << name << "\","
             << stat.callCount << ","
             << stat.getAverageMs() << ","
             << stat.minTimeMs << ","
             << stat.maxTimeMs << ","
             << stat.totalTimeMs << ","
             << stat.getAverageAllocatedKB() << ","
             << stat.getNetMemoryKB() << "\n";
    }
    return true;
}

bool PerfLogger::exportChromeTracingJSON(const std::string &filepath) const
{
    std::lock_guard<std::mutex> lock(m_mutex);

    std::ofstream file(filepath);
    if (!file.is_open())
        return false;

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
             << "\"ts\":" << ev.startMicroseconds << ","
             << "\"args\":{\"allocated_bytes\":" << ev.allocatedBytes << "}"
             << "}";
    }

    file << "\n]}\n";
    return true;
}

void PerfLogger::clear()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::unordered_map<std::string, ProfileStat>().swap(m_stats);
    std::vector<TraceEvent>().swap(m_traceEvents);
}