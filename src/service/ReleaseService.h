#pragma once
#include <vector>
#include <string>
#include "model/Order.h"
#include "repository/OrderRepository.h"

class ReleaseService {
public:
    explicit ReleaseService(OrderRepository& orderRepo);
    std::vector<Order> getConfirmedOrders() const;
    bool release(const std::string& orderId);
private:
    OrderRepository& orderRepo_;
};
