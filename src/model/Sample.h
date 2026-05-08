#pragma once
#include <string>

struct Sample {
    std::string id;            // "S-001"
    std::string name;
    double avgProductionTime;  // min/ea
    double yield;              // 0.0 ~ 1.0
};
