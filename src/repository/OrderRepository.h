#pragma once
#include <vector>
#include <optional>
#include <string>
#include "model/Order.h"

class OrderRepository {
public:
    std::string generateOrderId();
    void add(const Order& order);
    std::vector<Order> findAll() const;
    std::optional<Order> findById(const std::string& orderId) const;
    std::vector<Order> findByStatus(OrderStatus status) const;
    bool updateStatus(const std::string& orderId, OrderStatus newStatus);
    int countByStatus(OrderStatus status) const;
    int countExceptRejected() const;
private:
    std::vector<Order> orders_;
    int orderSeq_ = 1;
};
