#include "../include/queue.hpp"
#include <iostream>
#include <stdexcept>

int main() {
    Queue<int> queue;
    int choice, element;

    while (true) {
        std::cout << "\nМеню:\n";
        std::cout << "1. Добавить элемент в очередь\n";
        std::cout << "2. Просмотреть первый элемент очереди\n";
        std::cout << "3. Просмотреть последний элемент очереди\n";
        std::cout << "4. Удалить первый элемент из очереди\n";
        std::cout << "5. Выйти\n";
        std::cout << "Выберите опцию: ";
        std::cin >> choice;

        try {
            switch (choice) {
                case 1:
                    std::cout << "Введите элемент для добавления: ";
                    std::cin >> element;
                    queue.push(element);
                    std::cout << "Элемент " << element << " добавлен в очередь.\n";
                    break;
                case 2:
                    std::cout << "Первый элемент очереди: " << queue.front() << "\n";
                    break;
                case 3:
                    std::cout << "Последний элемент очереди: " << queue.back() << "\n";
                    break;
                case 4:
                    std::cout << "Удален элемент: " << queue.pop() << "\n";
                    break;
                case 5:
                    return 0;
                default:
                    std::cout << "Неверный выбор. Пожалуйста, попробуйте снова.\n";
            }
        } catch (const std::exception &e) {
            std::cerr << "Ошибка: " << e.what() << "\n";
        }
    }
}