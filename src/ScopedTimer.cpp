#include "ScopedTimer.hpp"
#include <iostream>
#include <utility>

ScopedTimer::ScopedTimer(std::string name)
    : m_name(std::move(name)), m_timer(true), m_callback(nullptr) {}

ScopedTimer::ScopedTimer(std::string name, Callback callback)
    : m_name(std::move(name)), m_timer(true), m_callback(std::move(callback)) {}

ScopedTimer::~ScopedTimer() {
    m_timer.stop();
    double durationMs = m_timer.elapsedMilliseconds();

    if (m_callback) {
        m_callback(m_name, durationMs);
    } else {
        std::cout << "[ScopedTimer] " << m_name << ": " << durationMs << " ms\n";
    }
}