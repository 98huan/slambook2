find_package(Sophus REQUIRED)
include_directories(${Sophus_INCLUDE_DIRS})

find_package(Pangolin REQUIRED)
# 1. 打印Pangolin的根目录（核心路径，包含include、lib等子目录）
message(STATUS "Pangolin 根目录: ${Pangolin_DIR}")
# 2. 打印Pangolin的头文件（include）目录
message(STATUS "Pangolin 头文件目录: ${Pangolin_INCLUDE_DIRS}")
# 3. 打印Pangolin的库文件（lib）目录
message(STATUS "Pangolin 库文件目录: ${Pangolin_LIBRARY_DIRS}")
# 4. 打印Pangolin的链接库名称（如pangolin）
message(STATUS "Pangolin 链接库: ${Pangolin_LIBRARIES}")

add_executable(joinMap joinMap.cpp)
target_link_libraries(joinMap ${OpenCV_LIBS} ${Pangolin_LIBRARIES})