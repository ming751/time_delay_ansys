/**
 * @file controller_interface.cpp
 * @brief 控制器通信接口实现
 */

#include "controller_interface.hpp"
#include "udp_communication.hpp"
#include <iostream>
#include <chrono>

namespace Interface {

// Pimpl实现类
class ControllerInterface::Impl {
public:
    Impl(int listen_port, const std::string& simulator_host, int simulator_port)
        : communicator_(listen_port, simulator_host, simulator_port) {
        
        // 设置接收回调
        communicator_.set_simulation_callback([this](const std::string& message) {
            this->handle_simulation_message(message);
        });
        
        stats_start_time_ = std::chrono::steady_clock::now();
    }
    
    bool start() {
        std::cout << "[控制器接口] 启动通信..." << std::endl;
        return communicator_.start();
    }
    
    void stop() {
        std::cout << "[控制器接口] 停止通信..." << std::endl;
        communicator_.stop();
    }
    
    void set_simulation_callback(std::function<void(const SimState&)> callback) {
        simulation_callback_ = callback;
    }
    
    void send_control(double force, bool is_valid) {
        Communication::ControlMessage command;
        command.force = force;
        command.is_valid = is_valid;
        
        std::string serialized = command.serialize();
        if (communicator_.send_control_command(serialized)) {
            messages_sent_++;
            bytes_sent_ += serialized.size();
            
            // 记录最新发送的控制数据
            last_sent_force_ = force;
            last_sent_valid_ = is_valid;
        }
    }
    
    bool is_connected() const {
        return communicator_.is_connected();
    }
    
    ControllerInterface::Stats get_stats() const {
        auto now = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration<double>(now - stats_start_time_).count();
        
        ControllerInterface::Stats stats;
        stats.messages_sent = messages_sent_;
        stats.messages_received = messages_received_;
        stats.send_rate = duration > 0 ? messages_sent_ / duration : 0.0;
        stats.receive_rate = duration > 0 ? messages_received_ / duration : 0.0;
        
        // 最新的数据内容
        stats.last_received_time = last_received_time_;
        stats.last_received_x = last_received_x_;
        stats.last_received_theta = last_received_theta_;
        stats.last_sent_force = last_sent_force_;
        stats.last_sent_valid = last_sent_valid_;
        
        return stats;
    }

private:
    void handle_simulation_message(const std::string& message) {
        Communication::SimulationMessage state;
        if (state.deserialize(message)) {
            messages_received_++;
            bytes_received_ += message.size();
            
            // 检查是否是新数据
            if (state.time <= last_sim_time_) {
                return; // 忽略重复或过期数据
            }
            last_sim_time_ = state.time;
            
            // 记录最新接收的仿真数据
            last_received_time_ = state.time;
            last_received_x_ = state.x;
            last_received_theta_ = state.theta;
            
            if (simulation_callback_) {
                SimState sim_state;
                sim_state.time = state.time;
                sim_state.x = state.x;
                sim_state.x_dot = state.x_dot;
                sim_state.theta = state.theta;
                sim_state.theta_dot = state.theta_dot;
                sim_state.is_done = state.is_done;
                
                simulation_callback_(sim_state);
            }
        } else {
            std::cerr << "[控制器接口] 无法解析仿真状态" << std::endl;
        }
    }
    
    Communication::ControllerCommunicator communicator_;
    std::function<void(const SimState&)> simulation_callback_;
    
    // 统计信息
    std::atomic<uint64_t> messages_sent_{0};
    std::atomic<uint64_t> messages_received_{0};
    std::atomic<uint64_t> bytes_sent_{0};
    std::atomic<uint64_t> bytes_received_{0};
    std::chrono::steady_clock::time_point stats_start_time_;
    double last_sim_time_ = 0.0;
    
    // 最新的数据内容
    std::atomic<double> last_received_time_{0.0};
    std::atomic<double> last_received_x_{0.0};
    std::atomic<double> last_received_theta_{0.0};
    std::atomic<double> last_sent_force_{0.0};
    std::atomic<bool> last_sent_valid_{false};
};

// ControllerInterface 公共接口实现
ControllerInterface::ControllerInterface(int listen_port, const std::string& simulator_host, int simulator_port)
    : pimpl_(std::make_unique<Impl>(listen_port, simulator_host, simulator_port)) {
}

ControllerInterface::~ControllerInterface() = default;

bool ControllerInterface::start() {
    return pimpl_->start();
}

void ControllerInterface::stop() {
    pimpl_->stop();
}

void ControllerInterface::set_simulation_callback(std::function<void(const SimState&)> callback) {
    pimpl_->set_simulation_callback(callback);
}

void ControllerInterface::send_control(double force, bool is_valid) {
    pimpl_->send_control(force, is_valid);
}

bool ControllerInterface::is_connected() const {
    return pimpl_->is_connected();
}

ControllerInterface::Stats ControllerInterface::get_stats() const {
    return pimpl_->get_stats();
}

} // namespace Interface