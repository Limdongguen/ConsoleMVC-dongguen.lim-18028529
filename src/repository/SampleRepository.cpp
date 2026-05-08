#include "repository/SampleRepository.h"
#include <sstream>
#include <iomanip>

std::string SampleRepository::nextId() {
    std::ostringstream oss;
    oss << "S-" << std::setw(3) << std::setfill('0') << nextSeq_++;
    return oss.str();
}

void SampleRepository::add(const Sample& sample) {
    samples_.push_back(sample);
}

std::vector<Sample> SampleRepository::findAll() const {
    return samples_;
}

std::optional<Sample> SampleRepository::findById(const std::string& id) const {
    for (const auto& s : samples_)
        if (s.id == id) return s;
    return std::nullopt;
}

std::vector<Sample> SampleRepository::findByNameKeyword(const std::string& keyword) const {
    std::vector<Sample> result;
    for (const auto& s : samples_)
        if (s.name.find(keyword) != std::string::npos) result.push_back(s);
    return result;
}

bool SampleRepository::exists(const std::string& id) const {
    return findById(id).has_value();
}
