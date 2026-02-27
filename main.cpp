#include "simulation/Cafe.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

int main() {
    std::cout << "==============================\n"
              << "   Симуляция кафе\n"
              << "==============================\n\n";

    // --- Seed ---
    unsigned int seed;
    std::cout << "Введите seed (0 = случайный): ";
    std::cin >> seed;
    if (seed == 0) seed = static_cast<unsigned int>(std::time(nullptr));
    std::srand(seed);
    std::cout << "Seed: " << seed << "\n\n";

    // --- Количество поваров ---
    int numChefs;
    std::cout << "Количество поваров (1-4): ";
    std::cin >> numChefs;
    if (numChefs < 1) numChefs = 1;
    if (numChefs > 4) numChefs = 4;

    // --- Ставка повара ---
    double hourlyRate;
    std::cout << "Ставка повара (руб./час):  ";
    std::cin >> hourlyRate;
    if (hourlyRate < 0) hourlyRate = 0;

    std::cout << "\n";

    // --- Запуск ---
    Cafe cafe(numChefs, hourlyRate);
    cafe.printMenu();
    cafe.run();
    cafe.printStats();

    return 0;
}
