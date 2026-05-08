#include "controller/OrderController.h"
#include <iostream>
#include <string>
#include <limits>

OrderController::OrderController(OrderService& orderService,
                                  SampleService& sampleService, OrderView& view)
    : orderService_(orderService), sampleService_(sampleService), view_(view) {}

void OrderController::placeOrder() {
    view_.printOrderForm();
    std::string sampleId, customer;
    int qty;

    std::cout << "  시료 ID > ";
    std::cin >> sampleId;

    auto sampleOpt = sampleService_.getById(sampleId);
    if (!sampleOpt) { view_.printError("존재하지 않는 시료 ID입니다."); return; }

    std::cout << "  고객명  > "; std::cin >> customer;
    std::cout << "  수량    > "; std::cin >> qty;
    if (qty <= 0) { view_.printError("수량은 1 이상이어야 합니다."); return; }

    view_.printOrderConfirmation(*sampleOpt, customer, qty);
    char confirm;
    std::cin >> confirm;
    if (confirm != 'Y' && confirm != 'y') {
        std::cout << "  취소되었습니다.\n";
        return;
    }

    auto order = orderService_.createOrder(sampleId, customer, qty);
    view_.printOrderCreated(order);
}

void OrderController::processApproval() {
    view_.printApprovalHeader();
    auto reserved = orderService_.getReservedOrders();
    auto samples  = sampleService_.getAll();
    view_.printReservedList(reserved, samples);

    if (reserved.empty()) { view_.printNoReservedOrders(); return; }

    int idx;
    std::cout << "  승인할 번호 > ";
    if (!(std::cin >> idx) || idx < 1 || idx > static_cast<int>(reserved.size())) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        view_.printError("잘못된 번호입니다.");
        return;
    }

    const auto& order = reserved[idx - 1];
    auto sampleOpt = sampleService_.getById(order.sampleId);
    if (!sampleOpt) { view_.printError("시료 정보를 찾을 수 없습니다."); return; }

    int currentStock = sampleService_.getStock(order.sampleId);
    view_.printApprovalDetail(order, *sampleOpt, currentStock);

    char confirm;
    std::cin >> confirm;
    if (confirm == 'Y' || confirm == 'y') {
        auto result = orderService_.approveOrder(order.orderId);
        view_.printApprovalResult(order, result);
    } else {
        orderService_.rejectOrder(order.orderId);
        view_.printRejected(order);
    }
}
