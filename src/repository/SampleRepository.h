#pragma once
#include <vector>
#include <optional>
#include <string>
#include "model/Sample.h"

class SampleRepository {
public:
    std::string nextId();
    void add(const Sample& sample);
    std::vector<Sample> findAll() const;
    std::optional<Sample> findById(const std::string& id) const;
    std::vector<Sample> findByNameKeyword(const std::string& keyword) const;
    bool exists(const std::string& id) const;
private:
    std::vector<Sample> samples_;
    int nextSeq_ = 1;
};
