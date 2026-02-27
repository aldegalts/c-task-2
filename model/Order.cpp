#include "model/Order.h"

void Order::addDish(std::shared_ptr<Dish> dish) {
    totalPrepTime += dish->getPrepTime();
    dishes.push_back(std::move(dish));
}

int Order::getTotalPrepTime() const { return totalPrepTime; }

double Order::getTotalPrice() const {
    double sum = 0.0;
    for (const auto& d : dishes) sum += d->getPrice();
    return sum;
}

double Order::getTotalIngredientCost() const {
    double sum = 0.0;
    for (const auto& d : dishes) sum += d->getIngredientCost();
    return sum;
}

OrderStatus Order::getStatus() const        { return status; }
void        Order::setStatus(OrderStatus s) { status = s;   }

const std::vector<std::shared_ptr<Dish>>& Order::getDishes() const { return dishes; }
bool Order::isEmpty() const { return dishes.empty(); }
