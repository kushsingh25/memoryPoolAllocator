#include "MemoryPool.h"

MemoryPool::MemoryPool(size_t chunkSize, size_t poolSize)
    : chunkSize(chunkSize), poolSize(poolSize), freeList(nullptr), usedChunks(0), peakUsage(0)
{
    pool = std::malloc(chunkSize * poolSize);
    if (!pool) {
        std::cerr << "Memory allocation failed\n";
        std::exit(1);
    }

    freeList = reinterpret_cast<Node*>(pool);
    Node* current = freeList;
    for (size_t i = 1; i < poolSize; ++i) {
        current->next = reinterpret_cast<Node*>(reinterpret_cast<char*>(pool) + i * chunkSize);
        current = current->next;
    }
    current->next = nullptr;
}

MemoryPool::~MemoryPool() {
    std::free(pool);
}

void* MemoryPool::allocate() {
    if (!freeList) {
        std::cerr << "[MemoryPool] Pool exhausted!\n";
        return nullptr;
    }
    Node* node = freeList;
    freeList = freeList->next;
    usedChunks++;
    if (usedChunks > peakUsage) peakUsage = usedChunks;
    return node;
}

void MemoryPool::deallocate(void* ptr) {
    if (!ptr) return;
    Node* node = reinterpret_cast<Node*>(ptr);
    node->next = freeList;
    freeList = node;
    if (usedChunks > 0) usedChunks--;
}
