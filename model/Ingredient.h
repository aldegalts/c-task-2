#pragma once

#include <string>

struct Ingredient {
    std::string name;
    double costPerUnit;
    double quantity;

    Ingredient(const std::string &name, double costPerUnit, double quantity)
            : name(name), costPerUnit(costPerUnit), quantity(quantity) {}

    double totalCost() const { return costPerUnit * quantity; }
};
