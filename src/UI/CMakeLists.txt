cmake_minimum_required(VERSION 3.19)
project(lab3_gui LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(lab3_gui
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.hpp
    mainwindow.ui

    MainScreenWidget.ui
    MainScreenWidget.hpp
    MainScreenWidget.cpp

    LinearFormWidget.ui
    LinearFormWidget.hpp
    LinearFormWidget.cpp


    AdjustmentFireWidget.hpp
    AdjustmentFireWidget.cpp
    AdjustmentFireWidget.ui
    NumberDelegate.hpp
    numberdelegate.cpp
    TrajectoryDialog.hpp
    TrajectoryDialog.cpp
)

target_link_libraries(lab3_gui
    PRIVATE
        Qt::Core
        Qt::Widgets
)

target_include_directories(lab3_gui PRIVATE
    "D:/2_semester/lab_2/src/core/Sequence"
    "D:/2_semester/lab_2/src/core/Array"
    "D:/2_semester/lab_2/src/core/List"
    "D:/2_semester/lab_2/src/core"
    #"D:/2_semester/lab_3/src/core"
    "D:/lab_3_Mark_Edition/src/core"
)

install(TARGETS lab3_gui
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET lab3_gui
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})