#pragma once
#include "service/MonitorService.h"
#include "view/MonitorView.h"

class MonitorController {
public:
    MonitorController(MonitorService& service, MonitorView& view);
    void run();
private:
    MonitorService& service_;
    MonitorView&    view_;
};
