#include "controller/MainController.h"
#include <iostream>
#include <limits>

MainController::MainController()
    : sampleService_(sampleRepo_, inventoryRepo_),
      orderService_(orderRepo_, sampleRepo_, inventoryRepo_, productionRepo_),
      monitorService_(orderRepo_, sampleRepo_, inventoryRepo_),
      productionService_(productionRepo_, orderRepo_, inventoryRepo_),
      releaseService_(orderRepo_),
      sampleCtrl_(sampleService_, sampleView_),
      orderCtrl_(orderService_, sampleService_, orderView_),
      monitorCtrl_(monitorService_, monitorView_),
      productionCtrl_(productionService_, sampleService_, productionView_),
      releaseCtrl_(releaseService_, sampleService_, releaseView_)
{
    // 데모용 시료 3종 사전 등록
    sampleService_.registerSample("실리콘 웨이퍼-8인치", 0.5, 0.92, 480);
    sampleService_.registerSample("GaN 에피택셜-4인치", 0.3, 0.78, 220);
    sampleService_.registerSample("SiC 파워기판-6인치", 0.8, 0.92,  30);
}

SystemStats MainController::buildStats() const {
    return {
        sampleService_.totalSamples(),
        inventoryRepo_.totalStock(),
        orderService_.totalOrdersExceptRejected(),
        productionService_.queueSize()
    };
}

void MainController::run() {
    int choice;
    do {
        mainView_.printMenu(buildStats());
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            choice = -1; continue;
        }
        std::cout << "\n";
        switch (choice) {
        case 1: sampleCtrl_.run();       break;
        case 2: orderCtrl_.placeOrder(); break;
        case 3: orderCtrl_.processApproval(); break;
        case 4: monitorCtrl_.run();      break;
        case 5: productionCtrl_.run();   break;
        case 6: releaseCtrl_.run();      break;
        case 0: std::cout << "  시스템을 종료합니다.\n"; break;
        default: mainView_.printError("잘못된 입력입니다."); break;
        }
        if (choice != 0 && choice != -1)
            std::cout << "\n";
    } while (choice != 0);
}
