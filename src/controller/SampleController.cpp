#include "controller/SampleController.h"
#include <iostream>
#include <string>
#include <limits>

SampleController::SampleController(SampleService& service, SampleView& view)
    : service_(service), view_(view) {}

void SampleController::run() {
    int choice;
    do {
        view_.printSubMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            choice = -1; continue;
        }
        switch (choice) {
        case 1: doRegister(); break;
        case 2: doList();     break;
        case 3: doSearch();   break;
        case 0: break;
        default: view_.printError("잘못된 입력입니다."); break;
        }
    } while (choice != 0);
}

void SampleController::doRegister() {
    std::string name;
    double avgTime, yield;
    int initialStock;
    std::cout << "\n  시료명: ";        std::cin >> name;
    std::cout << "  평균생산시간(min/ea): "; std::cin >> avgTime;
    std::cout << "  수율(0.0~1.0): ";   std::cin >> yield;
    std::cout << "  초기 재고(ea): ";   std::cin >> initialStock;

    if (avgTime <= 0) { view_.printError("평균 생산시간은 0보다 커야 합니다."); return; }
    if (yield <= 0 || yield > 1) { view_.printError("수율은 0 초과 1 이하여야 합니다."); return; }
    if (initialStock < 0) { view_.printError("초기 재고는 0 이상이어야 합니다."); return; }

    auto sample = service_.registerSample(name, avgTime, yield, initialStock);
    view_.printRegistered(sample, initialStock);
}

void SampleController::doList() {
    auto samples = service_.getAll();
    auto stock   = service_.getAllStock();
    view_.printList(samples, stock);
}

void SampleController::doSearch() {
    std::string keyword;
    std::cout << "\n  검색어: ";
    std::cin >> keyword;
    auto results = service_.searchByName(keyword);
    auto stock   = service_.getAllStock();
    view_.printSearchResults(results, stock);
}
