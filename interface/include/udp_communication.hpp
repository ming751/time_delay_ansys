#pragma once

#include <string>
#include <memory>
#include <functional>
#include <thread>
#include <atomic>
#include <chrono>

namespace Communication {

// UDP通信基类
class UdpCommunicator {
public:
    UdpCommunicator(int local_port, const std::string& remote_host = "", int remote_port = 0);
    virtual ~UdpCommunicator();

    // 启动通信
    bool start();
    
    // 停止通信
    void stop();
    
    // 发送数据
    bool send(const std::string& data);
    
    // 设置接收回调
    void set_receive_callback(std::function<void(const std::string&)> callback);
    
    // 检查连接状态
    bool is_connected() const { return connected_.load(); }

private:
    void receive_loop();
    
    int socket_fd_;
    int local_port_;
    std::string remote_host_;
    int remote_port_;
    
    std::atomic<bool> running_;
    std::atomic<bool> connected_;
    std::thread receive_thread_;
    
    std::function<void(const std::string&)> receive_callback_;
};

// 仿真器通信接口
class SimulatorCommunicator : public UdpCommunicator {
public:
    SimulatorCommunicator(int local_port = 8001, const std::string& controller_host = "localhost", int controller_port = 8002);
    
    // 发送仿真状态
    bool send_simulation_state(const std::string& serialized_state);
    
    // 设置控制指令接收回调
    void set_control_callback(std::function<void(const std::string&)> callback);
};

// 控制器通信接口
class ControllerCommunicator : public UdpCommunicator {
public:
    ControllerCommunicator(int local_port = 8002, const std::string& simulator_host = "localhost", int simulator_port = 8001);
    
    // 发送控制指令
    bool send_control_command(const std::string& serialized_command);
    
    // 设置仿真状态接收回调
    void set_simulation_callback(std::function<void(const std::string&)> callback);
};

// 统计信息
struct CommunicationStats {
    uint64_t messages_sent = 0;
    uint64_t messages_received = 0;
    uint64_t bytes_sent = 0;
    uint64_t bytes_received = 0;
    std::chrono::steady_clock::time_point start_time;
    
    void reset() {
        messages_sent = messages_received = 0;
        bytes_sent = bytes_received = 0;
        start_time = std::chrono::steady_clock::now();
    }
    
    double get_send_rate() const {
        auto duration = std::chrono::steady_clock::now() - start_time;
        auto seconds = std::chrono::duration<double>(duration).count();
        return seconds > 0 ? messages_sent / seconds : 0.0;
    }
    
    double get_receive_rate() const {
        auto duration = std::chrono::steady_clock::now() - start_time;
        auto seconds = std::chrono::duration<double>(duration).count();
        return seconds > 0 ? messages_received / seconds : 0.0;
    }
};

} // namespace Communication