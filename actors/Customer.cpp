#include "actors/Customer.h"
#include <cstdlib>

int Customer::nextId = 1;

Customer::Customer(int arrivalTime, std::shared_ptr<OrderStrategy> strat)
    : id(nextId++), arrivalTime(arrivalTime), strategy(std::move(strat))
{
    patience = 15 + std::rand() % 31;
    name     = "Клиент #" + std::to_string(id);
}

void Customer::createOrder(const Menu& menu) {
    strategy->fillOrder(menu, order);
}

int                Customer::getId()          const { return id;                     }
const std::string& Customer::getName()        const { return name;                   }
int                Customer::getPatience()    const { return patience;               }
int                Customer::getArrivalTime() const { return arrivalTime;            }
int                Customer::getDeadline()    const { return arrivalTime + patience; }

const std::shared_ptr<OrderStrategy>& Customer::getStrategy() const { return strategy; }
Order&       Customer::getOrder()       { return order; }
const Order& Customer::getOrder() const { return order; }
