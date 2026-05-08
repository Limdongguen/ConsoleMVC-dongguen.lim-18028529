#pragma once
#include "service/ItemService.h"
#include "view/ItemView.h"

class ItemController {
public:
    ItemController(ItemService& service, ItemView& view);
    void listItems() const;
    void addItem();
    void updateItem();
    void deleteItem();
private:
    ItemService& service_;
    ItemView& view_;
};
