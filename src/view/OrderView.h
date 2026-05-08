#pragma once
#include <vector>
#include <string>
#include "model/Order.h"
#include "model/Sample.h"
#include "model/ApprovalResult.h"

class OrderView {
public:
    // 시료 주문
    void printOrderForm() const;
    void printOrderConfirmation(const Sample& sample,
                                const std::string& customer, int qty) const;
    void printOrderCreated(const Order& order) const;
    // 주문 승인/거절
    void printApprovalHeader() const;
    void printReservedList(const std::vector<Order>& orders,
                           const std::vector<Sample>& samples) const;
    void printApprovalDetail(const Order& order, const Sample& sample,
                              int currentStock) const;
    void printApprovalResult(const Order& order, const ApprovalResult& result) const;
    void printRejected(const Order& order) const;
    void printNoReservedOrders() const;
    void printError(const std::string& msg) const;
};
