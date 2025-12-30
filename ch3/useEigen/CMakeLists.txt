cmake_minimum_required(VERSION 2.8)
project(useEigen)

set(CMAKE_BUILD_TYPE "Release")
set(CMAKE_CXX_FLAGS "-O3")

# 添加Eigen头文件
find_package(Eigen3 REQUIRED)
# 包含 Eigen3 的头文件目录
include_directories(${EIGEN3_INCLUDE_DIRS})
# include_directories("/usr/include/eigen3")
add_executable(eigenMatrix eigenMatrix.cpp)
