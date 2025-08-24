#ifndef MEMORYPOOL_H
#define MEMORYPOOL_H

#include <cstddef>
#include <iostream>
#include <cstdlib>
#include <cassert>

class MemoryPool {
private:
    struct Node {
        Node* next;
    };

    Node* freeList;
    void* pool;
    size_t chunkSize;
    size_t poolSize;

    size_t usedChunks;
    size_t peakUsage;

public:
    // Constructor / Destructor
    MemoryPool(size_t chunkSize, size_t poolSize);
    ~MemoryPool();

    // Allocate / Deallocate
    void* allocate();
    void deallocate(void* ptr);

    // Getters for stats
    size_t getUsedChunks() const { return usedChunks; }
    size_t getPeakUsage() const { return peakUsage; }
    float getUsagePercent() const { return (float)usedChunks / poolSize * 100.0f; }
    size_t getChunkSize() const { return chunkSize; }  // FIXED: getter for chunk size
};

// -------------------------
// Global placement new/delete
// Allows: new(pool) Object
// -------------------------
inline void* operator new(size_t size, MemoryPool& pool) {
    assert(size <= pool.getChunkSize() && "Object too large for pool chunk!");
    return pool.allocate();
}

inline void operator delete(void* ptr, MemoryPool& pool) {
    pool.deallocate(ptr);
}

#endif
