cmake_minimum_required(VERSION 3.10.0)
project(practice VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std:c++latest -nologo -EHsc")

add_custom_target(print_config ALL
  # Prints "Config is Debug" in this single-config case
  COMMAND ${CMAKE_COMMAND} -E echo "Config is $<CONFIG>"
  VERBATIM
)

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

#set(CPACK_PROJECT_NAME ${PROJECT_NAME})
#set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
#include(CPack)

add_executable(practice ./cpp/main.cpp)
