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
if(NOT TARGET Eigen3::Eigen)
    # 如果没有找到现代CMake目标，尝试使用传统方式
    find_package(PkgConfig QUIET)
    if(PkgConfig_FOUND)
        pkg_check_modules(EIGEN3 QUIET eigen3)
        if(EIGEN3_FOUND)
            add_library(Eigen3::Eigen INTERFACE IMPORTED)
            target_include_directories(Eigen3::Eigen INTERFACE ${EIGEN3_INCLUDE_DIRS})
        endif()
    endif()
    
    # 最后的备选方案
    if(NOT TARGET Eigen3::Eigen AND EIGEN3_INCLUDE_DIR)
        add_library(Eigen3::Eigen INTERFACE IMPORTED)
        target_include_directories(Eigen3::Eigen INTERFACE ${EIGEN3_INCLUDE_DIR})
    endif()
endif()

# 临时注释Protobuf依赖，使用简单协议
# find_package(Protobuf REQUIRED)
message(STATUS "使用简单文本协议代替Protobuf进行测试")

# 全局包含目录
include_directories(${CMAKE_SOURCE_DIR}/interface/include)
include_directories(${CMAKE_SOURCE_DIR}/sim/include)
include_directories(${CMAKE_SOURCE_DIR}/controller/include)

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

# 添加数学库链接（Linux需要）
if(UNIX AND NOT APPLE)
    link_libraries(m)
endif()