#include "view/OrderView.h"
#include "view/ConsoleUtils.h"
#include <iostream>
#include <iomanip>
#include <cmath>

void OrderView::printOrderForm() const {
    printLine('=', 62);
    std::cout << color::BOLD << "  [2] 시료 주문\n" << color::RESET;
    printLine('-', 62);
}

void OrderView::printOrderConfirmation(const Sample& sample,
                                        const std::string& customer, int qty) const {
    std::cout << "\n  입력 내용 확인\n";
    printLine('-', 62);
    std::cout << "  시료     " << sample.name << " (" << sample.id << ")\n";
    std::cout << "  고객     " << customer << "\n";
    std::cout << "  수량     " << qty << " ea\n";
    printLine('-', 62);
    std::cout << "  " << color::GREEN << "[Y]" << color::RESET << " 예약 접수   "
              << color::RED << "[N]" << color::RESET << " 취소\n";
    std::cout << "  선택 > ";
}

void OrderView::printOrderCreated(const Order& order) const {
    std::cout << color::GREEN << "\n  예약 접수 완료.\n" << color::RESET;
    printLine('-', 62);
    std::cout << "  주문번호   " << order.orderId << "\n";
    std::cout << "  현재 상태  " << statusColored("RESERVED") << "\n";
    std::cout << "  ※ 재고 확인은 [3] 승인 메뉴에서 진행하세요.\n";
    printLine('-', 62);
}

void OrderView::printApprovalHeader() const {
    printLine('=', 62);
    std::cout << color::BOLD << "  [3] 주문 승인/거절\n" << color::RESET;
    printLine('-', 62);
}

void OrderView::printReservedList(const std::vector<Order>& orders,
                                   const std::vector<Sample>& samples) const {
    std::cout << "  승인 대기 중인 예약 목록 (RESERVED)\n";
    printLine('-', 62);
    if (orders.empty()) {
        std::cout << "  (대기 중인 주문 없음)\n";
        printLine('-', 62);
        return;
    }
    std::cout << color::CYAN
              << std::left
              << "  " << std::setw(5) << "번호"
              << std::setw(22) << "주문번호"
              << std::setw(14) << "고객"
              << std::setw(14) << "시료"
              << "수량\n" << color::RESET;
    printLine('-', 62);
    int idx = 1;
    for (const auto& o : orders) {
        std::string sampleName;
        for (const auto& s : samples)
            if (s.id == o.sampleId) { sampleName = s.name; break; }
        std::cout << "  " << std::left
                  << std::setw(5) << ("[" + std::to_string(idx++) + "]")
                  << std::setw(22) << o.orderId
                  << std::setw(14) << o.customerName
                  << std::setw(14) << sampleName
                  << o.quantity << " ea\n";
    }
    printLine('-', 62);
}

void OrderView::printApprovalDetail(const Order& order, const Sample& sample,
                                     int currentStock) const {
    std::cout << "\n  재고 확인 중...\n";
    printLine('-', 62);
    std::cout << "  시료       " << sample.name << "  현재 재고 " << currentStock << " ea\n";
    std::cout << "  주문 수량  " << order.quantity << " ea\n";
    if (currentStock >= order.quantity) {
        std::cout << "  " << color::GREEN
                  << "재고 충분. 즉시 출고 대기(CONFIRMED)로 전환됩니다."
                  << color::RESET << "\n";
    } else {
        int shortage = order.quantity - currentStock;
        int actualProd = static_cast<int>(std::ceil(shortage / (sample.yield * 0.9)));
        double totalTime = sample.avgProductionTime * actualProd;
        std::cout << "  " << color::YELLOW
                  << "재고 부족.  부족분 " << shortage << " ea"
                  << " → 실생산량 " << actualProd << " ea"
                  << " / " << static_cast<int>(totalTime) << " min"
                  << color::RESET << "\n";
    }
    printLine('-', 62);
    std::cout << "  " << color::GREEN << "[Y]" << color::RESET << " 승인   "
              << color::RED   << "[N]" << color::RESET << " 주문 거절\n";
    std::cout << "  선택 > ";
}

void OrderView::printApprovalResult(const Order& order, const ApprovalResult& result) const {
    if (!result.success) {
        std::cout << color::RED << "  처리 실패.\n" << color::RESET;
        return;
    }
    std::cout << color::GREEN << "\n  승인 완료.\n" << color::RESET;
    printLine('-', 62);
    std::cout << "  주문번호   " << order.orderId << "\n";
    std::cout << "  상태 변경  " << statusColored("RESERVED") << " → "
              << statusColored(statusToString(result.newStatus)) << "\n";
    if (result.newStatus == OrderStatus::PRODUCING) {
        std::cout << "  부족분 " << result.shortage
                  << " ea → 생산 라인 등록  (실생산량 " << result.actualProduction
                  << " ea / " << static_cast<int>(result.totalTime) << " min)\n";
    }
    printLine('-', 62);
}

void OrderView::printRejected(const Order& order) const {
    std::cout << color::RED << "\n  주문 거절 완료.\n" << color::RESET;
    printLine('-', 62);
    std::cout << "  주문번호   " << order.orderId << "\n";
    std::cout << "  상태 변경  " << statusColored("RESERVED")
              << " → " << statusColored("REJECTED") << "\n";
    printLine('-', 62);
}

void OrderView::printNoReservedOrders() const {
    std::cout << "  " << color::YELLOW << "대기 중인 주문이 없습니다." << color::RESET << "\n";
}

void OrderView::printError(const std::string& msg) const {
    std::cout << "  " << color::RED << "오류: " << msg << color::RESET << "\n";
}
