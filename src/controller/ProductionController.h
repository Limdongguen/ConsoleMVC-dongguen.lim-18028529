#pragma once
#include "service/ProductionService.h"
#include "service/SampleService.h"
#include "view/ProductionView.h"

class ProductionController {
public:
    ProductionController(ProductionService& service, SampleService& sampleService,
                         ProductionView& view);
    void run();
private:
    ProductionService& service_;
    SampleService&     sampleService_;
    ProductionView&    view_;
};
