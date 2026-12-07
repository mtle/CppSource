# Top level CMakeLists
cmake_minimum_required(VERSION 3.23 FATAL_ERROR)

# ------------------ Project Name ------------------
set(PROJECT_NAME "practice")

# ------------------ Project Setup ------------------
project(${PROJECT_NAME} VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_custom_target(print_config ALL
  # Prints "Config is Debug" in this single-config case
  COMMAND ${CMAKE_COMMAND} -E echo "Config is $<CONFIG>"
  VERBATIM
)

# ------------------ System names -----------------------
if(APPLE)
  # macOS
  message(STATUS "=== MacOS ===")
elseif(BSD)
  # FreeBSD, NetBSD, OpenBSD, etc.
  message(STATUS "=== BSD ===")
elseif(LINUX)
  # Linux
  message(STATUS "=== Linux ===")
elseif(UNIX)
  # Linux, BSD, etc. (including macOS if not trapped above)
  message(STATUS "=== UNIX ===")
elseif(WIN32)
  # Windows
  message(STATUS "=== Windows ===")
else()
  message(FATAL_ERROR "Unsupported system: ${CMAKE_SYSTEM_NAME}")
endif()

# ------------------ Compiler IDs -----------------------
# https://cmake.org/cmake/help/latest/variable/CMAKE_LANG_COMPILER_ID.html
# ------------------ Compiler Warnings ------------------
if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    target_compile_options(${PROJECT_NAME} PRIVATE /W3 /wd4820 /wd4626 /wd5027 /wd4625 /wd5045 /wd4365 /nologo /EHsc)
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    #    target_compile_options(${PROJECT_NAME} PRIVATE -Wall)
endif()
#[[
if (MSVC)
    # warning level 4
    add_compile_definitions (W4 std:c++latest nologo EHsc)
    #add_compile_options(/W4 /std:c++latest /nologo /EHsc)
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} /DDEBUG /MDd /Zi /Od /RTC1 /W4")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /O2 /MD")
else()
    # additional warnings
    add_compile_definitions (-std:c++latest -Wall -Wextra -Wpedantic)
    #add_compile_options(-Wall -Wextra -Wpedantic)
endif()
]]

#set(CPACK_PROJECT_NAME ${PROJECT_NAME})
#set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
#include(CPack)



# ------------------ Build Target ------------------
# add_subdirectory(Main)
add_subdirectory(gtests)
# add_subdirectory(common)

# Additional objects/libraries
#add_subdirectory(test_interface)
#add_subdirectory(test_object)
# add_subdirectory(array)
# add_subdirectory(design-patterns-cplusplus)
# add_subdirectory(linked-lists)
# add_subdirectory(lru)
# add_subdirectory(ssl)
# add_subdirectory(string)
# add_subdirectory(tree)

# -- No GTests
# add_executable(${PROJECT_NAME})
# add sources to the example executable
# target_sources(${PROJECT_NAME} PRIVATE Main/main.cpp)
# Add link libraries: libraries are described in the subdirectories
# target_link_libraries(${PROJECT_NAME} PRIVATE test_interface test_object)

# -- GoogleTests --
enable_testing()
find_package(GTest REQUIRED)
add_executable(${PROJECT_NAME})
target_sources(${PROJECT_NAME} PRIVATE gtests/gtest_tests.cpp)
# Add link libraries: libraries are described in the subdirectories
target_link_libraries(${PROJECT_NAME} PRIVATE GTest::gtest_main)
include (GoogleTest)
gtest_discover_tests(${PROJECT_NAME})

# ------------------ Output Directory ------------------
message("bin dir: ${CMAKE_BINARY_DIR}")
# set_target_properties(${PROJECT_NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# vi: set ts=4 sw=4 et:
