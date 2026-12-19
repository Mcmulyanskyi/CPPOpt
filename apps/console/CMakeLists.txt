add_executable(optimizer main.cpp)
target_link_libraries(optimizer PRIVATE optimization_core)
set_target_properties(optimizer PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)
