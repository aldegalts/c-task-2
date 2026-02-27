#include "simulation/Cafe.h"
#include "strategy/Strategy.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cstdlib>
#include <cmath>
#include <algorithm>

static const int CAFE_OPEN   = 6  * 60; // 06:00
static const int CAFE_CLOSE  = 22 * 60; // 22:00
static const int MORNING_END = 11 * 60; // 11:00
static const int LUNCH_END   = 16 * 60; // 16:00

Cafe::Cafe(int numChefs, double chefHourlyRate) : currentTime(CAFE_OPEN) {
    buildMenu();
    for (int i = 0; i < numChefs; ++i)
        chefs.emplace_back(chefHourlyRate);
}

std::string Cafe::formatTime(int minutes) const {
    std::ostringstream oss;
    oss << std::setw(2) << std::setfill('0') << minutes / 60 << ":"
        << std::setw(2) << std::setfill('0') << minutes % 60;
    return oss.str();
}

std::string Cafe::formatMoney(double amount) const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << amount << " руб.";
    return oss.str();
}

void Cafe::log(const std::string& msg) const {
    std::cout << "[" << formatTime(currentTime) << "] " << msg << "\n";
}

void Cafe::buildMenu() {
    {
        auto d = std::make_shared<BreakfastDish>("Омлет", 10, 180.0);
        d->addIngredient({"Яйца",   10.0,  3});
        d->addIngredient({"Молоко", 0.09, 50});
        d->addIngredient({"Масло",  0.25, 10});
        menu.addDish(d);
    }
    {
        auto d = std::make_shared<BreakfastDish>("Овсяная каша", 15, 120.0);
        d->addIngredient({"Овёс",   0.05, 100});
        d->addIngredient({"Молоко", 0.09, 200});
        d->addIngredient({"Сахар",  0.05,  20});
        menu.addDish(d);
    }

    {
        auto d = std::make_shared<FirstCourse>("Борщ", 40, 250.0);
        d->addIngredient({"Свёкла",    0.08, 150});
        d->addIngredient({"Капуста",   0.04, 100});
        d->addIngredient({"Говядина",  1.00, 100});
        d->addIngredient({"Картофель", 0.03, 100});
        menu.addDish(d);
    }
    {
        auto d = std::make_shared<FirstCourse>("Куриный суп", 35, 220.0);
        d->addIngredient({"Курица",    0.50, 150});
        d->addIngredient({"Морковь",   0.05,  50});
        d->addIngredient({"Картофель", 0.03, 100});
        d->addIngredient({"Лук",       0.04,  30});
        menu.addDish(d);
    }

    {
        auto d = std::make_shared<SecondCourse>("Котлета с пюре", 25, 300.0);
        d->addIngredient({"Фарш",      0.80, 150});
        d->addIngredient({"Картофель", 0.03, 200});
        d->addIngredient({"Масло",     0.25,  20});
        menu.addDish(d);
    }
    {
        auto d = std::make_shared<SecondCourse>("Паста карбонара", 20, 280.0);
        d->addIngredient({"Паста",    0.15, 100});
        d->addIngredient({"Бекон",    0.60,  80});
        d->addIngredient({"Пармезан", 0.80,  20});
        d->addIngredient({"Яйца",    10.00,   2});
        menu.addDish(d);
    }
    {
        auto d = std::make_shared<SecondCourse>("Стейк", 30, 550.0);
        d->addIngredient({"Говядина", 1.00, 250});
        d->addIngredient({"Масло",    0.25,  15});
        d->addIngredient({"Специи",   0.10,  10});
        menu.addDish(d);
    }

    {
        auto d = std::make_shared<Drink>("Чай", 5, 80.0);
        d->addIngredient({"Чайный пакетик", 5.00,  1});
        d->addIngredient({"Сахар",          0.05, 10});
        menu.addDish(d);
    }
    {
        auto d = std::make_shared<Drink>("Кофе", 7, 120.0);
        d->addIngredient({"Кофе молотый", 1.00, 10});
        d->addIngredient({"Молоко",       0.09, 50});
        menu.addDish(d);
    }
    {
        auto d = std::make_shared<Drink>("Апельсиновый сок", 3, 100.0);
        d->addIngredient({"Апельсин", 0.35, 200});
        menu.addDish(d);
    }

    {
        auto d = std::make_shared<ComboMeal>("Бизнес-ланч", 60, 450.0);
        d->addIngredient({"Куриная грудка", 0.50, 150});
        d->addIngredient({"Картофель",      0.03, 150});
        d->addIngredient({"Капуста",        0.04, 100});
        d->addIngredient({"Хлеб",           0.07,  50});
        d->addIngredient({"Компот",         0.02, 200});
        menu.addDish(d);
    }

    {
        auto d = std::make_shared<Cocktail>("Мохито", 8, 350.0);
        d->addIngredient({"Ром",       1.50,  50});
        d->addIngredient({"Лайм",     20.00,   1});
        d->addIngredient({"Мята",      0.30,  10});
        d->addIngredient({"Газировка", 0.03, 150});
        menu.addDish(d);
    }
    {
        auto d = std::make_shared<Cocktail>("Пина колада", 10, 380.0);
        d->addIngredient({"Ром",              1.50,  50});
        d->addIngredient({"Кокосовое молоко", 0.40, 100});
        d->addIngredient({"Ананасовый сок",   0.25, 100});
        menu.addDish(d);
    }
}

