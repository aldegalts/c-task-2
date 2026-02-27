#pragma once
#include "model/Order.h"
#include "strategy/Strategy.h"
#include <memory>
#include <string>

class Customer {
    static int nextId;

    int         id;
    std::string name;
    int         patience;    // терпение, минуты
    int         arrivalTime;
    std::shared_ptr<OrderStrategy> strategy;
    Order       order;

public:
    Customer(int arrivalTime, std::shared_ptr<OrderStrategy> strategy);

    void createOrder(const Menu& menu);

    int                getId()          const;
    const std::string& getName()        const;
    int                getPatience()    const;
    int                getArrivalTime() const;
    int                getDeadline()    const;

    const std::shared_ptr<OrderStrategy>& getStrategy() const;
    Order&       getOrder();
    const Order& getOrder() const;
};
