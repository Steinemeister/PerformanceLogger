#include "Timer.hpp"

Timer::Timer(bool autoStart) {
    if (autoStart) {
        start();
    }
}

void Timer::start() {
    m_startTime = Clock::now();
    m_isRunning = true;
}

void Timer::stop() {
    if (m_isRunning) {
        m_endTime = Clock::now();
        m_isRunning = false;
    }
}

bool Timer::isRunning() const {
    return m_isRunning;
}

double Timer::elapsedSeconds() const {
    return elapsed<std::chrono::seconds>();
}

double Timer::elapsedMilliseconds() const {
    return elapsed<std::chrono::milliseconds>();
}

double Timer::elapsedMicroseconds() const {
    return elapsed<std::chrono::microseconds>();
}

long long Timer::elapsedNanoseconds() const {
    return elapsed<std::chrono::nanoseconds, long long>();
}