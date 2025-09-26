#pragma once

#include "data.hpp"
#include <memory>
#include <functional>
#include <atomic>

namespace Interface {

// 仿真器接口类 - 封装所有通信细节
class SimulatorInterface {
public:
    // 构造函数
    SimulatorInterface(int listen_port = 8001, const std::string& controller_host = "127.0.0.1", int controller_port = 8002);
    
    // 析构函数
    ~SimulatorInterface();
    
    // 启动接口（开始监听和通信）
    bool start();
    
    // 停止接口
    void stop();
    
    // 设置仿真数据更新回调 - 当收到控制指令时调用
    // 回调函数参数: (force, is_valid) -> void
    void set_control_callback(std::function<void(double, bool)> callback);
    
    // 发送仿真状态给控制器
    // 参数: 仿真数据指针
    void send_state(std::shared_ptr<const Data::CartPoleData> data);
    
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