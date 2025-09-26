# CartPole 分布式仿真系统架构

## 概述

这是一个高度模块化的分布式CartPole仿真系统，仿真器和控制器作为独立进程运行，通过UDP+Protobuf进行通信。

## 架构特点

### 🎯 完全模块化
- **仿真器主程序**：只关注仿真逻辑，无通信代码
- **控制器主程序**：只关注控制算法，无通信代码  
- **接口库**：封装所有通信细节，提供简洁的API

### 🚀 分布式设计
- 仿真器和控制器可运行在不同机器上
- 通过UDP协议实现低延迟通信
- 使用Protobuf确保数据序列化的高效性和跨平台兼容性

### 📦 动态库架构
- `libcartpolesim.so` - 仿真引擎库
- `libinterface.so` - 通信接口库
- `libcontroller.so` - 控制算法库（接口库）

## 项目结构

```
cartpole_sim/
├── sim/                    # 仿真器模块
│   ├── include/           # 仿真引擎头文件
│   ├── src/               # 仿真引擎实现
│   ├── simulator_main.cpp # 仿真器主程序（简洁）
│   └── CMakeLists.txt
├── controller/            # 控制器模块  
│   ├── include/           # 控制算法头文件
│   ├── controller_main.cpp # 控制器主程序（简洁）
│   └── CMakeLists.txt
├── interface/             # 通信接口模块
│   ├── include/           # 接口头文件
│   │   ├── simulator_interface.hpp    # 仿真器接口
│   │   ├── controller_interface.hpp   # 控制器接口
│   │   └── udp_communication.hpp      # UDP通信基础类
│   ├── src/               # 接口实现
│   ├── proto/             # Protobuf消息定义
│   └── CMakeLists.txt
└── CMakeLists.txt         # 主构建文件
```

## 核心接口设计

### 仿真器接口 (`SimulatorInterface`)
```cpp
class SimulatorInterface {
public:
    // 启动通信
    bool start();
    
    // 设置控制指令回调
    void set_control_callback(std::function<void(double force, bool is_valid)> callback);
    
    // 发送仿真状态
    void send_state(std::shared_ptr<const Data::CartPoleData> data);
    
    // 获取统计信息
    Stats get_stats() const;
};
```

### 控制器接口 (`ControllerInterface`)
```cpp
class ControllerInterface {
public:
    // 启动通信
    bool start();
    
    // 设置仿真状态回调
    void set_simulation_callback(std::function<void(const SimState&)> callback);
    
    // 发送控制指令
    void send_control(double force, bool is_valid = true);
    
    // 获取统计信息
    Stats get_stats() const;
};
```

## 使用示例

### 仿真器主程序（简化版）
```cpp
#include "engine.hpp"
#include "simulator_interface.hpp"

class CartPoleSimulator {
    std::shared_ptr<Data::CartPoleData> data_;
    Interface::SimulatorInterface interface_;
    
public:
    CartPoleSimulator() {
        // 初始化仿真数据
        data_ = std::make_shared<Data::CartPoleData>();
        data_->model = std::make_shared<Data::CartPoleModel>();
        
        // 设置控制回调
        interface_.set_control_callback([this](double force, bool is_valid) {
            if (is_valid) data_->force = force;
        });
    }
    
    void run() {
        interface_.start();
        while (running) {
            interface_.send_state(data_);  // 发送状态
            Engine::step(data_);           // 仿真步进
        }
    }
};
```

### 控制器主程序（简化版）
```cpp
#include "bangbang_controller.hpp"
#include "controller_interface.hpp"

class CartPoleController {
    Interface::ControllerInterface interface_;
    Controller::BangBangConfig config_;
    
public:
    CartPoleController() {
        // 设置仿真状态回调
        interface_.set_simulation_callback([this](const Interface::SimState& state) {
            // 计算控制输出
            auto control = Controller::bangbang_callback(state, &config_);
            // 发送控制指令
            interface_.send_control(control.force, control.is_valid);
        });
    }
    
    void run() {
        interface_.start();
        // 等待仿真数据并自动响应
        while (running) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }
};
```

## 构建和运行

### 构建系统
```bash
# 构建所有组件
mkdir build && cd build
cmake ..
make -j4
make install

# 或使用提供的脚本
./build_and_run.sh
```

### 运行分布式系统
```bash
# 终端1：启动仿真器
./release/bin/cartpole_simulator

# 终端2：启动控制器  
./release/bin/cartpole_controller
```

## 通信协议

使用Protobuf定义的消息格式：

### 仿真状态消息
```protobuf
message SimulationState {
    double time = 1;
    double x = 2;
    double x_dot = 3; 
    double theta = 4;
    double theta_dot = 5;
    bool is_done = 6;
    uint64 timestamp_ns = 7;
}
```

### 控制指令消息
```protobuf
message ControlCommand {
    double force = 1;
    bool is_valid = 2;
    uint64 timestamp_ns = 3;
}
```

## 优势

1. **高内聚低耦合**：每个模块职责单一，依赖关系清晰
2. **易于扩展**：可轻松添加新的控制算法或仿真功能
3. **分布式部署**：支持跨机器运行，便于分布式测试
4. **性能监控**：内置通信统计和性能指标
5. **容错设计**：网络异常时能优雅处理和恢复

## 扩展性

- 添加新控制器：只需实现控制算法，无需关心通信
- 修改仿真模型：只需修改仿真引擎，接口保持不变
- 更换通信协议：只需修改接口库实现，主程序无需变化
- 支持多控制器：可扩展为一对多或多对多的通信模式