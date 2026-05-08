#include "view/SampleView.h"
#include "view/ConsoleUtils.h"
#include <iostream>
#include <iomanip>

void SampleView::printSubMenu() const {
    printLine('=', 62);
    std::cout << color::BOLD << "  [1] 시료 관리\n" << color::RESET;
    printLine('-', 62);
    std::cout << "  " << color::CYAN << "[1]" << color::RESET << " 시료 등록   "
              << color::CYAN << "[2]" << color::RESET << " 시료 목록   "
              << color::CYAN << "[3]" << color::RESET << " 시료 검색   "
              << color::RED  << "[0]" << color::RESET << " 뒤로\n";
    std::cout << "  선택 > ";
}

static void printSampleTable(const std::vector<Sample>& samples,
                              const std::map<std::string, int>& stock) {
    if (samples.empty()) {
        std::cout << "  (등록된 시료 없음)\n";
        return;
    }
    std::cout << color::CYAN
              << std::left
              << "  " << std::setw(8) << "ID"
              << std::setw(20) << "시료명"
              << std::setw(14) << "생산시간(min/ea)"
              << std::setw(8)  << "수율"
              << "현재 재고\n" << color::RESET;
    printLine('-', 62);
    for (const auto& s : samples) {
        int qty = stock.count(s.id) ? stock.at(s.id) : 0;
        std::cout << "  " << std::left
                  << std::setw(8) << s.id
                  << std::setw(20) << s.name
                  << std::setw(14) << s.avgProductionTime
                  << std::setw(8)  << s.yield
                  << qty << " ea\n";
    }
}

void SampleView::printList(const std::vector<Sample>& samples,
                            const std::map<std::string, int>& stock) const {
    std::cout << "\n  등록 시료 목록 (총 " << samples.size() << "종)\n";
    printLine('-', 62);
    printSampleTable(samples, stock);
    printLine('-', 62);
}

void SampleView::printRegistered(const Sample& sample, int initialStock) const {
    std::cout << color::GREEN << "\n  시료 등록 완료.\n" << color::RESET;
    printLine('-', 62);
    std::cout << "  ID: " << sample.id
              << "  이름: " << sample.name
              << "  생산시간: " << sample.avgProductionTime << " min/ea"
              << "  수율: " << sample.yield
              << "  초기재고: " << initialStock << " ea\n";
    printLine('-', 62);
}

void SampleView::printSearchResults(const std::vector<Sample>& samples,
                                     const std::map<std::string, int>& stock) const {
    if (samples.empty()) {
        std::cout << "  " << color::YELLOW << "검색 결과가 없습니다." << color::RESET << "\n";
        return;
    }
    std::cout << "\n  검색 결과 (" << samples.size() << "건)\n";
    printLine('-', 62);
    printSampleTable(samples, stock);
    printLine('-', 62);
}

void SampleView::printError(const std::string& msg) const {
    std::cout << "  " << color::RED << "오류: " << msg << color::RESET << "\n";
}
