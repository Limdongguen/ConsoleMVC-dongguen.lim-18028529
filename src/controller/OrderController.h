#pragma once
#include "service/OrderService.h"
#include "service/SampleService.h"
#include "view/OrderView.h"

class OrderController {
public:
    OrderController(OrderService& orderService, SampleService& sampleService, OrderView& view);
    void placeOrder();
    void processApproval();
private:
    OrderService&  orderService_;
    SampleService& sampleService_;
    OrderView&     view_;
};
