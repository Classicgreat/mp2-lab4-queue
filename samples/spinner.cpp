#include <cmath>
#include <cstdlib>
#include <ctime>
#include <ncurses.h>

#include "../include/queue.hpp"

constexpr double PI = 3.14159265358979323846;

struct Stats {
  long push_ok = 0;
  long pop_ok = 0;
  long push_fail = 0;
  long pop_fail = 0;
};

static double clamp01(double v) {
  if (v < 0.0)
    return 0.0;
  if (v > 1.0)
    return 1.0;
  return v;
}

static double rand01() { return (double)std::rand() / (double)RAND_MAX; }

int main(int argc, char **argv) {
  double p_push = 0.60;
  double p_pop = 0.50;
  if (argc > 1) {
    p_push = clamp01(std::atof(argv[1]));
    if (argc > 2)
      p_pop = clamp01(std::atof(argv[2]));
  }

  std::srand(static_cast<unsigned>(std::time(nullptr)));

  constexpr int QCAP = 360;
  Queue<int> arcQ(QCAP);
  for (int i = 0; i < 90; ++i)
    arcQ.push(i);

  initscr();
  cbreak();
  noecho();
  nodelay(stdscr, TRUE);
  keypad(stdscr, TRUE);
  curs_set(0);

  const bool color = has_colors();
  if (color) {
    start_color();
    use_default_colors();
    init_pair(1, COLOR_GREEN, -1);  // head
    init_pair(2, COLOR_RED, -1);    // tail
    init_pair(3, COLOR_YELLOW, -1); // occupied
    init_pair(4, COLOR_BLUE, -1);   // empty
    init_pair(5, COLOR_WHITE, -1);  // stats
    init_pair(6, COLOR_CYAN, -1);   // help
  }

  double rotation = 0.0;
  bool paused = false;
  long frame = 0;
  Stats stats;
  bool quit = false;
  constexpr int FRAME_MS = 40;

  while (!quit) {
    int ch;
    while ((ch = getch()) != ERR) {
      switch (ch) {
      case 'q':
      case 'Q':
      case 27:
        quit = true;
        break;
      case ' ':
        paused = !paused;
        break;
      case 'w':
      case 'W':
      case KEY_UP:
        p_push = clamp01(p_push + 0.05);
        break;
      case 's':
      case 'S':
      case KEY_DOWN:
        p_push = clamp01(p_push - 0.05);
        break;
      case 'd':
      case 'D':
      case KEY_RIGHT:
        p_pop = clamp01(p_pop + 0.05);
        break;
      case 'a':
      case 'A':
      case KEY_LEFT:
        p_pop = clamp01(p_pop - 0.05);
        break;
      }
    }

    // ---------- 2. независимое обновление очереди ----------
    if (!paused) {
      const bool do_push = rand01() < p_push;
      const bool do_pop = rand01() < p_pop;

      // Сначала push: даёт «пополнению» шанс попасть в очередь,
      // которую в этом же кадре потом могут «съесть» pop-ом.
      if (do_push) {
        if (arcQ.isFull())
          ++stats.push_fail;
        else {
          arcQ.push(static_cast<int>(frame));
          ++stats.push_ok;
        }
      }
      if (do_pop) {
        if (arcQ.isEmpty())
          ++stats.pop_fail;
        else {
          arcQ.pop();
          ++stats.pop_ok;
        }
      }
      // Случай, когда оба выстрела «мимо» — просто кадр без изменений.

      rotation += 5.0;
      while (rotation >= 360.0)
        rotation -= 360.0;
      ++frame;
    }

    // ---------- 3. отрисовка ----------
    const int W = COLS;
    const int H = LINES - 2;
    if (W < 40 || H < 12) {
      erase();
      mvprintw(0, 0, "Terminal too small: %dx%d (need >= 40x12)", W, H);
      refresh();
      napms(FRAME_MS);
      continue;
    }

    const double cx = (W - 1) / 2.0;
    const double cy = (H - 1) / 2.0;
    double R = std::min(W / 4.0, H / 2.0) * 0.85;
    if (R < 3.0)
      R = 3.0;
    const double Rx = 2.0 * R;

    const int head = arcQ.getHead();
    const int size = arcQ.getSize();
    const int maxs = arcQ.getMaxSize();
    const int tail = (size > 0) ? (head + size - 1) % maxs : -1;

    erase();

    for (int y = 0; y < H; ++y) {
      move(y, 0);
      for (int x = 0; x < W; ++x) {
        const double dx = (x - cx) / Rx;
        const double dy = (y - cy) / R;
        const double d2 = dx * dx + dy * dy;
        if (d2 < 0.85 || d2 > 1.15) {
          addch(' ');
          continue;
        }

        double sa = std::atan2(dy, dx) * 180.0 / PI - rotation;
        while (sa < 0.0)
          sa += 360.0;
        while (sa >= 360.0)
          sa -= 360.0;

        int slot = (int)(sa * maxs / 360.0);
        if (slot >= maxs)
          slot = maxs - 1;

        const int dist = (slot - head + maxs) % maxs;
        const bool occupied = dist < size;
        const bool is_head = occupied && slot == head;
        const bool is_tail = occupied && slot == tail && size > 1;

        char cc = '.';
        int pair = 4;
        if (is_head) {
          cc = 'H';
          pair = 1;
        } else if (is_tail) {
          cc = 'T';
          pair = 2;
        } else if (occupied) {
          cc = '#';
          pair = 3;
        }

        if (color)
          attron(COLOR_PAIR(pair));
        addch(cc);
        if (color)
          attroff(COLOR_PAIR(pair));
      }
    }

    // ---------- 4. статистика ----------
    const int sy = LINES - 2;
    move(sy, 0);
    if (color)
      attron(COLOR_PAIR(5));
    printw("Frame %-7ld | size %3d/%3d | p_push=%.2f p_pop=%.2f | %s   ", frame,
           size, maxs, p_push, p_pop, paused ? "PAUSED  " : "running ");
    if (color)
      attroff(COLOR_PAIR(5));

    move(sy + 1, 0);
    if (color)
      attron(COLOR_PAIR(6));
    printw("push+ %-5ld pop+ %-5ld pushX %-5ld popX %-5ld | "
           "[Space]pause [W/S]pPush [A/D]pPop [Q]uit   ",
           stats.push_ok, stats.pop_ok, stats.push_fail, stats.pop_fail);
    if (color)
      attroff(COLOR_PAIR(6));

    refresh();
    napms(FRAME_MS);
  }

  endwin();
  return 0;
}
