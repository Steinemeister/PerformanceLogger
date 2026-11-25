#include "PerfLogger.hpp"
#include <thread>

int main() {
    {
        ScopedTimer timer("Test-Schlaf");
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    return 0;
}