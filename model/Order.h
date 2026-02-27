#pragma once
#include "model/Dish.h"
#include <vector>
#include <memory>

enum class OrderStatus {
    WAITING,
    IN_PROGRESS,
    COMPLETED,
    DISPOSED,    // клиент ушёл во время готовки — блюдо утилизировано
    CANCELLED    // клиент ушёл из очереди до повара
};

class Order {
    std::vector<std::shared_ptr<Dish>> dishes;
    OrderStatus status    = OrderStatus::WAITING;
    int totalPrepTime     = 0;

public:
    void addDish(std::shared_ptr<Dish> dish);

    int    getTotalPrepTime()       const;
    double getTotalPrice()          const;
    double getTotalIngredientCost() const;

    OrderStatus getStatus() const;
    void        setStatus(OrderStatus s);

    const std::vector<std::shared_ptr<Dish>>& getDishes() const;
    bool isEmpty() const;
};
