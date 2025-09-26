/**
 * @file simulator_interface.cpp
 * @brief 仿真器通信接口实现
 */

#include "simulator_interface.hpp"
#include "udp_communication.hpp"
#include <iostream>
#include <chrono>

namespace Interface {

// Pimpl实现类
class SimulatorInterface::Impl {
public:
    Impl(int listen_port, const std::string& controller_host, int controller_port)
        : communicator_(listen_port, controller_host, controller_port) {
        
        // 设置接收回调
        communicator_.set_control_callback([this](const std::string& message) {
            this->handle_control_message(message);
        });
        
        stats_start_time_ = std::chrono::steady_clock::now();
    }
    
    bool start() {
        std::cout << "[仿真器接口] 启动通信..." << std::endl;
        return communicator_.start();
    }
    
    void stop() {
        std::cout << "[仿真器接口] 停止通信..." << std::endl;
        communicator_.stop();
    }
    
    void set_control_callback(std::function<void(double, bool)> callback) {
        control_callback_ = callback;
    }
    
    void send_state(std::shared_ptr<const Data::CartPoleData> data) {
        if (!data) return;
        
        Communication::SimulationMessage msg;
        msg.time = data->time;
        msg.x = data->state(0);
        msg.x_dot = data->state(1);
        msg.theta = data->state(2);
        msg.theta_dot = data->state(3);
        msg.is_done = false; // 这里可以根据需要设置
        
        std::string serialized = msg.serialize();
        if (communicator_.send_simulation_state(serialized)) {
            messages_sent_++;
            bytes_sent_ += serialized.size();
            
            // 记录最新发送的数据
            last_sent_time_ = msg.time;
            last_sent_x_ = msg.x;
            last_sent_theta_ = msg.theta;
        }
    }
    
    bool is_connected() const {
        return communicator_.is_connected();
    }
    
    SimulatorInterface::Stats get_stats() const {
        auto now = std::chrono::steady_clock::now();
        auto duration = std::chrono::duration<double>(now - stats_start_time_).count();
        
        SimulatorInterface::Stats stats;
        stats.messages_sent = messages_sent_;
        stats.messages_received = messages_received_;
        stats.send_rate = duration > 0 ? messages_sent_ / duration : 0.0;
        stats.receive_rate = duration > 0 ? messages_received_ / duration : 0.0;
        
        // 最新的数据内容
        stats.last_sent_time = last_sent_time_;
        stats.last_sent_x = last_sent_x_;
        stats.last_sent_theta = last_sent_theta_;
        stats.last_received_force = last_received_force_;
        stats.last_received_valid = last_received_valid_;
        
        return stats;
    }

private:
    void handle_control_message(const std::string& message) {
        Communication::ControlMessage command;
        if (command.deserialize(message)) {
            messages_received_++;
            bytes_received_ += message.size();
            
            // 记录最新接收的控制数据
            last_received_force_ = command.force;
            last_received_valid_ = command.is_valid;
            
            if (control_callback_) {
                control_callback_(command.force, command.is_valid);
            }
        } else {
            std::cerr << "[仿真器接口] 无法解析控制指令" << std::endl;
        }
    }
    
    Communication::SimulatorCommunicator communicator_;
    std::function<void(double, bool)> control_callback_;
    
    // 统计信息
    std::atomic<uint64_t> messages_sent_{0};
    std::atomic<uint64_t> messages_received_{0};
    std::atomic<uint64_t> bytes_sent_{0};
    std::atomic<uint64_t> bytes_received_{0};
    std::chrono::steady_clock::time_point stats_start_time_;
    
    // 最新的数据内容
    std::atomic<double> last_sent_time_{0.0};
    std::atomic<double> last_sent_x_{0.0};
    std::atomic<double> last_sent_theta_{0.0};
    std::atomic<double> last_received_force_{0.0};
    std::atomic<bool> last_received_valid_{false};
};

// SimulatorInterface 公共接口实现
SimulatorInterface::SimulatorInterface(int listen_port, const std::string& controller_host, int controller_port)
    : pimpl_(std::make_unique<Impl>(listen_port, controller_host, controller_port)) {
}

SimulatorInterface::~SimulatorInterface() = default;

bool SimulatorInterface::start() {
    return pimpl_->start();
}

void SimulatorInterface::stop() {
    pimpl_->stop();
}

void SimulatorInterface::set_control_callback(std::function<void(double, bool)> callback) {
    pimpl_->set_control_callback(callback);
}

void SimulatorInterface::send_state(std::shared_ptr<const Data::CartPoleData> data) {
    pimpl_->send_state(data);
}

bool SimulatorInterface::is_connected() const {
    return pimpl_->is_connected();
}

SimulatorInterface::Stats SimulatorInterface::get_stats() const {
    return pimpl_->get_stats();
}

} // namespace Interface