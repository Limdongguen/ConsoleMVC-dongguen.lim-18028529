#pragma once
#include <string>
#include <vector>

struct OrderCounts {
    int reserved;
    int producing;
    int confirmed;
    int released;
};

struct InventoryInfo {
    std::string sampleId;
    std::string sampleName;
    int stock;
    int totalPendingQty;   // PRODUCING 주문의 총 수량
    std::string stockStatus; // "여유" | "부족" | "고갈"
};