std::shared_ptr<OrderStrategy> Cafe::pickStrategy() const {
    int r = std::rand() % 100;
    if (currentTime < MORNING_END) {
        // 06–11: 70% утро, 20% обед, 10% вечер
        if (r < 70) return std::make_shared<MorningStrategy>();
        if (r < 90) return std::make_shared<LunchStrategy>();
        return std::make_shared<EveningStrategy>();
    } else if (currentTime < LUNCH_END) {
        // 11–16: 15% утро, 65% обед, 20% вечер
        if (r < 15) return std::make_shared<MorningStrategy>();
        if (r < 80) return std::make_shared<LunchStrategy>();
        return std::make_shared<EveningStrategy>();
    } else {
        // 16–22: 5% утро, 25% обед, 70% вечер
        if (r < 5)  return std::make_shared<MorningStrategy>();
        if (r < 30) return std::make_shared<LunchStrategy>();
        return std::make_shared<EveningStrategy>();
    }
}

// =====================================================================
// Генерация нового клиента (вызывается каждый тик)
// =====================================================================
void Cafe::generateCustomer() {
    int chance;
    if      (currentTime < MORNING_END) chance = 10;
    else if (currentTime < LUNCH_END)   chance = 13;
    else                                chance = 9;

    if (std::rand() % 100 >= chance) return;

    auto strategy = pickStrategy();
    auto customer = std::make_shared<Customer>(currentTime, strategy);
    customer->createOrder(menu);

    if (customer->getOrder().isEmpty()) return;

    std::ostringstream dishes;
    for (const auto& d : customer->getOrder().getDishes())
        dishes << d->getName() << " (" << d->getType() << ", "
               << d->getPrepTime() << " мин), ";
    std::string dishStr = dishes.str();
    if (!dishStr.empty()) dishStr.pop_back(), dishStr.pop_back();

    log(customer->getName() + " пришёл  ["
        + strategy->getName()
        + ", терпение: " + std::to_string(customer->getPatience()) + " мин]\n"
        "           Заказ: " + dishStr + "\n"
        "           Итого готовка: "
        + std::to_string(customer->getOrder().getTotalPrepTime()) + " мин | "
        + formatMoney(customer->getOrder().getTotalPrice()));

    waitingQueue.push(customer);
}

// =====================================================================
// Удаление нетерпеливых клиентов из очереди
// =====================================================================
void Cafe::checkPatience() {
    int sz = static_cast<int>(waitingQueue.size());
    for (int i = 0; i < sz; ++i) {
        auto c = waitingQueue.front();
        waitingQueue.pop();

        if (currentTime > c->getDeadline()) {
            c->getOrder().setStatus(OrderStatus::CANCELLED);
            ++customersLeft;
            log("  !! " + c->getName()
                + " потерял терпение в очереди и ушёл (ждал "
                + std::to_string(currentTime - c->getArrivalTime()) + " мин)");
        } else {
            waitingQueue.push(c);
        }
    }
}

