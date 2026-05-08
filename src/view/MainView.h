#pragma once
#include <string>
#include "model/SystemStats.h"

class MainView {
public:
    void printMenu(const SystemStats& stats) const;
    void printError(const std::string& msg) const;
};
