#include "service/ProductionService.h"
#include <algorithm>

ProductionService::ProductionService(ProductionRepository& prodRepo, OrderRepository& orderRepo,
                                      InventoryRepository& inventoryRepo)
    : prodRepo_(prodRepo), orderRepo_(orderRepo), inventoryRepo_(inventoryRepo) {}

std::optional<ProductionJob> ProductionService::getCurrentJob() const {
    return prodRepo_.currentJob();
}

std::vector<ProductionJob> ProductionService::getWaitingJobs() const {
    return prodRepo_.waitingJobs();
}

bool ProductionService::completeCurrentJob() {
    if (!prodRepo_.hasWork()) return false;
    auto job = prodRepo_.dequeue();

    int goodItems = static_cast<int>(job.actualProduction * job.yield);
    goodItems = std::max(goodItems, job.shortage);

    inventoryRepo_.addStock(job.sampleId, goodItems);
    inventoryRepo_.deductStock(job.sampleId, job.orderQty);
    orderRepo_.updateStatus(job.orderId, OrderStatus::CONFIRMED);
    return true;
}

bool ProductionService::hasWork() const {
    return prodRepo_.hasWork();
}

int ProductionService::queueSize() const {
    return prodRepo_.totalCount();
}
