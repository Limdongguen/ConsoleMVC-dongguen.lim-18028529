#pragma once
#include <vector>
#include <string>
#include "model/Item.h"

class ItemView {
public:
    void printList(const std::vector<Item>& items) const;
    void printItem(const Item& item) const;
    void printSuccess() const;
    void printError(const std::string& msg) const;
    void printMenu() const;
};
