#pragma once
#include "model/Menu.h"
#include "actors/Chef.h"
#include <vector>
#include <queue>
#include <memory>
#include <string>

class Cafe {
    Menu              menu;
    std::vector<Chef> chefs;
    std::queue<std::shared_ptr<Customer>> waitingQueue;

    int currentTime;

    double totalRevenue        = 0.0;
    double totalIngredientCost = 0.0;
    double totalChefCost       = 0.0;

    int customersServed = 0;
    int customersLeft   = 0;
    int ordersDisposed  = 0;

    std::string formatTime (int minutes)   const;
    std::string formatMoney(double amount) const;
    void        log        (const std::string& msg) const;

    void buildMenu();

    std::shared_ptr<OrderStrategy> pickStrategy() const;
    void generateCustomer(); // возможное появление клиента
    void checkPatience();    // убрать нетерпеливых из очереди
    void updateChefs();      // завершить готовые заказы
    void assignOrders();     // раздать заказы свободным поварам

public:
    Cafe(int numChefs, double chefHourlyRate);

    void printMenu()  const;
    void run();
    void printStats() const;
};
