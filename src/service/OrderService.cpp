#include "service/OrderService.h"
#include <cmath>

OrderService::OrderService(OrderRepository& orderRepo, SampleRepository& sampleRepo,
                           InventoryRepository& inventoryRepo, ProductionRepository& productionRepo)
    : orderRepo_(orderRepo), sampleRepo_(sampleRepo),
      inventoryRepo_(inventoryRepo), productionRepo_(productionRepo) {}

Order OrderService::createOrder(const std::string& sampleId, const std::string& customer, int qty) {
    Order o{ orderRepo_.generateOrderId(), sampleId, customer, qty, OrderStatus::RESERVED };
    orderRepo_.add(o);
    return o;
}

ApprovalResult OrderService::approveOrder(const std::string& orderId) {
    auto orderOpt = orderRepo_.findById(orderId);
    if (!orderOpt || orderOpt->status != OrderStatus::RESERVED)
        return { false };

    auto sampleOpt = sampleRepo_.findById(orderOpt->sampleId);
    if (!sampleOpt) return { false };

    const auto& sample = *sampleOpt;
    int currentStock = inventoryRepo_.getStock(orderOpt->sampleId);
    int qty = orderOpt->quantity;

    if (currentStock >= qty) {
        inventoryRepo_.deductStock(orderOpt->sampleId, qty);
        orderRepo_.updateStatus(orderId, OrderStatus::CONFIRMED);
        return { true, OrderStatus::CONFIRMED, currentStock, 0, 0, 0.0 };
    }

    int shortage = qty - currentStock;
    int actualProd = static_cast<int>(std::ceil(shortage / (sample.yield * 0.9)));
    double totalTime = sample.avgProductionTime * actualProd;

    ProductionJob job{ orderId, orderOpt->sampleId, qty, currentStock,
                       shortage, actualProd, totalTime, sample.yield };
    productionRepo_.enqueue(job);
    orderRepo_.updateStatus(orderId, OrderStatus::PRODUCING);
    return { true, OrderStatus::PRODUCING, currentStock, shortage, actualProd, totalTime };
}

bool OrderService::rejectOrder(const std::string& orderId) {
    auto orderOpt = orderRepo_.findById(orderId);
    if (!orderOpt || orderOpt->status != OrderStatus::RESERVED) return false;
    return orderRepo_.updateStatus(orderId, OrderStatus::REJECTED);
}

std::vector<Order> OrderService::getReservedOrders() const {
    return orderRepo_.findByStatus(OrderStatus::RESERVED);
}

std::vector<Order> OrderService::getAllOrders() const {
    return orderRepo_.findAll();
}

int OrderService::totalOrdersExceptRejected() const {
    return orderRepo_.countExceptRejected();
}
