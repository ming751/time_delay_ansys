#include "bangbang_controller.hpp"
#include "controller_interface.hpp"
#include <iostream>
#include <chrono>
#include <thread>
#include <signal.h>
#include <atomic>
#include <iomanip>

// 全局变量用于优雅退出
std::atomic<bool> g_running(true);

void signal_handler(int signal) {
    std::cout << "\n接收到信号 " << signal << "，正在关闭控制器..." << std::endl;
    g_running.store(false);
}

class CartPoleController {
public:
    CartPoleController() 
        : interface_(),
          control_count_(0) {
        
        // 配置Bang-Bang控制器
        config_.force_mag = 10.0;
        config_.angle_gain = 1.0;
        
        // 设置仿真状态接收回调
        interface_.set_simulation_callback([this](const Interface::SimState& sim_state) {
            this->handle_simulation_state(sim_state);
        });
    }
    
    bool start() {
        std::cout << "启动控制器..." << std::endl;
        std::cout << "控制器配置:" << std::endl;
        std::cout << "  - 类型: Bang-Bang" << std::endl;
        std::cout << "  - 力幅值: " << config_.force_mag << " N" << std::endl;
        std::cout << "  - 角度增益: " << config_.angle_gain << std::endl;
        
        if (!interface_.start()) {
            std::cerr << "无法启动通信接口" << std::endl;
            return false;
        }
        
        std::cout << "控制器已启动，等待仿真器连接..." << std::endl;
        return true;
    }
    
    void run() {
        std::cout << "控制器准备就绪，等待仿真数据..." << std::endl;
        
        while (g_running.load()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            
            // 定期打印状态
            if (control_count_ > 0 && control_count_ % 100 == 0) {
                print_status();
            }
        }
    }
    
    void stop() {
        std::cout << "停止控制器..." << std::endl;
        interface_.stop();
    }

private:
    void handle_simulation_state(const Interface::SimState& sim_state) {
        // 检查是否是新的仿真数据
        if (sim_state.time <= last_simulation_time_) {
            return; // 忽略重复或过期的数据
        }
        last_simulation_time_ = sim_state.time;
        
        // 转换为控制器需要的格式
        auto sim_data = sim_state.to_simulation_data();
        
        // 调用控制器计算控制输出
        auto control_output = Controller::bangbang_callback(sim_data, &config_);
        
        // 发送控制指令
        interface_.send_control(control_output.force, control_output.is_valid);
        
        control_count_++;
        
        // 检查仿真是否结束
        if (sim_state.is_done) {
            std::cout << "仿真结束，等待重新开始..." << std::endl;
            control_count_ = 0;
        }
    }
    
    void print_status() {
        auto stats = interface_.get_stats();
        std::cout << "控制步数: " << std::setw(6) << control_count_
                  << " | 仿真时间: " << std::fixed << std::setprecision(3) << last_simulation_time_
                  << " | 发送: " << std::setw(6) << std::setprecision(1) << stats.send_rate << " Hz"
                  << " | 接收: " << std::setw(6) << std::setprecision(1) << stats.receive_rate << " Hz"
                  << " | 发送消息: " << stats.messages_sent
                  << " | 接收消息: " << stats.messages_received
                  << std::endl;
    }
    
    Interface::ControllerInterface interface_;
    Controller::BangBangConfig config_;
    double last_simulation_time_ = 0.0;
    uint64_t control_count_;
};

int main(int argc, char* argv[]) {
    // 设置信号处理器
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    std::cout << "=== CartPole 控制器 ===" << std::endl;
    
    CartPoleController controller;
    
    if (!controller.start()) {
        return 1;
    }
    
    controller.run();
    controller.stop();
    
    std::cout << "控制器已关闭" << std::endl;
    return 0;
}