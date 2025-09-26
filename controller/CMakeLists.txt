# Controller库 - 控制算法实现
cmake_minimum_required(VERSION 3.10)

# 创建控制器库（仅头文件库，因为当前是内联实现）
add_library(controller INTERFACE)

# 设置包含目录
target_include_directories(controller INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# 链接依赖
target_link_libraries(controller INTERFACE interface)

# 创建控制器可执行程序
add_executable(cartpole_controller controller_main.cpp)

# 链接库
target_link_libraries(cartpole_controller PRIVATE
    controller
    interface
)

# 安装
install(TARGETS controller
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

install(TARGETS cartpole_controller
    RUNTIME DESTINATION bin
)

# 安装头文件
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/ 
    DESTINATION include 
    FILES_MATCHING PATTERN "*.hpp" PATTERN "*.h"
)