#include "view/ReleaseView.h"
#include "view/ConsoleUtils.h"
#include <iostream>
#include <iomanip>

void ReleaseView::printHeader() const {
    printLine('=', 62);
    std::cout << color::BOLD << "  [6] 출고 처리\n" << color::RESET;
    printLine('-', 62);
}

void ReleaseView::printConfirmedList(const std::vector<Order>& orders,
                                      const std::vector<Sample>& samples) const {
    std::cout << "  출고 가능 주문 (CONFIRMED)\n";
    printLine('-', 62);
    if (orders.empty()) {
        std::cout << "  (출고 가능 주문 없음)\n";
        printLine('-', 62);
        return;
    }
    std::cout << color::CYAN
              << std::left
              << "  " << std::setw(5) << "번호"
              << std::setw(22) << "주문번호"
              << std::setw(16) << "고객"
              << std::setw(16) << "시료"
              << "수량\n" << color::RESET;
    printLine('-', 62);
    int idx = 1;
    for (const auto& o : orders) {
        std::string sampleName;
        for (const auto& s : samples)
            if (s.id == o.sampleId) { sampleName = s.name; break; }
        std::cout << "  " << std::left
                  << std::setw(5)  << ("[" + std::to_string(idx++) + "]")
                  << std::setw(22) << o.orderId
                  << std::setw(16) << o.customerName
                  << std::setw(16) << sampleName
                  << o.quantity << " ea\n";
    }
    printLine('-', 62);
    std::cout << "  출고할 번호 입력 (0=취소) > ";
}

void ReleaseView::printReleased(const Order& order) const {
    std::cout << color::GREEN << "\n  출고 처리 완료.\n" << color::RESET;
    printLine('-', 62);
    std::cout << "  주문번호   " << order.orderId << "\n";
    std::cout << "  출고 수량  " << order.quantity << " ea\n";
    std::cout << "  처리 일시  " << nowStr() << "\n";
    std::cout << "  상태       " << statusColored("CONFIRMED")
              << " → " << statusColored("RELEASED") << "\n";
    printLine('-', 62);
}

void ReleaseView::printNoConfirmedOrders() const {
    std::cout << "  " << color::YELLOW << "출고 가능한 주문이 없습니다." << color::RESET << "\n";
}

void ReleaseView::printError(const std::string& msg) const {
    std::cout << "  " << color::RED << "오류: " << msg << color::RESET << "\n";
}
