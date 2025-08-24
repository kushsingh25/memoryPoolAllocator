#include "SnakeGame.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <new> // placement new

#ifdef _WIN32
#include <conio.h>
void clearScreen() { system("cls"); }
#else
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>
void clearScreen() { std::cout << "\033[2J\033[H"; }

int _kbhit() {
    static const int STDIN = 0;
    static bool initialized = false;
    if (!initialized) {
        termios term;
        tcgetattr(STDIN, &term);
        term.c_lflag &= ~ICANON;
        term.c_lflag &= ~ECHO;
        tcsetattr(STDIN, TCSANOW, &term);
        setbuf(stdin, nullptr);
        initialized = true;
    }
    int bytesWaiting;
    ioctl(STDIN, FIONREAD, &bytesWaiting);
    return bytesWaiting;
}

int _getch() { return getchar(); }
#endif

SnakeGame::SnakeGame(MemoryPool& poolRef)
    : pool(poolRef), head(nullptr), food(nullptr), dirX(1), dirY(0), gameOver(false)
{
    srand(static_cast<unsigned>(time(nullptr)));
    head = new(pool) SnakeNode;
    head->x = width/2;
    head->y = height/2;
    head->next = nullptr;
    spawnFood();
}

void SnakeGame::spawnFood() {
    food = new(pool) SnakeNode;
    do {
        food->x = rand() % width;
        food->y = rand() % height;
    } while (checkCollision(food->x, food->y));
    food->next = nullptr;
}

bool SnakeGame::checkCollision(int x, int y) {
    SnakeNode* node = head;
    while (node) {
        if (node->x == x && node->y == y) return true;
        node = node->next;
    }
    return false;
}

void SnakeGame::moveSnake() {
    int newX = head->x + dirX;
    int newY = head->y + dirY;

    if (newX < 0 || newX >= width || newY < 0 || newY >= height || checkCollision(newX, newY)) {
        gameOver = true;
        return;
    }

    SnakeNode* newHead = new(pool) SnakeNode;
    newHead->x = newX;
    newHead->y = newY;
    newHead->next = head;
    head = newHead;

    if (newX == food->x && newY == food->y) {
        spawnFood();
    } else {
        SnakeNode* node = head;
        while (node->next && node->next->next) node = node->next;
        pool.deallocate(node->next);
        node->next = nullptr;
    }
}

void SnakeGame::run() {
    while (!gameOver) {
        if (_kbhit()) {
            char ch = _getch();
            switch (ch) {
                case 'w': if (dirY != 1) { dirX = 0; dirY = -1; } break;
                case 's': if (dirY != -1) { dirX = 0; dirY = 1; } break;
                case 'a': if (dirX != 1) { dirX = -1; dirY = 0; } break;
                case 'd': if (dirX != -1) { dirX = 1; dirY = 0; } break;
            }
        }

        moveSnake();

        clearScreen();
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                if (head->x == x && head->y == y) std::cout << "O";
                else if (food->x == x && food->y == y) std::cout << "*";
                else {
                    bool printed = false;
                    SnakeNode* node = head->next;
                    while (node) {
                        if (node->x == x && node->y == y) { std::cout << "o"; printed = true; break; }
                        node = node->next;
                    }
                    if (!printed) std::cout << ".";
                }
            }
            std::cout << "\n";
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    std::cout << "Game Over!\n";
}
