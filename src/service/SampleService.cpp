#include "service/SampleService.h"

SampleService::SampleService(SampleRepository& sampleRepo, InventoryRepository& inventoryRepo)
    : sampleRepo_(sampleRepo), inventoryRepo_(inventoryRepo) {}

Sample SampleService::registerSample(const std::string& name, double avgTime, double yield, int initialStock) {
    Sample s{ sampleRepo_.nextId(), name, avgTime, yield };
    sampleRepo_.add(s);
    inventoryRepo_.initStock(s.id, initialStock);
    return s;
}

std::vector<Sample> SampleService::getAll() const {
    return sampleRepo_.findAll();
}

std::optional<Sample> SampleService::getById(const std::string& id) const {
    return sampleRepo_.findById(id);
}

std::vector<Sample> SampleService::searchByName(const std::string& keyword) const {
    return sampleRepo_.findByNameKeyword(keyword);
}

bool SampleService::exists(const std::string& id) const {
    return sampleRepo_.exists(id);
}

int SampleService::getStock(const std::string& sampleId) const {
    return inventoryRepo_.getStock(sampleId);
}

std::map<std::string, int> SampleService::getAllStock() const {
    return inventoryRepo_.getAllStock();
}

int SampleService::totalSamples() const {
    return static_cast<int>(sampleRepo_.findAll().size());
}
