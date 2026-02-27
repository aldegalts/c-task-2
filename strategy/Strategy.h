#pragma once
#include "model/Menu.h"
#include "model/Order.h"
#include <string>


class OrderStrategy {
public:
    virtual ~OrderStrategy() = default;
    virtual void fillOrder(const Menu& menu, Order& order) const = 0;
    virtual std::string getName() const = 0;
};


class MorningStrategy : public OrderStrategy {
public:
    void fillOrder(const Menu& menu, Order& order) const override;
    std::string getName() const override { return "Утренняя (завтрак)"; }
};

class LunchStrategy : public OrderStrategy {
public:
    void fillOrder(const Menu& menu, Order& order) const override;
    std::string getName() const override { return "Обеденная (обед)"; }
};

class EveningStrategy : public OrderStrategy {
public:
    void fillOrder(const Menu& menu, Order& order) const override;
    std::string getName() const override { return "Вечерняя (ужин)"; }
};
