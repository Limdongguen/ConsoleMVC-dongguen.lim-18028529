cmake_minimum_required(VERSION 3.20)
project(console-mvc LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    src/main.cpp
    src/repository/SampleRepository.cpp
    src/repository/OrderRepository.cpp
    src/repository/InventoryRepository.cpp
    src/repository/ProductionRepository.cpp
    src/service/SampleService.cpp
    src/service/OrderService.cpp
    src/service/MonitorService.cpp
    src/service/ProductionService.cpp
    src/service/ReleaseService.cpp
    src/view/MainView.cpp
    src/view/SampleView.cpp
    src/view/OrderView.cpp
    src/view/MonitorView.cpp
    src/view/ProductionView.cpp
    src/view/ReleaseView.cpp
    src/controller/SampleController.cpp
    src/controller/OrderController.cpp
    src/controller/MonitorController.cpp
    src/controller/ProductionController.cpp
    src/controller/ReleaseController.cpp
    src/controller/MainController.cpp
)

add_executable(console-mvc ${SOURCES})
target_include_directories(console-mvc PRIVATE src)
