project (test)

add_library(${PROJECT_NAME} test.cpp)
# add_library(${PROJECT_NAME} OBJECT test.cpp)
target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(${PROJECT_NAME} PUBLIC TEST)

# vi: set ts=4 sw=4 et:
