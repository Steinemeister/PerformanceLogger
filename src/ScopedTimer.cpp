#include "ScopedTimer.hpp"
#include "PerfLogger.hpp"
#include <iostream>
#include <utility>

ScopedTimer::ScopedTimer(std::string name, bool logToGlobal)
    : m_name(std::move(name)), m_timer(true), m_logToGlobal(logToGlobal), m_callback(nullptr)
{
    m_startTimestampUs = PerfLogger::getInstance().getCurrentTimestampUs();
}

ScopedTimer::ScopedTimer(std::string name, Callback callback)
    : m_name(std::move(name)), m_timer(true), m_logToGlobal(false), m_callback(std::move(callback))
{
    m_startTimestampUs = PerfLogger::getInstance().getCurrentTimestampUs();
}

ScopedTimer::~ScopedTimer()
{
    m_timer.stop();
    long long durationUs = m_timer.elapsedMicroseconds();

    if (m_callback)
    {
        m_callback(m_name, static_cast<double>(durationUs) / 1000.0);
    }
    else if (m_logToGlobal)
    {
        PerfLogger::getInstance().record(m_name, m_startTimestampUs, durationUs);
    }
    else
    {
        std::cout << "[ScopedTimer] " << m_name << ": " << (durationUs / 1000.0) << " ms\n";
    }
}