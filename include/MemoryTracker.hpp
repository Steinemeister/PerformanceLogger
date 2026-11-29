#pragma once

#include <atomic>
#include <cstddef>

struct MemoryStats
{
    size_t currentBytes{0};
    size_t peakBytes{0};
    size_t totalAllocatedBytes{0};
    size_t totalFreedBytes{0};
    size_t allocationCount{0};
    size_t freeCount{0};
};

class MemoryTracker
{
public:
    static MemoryTracker &getInstance();

    void recordAllocation(size_t size);
    void recordFree(size_t size);

    MemoryStats getStats() const;
    void printSummary() const;
    void reset();

private:
    MemoryTracker() = default;
    ~MemoryTracker() = default;

    std::atomic<size_t> m_currentBytes{0};
    std::atomic<size_t> m_peakBytes{0};
    std::atomic<size_t> m_totalAllocatedBytes{0};
    std::atomic<size_t> m_totalFreedBytes{0};
    std::atomic<size_t> m_allocationCount{0};
    std::atomic<size_t> m_freeCount{0};
};