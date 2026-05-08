#include "repository/ItemRepository.h"
#include <algorithm>

void ItemRepository::add(const Item& item) {
    items_.push_back(item);
}

std::vector<Item> ItemRepository::findAll() const {
    return items_;
}

std::optional<Item> ItemRepository::findById(int id) const {
    for (const auto& item : items_) {
        if (item.id == id) return item;
    }
    return std::nullopt;
}

bool ItemRepository::update(const Item& updated) {
    for (auto& item : items_) {
        if (item.id == updated.id) {
            item = updated;
            return true;
        }
    }
    return false;
}

bool ItemRepository::remove(int id) {
    auto it = std::remove_if(items_.begin(), items_.end(),
        [id](const Item& item) { return item.id == id; });
    if (it == items_.end()) return false;
    items_.erase(it, items_.end());
    return true;
}
