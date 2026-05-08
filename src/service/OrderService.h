#pragma once
#include <string>
#include <vector>
#include <optional>
#include "model/Order.h"
#include "model/ApprovalResult.h"
#include "repository/OrderRepository.h"
#include "repository/SampleRepository.h"
#include "repository/InventoryRepository.h"
#include "repository/ProductionRepository.h"

class OrderService {
public:
    OrderService(OrderRepository& orderRepo, SampleRepository& sampleRepo,
                 InventoryRepository& inventoryRepo, ProductionRepository& productionRepo);
    Order createOrder(const std::string& sampleId, const std::string& customer, int qty);
    ApprovalResult approveOrder(const std::string& orderId);
    bool rejectOrder(const std::string& orderId);
    std::vector<Order> getReservedOrders() const;
    std::vector<Order> getAllOrders() const;
    int totalOrdersExceptRejected() const;
private:
    OrderRepository& orderRepo_;
    SampleRepository& sampleRepo_;
    InventoryRepository& inventoryRepo_;
    ProductionRepository& productionRepo_;
};
