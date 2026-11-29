#include "Profiling.hpp"
#include <vector>

void temporaryWork()
{
    PROFILE_FUNCTION();
    // Fordert ~100 KB an, gibt sie am Funktionsende aber sauber wieder frei
    std::vector<int> tempBuffer(25000, 1);
}

std::vector<int *> persistentStorage;

void loadLevelData()
{
    PROFILE_FUNCTION();
    // Fordert ~40 KB an und behält sie im Speicher (Net Mem > 0)
    int *data = new int[10000];
    persistentStorage.push_back(data);
}

int main()
{
    for (int i = 0; i < 3; ++i)
    {
        temporaryWork();
    }

    loadLevelData();

    // Tabelle zeigt:
    // temporaryWork: Avg Alloc ~97.66 KB, Net Mem 0.00 KB
    // loadLevelData: Avg Alloc ~39.06 KB, Net Mem +39.06 KB
    PROFILE_PRINT_SUMMARY();

    // Aufräumen
    for (int *ptr : persistentStorage)
    {
        delete[] ptr;
    }
    persistentStorage.clear();
    persistentStorage.shrink_to_fit();

    // Globaler Leak-Check am Ende: Muss 0 B anzeigen
    PROFILE_CLEAR();
    PROFILE_PRINT_MEMORY();

    return 0;
}