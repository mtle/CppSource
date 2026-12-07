set (PROJECT_NAME behavioral)
project (
    ${PROJECT_NAME}
    VERSION 1.0
    DESCRIPTION "behavioral interface lib"
    LANGUAGES CXX
)

# Create a library target
add_library(${PROJECT_NAME} INTERFACE)

# expose the include directories
target_include_directories(${PROJECT_NAME} INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
# expose the minimum C++ standard needed to compile this library
target_compile_features(${PROJECT_NAME} INTERFACE cxx_std_20)


# vi: set ts=4 sw=4 et:
