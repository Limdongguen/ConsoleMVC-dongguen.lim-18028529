#pragma once
#include "repository/SampleRepository.h"
#include "repository/OrderRepository.h"
#include "repository/InventoryRepository.h"
#include "repository/ProductionRepository.h"
#include "service/SampleService.h"
#include "service/OrderService.h"
#include "service/MonitorService.h"
#include "service/ProductionService.h"
#include "service/ReleaseService.h"
#include "view/MainView.h"
#include "view/SampleView.h"
#include "view/OrderView.h"
#include "view/MonitorView.h"
#include "view/ProductionView.h"
#include "view/ReleaseView.h"
#include "controller/SampleController.h"
#include "controller/OrderController.h"
#include "controller/MonitorController.h"
#include "controller/ProductionController.h"
#include "controller/ReleaseController.h"

class MainController {
public:
    MainController();
    void run();
private:
    SystemStats buildStats() const;

    // Repositories
    SampleRepository     sampleRepo_;
    OrderRepository      orderRepo_;
    InventoryRepository  inventoryRepo_;
    ProductionRepository productionRepo_;

    // Services
    SampleService     sampleService_;
    OrderService      orderService_;
    MonitorService    monitorService_;
    ProductionService productionService_;
    ReleaseService    releaseService_;

    // Views
    MainView       mainView_;
    SampleView     sampleView_;
    OrderView      orderView_;
    MonitorView    monitorView_;
    ProductionView productionView_;
    ReleaseView    releaseView_;

    // Sub-controllers
    SampleController     sampleCtrl_;
    OrderController      orderCtrl_;
    MonitorController    monitorCtrl_;
    ProductionController productionCtrl_;
    ReleaseController    releaseCtrl_;
};
