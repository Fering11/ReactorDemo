include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../)
add_executable(test_demo "main.cpp")
target_link_libraries(test_demo PRIVATE reactor)
