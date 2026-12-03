cmake_minimum_required(VERSION 3.15)

set(CMAKE_CXX_COMPILER /usr/bin/clang++)
set(CMAKE_C_COMPILER /usr/bin/clang)

# ------------------ Project Name ------------------
set(PROJECT_NAME "builder")

# ------------------ Project Setup ------------------
project(${PROJECT_NAME} VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_STANDARD 20)
# ------------------ Build Target ------------------
add_executable(${PROJECT_NAME} 
    Facets.cpp
    Person.cpp
    PersonBuilder.cpp
)

# ------------------ Compiler Warnings ------------------
# ------------------ Compiler IDs -----------------------
# https://cmake.org/cmake/help/latest/variable/CMAKE_LANG_COMPILER_ID.html
# ------------------ Compiler Warnings ------------------
if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    target_compile_options(${PROJECT_NAME} PRIVATE /W3 /wd4820 /wd4626 /wd5027 /wd4625 /wd5045 /wd4365)
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall)
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall)
endif()

#if(MSVC)
#    target_compile_options(${PROJECT_NAME} PRIVATE /W3 /wd4820 /wd4626 /wd5027 /wd4625 /wd5045 /wd4365)
#else()
#    target_compile_options(${PROJECT_NAME} PRIVATE -Wall)
#endif()


# ------------------ Output Directory ------------------
set_target_properties(${PROJECT_NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# vi: set ts=4 sw=4 et:
