#include <chrono>
#include <thread>
#include <iostream>

#include "../include/queue.hpp"

const int WIDTH = 20;
const int HEIGHT = 10;

void draw(const Queue<std::pair<int, int>>& q) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) {
                // std::cout << '#';
            } else if (y == q.front().second && x == q.front().first) {
                std::cout << '@';
            // } else if (y == q.back().second && x == q.back().first) {
            //     std::cout << '@';
            } else {
                std::cout << ' ';
            }
        }
        std::cout << std::endl;
    }
}

int main() {
    Queue<std::pair<int, int>> q(100);
    int x0 = 2, y0 = 2, x1 = WIDTH-3, y1 = HEIGHT-3;

    for (int y = y0; y < y1; ++y) {
        q.push(std::make_pair(x0, y));
    }
    for (int x = x0; x < x1; ++x) {
        q.push(std::make_pair(x, y1));
    }
    for (int y = y1; y > y0; --y) {
        q.push(std::make_pair(x1, y));
    }
    for (int x = x1; x > x0; --x) {
        q.push(std::make_pair(x, y0));
    }

    while (true)
    {
        draw(q);
        q.push(q.pop());
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    return 0;
}