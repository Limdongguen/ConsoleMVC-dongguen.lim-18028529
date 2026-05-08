#pragma once
#include <vector>
#include <optional>
#include <string>
#include <map>
#include "model/Sample.h"
#include "repository/SampleRepository.h"
#include "repository/InventoryRepository.h"

class SampleService {
public:
    SampleService(SampleRepository& sampleRepo, InventoryRepository& inventoryRepo);
    Sample registerSample(const std::string& name, double avgTime, double yield, int initialStock = 0);
    std::vector<Sample> getAll() const;
    std::optional<Sample> getById(const std::string& id) const;
    std::vector<Sample> searchByName(const std::string& keyword) const;
    bool exists(const std::string& id) const;
    int getStock(const std::string& sampleId) const;
    std::map<std::string, int> getAllStock() const;
    int totalSamples() const;
private:
    SampleRepository& sampleRepo_;
    InventoryRepository& inventoryRepo_;
};
