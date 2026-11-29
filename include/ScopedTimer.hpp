#pragma once

#include "Timer.hpp"
#include <functional>
#include <string>

class ScopedTimer
{
public:
    using Callback = std::function<void(const std::string &, double)>;

    explicit ScopedTimer(std::string name, bool logToGlobal = true);
    ScopedTimer(std::string name, Callback callback);

    ~ScopedTimer();

    ScopedTimer(const ScopedTimer &) = delete;
    ScopedTimer &operator=(const ScopedTimer &) = delete;

private:
    std::string m_name;
    Timer m_timer;
    long long m_startTimestampUs{0};

    size_t m_startAllocatedBytes{0};
    size_t m_startCurrentBytes{0};

    bool m_logToGlobal{true};
    Callback m_callback;
};