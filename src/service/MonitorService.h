#pragma once
#include <vector>
#include "model/MonitorData.h"
#include "repository/OrderRepository.h"
#include "repository/SampleRepository.h"
#include "repository/InventoryRepository.h"

class MonitorService {
public:
    MonitorService(OrderRepository& orderRepo, SampleRepository& sampleRepo,
                   InventoryRepository& inventoryRepo);
    OrderCounts getOrderCounts() const;
    std::vector<InventoryInfo> getInventoryStatus() const;
private:
    OrderRepository& orderRepo_;
    SampleRepository& sampleRepo_;
    InventoryRepository& inventoryRepo_;
};
