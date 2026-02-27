#include "actors/Chef.h"

int Chef::nextId = 1;

Chef::Chef(double hourlyRate)
    : id(nextId++), hourlyRate(hourlyRate), busy(false), finishTime(0)
{
    name = "Повар #" + std::to_string(id);
}

bool Chef::isAvailable() const { return !busy; }

void Chef::assign(std::shared_ptr<Customer> customer, int startTime) {
    currentCustomer = customer;
    busy            = true;
    finishTime      = startTime + customer->getOrder().getTotalPrepTime();
    customer->getOrder().setStatus(OrderStatus::IN_PROGRESS);
}

std::shared_ptr<Customer> Chef::checkCompletion(int currentTime) {
    if (busy && currentTime >= finishTime) {
        busy = false;
        auto c = currentCustomer;
        currentCustomer = nullptr;
        return c;
    }
    return nullptr;
}

int                Chef::getFinishTime() const { return finishTime; }
const std::string& Chef::getName()       const { return name;       }
double             Chef::getHourlyRate() const { return hourlyRate; }
bool               Chef::isBusy()        const { return busy;       }
