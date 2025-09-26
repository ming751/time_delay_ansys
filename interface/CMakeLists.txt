# Interface库 - 仿真器和控制器之间的接口
cmake_minimum_required(VERSION 3.10)

# 创建接口共享库（临时使用简单协议代替Protobuf）
add_library(interface SHARED
    src/udp_communication.cpp
    src/simulator_interface.cpp
    src/controller_interface.cpp
)

# 设置包含目录
target_include_directories(interface PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/sim/include
)

# 链接依赖（临时移除Protobuf）
target_link_libraries(interface PUBLIC
    Eigen3::Eigen
    pthread
)

# 安装库文件
install(TARGETS interface
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

# 安装头文件
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/ 
    DESTINATION include 
    FILES_MATCHING PATTERN "*.hpp" PATTERN "*.h"
)

# 安装通信类型头文件
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/include/communication_types.hpp
    DESTINATION include
)