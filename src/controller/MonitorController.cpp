#include "controller/MonitorController.h"

MonitorController::MonitorController(MonitorService& service, MonitorView& view)
    : service_(service), view_(view) {}

void MonitorController::run() {
    view_.printHeader();
    auto counts    = service_.getOrderCounts();
    auto inventory = service_.getInventoryStatus();
    view_.printOrderCounts(counts);
    view_.printInventory(inventory);
}
