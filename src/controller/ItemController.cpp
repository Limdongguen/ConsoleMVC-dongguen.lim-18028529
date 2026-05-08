#include "controller/ItemController.h"
#include <iostream>
#include <string>

ItemController::ItemController(ItemService& service, ItemView& view)
    : service_(service), view_(view) {}

void ItemController::listItems() const {
    view_.printList(service_.getAll());
}

void ItemController::addItem() {
    std::string name;
    int value;
    std::cout << "  이름: ";
    std::cin >> name;
    std::cout << "  가격: ";
    std::cin >> value;
    auto item = service_.createItem(name, value);
    view_.printItem(item);
    view_.printSuccess();
}

void ItemController::updateItem() {
    int id, value;
    std::string name;
    std::cout << "  수정할 ID: ";
    std::cin >> id;
    std::cout << "  새 이름: ";
    std::cin >> name;
    std::cout << "  새 가격: ";
    std::cin >> value;
    if (service_.updateItem(id, name, value))
        view_.printSuccess();
    else
        view_.printError("해당 ID가 없습니다.");
}

void ItemController::deleteItem() {
    int id;
    std::cout << "  삭제할 ID: ";
    std::cin >> id;
    if (service_.deleteItem(id))
        view_.printSuccess();
    else
        view_.printError("해당 ID가 없습니다.");
}
