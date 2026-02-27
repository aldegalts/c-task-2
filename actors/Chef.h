#pragma once
#include "actors/Customer.h"
#include <memory>
#include <string>

class Chef {
    static int nextId;

    int         id;
    std::string name;
    double      hourlyRate;
    bool        busy;
    int         finishTime;
    std::shared_ptr<Customer> currentCustomer;

public:
    explicit Chef(double hourlyRate);

    bool isAvailable() const;

    void assign(std::shared_ptr<Customer> customer, int startTime);

    std::shared_ptr<Customer> checkCompletion(int currentTime);

    int                getFinishTime() const;
    const std::string& getName()       const;
    double             getHourlyRate() const;
    bool               isBusy()        const;
};
