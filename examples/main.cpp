#include "Profiling.hpp"
#include <vector>

int main()
{
    // 1. Saubere Allokation (wird am Scope-Ende automatisch freigegeben)
    {
        std::vector<int> numbers(10000, 42); // Belegt ca. 40 KB
    }
    PROFILE_PRINT_MEMORY();

    // 2. Absichtliches Memory Leak simulieren
    int *leakedData = new int[250]; // 1000 Bytes ohne delete!

    // Am Programmende prüfen, ob alles freigegeben wurde
    PROFILE_PRINT_MEMORY(); // Zeigt Peak ~40 KB, Current 1000 B + [WARNING] Potential memory leak!

    delete[] leakedData; // Aufräumen
    return 0;
}