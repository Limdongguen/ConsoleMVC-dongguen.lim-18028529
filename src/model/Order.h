#pragma once
#include <string>
#include "model/OrderStatus.h"

struct Order {
    std::string orderId;       // "ORD-20260508-0001"
    std::string sampleId;
    std::string customerName;
    int quantity;
    OrderStatus status;
};
