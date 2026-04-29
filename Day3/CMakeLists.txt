cmake_minimum_required(VERSION 3.10)
project(Day3)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
find_package(Eigen3 REQUIRED)

add_executable(astar_test astar_test.cpp)
add_executable(astar astar.cpp)

target_link_libraries(astar_test Eigen3::Eigen)
target_link_libraries(astar Eigen3::Eigen)