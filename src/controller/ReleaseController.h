#pragma once
#include "service/ReleaseService.h"
#include "service/SampleService.h"
#include "view/ReleaseView.h"

class ReleaseController {
public:
    ReleaseController(ReleaseService& releaseService, SampleService& sampleService,
                      ReleaseView& view);
    void run();
private:
    ReleaseService& releaseService_;
    SampleService&  sampleService_;
    ReleaseView&    view_;
};
