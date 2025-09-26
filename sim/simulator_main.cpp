#include "engine.hpp"
#include "data.hpp"
#include "simulator_interface.hpp"
#include <iostream>
#include <chrono>
#include <thread>
#include <signal.h>
#include <atomic>
#include <iomanip>

// 全局变量用于优雅退出
std::atomic<bool> g_running(true);

void signal_handler(int signal) {
    std::cout << "\n接收到信号 " << signal << "，正在关闭仿真器..." << std::endl;
    g_running.store(false);
}

class CartPoleSimulator {
public:
    CartPoleSimulator() 
        : data_(std::make_shared<Data::CartPoleData>()),
          interface_(),
          step_count_(0) {
        
        // 初始化仿真数据
        data_->model = std::make_shared<Data::CartPoleModel>();
        Engine::reset(data_);
        
        // 设置控制指令接收回调
        interface_.set_control_callback([this](double force, bool is_valid) {
            if (is_valid) {
                data_->force = force;
            }
        });
    }
    
    bool start() {
        std::cout << "启动仿真器..." << std::endl;
        
        if (!interface_.start()) {
            std::cerr << "无法启动通信接口" << std::endl;
            return false;
        }
        
        std::cout << "仿真器已启动，等待控制器连接..." << std::endl;
        return true;
    }
    
    void run() {
        using clock = std::chrono::steady_clock;
        const auto time_step = std::chrono::duration<double>(data_->time_step);
        const auto tick = std::chrono::duration_cast<clock::duration>(time_step);
        auto next_time = clock::now() + tick;
        
        std::cout << "开始仿真循环 (步长: " << data_->time_step << "s)" << std::endl;
        
        while (g_running.load()) {
            // 等待到下一个时间步
            std::this_thread::sleep_until(next_time);
            next_time += tick;
            
            // 检查终止条件
            if (Engine::is_done(data_)) {
                std::cout << "仿真结束条件满足，重置仿真状态" << std::endl;
                Engine::reset(data_);
                step_count_ = 0;
                continue;
            }
            
            // 发送当前状态给控制器
            interface_.send_state(data_);
            
            // 执行仿真步进
            Engine::step(data_);
            step_count_++;
            
            // 定期打印状态信息
            if (step_count_ % 100 == 0) {
                print_status();
            }
        }
    }
    
    void stop() {
        std::cout << "停止仿真器..." << std::endl;
        interface_.stop();
    }

private:
    void print_status() {
        auto stats = interface_.get_stats();
        std::cout << "=== 仿真器状态 ===" << std::endl;
        std::cout << "步数: " << std::setw(6) << step_count_
                  << " | 时间: " << std::fixed << std::setprecision(3) << data_->time
                  << " | x: " << std::setw(8) << std::setprecision(4) << data_->state(0)
                  << " | θ: " << std::setw(8) << std::setprecision(3) << (data_->state(2) * 180.0 / M_PI) << "°"
                  << std::endl;
        std::cout << "通信: 发送 " << stats.send_rate << " Hz, 接收 " << stats.receive_rate << " Hz"
                  << " | 发送消息: " << stats.messages_sent
                  << " | 接收消息: " << stats.messages_received
                  << std::endl;
        std::cout << "最新数据: 发送时间=" << std::setprecision(3) << stats.last_sent_time
                  << ", x=" << std::setprecision(4) << stats.last_sent_x
                  << ", θ=" << std::setprecision(3) << (stats.last_sent_theta * 180.0 / M_PI) << "°"
                  << std::endl;
        std::cout << "控制指令: 力=" << std::setprecision(2) << stats.last_received_force
                  << ", 有效=" << (stats.last_received_valid ? "是" : "否")
                  << std::endl << std::endl;
    }
    
    std::shared_ptr<Data::CartPoleData> data_;
    Interface::SimulatorInterface interface_;
    uint64_t step_count_;
};

int main(int argc, char* argv[]) {
    // 设置信号处理器
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    std::cout << "=== CartPole 仿真器 ===" << std::endl;
    
    CartPoleSimulator simulator;
    
    if (!simulator.start()) {
        return 1;
    }
    
    simulator.run();
    simulator.stop();
    
    std::cout << "仿真器已关闭" << std::endl;
    return 0;
}