set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE BOOL "Enable compile_commands.json")
# CMakeLists.txt

cmake_minimum_required(VERSION 3.10)
project(CartPoleSim LANGUAGES CXX)
set (PROJECT_NAME cartpolesim)
# 设置 C++ 标准为 C++17
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


find_package(Eigen3 REQUIRED)

# 计算工程根目录并默认将安装前缀指向根目录下的 release
get_filename_component(PROJECT_ROOT "${CMAKE_SOURCE_DIR}" DIRECTORY)
set(RELEASE_DIR "${PROJECT_ROOT}/release")
if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX "${RELEASE_DIR}" CACHE PATH "Install path prefix" FORCE)
endif()

add_library(${PROJECT_NAME} SHARED
                src/data.cpp
                src/engine.cpp)

target_include_directories(${PROJECT_NAME} PUBLIC 
            ${EIGEN3_INCLUDE_DIRS}
            ${CMAKE_CURRENT_SOURCE_DIR}/include)

message(build shared library)


# 添加可执行文件及其所有源文件
add_executable(
    cartpole_sim
    main.cpp
)

target_link_libraries(cartpole_sim PUBLIC ${PROJECT_NAME})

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

install(TARGETS cartpole_sim
    RUNTIME DESTINATION bin
)

install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/
    DESTINATION include
    FILES_MATCHING PATTERN "*.hpp" PATTERN "*.h"
)

# 设置可执行文件安装后的 RPATH，便于在 bin 中找到 ../lib 下的共享库
set_target_properties(cartpole_sim PROPERTIES INSTALL_RPATH "$ORIGIN/../lib")
