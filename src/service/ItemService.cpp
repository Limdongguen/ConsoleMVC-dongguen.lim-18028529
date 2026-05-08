#include "service/ItemService.h"

ItemService::ItemService(ItemRepository& repo) : repo_(repo) {}

Item ItemService::createItem(const std::string& name, int value) {
    Item item{ nextId_++, name, value };
    repo_.add(item);
    return item;
}

std::vector<Item> ItemService::getAll() const {
    return repo_.findAll();
}

std::optional<Item> ItemService::getById(int id) const {
    return repo_.findById(id);
}

bool ItemService::updateItem(int id, const std::string& name, int value) {
    if (!repo_.findById(id)) return false;
    return repo_.update(Item{ id, name, value });
}

bool ItemService::deleteItem(int id) {
    return repo_.remove(id);
}
