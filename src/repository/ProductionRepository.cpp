#include "repository/ProductionRepository.h"

void ProductionRepository::enqueue(const ProductionJob& job) {
    jobs_.push_back(job);
}

bool ProductionRepository::hasWork() const {
    return !jobs_.empty();
}

std::optional<ProductionJob> ProductionRepository::currentJob() const {
    if (jobs_.empty()) return std::nullopt;
    return jobs_.front();
}

std::vector<ProductionJob> ProductionRepository::waitingJobs() const {
    if (jobs_.size() <= 1) return {};
    return std::vector<ProductionJob>(jobs_.begin() + 1, jobs_.end());
}

ProductionJob ProductionRepository::dequeue() {
    ProductionJob job = jobs_.front();
    jobs_.pop_front();
    return job;
}

int ProductionRepository::totalCount() const {
    return static_cast<int>(jobs_.size());
}
