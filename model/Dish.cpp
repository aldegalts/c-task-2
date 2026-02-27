#include "model/Dish.h"

Dish::Dish(const std::string& name, int prepTime, double price)
    : name(name), prepTime(prepTime), price(price) {}

const std::string& Dish::getName()     const { return name;    }
int                Dish::getPrepTime() const { return prepTime; }
double             Dish::getPrice()    const { return price;    }

double Dish::getIngredientCost() const {
    double total = 0.0;
    for (const auto& ing : ingredients)
        total += ing.totalCost();
    return total;
}

void Dish::addIngredient(const Ingredient& ing) {
    ingredients.push_back(ing);
}

const std::vector<Ingredient>& Dish::getIngredients() const {
    return ingredients;
}
