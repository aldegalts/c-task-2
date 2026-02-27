#pragma once
#include "model/Ingredient.h"
#include <vector>
#include <string>

class Dish {
protected:
    std::string name;
    std::vector<Ingredient> ingredients;
    int    prepTime; // в минутах
    double price;    // в рублях

public:
    Dish(const std::string& name, int prepTime, double price);
    virtual ~Dish() = default;

    virtual std::string getType() const = 0;

    const std::string& getName()           const;
    int                getPrepTime()       const;
    double             getPrice()          const;
    double             getIngredientCost() const;

    void addIngredient(const Ingredient& ing);
    const std::vector<Ingredient>& getIngredients() const;
};


class BreakfastDish : public Dish {
public:
    using Dish::Dish;
    std::string getType() const override { return "Завтрак"; }
};

class FirstCourse : public Dish {
public:
    using Dish::Dish;
    std::string getType() const override { return "Первое"; }
};

class SecondCourse : public Dish {
public:
    using Dish::Dish;
    std::string getType() const override { return "Второе"; }
};

class Drink : public Dish {
public:
    using Dish::Dish;
    std::string getType() const override { return "Напиток"; }
};

class Cocktail : public Dish {
public:
    using Dish::Dish;
    std::string getType() const override { return "Коктейль"; }
};

class ComboMeal : public Dish {
public:
    using Dish::Dish;
    std::string getType() const override { return "Комплексный обед"; }
};
