# Top level CMakeLists
cmake_minimum_required(VERSION 3.23 FATAL_ERROR)

# ------------------ Project Name ------------------
set(PROJECT_NAME "DesignPatterns")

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

# ------------------ Build Target ------------------
#[==[
set(SOURCES
    03-Builder/Facets.cpp
    03-Builder/Person.cpp
    03-Builder/PersonBuilder.cpp
)
#]==]
# add_subdirectory(03-builder)
# add_subdirectory(04-factories)
# add_subdirectory(05-prototype)
# add_subdirectory(06-singleton)
# add_subdirectory(07-adapter)
# add_subdirectory(08-bridge)
# add_subdirectory(09-composite)
# add_subdirectory(10-decorator)
# add_subdirectory(11-facade)
# add_subdirectory(12-flyweight)
# add_subdirectory(13-proxy)
# add_subdirectory(14-chain-of-resp)
# add_subdirectory(15-command)
# add_subdirectory(16-interpreter)
# add_subdirectory(17-iterator)
# add_subdirectory(18-mediator)
# add_subdirectory(19-memento)
# add_subdirectory(20-observer)
# add_subdirectory(21-state)
# add_subdirectory(22-strategy)
# add_subdirectory(23-template-method)
# add_subdirectory(24-visitor)

add_executable(${PROJECT_NAME})
# add sources to the example executable
target_sources(${PROJECT_NAME} PRIVATE apps/main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE )


# ------------------ Output Directory ------------------
message("bin dir: ${CMAKE_BINARY_DIR}")
set_target_properties(${PROJECT_NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# vi: set ts=4 sw=4 et:
