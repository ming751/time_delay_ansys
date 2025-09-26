#!/bin/bash

# CartPole分布式仿真构建和运行脚本

set -e  # 遇到错误立即退出

echo "=== CartPole 分布式仿真系统 ==="

# 清理并创建构建目录
echo "清理构建目录..."
rm -rf build
mkdir -p build
cd build

# 配置和构建
echo "配置CMake..."
# 检查依赖
echo "检查系统依赖..."
if ! pkg-config --exists eigen3; then
    echo "警告: 未找到eigen3，请安装: sudo apt-get install libeigen3-dev"
fi

if ! pkg-config --exists protobuf; then
    echo "警告: 未找到protobuf，请安装: sudo apt-get install libprotobuf-dev protobuf-compiler"
fi

cmake .. -DCMAKE_BUILD_TYPE=Release

echo "编译项目..."
make -j$(nproc)

echo "安装到release目录..."
make install

cd ..

echo ""
echo "=== 构建完成 ==="
echo "生成的可执行文件："
echo "  - release/bin/cartpole_simulator  (仿真器)"
echo "  - release/bin/cartpole_controller (控制器)"
echo "  - release/bin/cartpole_sim        (单体程序)"
echo ""
echo "生成的动态库："
echo "  - release/lib/libcartpolesim.so   (仿真引擎)"
echo "  - release/lib/libinterface.so     (通信接口)"
echo ""

# 询问是否运行测试
read -p "是否运行分布式测试? (y/n): " -n 1 -r
echo
if [[ $REPLY =~ ^[Yy]$ ]]; then
    echo "启动分布式测试..."
    echo "注意：仿真器和控制器将在后台运行"
    echo "按 Ctrl+C 停止测试"
    
    # 设置环境变量
    export LD_LIBRARY_PATH=./release/lib:$LD_LIBRARY_PATH
    
    # 启动仿真器（后台）
    echo "启动仿真器..."
    ./release/bin/cartpole_simulator &
    SIM_PID=$!
    
    # 等待一秒让仿真器启动
    sleep 1
    
    # 启动控制器（后台）
    echo "启动控制器..."
    ./release/bin/cartpole_controller &
    CTRL_PID=$!
    
    # 等待用户按键
    echo ""
    echo "系统运行中... 按任意键停止"
    read -n 1 -s
    
    # 停止进程
    echo "停止系统..."
    kill $SIM_PID 2>/dev/null || true
    kill $CTRL_PID 2>/dev/null || true
    
    echo "测试完成"
fi

echo "脚本执行完成！"