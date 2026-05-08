#pragma once
#include <vector>
#include <optional>
#include <string>
#include "model/ProductionJob.h"
#include "model/Sample.h"

class ProductionView {
public:
    void printHeader() const;
    void printProductionLine(const std::optional<ProductionJob>& current,
                              const std::vector<ProductionJob>& waiting,
                              const std::vector<Sample>& samples) const;
    void printCompleted(const ProductionJob& job) const;
    void printError(const std::string& msg) const;
};
