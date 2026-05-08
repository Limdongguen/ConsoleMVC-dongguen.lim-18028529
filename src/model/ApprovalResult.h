#pragma once
#include "model/OrderStatus.h"

struct ApprovalResult {
    bool success;
    OrderStatus newStatus;
    int currentStock;
    int shortage;
    int actualProduction;
    double totalTime;
};
