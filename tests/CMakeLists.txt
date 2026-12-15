cmake_minimum_required(VERSION 3.20)
project(KeyFixTests CXX)
set(CMAKE_CXX_STANDARD 20)
add_executable(test_detector
    test_detector.cpp
    ../src/LayoutMapper.cpp
)
target_include_directories(test_detector PRIVATE ../src)
