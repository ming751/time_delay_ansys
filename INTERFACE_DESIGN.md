# 接口设计说明

## 接口文件层次结构

### 1. `control_interface.hpp` - 核心数据结构和回调接口
**作用**: 定义仿真和控制的基本数据结构，供控制算法使用
**使用者**: 
- 控制算法实现 (bangbang_controller.hpp)
- 单体程序 (main.cpp)
- 其他接口文件

**核心内容**:
```cpp
// 仿真数据结构 - 控制器输入
struct SimulationData {
    double time, x, x_dot, theta, theta_dot;
};

// 控制数据结构 - 控制器输出  
struct ControlData {
    double force;
    bool is_valid;
};

// 控制回调函数类型
using ControlCallback = ControlData(*)(const SimulationData&, void*);
```

### 2. `simulator_interface.hpp` - 仿真器通信接口
**作用**: 为仿真器提供高级通信接口，封装UDP+Protobuf细节
**使用者**: 仿真器主程序 (simulator_main.cpp)

**核心接口**:
```cpp
class SimulatorInterface {
    bool start();
    void send_state(std::shared_ptr<const Data::CartPoleData> data);
    void set_control_callback(std::function<void(double, bool)> callback);
};
```

### 3. `controller_interface.hpp` - 控制器通信接口
**作用**: 为控制器提供高级通信接口，封装UDP+Protobuf细节
**使用者**: 控制器主程序 (controller_main.cpp)
**依赖**: control_interface.hpp (复用数据结构)

**核心接口**:
```cpp
struct SimState {  // 扩展了SimulationData，增加is_done字段
    double time, x, x_dot, theta, theta_dot;
    bool is_done;
    
    SimulationData to_simulation_data() const;  // 转换为控制算法格式
};

class ControllerInterface {
    bool start();
    void send_control(double force, bool is_valid);
    void set_simulation_callback(std::function<void(const SimState&)> callback);
};
```

### 4. `udp_communication.hpp` - UDP通信基础类
**作用**: 提供底层UDP通信功能
**使用者**: simulator_interface.cpp, controller_interface.cpp

## 设计原则

### 🎯 分层设计
```
应用层     [仿真器主程序]  [控制器主程序]
           ↓              ↓
高级接口层  [SimulatorInterface] [ControllerInterface]  
           ↓              ↓
数据层     [control_interface.hpp - 共享数据结构]
           ↓              ↓  
通信层     [udp_communication.hpp]
           ↓              ↓
协议层     [Protobuf Messages]
```

### 📦 职责分离

1. **control_interface.hpp**: 
   - ✅ 定义核心数据结构
   - ✅ 供控制算法使用
   - ✅ 提供回调接口（用于单体程序）

2. **simulator_interface.hpp**:
   - ✅ 封装仿真器通信逻辑
   - ✅ 隐藏Protobuf和UDP细节
   - ✅ 提供简洁的仿真器API

3. **controller_interface.hpp**:
   - ✅ 封装控制器通信逻辑  
   - ✅ 复用control_interface的数据结构
   - ✅ 提供简洁的控制器API

## 使用场景

### 场景1: 分布式模式 (推荐)
- 仿真器使用 `SimulatorInterface`
- 控制器使用 `ControllerInterface` 
- 通过UDP+Protobuf通信

### 场景2: 单体模式 (用于测试)
- 单个程序直接使用 `control_interface.hpp`
- 通过函数回调通信

### 场景3: 算法开发
- 控制算法只需要包含 `control_interface.hpp`
- 实现 `ControlCallback` 函数
- 无需关心通信细节

## 依赖关系

```
simulator_interface.hpp
├── udp_communication.hpp
├── cartpole_messages.pb.h
└── data.hpp

controller_interface.hpp  
├── control_interface.hpp
├── udp_communication.hpp
└── cartpole_messages.pb.h

control_interface.hpp
└── data.hpp

bangbang_controller.hpp
└── control_interface.hpp
```

## 优势

1. **模块化**: 每个接口文件职责单一
2. **可复用**: control_interface.hpp被多个模块复用
3. **易扩展**: 可以轻松添加新的通信方式或控制算法
4. **向后兼容**: 保持了原有的单体程序接口