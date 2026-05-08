#pragma once
#include <string>
#include <map>

class InventoryRepository {
public:
    void initStock(const std::string& sampleId, int quantity = 0);
    int getStock(const std::string& sampleId) const;
    void addStock(const std::string& sampleId, int quantity);
    bool deductStock(const std::string& sampleId, int quantity);
    std::map<std::string, int> getAllStock() const;
    int totalStock() const;
private:
    std::map<std::string, int> stock_;
};
