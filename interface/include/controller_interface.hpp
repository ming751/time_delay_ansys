#pragma once

#include "control_interface.hpp"
#include <memory>
#include <functional>

namespace Interface {

// 使用原有的SimulationData结构，但添加is_done字段
struct SimState {
    double time;
    double x, x_dot;
    double theta, theta_dot;
    bool is_done;
    
    // 从SimulationData转换
    static SimState from_simulation_data(const SimulationData& sim_data, bool done = false) {
        SimState state;
        state.time = sim_data.time;
        state.x = sim_data.x;
        state.x_dot = sim_data.x_dot;
        state.theta = sim_data.theta;
        state.theta_dot = sim_data.theta_dot;
        state.is_done = done;
        return state;
    }
    
    // 转换为SimulationData
    SimulationData to_simulation_data() const {
        SimulationData sim_data;
        sim_data.time = time;
        sim_data.x = x;
        sim_data.x_dot = x_dot;
        sim_data.theta = theta;
        sim_data.theta_dot = theta_dot;
        return sim_data;
    }
};

// 控制器接口类 - 封装所有通信细节
class ControllerInterface {
public:
    // 构造函数
    ControllerInterface(int listen_port = 8002, const std::string& simulator_host = "127.0.0.1", int simulator_port = 8001);
    
    // 析构函数
    ~ControllerInterface();
    
    // 启动接口（开始监听和通信）
    bool start();
    
    // 停止接口
    void stop();
    
    // 设置仿真状态接收回调 - 当收到仿真状态时调用
    // 回调函数参数: (SimState) -> void
    // 回调函数应该调用send_control来发送控制指令
    void set_simulation_callback(std::function<void(const SimState&)> callback);
    
    // 发送控制指令给仿真器
    // 参数: 控制力, 是否有效
    void send_control(double force, bool is_valid = true);
    
    // 检查是否连接
    bool is_connected() const;
    
    // 获取统计信息
    struct Stats {
        uint64_t messages_sent = 0;
        uint64_t messages_received = 0;
        double send_rate = 0.0;
        double receive_rate = 0.0;
    };
    Stats get_stats() const;

private:
    class Impl; // 前向声明，隐藏实现细节
    std::unique_ptr<Impl> pimpl_;
};

} // namespace Interface