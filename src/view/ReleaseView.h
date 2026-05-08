#pragma once
#include <vector>
#include <string>
#include "model/Order.h"
#include "model/Sample.h"

class ReleaseView {
public:
    void printHeader() const;
    void printConfirmedList(const std::vector<Order>& orders,
                             const std::vector<Sample>& samples) const;
    void printReleased(const Order& order) const;
    void printNoConfirmedOrders() const;
    void printError(const std::string& msg) const;
};
