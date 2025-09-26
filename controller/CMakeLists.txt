# Controller库 - 控制算法实现
cmake_minimum_required(VERSION 3.10)

# 创建控制器库（仅头文件库，因为当前是内联实现）
add_library(controller INTERFACE)

# 设置包含目录
target_include_directories(controller INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/interface/include
    ${CMAKE_SOURCE_DIR}/sim/include
)

# 链接依赖
target_link_libraries(controller INTERFACE interface)

# 安装头文件
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/ 
    DESTINATION include 
    FILES_MATCHING PATTERN "*.hpp" PATTERN "*.h"
)