#pragma once

#include "Timer.hpp"
#include <functional>
#include <string>

class ScopedTimer {
public:
    // Callback-Typ: erhält den Namen der Messung und die Dauer in Millisekunden
    using Callback = std::function<void(const std::string&, double)>;

    // Standard-Konstruktor: gibt das Ergebnis auf der Konsole aus
    explicit ScopedTimer(std::string name);

    // Optionaler Konstruktor: leitet das Ergebnis an eine eigene Funktion weiter
    ScopedTimer(std::string name, Callback callback);

    ~ScopedTimer();

    // Kopieren verbieten, damit der Destruktor nicht mehrfach für dieselbe Messung feuert
    ScopedTimer(const ScopedTimer&) = delete;
    ScopedTimer& operator=(const ScopedTimer&) = delete;

private:
    std::string m_name;
    Timer m_timer;
    Callback m_callback;
};