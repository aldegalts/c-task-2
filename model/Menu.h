#pragma once

#include "model/Dish.h"
#include <vector>
#include <memory>

class Menu {
    std::vector<std::shared_ptr<Dish>> dishes;

public:
    void addDish(std::shared_ptr<Dish> dish);

    std::vector<std::shared_ptr<Dish>> getByType(const std::string &type) const;

    const std::vector<std::shared_ptr<Dish>> &getAllDishes() const;

    void print() const;
};
