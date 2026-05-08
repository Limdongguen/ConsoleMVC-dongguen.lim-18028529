#pragma once
#include <vector>
#include <map>
#include <string>
#include "model/Sample.h"

class SampleView {
public:
    void printSubMenu() const;
    void printList(const std::vector<Sample>& samples,
                   const std::map<std::string, int>& stock) const;
    void printRegistered(const Sample& sample, int initialStock) const;
    void printSearchResults(const std::vector<Sample>& samples,
                            const std::map<std::string, int>& stock) const;
    void printError(const std::string& msg) const;
};
