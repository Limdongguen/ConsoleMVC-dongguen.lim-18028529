#pragma once
#include <string>

struct ProductionJob {
    std::string orderId;
    std::string sampleId;
    int orderQty;
    int currentStock;
    int shortage;
    int actualProduction;  // ceil(shortage / (yield * 0.9))
    double totalTime;      // avgProductionTime * actualProduction (min)
    double yield;
};
