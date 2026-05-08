#pragma once
#include <deque>
#include <vector>
#include <optional>
#include "model/ProductionJob.h"

class ProductionRepository {
public:
    void enqueue(const ProductionJob& job);
    bool hasWork() const;
    std::optional<ProductionJob> currentJob() const;
    std::vector<ProductionJob> waitingJobs() const;
    ProductionJob dequeue();
    int totalCount() const;
private:
    std::deque<ProductionJob> jobs_;
};
