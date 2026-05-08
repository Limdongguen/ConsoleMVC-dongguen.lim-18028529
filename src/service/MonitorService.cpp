#include "service/MonitorService.h"

MonitorService::MonitorService(OrderRepository& orderRepo, SampleRepository& sampleRepo,
                                InventoryRepository& inventoryRepo)
    : orderRepo_(orderRepo), sampleRepo_(sampleRepo), inventoryRepo_(inventoryRepo) {}

OrderCounts MonitorService::getOrderCounts() const {
    return {
        orderRepo_.countByStatus(OrderStatus::RESERVED),
        orderRepo_.countByStatus(OrderStatus::PRODUCING),
        orderRepo_.countByStatus(OrderStatus::CONFIRMED),
        orderRepo_.countByStatus(OrderStatus::RELEASED)
    };
}

std::vector<InventoryInfo> MonitorService::getInventoryStatus() const {
    std::vector<InventoryInfo> result;
    auto samples = sampleRepo_.findAll();
    auto producingOrders = orderRepo_.findByStatus(OrderStatus::PRODUCING);

    for (const auto& s : samples) {
        int stock = inventoryRepo_.getStock(s.id);

        int pendingQty = 0;
        for (const auto& o : producingOrders)
            if (o.sampleId == s.id) pendingQty += o.quantity;

        std::string status;
        if (stock == 0)             status = "고갈";
        else if (pendingQty > 0)    status = "부족";
        else                        status = "여유";

        result.push_back({ s.id, s.name, stock, pendingQty, status });
    }
    return result;
}
