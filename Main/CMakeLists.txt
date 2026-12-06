project (Main)
add_executable(${PROJECT_NAME} main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE test)
# target_link_libraries(${PROJECT_NAME} PRIVATE $<TARGET_OBJECTS:test>)

# vi: set ts=4 sw=4 et:
