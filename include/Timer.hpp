#pragma once

#include <chrono>

class Timer {
public:
    using Clock = std::chrono::steady_clock;
    using TimePoint = std::chrono::time_point<Clock>;

    explicit Timer(bool autoStart = true);

    void start();
    void stop();
    bool isRunning() const;

    // Templates MÜSSEN im Header implementiert werden
    template <typename DurationType = std::chrono::milliseconds, typename ReturnType = double>
    ReturnType elapsed() const {
        TimePoint endPoint = m_isRunning ? Clock::now() : m_endTime;
        return std::chrono::duration<ReturnType, typename DurationType::period>(endPoint - m_startTime).count();
    }

    // Normale Methoden werden nur deklariert
    double elapsedSeconds() const;
    double elapsedMilliseconds() const;
    double elapsedMicroseconds() const;
    long long elapsedNanoseconds() const;

private:
    TimePoint m_startTime{};
    TimePoint m_endTime{};
    bool m_isRunning{false};
};