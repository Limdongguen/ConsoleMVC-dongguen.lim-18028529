#include "repository/InventoryRepository.h"

void InventoryRepository::initStock(const std::string& sampleId, int quantity) {
    stock_[sampleId] = quantity;
}

int InventoryRepository::getStock(const std::string& sampleId) const {
    auto it = stock_.find(sampleId);
    return it != stock_.end() ? it->second : 0;
}

void InventoryRepository::addStock(const std::string& sampleId, int quantity) {
    stock_[sampleId] += quantity;
}

bool InventoryRepository::deductStock(const std::string& sampleId, int quantity) {
    auto it = stock_.find(sampleId);
    if (it == stock_.end() || it->second < quantity) return false;
    it->second -= quantity;
    return true;
}

std::map<std::string, int> InventoryRepository::getAllStock() const {
    return stock_;
}

int InventoryRepository::totalStock() const {
    int total = 0;
    for (const auto& [id, qty] : stock_) total += qty;
    return total;
}
