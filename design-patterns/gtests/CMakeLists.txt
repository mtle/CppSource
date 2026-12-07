# gtests/CMakeLists.txt

cmake_minimum_required(VERSION 3.23 FATAL_ERROR)

# ------------------ Project Name ------------------
set(PROJECT_NAME gtest_tests)

# ------------------ Project Setup ------------------
project(${PROJECT_NAME} VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

find_package(GTest REQUIRED)

add_executable(${PROJECT_NAME} gtest_tests.cpp)
target_link_libraries(
    ${PROJECT_NAME}
    PRIVATE
    creational
    GTest::gtest_main
)

include (GoogleTest)
gtest_discover_tests(${PROJECT_NAME})

# vi: set ts=4 sw=4 :
