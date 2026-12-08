#include <atomic>
#include <chrono>
#include <csignal>
#include <iostream>
#include <string>
#include <thread>

#include "../include/queue.hpp"

std::atomic<bool> g_stop{false};
void onSigint(int) { g_stop = true; }

int main() {
    std::signal(SIGINT, onSigint);

    Queue<char> frames(4);
    frames.push('|');
    frames.push('/');
    frames.push('-');
    frames.push('\\');

    const int total     = 100;
    const int barWidth  = 30;

    for (int i = 0; i <= total && !g_stop; ++i) {
        char spin = frames.pop();
        frames.push(spin);
        int filled = barWidth * i / total;

        std::cout << "\r[";
        for (int k = 0; k < barWidth; ++k)
            std::cout << (k < filled ? '#' : ' ');
        std::cout << "] " << i << "% " << spin
                  << std::flush;

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    if (g_stop)
        std::cout << "\nInterrupted by user.\n";
    else
        std::cout << "\r[" << std::string(barWidth, '#')
                  << "] 100% Done!      \n";
    return 0;
}