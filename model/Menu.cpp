#include "model/Menu.h"
#include <iostream>
#include <iomanip>

void Menu::addDish(std::shared_ptr<Dish> dish) {
    dishes.push_back(std::move(dish));
}

std::vector<std::shared_ptr<Dish>> Menu::getByType(const std::string& type) const {
    std::vector<std::shared_ptr<Dish>> result;
    for (const auto& d : dishes)
        if (d->getType() == type)
            result.push_back(d);
    return result;
}

const std::vector<std::shared_ptr<Dish>>& Menu::getAllDishes() const {
    return dishes;
}

void Menu::print() const {
    std::cout << "\n========== МЕНЮ КАФЕ ==========\n";
    std::string lastType;
    for (const auto& d : dishes) {
        if (d->getType() != lastType) {
            lastType = d->getType();
            std::cout << "\n  [" << lastType << "]\n";
        }
        std::cout << "    "
                  << std::left  << std::setw(22) << d->getName()
                  << " | "      << std::setw(3)  << d->getPrepTime() << " мин"
                  << " | "      << std::fixed << std::setprecision(2)
                  << d->getPrice() << " руб."
                  << "  (себест. " << d->getIngredientCost() << " руб.)\n";
    }
    std::cout << "================================\n\n";
}
