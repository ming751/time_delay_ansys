#!/bin/bash

# CartPole仿真系统依赖安装脚本

echo "=== CartPole仿真系统依赖安装 ==="

# 检测操作系统
if [[ "$OSTYPE" == "linux-gnu"* ]]; then
    # Linux
    if command -v apt-get &> /dev/null; then
        # Ubuntu/Debian
        echo "检测到Ubuntu/Debian系统，使用apt-get安装依赖..."
        
        sudo apt-get update
        
        echo "安装Eigen3..."
        sudo apt-get install -y libeigen3-dev
        
        echo "安装Protobuf..."
        sudo apt-get install -y libprotobuf-dev protobuf-compiler
        
        echo "安装CMake和构建工具..."
        sudo apt-get install -y cmake build-essential
        
        echo "安装pkg-config..."
        sudo apt-get install -y pkg-config
        
    elif command -v yum &> /dev/null; then
        # CentOS/RHEL
        echo "检测到CentOS/RHEL系统，使用yum安装依赖..."
        
        sudo yum update -y
        
        echo "安装Eigen3..."
        sudo yum install -y eigen3-devel
        
        echo "安装Protobuf..."
        sudo yum install -y protobuf-devel protobuf-compiler
        
        echo "安装CMake和构建工具..."
        sudo yum groupinstall -y "Development Tools"
        sudo yum install -y cmake
        
        echo "安装pkg-config..."
        sudo yum install -y pkgconfig
        
    elif command -v pacman &> /dev/null; then
        # Arch Linux
        echo "检测到Arch Linux系统，使用pacman安装依赖..."
        
        sudo pacman -Syu
        
        echo "安装依赖..."
        sudo pacman -S --noconfirm eigen protobuf cmake base-devel pkgconf
        
    else
        echo "未识别的Linux发行版，请手动安装以下依赖:"
        echo "  - Eigen3 (libeigen3-dev)"
        echo "  - Protobuf (libprotobuf-dev, protobuf-compiler)"
        echo "  - CMake"
        echo "  - pkg-config"
        exit 1
    fi
    
elif [[ "$OSTYPE" == "darwin"* ]]; then
    # macOS
    echo "检测到macOS系统，使用Homebrew安装依赖..."
    
    if ! command -v brew &> /dev/null; then
        echo "请先安装Homebrew: https://brew.sh/"
        exit 1
    fi
    
    echo "安装依赖..."
    brew install eigen protobuf cmake pkg-config
    
else
    echo "不支持的操作系统: $OSTYPE"
    echo "请手动安装以下依赖:"
    echo "  - Eigen3"
    echo "  - Protobuf"
    echo "  - CMake"
    echo "  - pkg-config"
    exit 1
fi

echo ""
echo "=== 依赖安装完成 ==="
echo "验证安装..."

# 验证安装
echo -n "CMake: "
if command -v cmake &> /dev/null; then
    cmake --version | head -n1
else
    echo "❌ 未找到"
fi

echo -n "Eigen3: "
if pkg-config --exists eigen3; then
    echo "✅ $(pkg-config --modversion eigen3)"
else
    echo "❌ 未找到"
fi

echo -n "Protobuf: "
if pkg-config --exists protobuf; then
    echo "✅ $(pkg-config --modversion protobuf)"
else
    echo "❌ 未找到"
fi

echo -n "pkg-config: "
if command -v pkg-config &> /dev/null; then
    echo "✅ $(pkg-config --version)"
else
    echo "❌ 未找到"
fi

echo ""
echo "现在可以运行 ./build_and_run.sh 来构建项目了！"