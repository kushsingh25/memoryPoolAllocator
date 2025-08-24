#include "MemoryPool.h"
#include "SnakeGame.h"
#include "Benchmark.h"
#include <iostream>

int main() {
    std::cout << "1. Run Benchmark\n2. Play Snake Game\nChoose: ";
    int choice;
    std::cin >> choice;

    if (choice == 1) {
        runBenchmark();
    } else if (choice == 2) {
        const size_t poolSize = 1000;
        MemoryPool pool(sizeof(SnakeNode), poolSize);
        SnakeGame game(pool);
        game.run();
    } else {
        std::cout << "Invalid choice\n";
    }
    return 0;
}