// =====================================================================
// Обновление состояния поваров (завершение заказов)
// =====================================================================
void Cafe::updateChefs() {
    for (auto& chef : chefs) {
        auto customer = chef.checkCompletion(currentTime);
        if (!customer) continue;

        double ingCost  = customer->getOrder().getTotalIngredientCost();
        double cookCost = (customer->getOrder().getTotalPrepTime() / 60.0)
                          * chef.getHourlyRate();

        totalIngredientCost += ingCost;
        totalChefCost       += cookCost;

        if (chef.getFinishTime() <= customer->getDeadline()) {
            customer->getOrder().setStatus(OrderStatus::COMPLETED);
            totalRevenue += customer->getOrder().getTotalPrice();
            ++customersServed;

            log("  OK " + chef.getName() + " подал заказ "
                + customer->getName()
                + " | Выручка: " + formatMoney(customer->getOrder().getTotalPrice())
                + " | Расходы: " + formatMoney(ingCost + cookCost));
        } else {
            customer->getOrder().setStatus(OrderStatus::DISPOSED);
            ++ordersDisposed;

            log("  *** ИНЦИДЕНТ: " + customer->getName()
                + " не дождался! Готовка заняла "
                + std::to_string(customer->getOrder().getTotalPrepTime())
                + " мин, терпение было "
                + std::to_string(customer->getPatience()) + " мин.\n"
                "           " + chef.getName()
                + " утилизирует блюда. Убыток: "
                + formatMoney(ingCost + cookCost));
        }
    }
}

// =====================================================================
// Назначение заказов свободным поварам
// =====================================================================
void Cafe::assignOrders() {
    for (auto& chef : chefs) {
        if (waitingQueue.empty()) break;
        if (!chef.isAvailable())  continue;

        auto customer = waitingQueue.front();
        waitingQueue.pop();

        log("  -> " + chef.getName() + " берёт заказ " + customer->getName()
            + " (готово в " + formatTime(currentTime
                + customer->getOrder().getTotalPrepTime()) + ")");

        chef.assign(customer, currentTime);
    }
}

// =====================================================================
// Публичные методы
// =====================================================================
void Cafe::printMenu() const {
    menu.print();
}

void Cafe::run() {
    std::cout << "\n====== КАФЕ ОТКРЫТО ["
              << formatTime(CAFE_OPEN) << " – " << formatTime(CAFE_CLOSE)
              << "] ======\n\n";

    while (currentTime < CAFE_CLOSE) {
        generateCustomer();
        checkPatience();
        updateChefs();
        assignOrders();
        ++currentTime;
    }

    currentTime = CAFE_CLOSE;
    log("Кафе закрывается. Новых клиентов нет.");

    while (!waitingQueue.empty()) {
        auto c = waitingQueue.front();
        waitingQueue.pop();
        c->getOrder().setStatus(OrderStatus::CANCELLED);
        ++customersLeft;
        log("  !! " + c->getName() + " выпроводжен — кафе закрыто.");
    }

    while (true) {
        bool anyBusy = std::any_of(chefs.begin(), chefs.end(),
                                   [](const Chef& c){ return c.isBusy(); });
        if (!anyBusy) break;
        ++currentTime;
        updateChefs();
    }

    log("Все начатые заказы завершены.");
}

void Cafe::printStats() const {
    double profit = totalRevenue - totalIngredientCost - totalChefCost;

    std::cout << "\n========== ИТОГИ ДНЯ ==========\n"
              << " Обслужено клиентов:      " << customersServed  << "\n"
              << " Ушли из очереди:         " << customersLeft    << "\n"
              << " Инцидентов (утил.):      " << ordersDisposed   << "\n"
              << "\n Финансы:\n"
              << "   Выручка:               " << formatMoney(totalRevenue)        << "\n"
              << "   Расходы (ингредиенты): " << formatMoney(totalIngredientCost) << "\n"
              << "   Расходы (повара):      " << formatMoney(totalChefCost)       << "\n"
              << "   --------------------------------\n"
              << "   " << (profit >= 0 ? "Прибыль:  " : "Убыток:   ")
              << "             " << formatMoney(std::abs(profit)) << "\n"
              << "================================\n";
}
