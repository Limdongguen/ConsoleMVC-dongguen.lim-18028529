#include "view/ItemView.h"
#include <iostream>
#include <iomanip>

void ItemView::printList(const std::vector<Item>& items) const {
    if (items.empty()) {
        std::cout << "  (항목 없음)\n";
        return;
    }
    std::cout << "  ID  | 이름                     | 가격\n";
    std::cout << "  ----|--------------------------|------\n";
    for (const auto& item : items) {
        std::cout << "  " << std::setw(3) << item.id
                  << " | " << std::left << std::setw(24) << item.name
                  << " | " << item.value << "\n";
    }
    std::cout << std::right;
}

void ItemView::printItem(const Item& item) const {
    std::cout << "  [ID=" << item.id << "] " << item.name
              << " / 가격: " << item.value << "\n";
}

void ItemView::printSuccess() const {
    std::cout << "  완료.\n";
}

void ItemView::printError(const std::string& msg) const {
    std::cout << "  오류: " << msg << "\n";
}

void ItemView::printMenu() const {
    std::cout << "\n=== Item 관리 ===\n";
    std::cout << " [1] 목록 조회  [2] 추가  [3] 수정  [4] 삭제  [0] 종료\n";
    std::cout << "선택: ";
}
