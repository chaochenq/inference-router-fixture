cmake_minimum_required(VERSION 3.16)
project(inference_router CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(src)
file(GLOB_RECURSE SOURCES src/*.cpp)

add_executable(inference-router ${SOURCES})

enable_testing()
add_executable(tools_test tests/tools_test.cpp src/agent/tools.cpp)
add_test(NAME tools_test COMMAND tools_test)
