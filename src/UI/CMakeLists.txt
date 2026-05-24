cmake_minimum_required(VERSION 3.19)
project(lab3_gui LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(lab3_gui
    
    main.cpp

    mainwindow.cpp 
    mainwindow.hpp 
    mainwindow.ui

    MainScreenWidget.cpp 
    MainScreenWidget.hpp 
    MainScreenWidget.ui

    LinearFormWidget.cpp 
    LinearFormWidget.hpp 
    LinearFormWidget.ui

    AdjustmentFireWidget.cpp 
    AdjustmentFireWidget.hpp 
    AdjustmentFireWidget.ui

    numberdelegate.cpp 
    NumberDelegate.hpp

    TrajectoryDialog.cpp 
    TrajectoryDialog.hpp
)

target_link_libraries(lab3_gui PRIVATE Qt6::Core Qt6::Widgets)



target_include_directories(lab3_gui PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../core
    ${SEQ_BASE}
    ${SEQ_BASE}/Sequence
    ${SEQ_BASE}/Array
    ${SEQ_BASE}/List
    ${SEQ_BASE}/BitSequence
)

install(TARGETS lab3_gui
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET lab3_gui
    OUTPUT_SCRIPT 
    deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})