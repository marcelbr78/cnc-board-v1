cmake_minimum_required(VERSION 3.21)
project(CNCBoard VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt5 5.15 REQUIRED COMPONENTS Core Gui Widgets SerialPort Test)

add_library(cncboard_core
    src/core/GeometryEngine.cpp
    src/core/GRBLSimulator.cpp
    src/core/LayerController.cpp
    src/core/ProfileManager.cpp
    src/core/ToolpathGenerator.cpp
)
target_include_directories(cncboard_core PUBLIC src)
target_link_libraries(cncboard_core PUBLIC Qt5::Core)

add_executable(cnc-board
    src/app/main.cpp
    src/app/MainWindow.cpp
    src/app/MainWindow.h
    src/app/ToolpathView.cpp
    src/app/ToolpathView.h
)
target_include_directories(cnc-board PRIVATE src)
target_link_libraries(cnc-board PRIVATE cncboard_core Qt5::Core Qt5::Gui Qt5::Widgets Qt5::SerialPort)

enable_testing()
add_executable(cncboard_tests tests/test_core.cpp)
target_include_directories(cncboard_tests PRIVATE src)
target_link_libraries(cncboard_tests PRIVATE cncboard_core Qt5::Core Qt5::Test)
add_test(NAME cncboard_tests COMMAND cncboard_tests)

install(TARGETS cnc-board RUNTIME DESTINATION bin)
