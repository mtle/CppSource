set (PROJECT_NAME test_object)
project (
    ${PROJECT_NAME}
    VERSION 1.0
    DESCRIPTION "test object lib"
    LANGUAGES CXX
)

# add the library target
add_library(${PROJECT_NAME} OBJECT)

# add sources to the library target
target_sources(${PROJECT_NAME} PRIVATE test_object.cpp)

# define the C++ standard needed to compile this library and make it visible to
# dependers
target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_20)

# set the include directories
target_include_directories(
    ${PROJECT_NAME}
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)
#    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/test_object

# vi: set ts=4 sw=4 et:
