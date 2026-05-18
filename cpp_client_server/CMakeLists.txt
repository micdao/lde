cmake_minimum_required(VERSION 3.20)
project(cpp_client_server VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(net_demo src/net_demo.cpp)
target_include_directories(net_demo PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(WIN32)
    target_link_libraries(net_demo PUBLIC ws2_32)
endif()

add_executable(socket_example src/main.cpp)
target_link_libraries(socket_example PRIVATE net_demo)

add_executable(echo_server src/echo_server.cpp)
target_link_libraries(echo_server PRIVATE net_demo)

add_executable(echo_client src/echo_client.cpp)
target_link_libraries(echo_client PRIVATE net_demo)

enable_testing()
add_subdirectory(tests)
