cmake_minimum_required(VERSION 3.10)
project(CartPoleSim LANGUAGES CXX)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 启用导出编译命令
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 设置安装目录
set(RELEASE_DIR "${CMAKE_SOURCE_DIR}/release")
if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX "${RELEASE_DIR}" CACHE PATH "Install path prefix" FORCE)
endif()

# 查找依赖
find_package(Eigen3 REQUIRED)

# 添加子项目
add_subdirectory(interface)
add_subdirectory(controller)
add_subdirectory(sim)

# 全局编译选项
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# Windows 支持
if(MSVC)
    add_compile_definitions(_USE_MATH_DEFINES)
endif()