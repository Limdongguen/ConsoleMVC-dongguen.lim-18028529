#include "view/MonitorView.h"
#include "view/ConsoleUtils.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

void MonitorView::printHeader() const {
    printLine('=', 62);
    std::cout << color::BOLD << "  [4] 모니터링   " << nowStr() << color::RESET << "\n";
    printLine('-', 62);
}

void MonitorView::printOrderCounts(const OrderCounts& counts) const {
    std::cout << "  상태별 주문 현황\n";
    printLine('-', 62);
    int total = counts.reserved + counts.producing + counts.confirmed + counts.released;
    std::cout << "  " << statusColored("RESERVED")  << "   " << counts.reserved  << "건\n";
    std::cout << "  " << statusColored("PRODUCING") << "  " << counts.producing << "건"
              << (counts.producing > 0 ? " ← 생산라인 대기" : "") << "\n";
    std::cout << "  " << statusColored("CONFIRMED") << "  " << counts.confirmed << "건\n";
    std::cout << "  " << statusColored("RELEASED")  << "   " << counts.released  << "건\n";
    printLine('-', 62);
    std::cout << "  합계 (REJECTED 제외)   " << total << "건\n";
    printLine('-', 62);
}

void MonitorView::printInventory(const std::vector<InventoryInfo>& items) const {
    std::cout << "\n  재고 현황\n";
    printLine('-', 62);
    if (items.empty()) {
        std::cout << "  (등록된 시료 없음)\n";
        printLine('-', 62);
        return;
    }
    int maxStock = 1;
    for (const auto& i : items) maxStock = std::max(maxStock, i.stock);

    std::cout << color::CYAN
              << std::left << std::setw(20) << "  시료명"
              << std::setw(10) << "재고"
              << std::setw(8)  << "상태"
              << "잔여율\n" << color::RESET;
    printLine('-', 62);
    for (const auto& i : items) {
        int barLen = maxStock > 0 ? (i.stock * 16 / maxStock) : 0;
        std::string bar(barLen, '#');
        std::string fill(16 - barLen, '.');
        int pct = maxStock > 0 ? (i.stock * 100 / maxStock) : 0;
        std::cout << "  " << std::left << std::setw(20) << i.sampleName
                  << std::setw(10) << (std::to_string(i.stock) + " ea")
                  << std::setw(8)  << stockStatusColored(i.stockStatus)
                  << "[" << color::GREEN << bar << color::RESET << fill << "] "
                  << pct << "%\n";
    }
    printLine('-', 62);
}
