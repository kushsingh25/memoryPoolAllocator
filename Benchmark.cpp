#include "MemoryPool.h"
#include "SnakeNode.h"
#include <iostream>
#include <chrono>

void runBenchmark() {
    const size_t N = 1000000;
    std::cout << "Running benchmark...\n";

    auto start = std::chrono::high_resolution_clock::now();
    for (size_t i = 0; i < N; ++i) {
        SnakeNode* n = (SnakeNode*)malloc(sizeof(SnakeNode));
        free(n);
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::cout << "malloc/free: " << std::chrono::duration_cast<std::chrono::milliseconds>(end-start).count() << " ms\n";

    start = std::chrono::high_resolution_clock::now();
    for (size_t i = 0; i < N; ++i) {
        SnakeNode* n = new SnakeNode;
        delete n;
    }
    end = std::chrono::high_resolution_clock::now();
    std::cout << "new/delete: " << std::chrono::duration_cast<std::chrono::milliseconds>(end-start).count() << " ms\n";

    MemoryPool pool(sizeof(SnakeNode), N);
    start = std::chrono::high_resolution_clock::now();
    for (size_t i = 0; i < N; ++i) {
        SnakeNode* n = new(pool) SnakeNode;
        pool.deallocate(n);
    }
    end = std::chrono::high_resolution_clock::now();
    std::cout << "MemoryPool: " << std::chrono::duration_cast<std::chrono::milliseconds>(end-start).count() << " ms\n";
}
