#include "ScopedTimer.hpp"
#include "PerfLogger.hpp"
#include <iostream>
#include <utility>
#include <MemoryTracker.hpp>

ScopedTimer::ScopedTimer(std::string name, bool logToGlobal)
    : m_name(std::move(name)), m_timer(true), m_logToGlobal(logToGlobal), m_callback(nullptr)
{
    m_startTimestampUs = PerfLogger::getInstance().getCurrentTimestampUs();

    MemoryStats mem = MemoryTracker::getInstance().getStats();
    m_startAllocatedBytes = mem.totalAllocatedBytes;
    m_startCurrentBytes = mem.currentBytes;
}

ScopedTimer::ScopedTimer(std::string name, Callback callback)
    : m_name(std::move(name)), m_timer(true), m_logToGlobal(false), m_callback(std::move(callback))
{
    m_startTimestampUs = PerfLogger::getInstance().getCurrentTimestampUs();

    MemoryStats mem = MemoryTracker::getInstance().getStats();
    m_startAllocatedBytes = mem.totalAllocatedBytes;
    m_startCurrentBytes = mem.currentBytes;
}

ScopedTimer::~ScopedTimer()
{
    m_timer.stop();
    long long durationUs = m_timer.elapsedMicroseconds();

    MemoryStats endMem = MemoryTracker::getInstance().getStats();
    size_t allocatedInScope = (endMem.totalAllocatedBytes >= m_startAllocatedBytes)
                                  ? (endMem.totalAllocatedBytes - m_startAllocatedBytes)
                                  : 0;
    long long netBytesInScope = static_cast<long long>(endMem.currentBytes) - static_cast<long long>(m_startCurrentBytes);

    if (m_callback)
    {
        m_callback(m_name, static_cast<double>(durationUs) / 1000.0);
    }
    else if (m_logToGlobal)
    {
        PerfLogger::getInstance().record(m_name, m_startTimestampUs, durationUs, allocatedInScope, netBytesInScope);
    }
    else
    {
        std::cout << "[ScopedTimer] " << m_name << ": " << (durationUs / 1000.0) << " ms"
                  << " | Alloc: " << allocatedInScope << " B\n";
    }
}