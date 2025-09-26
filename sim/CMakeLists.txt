# Simulation库 - 仿真引擎实现
cmake_minimum_required(VERSION 3.10)

set(PROJECT_NAME cartpolesim)

# 创建仿真器共享库
add_library(${PROJECT_NAME} SHARED
    src/data.cpp
    src/engine.cpp
)

# 设置包含目录
target_include_directories(${PROJECT_NAME} PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# 链接依赖
target_link_libraries(${PROJECT_NAME} PUBLIC 
    Eigen3::Eigen
)

message(build shared library)


# 添加仿真器可执行文件
add_executable(cartpole_simulator simulator_main.cpp)

# 链接库
target_link_libraries(cartpole_simulator PRIVATE 
    ${PROJECT_NAME}
    interface
)

# 保留原来的单体程序（用于测试）
add_executable(cartpole_sim main.cpp)
target_link_libraries(cartpole_sim PRIVATE 
    ${PROJECT_NAME}
    controller
    interface
)

message(build executable success)

# 为 Windows 用户添加宏定义以使用 M_PI 等数学常量
if(MSVC)
    target_compile_definitions(cartpole_sim PRIVATE _USE_MATH_DEFINES)
endif()

# 为 GCC/Clang 添加推荐的编译警告选项
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(cartpole_sim PRIVATE -Wall -Wextra -pedantic)
endif()


# 安装规则：将共享库、可执行文件、头文件安装到 release 目录层级
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

install(TARGETS cartpole_simulator cartpole_sim
    RUNTIME DESTINATION bin
)

install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/ DESTINATION include FILES_MATCHING PATTERN "*.hpp" PATTERN "*.h")
install(DIRECTORY ${PROJECT_ROOT}/interface/include/ DESTINATION include FILES_MATCHING PATTERN "*.hpp" PATTERN "*.h")
install(DIRECTORY ${PROJECT_ROOT}/controller/include/ DESTINATION include FILES_MATCHING PATTERN "*.hpp" PATTERN "*.h")

# 设置可执行文件安装后的 RPATH，便于在 bin 中找到 ../lib 下的共享库
set_target_properties(cartpole_sim PROPERTIES INSTALL_RPATH "$ORIGIN/../lib")
