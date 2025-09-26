# Interface库 - 仿真器和控制器之间的接口
cmake_minimum_required(VERSION 3.10)

# 创建接口库（仅头文件库）
add_library(interface INTERFACE)

# 设置接口库的包含目录
target_include_directories(interface INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/sim/include  # 需要访问data.hpp
)

# 安装头文件
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/ 
    DESTINATION include 
    FILES_MATCHING PATTERN "*.hpp" PATTERN "*.h"
)