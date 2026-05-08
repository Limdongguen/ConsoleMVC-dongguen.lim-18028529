#include "controller/ReleaseController.h"
#include <iostream>
#include <limits>

ReleaseController::ReleaseController(ReleaseService& releaseService,
                                      SampleService& sampleService, ReleaseView& view)
    : releaseService_(releaseService), sampleService_(sampleService), view_(view) {}

void ReleaseController::run() {
    view_.printHeader();
    auto confirmed = releaseService_.getConfirmedOrders();
    auto samples   = sampleService_.getAll();
    view_.printConfirmedList(confirmed, samples);

    if (confirmed.empty()) { view_.printNoConfirmedOrders(); return; }

    int idx;
    if (!(std::cin >> idx) || idx == 0) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  취소되었습니다.\n";
        return;
    }
    if (idx < 1 || idx > static_cast<int>(confirmed.size())) {
        view_.printError("잘못된 번호입니다.");
        return;
    }

    const auto& order = confirmed[idx - 1];
    if (releaseService_.release(order.orderId)) {
        view_.printReleased(order);
    } else {
        view_.printError("출고 처리 실패.");
    }
}
