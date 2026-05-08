#pragma once
#include "service/SampleService.h"
#include "view/SampleView.h"

class SampleController {
public:
    SampleController(SampleService& service, SampleView& view);
    void run();
private:
    void doRegister();
    void doList();
    void doSearch();
    SampleService& service_;
    SampleView& view_;
};
