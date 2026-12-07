#include "../include/queue.hpp"
#include <iostream>

int main() {
  Queue<int> q;
  for (int i = 0; i < 10; i += 2) {
    q.push(i);
    q.push(i + 1);
    int res = q.pop();
    std::cout << res << " ";
  }

  std::cout << std::endl;

  try {
    while (true) {
      int res = q.pop();
      std::cout << res << " ";
    }
  } catch (...) {
  }

  return 0;
}
