#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <csignal>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include "../include/queue.hpp"

namespace {
constexpr double PI = 3.14159265358979323846;
std::atomic<bool> g_stop{false};
void onSigint(int) { g_stop = true; }
} // namespace

int main() {
    std::signal(SIGINT, onSigint);
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    // ─────────── Геометрия «экрана» ───────────
    constexpr int    W  = 64;              // ширина, символов
    constexpr int    H  = 20;              // высота, строк
    constexpr double cx = (W - 1) / 2.0;   // центр по X
    constexpr double cy = (H - 1) / 2.0;   // центр по Y
    constexpr double R  = 7.0;             // вертикальный радиус (строк)
    constexpr double Rx = 2.0 * R;         // горизонтальный радиус — 2:1

    // ─────────── Очередь = «дуга» ───────────
    // Один элемент == 1° закрашенной дуги.
    // getSize() == угловая длина дуги в градусах.
    constexpr int QCAP = 360;
    Queue<int> arcQ(QCAP);
    for (int i = 0; i < 90; ++i) arcQ.push(i);     // старт: 90°

    std::vector<std::string> buf(H, std::string(W, ' '));

    double rotation = 0.0;

    std::cout << "\033[?25l";    // спрятать курсор
    std::cout << "\033[2J";      // очистить экран

    for (int frame = 0; frame < 10000 && !g_stop; ++frame) {

        // ─── 1. Произвольно меняем длину дуги через очередь ───
        int cur = arcQ.getSize();
        if (cur < 40) {
            arcQ.push(cur);                              // слишком коротко — удлиняем
        } else if (cur > 200) {
            arcQ.pop();                                  // слишком длинно — укорачиваем
        } else if (std::rand() & 3) {
            arcQ.push(cur);                              // произвольное добавление
        } else if (!arcQ.isEmpty()) {
            arcQ.pop();                                  // произвольное удаление
        }
        int arcLen = arcQ.getSize();                     // текущая дуга, градусы

        // ─── 2. Очистка кадра ───
        for (auto& row : buf) std::fill(row.begin(), row.end(), ' ');

        // ─── 3. Растеризация кольца ───
        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                double dx = (x - cx) / Rx;               // нормируем к окружности
                double dy = (y - cy) / R;
                double d2 = dx*dx + dy*dy;
                if (d2 < 0.85 || d2 > 1.15) continue;    // не на кольце

                // угол точки — через atan2, что эквивалентно обратным cos/sin
                double theta = std::atan2(dy, dx) * 180.0 / PI;   // [-180, 180]
                double da    = theta - rotation;
                while (da >  180.0) da -= 360.0;
                while (da < -180.0) da += 360.0;

                bool filled = std::abs(da) <= arcLen / 2.0;
                buf[y][x]   = filled ? '#' : '.';
            }
        }

        // ─── 4. Вывод кадра ───
        std::cout << "\033[H";                       // курсор в (1,1)
        for (auto& row : buf) std::cout << row << '\n';
        std::cout << "Frame " << frame
                  << " | arc = " << arcLen << "\xC2\xB0"   // UTF-8 «°»
                  << " | |Q| = " << arcQ.getSize()
                  << "   " << std::flush;

        // ─── 5. Вращение ───
        rotation += 5.0;
        if (rotation >= 360.0) rotation -= 360.0;

        std::this_thread::sleep_for(std::chrono::milliseconds(40));
    }

    std::cout << "\033[?25h";       // вернуть курсор
    std::cout << (g_stop ? "\nInterrupted.\n" : "\nDone.\n");
    return 0;
}