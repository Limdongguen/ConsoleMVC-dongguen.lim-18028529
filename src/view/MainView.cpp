#include "view/MainView.h"
#include "view/ConsoleUtils.h"
#include <iostream>
#include <iomanip>

void MainView::printMenu(const SystemStats& stats) const {
    printLine('=', 62);
    std::cout << color::BOLD << color::CYAN
              << "        반도체 시료 생산주문관리 시스템\n"
              << color::RESET;
    printLine('=', 62);
    std::cout << "  시스템 현황   " << nowStr() << "\n\n";
    std::cout << "  등록 시료  "
              << color::YELLOW << std::setw(4) << stats.sampleCount << "종" << color::RESET
              << "       총 재고   "
              << color::GREEN << stats.totalStock << " ea" << color::RESET << "\n";
    std::cout << "  전체 주문  "
              << color::YELLOW << std::setw(4) << stats.orderCount << "건" << color::RESET
              << "       생산라인  "
              << color::CYAN << stats.productionQueueSize << "건 대기" << color::RESET << "\n";
    printLine('-', 62);
    std::cout << "\n";
    std::cout << "  " << color::CYAN << "[1]" << color::RESET << " 시료 관리          "
              << color::CYAN << "[2]" << color::RESET << " 시료 주문\n";
    std::cout << "  " << color::CYAN << "[3]" << color::RESET << " 주문 승인/거절      "
              << color::CYAN << "[4]" << color::RESET << " 모니터링\n";
    std::cout << "  " << color::CYAN << "[5]" << color::RESET << " 생산라인 조회      "
              << color::CYAN << "[6]" << color::RESET << " 출고 처리\n";
    std::cout << "  " << color::RED  << "[0]" << color::RESET << " 종료\n";
    printLine('-', 62);
    std::cout << "  선택 > ";
}

void MainView::printError(const std::string& msg) const {
    std::cout << "  " << color::RED << "오류: " << msg << color::RESET << "\n";
}
