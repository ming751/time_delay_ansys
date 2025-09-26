# CartPole 分布式仿真系统

一个高度模块化的分布式CartPole（倒立摆）仿真系统，仿真器和控制器作为独立进程运行，通过UDP通信。

## 🏗️ 项目结构

```
cartpole_sim/
├── sim/                    # 仿真器模块
│   ├── include/           # 仿真引擎头文件
│   │   ├── data.hpp       # 数据结构定义
│   │   └── engine.hpp     # 仿真引擎接口
│   ├── src/               # 仿真引擎实现
│   │   ├── data.cpp       # 数据结构实现
│   │   └── engine.cpp     # 仿真引擎实现
│   ├── main.cpp          # 单体程序（测试用）
│   ├── simulator_main.cpp # 分布式仿真器主程序
│   └── CMakeLists.txt    # 构建配置
├── controller/            # 控制器模块
│   ├── include/           # 控制算法头文件
│   │   ├── base_controller.hpp    # 控制器基类
│   │   ├── bangbang_controller.hpp # Bang-Bang控制器
│   │   └── pid_controller.hpp     # PID控制器
│   ├── controller_main.cpp        # 控制器主程序
│   └── CMakeLists.txt            # 构建配置
├── interface/             # 通信接口模块
│   ├── include/           # 接口头文件
│   │   ├── communication_types.hpp    # 通信数据类型
│   │   ├── control_interface.hpp      # 控制接口定义
│   │   ├── simulator_interface.hpp    # 仿真器接口
│   │   ├── controller_interface.hpp   # 控制器接口
│   │   └── udp_communication.hpp      # UDP通信基础类
│   ├── src/               # 接口实现
│   │   ├── simulator_interface.cpp
│   │   ├── controller_interface.cpp
│   │   └── udp_communication.cpp
│   └── CMakeLists.txt     # 构建配置
└── CMakeLists.txt         # 主构建文件
```

## 🎯 核心特性

### ✨ 高度模块化
- **仿真器模块**：纯粹的物理仿真，无通信代码
- **控制器模块**：纯粹的控制算法，支持多种控制器
- **接口模块**：封装所有通信细节，提供简洁API

### 🚀 分布式设计
- 仿真器和控制器作为独立进程运行
- 通过UDP协议实现低延迟通信
- 支持跨机器部署和测试

### 🎮 易于扩展
- 基于继承的控制器架构，轻松添加新算法
- 命令行参数切换控制器类型
- 完整的参数配置接口

## 📦 构建系统

### 依赖项
- CMake 3.10+
- C++17 编译器
- Eigen3 线性代数库

### 构建步骤
```bash
# 安装依赖（Ubuntu/Debian）
sudo apt-get install libeigen3-dev cmake build-essential

# 构建项目
mkdir build && cd build
cmake ..
make -j4

# 安装到release目录
make install
```

### 快速构建脚本
```bash
# 自动安装依赖、构建和测试
./build_and_run.sh
```

## 🚀 使用方法

### 分布式模式（推荐）

#### 启动仿真器
```bash
./release/bin/cartpole_simulator
```

#### 启动控制器
```bash
# 使用Bang-Bang控制器
./release/bin/cartpole_controller bangbang
# 或简写
./release/bin/cartpole_controller bb

# 使用PID控制器
./release/bin/cartpole_controller pid
# 或简写
./release/bin/cartpole_controller p
```

### 单体模式（测试用）
```bash
./release/bin/cartpole_sim
```

## 🎮 控制器类型

### Bang-Bang控制器
- **原理**：根据摆杆角度符号输出固定大小的控制力
- **参数**：控制力大小、角度增益
- **特点**：简单快速，适合快速测试

### PID控制器
- **原理**：经典的比例-积分-微分控制
- **参数**：Kp、Ki、Kd、最大控制力
- **特点**：平滑控制，更好的稳定性

## 📊 系统监控

系统提供丰富的实时状态信息：

### 仿真器状态
```
=== 仿真器状态 ===
步数:    500 | 时间: 0.500 | x:   0.1234 | θ:   12.5°
通信: 发送 1000.0 Hz, 接收 1000.0 Hz | 发送消息: 500 | 接收消息: 500
最新数据: 发送时间=0.500, x=0.1234, θ=12.5°
控制指令: 力=10.00, 有效=是
```

### 控制器状态
```
=== 控制器状态 ===
控制步数:    500 | 仿真时间: 0.500
通信: 发送 1000.0 Hz, 接收 1000.0 Hz | 发送消息: 500 | 接收消息: 500
接收数据: 时间=0.500, x=0.1234, θ=12.5°
发送控制: 力=10.00, 有效=是
```

## 🔧 开发指南

### 添加新的控制器

1. **继承基类**：
```cpp
class MyController : public Controller::BaseController {
public:
    Interface::ControlData compute_control(const Interface::SimulationData& sim_data) override {
        // 实现控制算法
    }
    
    std::string get_name() const override {
        return "My Controller";
    }
};
```

2. **创建工厂函数**：
```cpp
inline ControllerPtr create_my_controller() {
    return std::make_unique<MyController>();
}
```

3. **在主程序中注册**：
在 `controller_main.cpp` 的 `create_controller` 函数中添加新类型。

### 接口设计原则

- **高内聚低耦合**：每个模块职责单一
- **依赖注入**：通过接口而非具体实现编程
- **Pimpl模式**：隐藏实现细节，保持ABI稳定
- **RAII**：自动资源管理，异常安全

## 🏛️ 架构优势

1. **模块化**：清晰的模块边界，独立开发和测试
2. **可扩展**：轻松添加新的控制算法和仿真模型
3. **分布式**：支持跨进程、跨机器部署
4. **高性能**：UDP通信，实时控制循环
5. **易调试**：丰富的状态监控和日志输出

## 📈 性能特点

- **实时性**：1000Hz 控制频率
- **低延迟**：UDP通信，微秒级延迟
- **高吞吐**：支持高频率数据交换
- **稳定性**：异常处理和优雅退出

## 🤝 贡献指南

欢迎贡献代码！请遵循以下准则：

1. 遵循现有的代码风格和注释规范
2. 添加适当的单元测试
3. 更新相关文档
4. 提交前进行充分测试

## 📄 许可证

本项目采用 MIT 许可证。详见 LICENSE 文件。