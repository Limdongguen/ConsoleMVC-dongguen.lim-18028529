#include "view/ProductionView.h"
#include "view/ConsoleUtils.h"
#include <iostream>
#include <iomanip>

static std::string getSampleName(const std::string& id, const std::vector<Sample>& samples) {
    for (const auto& s : samples)
        if (s.id == id) return s.name;
    return id;
}

void ProductionView::printHeader() const {
    printLine('=', 62);
    std::cout << color::BOLD << "  [5] 생산라인 조회   FIFO 방식\n" << color::RESET;
    printLine('-', 62);
}

void ProductionView::printProductionLine(const std::optional<ProductionJob>& current,
                                          const std::vector<ProductionJob>& waiting,
                                          const std::vector<Sample>& samples) const {
    std::cout << "  생산라인 1개 (단일 라인)   현재 상태: ";
    if (current) std::cout << color::GREEN << "RUNNING" << color::RESET << "\n";
    else         std::cout << color::YELLOW << "IDLE" << color::RESET << "\n";
    printLine('-', 62);

    if (current) {
        std::cout << color::CYAN << "  현재 처리 중\n" << color::RESET;
        printLine('-', 62);
        const auto& j = *current;
        std::cout << "  주문번호   " << j.orderId << "\n";
        std::cout << "  시료       " << getSampleName(j.sampleId, samples) << "\n";
        std::cout << "  주문량     " << j.orderQty << " ea"
                  << "   재고 " << j.currentStock << " ea"
                  << " → 부족 " << j.shortage << " ea\n";
        std::cout << "  실생산량   " << j.actualProduction << " ea"
                  << "  (수율 " << j.yield << " / " << static_cast<int>(j.totalTime) << " min)\n";
        printLine('-', 62);
    } else {
        std::cout << "  (현재 생산 중인 작업 없음)\n";
        printLine('-', 62);
    }

    std::cout << "  대기 중인 주문 (FIFO 순)  " << waiting.size() << "건\n";
    if (!waiting.empty()) {
        printLine('-', 62);
        std::cout << color::CYAN
                  << std::left
                  << "  " << std::setw(5) << "순서"
                  << std::setw(22) << "주문번호"
                  << std::setw(16) << "시료"
                  << std::setw(10) << "주문량"
                  << std::setw(8)  << "부족분"
                  << "실생산량\n" << color::RESET;
        printLine('-', 62);
        int idx = 1;
        for (const auto& j : waiting) {
            std::cout << "  " << std::left
                      << std::setw(5)  << idx++
                      << std::setw(22) << j.orderId
                      << std::setw(16) << getSampleName(j.sampleId, samples)
                      << std::setw(10) << (std::to_string(j.orderQty) + " ea")
                      << std::setw(8)  << (std::to_string(j.shortage) + " ea")
                      << j.actualProduction << " ea\n";
        }
    }
    printLine('-', 62);
    if (current) {
        std::cout << "  " << color::GREEN << "[C]" << color::RESET
                  << " 현재 작업 생산 완료 처리   "
                  << color::RED << "[0]" << color::RESET << " 뒤로\n";
    } else {
        std::cout << "  " << color::RED << "[0]" << color::RESET << " 뒤로\n";
    }
    std::cout << "  선택 > ";
}

void ProductionView::printCompleted(const ProductionJob& job) const {
    std::cout << color::GREEN << "\n  생산 완료 처리.\n" << color::RESET;
    printLine('-', 62);
    std::cout << "  주문번호   " << job.orderId << "\n";
    std::cout << "  생산량     " << job.actualProduction << " ea (양품 "
              << static_cast<int>(job.actualProduction * job.yield) << " ea)\n";
    std::cout << "  주문 상태  " << statusColored("PRODUCING")
              << " → " << statusColored("CONFIRMED") << "\n";
    printLine('-', 62);
}

void ProductionView::printError(const std::string& msg) const {
    std::cout << "  " << color::RED << "오류: " << msg << color::RESET << "\n";
}
