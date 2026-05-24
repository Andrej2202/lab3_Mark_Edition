cmake_minimum_required(VERSION 3.16)
project(Lab3_LinearForm LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Отключаем тесты для внешних проектов ДО их обработки
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)


set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
add_subdirectory(googletest)


include(FetchContent)
FetchContent_Declare(
    sequence_repo
    GIT_REPOSITORY https://github.com/Andrej2202/2-semester
    GIT_TAG        main
)

set(BUILD_TESTING OFF CACHE BOOL "" FORCE)

# Только скачиваем файлы, НЕ запускаем их CMakeLists.txt
FetchContent_MakeAvailable(sequence_repo)

# Формируем абсолютные пути к заголовкам sequence_repo
set(SEQ_BASE "${sequence_repo_SOURCE_DIR}/lab_2/src/core")


add_subdirectory(src/UI)

add_executable(Lab3LinearTests
    tests/LinearForm_tests.cpp
)
add_executable(Lab3VectorTests
    tests/Vector_tests.cpp
)

target_include_directories(Lab3LinearTests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core
    ${SEQ_BASE}
    ${SEQ_BASE}/Sequence
    ${SEQ_BASE}/Array
    ${SEQ_BASE}/List
    ${SEQ_BASE}/BitSequence
)

target_include_directories(Lab3VectorTests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core
    ${SEQ_BASE}
    ${SEQ_BASE}/Sequence
    ${SEQ_BASE}/Array
    ${SEQ_BASE}/List
    ${SEQ_BASE}/BitSequence
)
target_link_libraries(Lab3LinearTests PRIVATE
    gtest gtest_main
)

target_link_libraries(Lab3VectorTests PRIVATE
    gtest gtest_main
)

add_executable(Lab3BallisticTests
    tests/BallisticSimulator_tests.cpp
)
target_include_directories(Lab3BallisticTests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core
    ${SEQ_BASE}
    ${SEQ_BASE}/Sequence
    ${SEQ_BASE}/Array
    ${SEQ_BASE}/List
    ${SEQ_BASE}/BitSequence
)
target_link_libraries(Lab3BallisticTests PRIVATE 
    gtest gtest_main
)


enable_testing()
add_test(NAME Lab3LinearTests COMMAND Lab3LinearTests)
add_test(NAME Lab3VectorTests COMMAND Lab3VectorTests)
add_test(NAME Lab3BallisticTests COMMAND Lab3BallisticTests)

# --output-on-failure -V

# cmake -G "MinGW Makefiles" -B build -DCMAKE_PREFIX_PATH="D:\Qt\6.11.0\mingw_64"

# D:\Qt\6.11.0\mingw_64\bin\windeployqt.exe lab3_gui.exe