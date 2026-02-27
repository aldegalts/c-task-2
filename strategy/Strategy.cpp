#include "strategy/Strategy.h"
#include <cstdlib>

static std::shared_ptr<Dish> rndDish(const std::vector<std::shared_ptr<Dish>>& v) {
    if (v.empty()) return nullptr;
    return v[std::rand() % v.size()];
}

void MorningStrategy::fillOrder(const Menu& menu, Order& order) const {
    if (auto d = rndDish(menu.getByType("Завтрак")))
        order.addDish(d);
    if (std::rand() % 100 < 70)
        if (auto d = rndDish(menu.getByType("Напиток")))
            order.addDish(d);
}

void LunchStrategy::fillOrder(const Menu& menu, Order& order) const {
    if (std::rand() % 100 < 40) {
        if (auto d = rndDish(menu.getByType("Комплексный обед")))
            order.addDish(d);
    } else {
        if (auto d = rndDish(menu.getByType("Первое")))  order.addDish(d);
        if (auto d = rndDish(menu.getByType("Второе")))  order.addDish(d);
        if (auto d = rndDish(menu.getByType("Напиток"))) order.addDish(d);
    }
}

void EveningStrategy::fillOrder(const Menu& menu, Order& order) const {
    if (auto d = rndDish(menu.getByType("Второе")))
        order.addDish(d);
    if (std::rand() % 100 < 70) {
        if (auto d = rndDish(menu.getByType("Коктейль")))
            order.addDish(d);
    } else {
        if (auto d = rndDish(menu.getByType("Напиток")))
            order.addDish(d);
    }
}
