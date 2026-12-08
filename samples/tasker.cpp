#include "../include/queue.hpp"
#include <iostream>
#include <string>

class Task {
public:
  std::string name;
  Task(const std::string &name = "") : name(name) {}
};

int main() {
  Queue<Task> taskQueue;
  int choice;
  std::string taskName;

  while (true) {
    std::cout << '\n' << std::string(40, '-') << '\n';
    std::cout << "Очередь задач из " << taskQueue.getSize() << " элементов\n";
    if (taskQueue.isEmpty()) {
      std::cout << "Очередь задач пуста.\n";
    } else {
      std::cout << "Текущая задача: " << taskQueue.front().name << "\n";
    }
    std::cout << "\nМеню:\n";
    std::cout << "1. Добавить задачу\n";
    std::cout << "2. Удалить текущую задачу\n";
    std::cout << "3. Выйти\n";
    std::cout << "Выберите опцию: ";
    std::cin >> choice;

    try {
      switch (choice) {
      case 1:
        std::cout << "Введите название задачи: ";
        std::cin >> taskName;
        taskQueue.push(Task(taskName));
        std::cout << "Задача \"" << taskName << "\" добавлена.\n";
        break;
      case 2:
        if (taskQueue.isEmpty()) {
          std::cout << "Очередь задач пуста.\n";
        } else {
          std::cout << "Удалена задача: " << taskQueue.pop().name << "\n";
        }
        break;
      case 3:
        return 0;
      default:
        std::cout << "Неверный выбор. Пожалуйста, попробуйте снова.\n";
      }
    } catch (const std::exception &e) {
      std::cerr << "Ошибка: " << e.what() << "\n";
    }
  }
}
