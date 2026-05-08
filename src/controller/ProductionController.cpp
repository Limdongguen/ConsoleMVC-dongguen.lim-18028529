#include "controller/ProductionController.h"
#include <iostream>
#include <string>

ProductionController::ProductionController(ProductionService& service,
                                            SampleService& sampleService, ProductionView& view)
    : service_(service), sampleService_(sampleService), view_(view) {}

void ProductionController::run() {
    view_.printHeader();
    auto current = service_.getCurrentJob();
    auto waiting = service_.getWaitingJobs();
    auto samples = sampleService_.getAll();
    view_.printProductionLine(current, waiting, samples);

    if (!current) return;

    std::string input;
    std::cin >> input;
    if (input == "C" || input == "c") {
        auto job = *current;
        if (service_.completeCurrentJob()) {
            view_.printCompleted(job);
        } else {
            view_.printError("생산 완료 처리 실패.");
        }
    }
}
