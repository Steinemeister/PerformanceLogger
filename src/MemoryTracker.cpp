#include "MemoryTracker.hpp"
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <new>
#include <sstream>

#ifndef ENABLE_PROFILING
#ifdef NDEBUG
#define ENABLE_PROFILING 0
#else
#define ENABLE_PROFILING 1
#endif
#endif

// Verhindert Endlosschleifen, falls innerhalb des Trackers selbst Speicher angefordert wird
static thread_local bool s_inTracker = false;

MemoryTracker &MemoryTracker::getInstance()
{
    static MemoryTracker instance;
    return instance;
}

void MemoryTracker::recordAllocation(size_t size)
{
    size_t current = m_currentBytes.fetch_add(size, std::memory_order_relaxed) + size;
    m_totalAllocatedBytes.fetch_add(size, std::memory_order_relaxed);
    m_allocationCount.fetch_add(1, std::memory_order_relaxed);

    // Peak-Wert atomar aktualisieren
    size_t peak = m_peakBytes.load(std::memory_order_relaxed);
    while (current > peak && !m_peakBytes.compare_exchange_weak(peak, current, std::memory_order_relaxed))
    {
    }
}

void MemoryTracker::recordFree(size_t size)
{
    m_currentBytes.fetch_sub(size, std::memory_order_relaxed);
    m_totalFreedBytes.fetch_add(size, std::memory_order_relaxed);
    m_freeCount.fetch_add(1, std::memory_order_relaxed);
}

MemoryStats MemoryTracker::getStats() const
{
    return {
        m_currentBytes.load(std::memory_order_relaxed),
        m_peakBytes.load(std::memory_order_relaxed),
        m_totalAllocatedBytes.load(std::memory_order_relaxed),
        m_totalFreedBytes.load(std::memory_order_relaxed),
        m_allocationCount.load(std::memory_order_relaxed),
        m_freeCount.load(std::memory_order_relaxed)};
}

// Hilfsfunktion zur lesbaren Formatierung (B, KB, MB)
static std::string formatBytes(size_t bytes)
{
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    if (bytes >= 1024 * 1024)
    {
        oss << (static_cast<double>(bytes) / (1024.0 * 1024.0)) << " MB";
    }
    else if (bytes >= 1024)
    {
        oss << (static_cast<double>(bytes) / 1024.0) << " KB";
    }
    else
    {
        oss << bytes << " B";
    }
    return oss.str();
}

void MemoryTracker::printSummary() const
{
    s_inTracker = true; // Eigene String-Allokationen bei der Ausgabe nicht mitzählen
    MemoryStats stats = getStats();

    std::cout << "\n====================== MEMORY SUMMARY =======================\n";
    std::cout << "Current Usage:    " << formatBytes(stats.currentBytes) << " (" << stats.currentBytes << " B)\n";
    std::cout << "Peak Usage:       " << formatBytes(stats.peakBytes) << "\n";
    std::cout << "Total Allocated:  " << formatBytes(stats.totalAllocatedBytes) << " (" << stats.allocationCount << " allocs)\n";
    std::cout << "Total Freed:      " << formatBytes(stats.totalFreedBytes) << " (" << stats.freeCount << " frees)\n";

    if (stats.currentBytes > 0)
    {
        std::cout << "[WARNING] Potential memory leak detected: " << stats.currentBytes << " bytes still allocated!\n";
    }
    std::cout << "=============================================================\n\n";
    s_inTracker = false;
}

void MemoryTracker::reset()
{
    m_currentBytes = 0;
    m_peakBytes = 0;
    m_totalAllocatedBytes = 0;
    m_totalFreedBytes = 0;
    m_allocationCount = 0;
    m_freeCount = 0;
}

// Globale Operatoren nur überladen, wenn Profiling aktiv ist!
#if ENABLE_PROFILING

// 16-Byte Header sorgt für perfektes Memory-Alignment (wichtig für SIMD / double / etc.)
struct AllocationHeader
{
    size_t size;
    size_t padding;
};

void *operator new(size_t size)
{
    if (size == 0)
        size = 1;

    // Platz für unseren Header + die angeforderten Bytes reservieren
    size_t totalSize = sizeof(AllocationHeader) + size;
    void *rawPtr = std::malloc(totalSize);
    if (!rawPtr)
        throw std::bad_alloc();

    // Größe im Header speichern
    auto *header = static_cast<AllocationHeader *>(rawPtr);
    header->size = size;

    if (!s_inTracker)
    {
        s_inTracker = true;
        MemoryTracker::getInstance().recordAllocation(size);
        s_inTracker = false;
    }

    // Zeiger direkt HINTER dem Header an das Programm zurückgeben
    return header + 1;
}

void *operator new[](size_t size)
{
    return ::operator new(size);
}

void operator delete(void *ptr) noexcept
{
    if (!ptr)
        return;

    // Header direkt VOR dem Zeiger wieder auslesen
    auto *header = static_cast<AllocationHeader *>(ptr) - 1;
    size_t size = header->size;

    if (!s_inTracker)
    {
        s_inTracker = true;
        MemoryTracker::getInstance().recordFree(size);
        s_inTracker = false;
    }

    std::free(header);
}

void operator delete(void *ptr, size_t) noexcept
{
    ::operator delete(ptr);
}

void operator delete[](void *ptr) noexcept
{
    ::operator delete(ptr);
}

void operator delete[](void *ptr, size_t) noexcept
{
    ::operator delete(ptr);
}

#endif