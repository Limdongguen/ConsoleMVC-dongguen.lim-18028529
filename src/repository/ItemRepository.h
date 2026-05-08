#pragma once
#include <vector>
#include <optional>
#include "model/Item.h"

class ItemRepository {
public:
    void add(const Item& item);
    std::vector<Item> findAll() const;
    std::optional<Item> findById(int id) const;
    bool update(const Item& item);
    bool remove(int id);
private:
    std::vector<Item> items_;
};
