#include "service/ReleaseService.h"

ReleaseService::ReleaseService(OrderRepository& orderRepo)
    : orderRepo_(orderRepo) {}

std::vector<Order> ReleaseService::getConfirmedOrders() const {
    return orderRepo_.findByStatus(OrderStatus::CONFIRMED);
}

bool ReleaseService::release(const std::string& orderId) {
    auto orderOpt = orderRepo_.findById(orderId);
    if (!orderOpt || orderOpt->status != OrderStatus::CONFIRMED) return false;
    return orderRepo_.updateStatus(orderId, OrderStatus::RELEASED);
}
