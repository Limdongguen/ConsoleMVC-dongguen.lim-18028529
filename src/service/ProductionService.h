#pragma once
#include <optional>
#include <vector>
#include "model/ProductionJob.h"
#include "repository/ProductionRepository.h"
#include "repository/OrderRepository.h"
#include "repository/InventoryRepository.h"

class ProductionService {
public:
    ProductionService(ProductionRepository& prodRepo, OrderRepository& orderRepo,
                      InventoryRepository& inventoryRepo);
    std::optional<ProductionJob> getCurrentJob() const;
    std::vector<ProductionJob> getWaitingJobs() const;
    bool completeCurrentJob();
    bool hasWork() const;
    int queueSize() const;
private:
    ProductionRepository& prodRepo_;
    OrderRepository& orderRepo_;
    InventoryRepository& inventoryRepo_;
};
