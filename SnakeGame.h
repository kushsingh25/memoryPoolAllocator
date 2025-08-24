#ifndef SNAKEGAME_H
#define SNAKEGAME_H

#include "MemoryPool.h"
#include "SnakeNode.h"

class SnakeGame {
private:
    static const int width = 20;
    static const int height = 20;
    SnakeNode* head;
    SnakeNode* food;
    MemoryPool& pool;
    int dirX, dirY;
    bool gameOver;

    void spawnFood();
    void moveSnake();
    bool checkCollision(int x, int y);

public:
    SnakeGame(MemoryPool& pool);
    void run();
};

#endif
