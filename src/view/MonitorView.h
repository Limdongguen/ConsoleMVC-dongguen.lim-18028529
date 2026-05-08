#pragma once
#include <vector>
#include "model/MonitorData.h"

class MonitorView {
public:
    void printHeader() const;
    void printOrderCounts(const OrderCounts& counts) const;
    void printInventory(const std::vector<InventoryInfo>& items) const;
};
