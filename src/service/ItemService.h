#pragma once
#include <vector>
#include <optional>
#include <string>
#include "model/Item.h"
#include "repository/ItemRepository.h"

class ItemService {
public:
    explicit ItemService(ItemRepository& repo);
    Item createItem(const std::string& name, int value);
    std::vector<Item> getAll() const;
    std::optional<Item> getById(int id) const;
    bool updateItem(int id, const std::string& name, int value);
    bool deleteItem(int id);
private:
    ItemRepository& repo_;
    int nextId_ = 1;
};
