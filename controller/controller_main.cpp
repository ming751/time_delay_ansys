/**
 * @file controller_main.cpp
 * @brief 控制器主程序
 * 
 * 简洁的控制器主程序，支持多种控制算法的切换
 */

#include "bangbang_controller.hpp"
#include "pid_controller.hpp"
#include "controller_interface.hpp"
#include <iostream>
#include <chrono>
#include <thread>
#include <signal.h>
#include <atomic>
#include <iomanip>
#include <map>
#include <string>
#include <algorithm>
#include <cctype>

// 全局变量用于优雅退出
std::atomic<bool> g_running(true);

void signal_handler(int signal) {
    std::cout << "\n接收到信号 " << signal << "，正在关闭控制器..." << std::endl;
    g_running.store(false);
}

/**
 * @brief 控制器主类
 * 
 * 封装控制器的通信和控制逻辑，支持多种控制算法
 */
class CartPoleController {
public:
    /**
     * @brief 构造函数
     * @param controller_type 控制器类型（"bangbang" 或 "pid"）
     */
    explicit CartPoleController(const std::string& controller_type = "bangbang") 
        : interface_(), control_count_(0), last_simulation_time_(0.0) {
        
        // 创建控制器
        create_controller(controller_type);
        
        // 设置仿真状态接收回调
        interface_.set_simulation_callback([this](const Interface::SimState& sim_state) {
            this->handle_simulation_state(sim_state);
        });
    }
    
    /**
     * @brief 启动控制器
     * @return 成功返回true
     */
    bool start() {
        std::cout << "启动控制器..." << std::endl;
        if (controller_) {
            std::cout << "控制器配置:" << std::endl;
            std::cout << "  - 名称: " << controller_->get_name() << std::endl;
            std::cout << "  - 描述: " << controller_->get_description() << std::endl;
        }
        
        if (!interface_.start()) {
            std::cerr << "无法启动通信接口" << std::endl;
            return false;
        }
        
        std::cout << "控制器已启动，等待仿真器连接..." << std::endl;
        return true;
    }
    
    /**
     * @brief 运行控制器主循环
     */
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
    
    /**
     * @brief 停止控制器
     */
    void stop() {
        std::cout << "停止控制器..." << std::endl;
        interface_.stop();
    }

private:
    /**
     * @brief 创建指定类型的控制器
     * @param controller_type 控制器类型
     */
    void create_controller(const std::string& controller_type) {
        if (controller_type == "bangbang") {
            controller_ = Controller::create_bangbang_controller(10.0, 1.0);
        } else if (controller_type == "pid") {
            controller_ = Controller::create_pid_controller(50.0, 0.1, 10.0, 20.0);
        } else {
            std::cerr << "未知的控制器类型: " << controller_type << "，使用默认Bang-Bang控制器" << std::endl;
            controller_ = Controller::create_bangbang_controller();
        }
    }
    
    /**
     * @brief 处理接收到的仿真状态
     * @param sim_state 仿真状态数据
     */
    void handle_simulation_state(const Interface::SimState& sim_state) {
        // 检查是否是新的仿真数据
        if (sim_state.time <= last_simulation_time_) {
            return; // 忽略重复或过期的数据
        }
        last_simulation_time_ = sim_state.time;
        
        if (!controller_) {
            std::cerr << "控制器未初始化" << std::endl;
            return;
        }
        
        // 转换为控制器需要的格式
        auto sim_data = sim_state.to_simulation_data();
        
        // 调用控制器计算控制输出
        auto control_output = controller_->compute_control(sim_data);
        
        // 发送控制指令
        interface_.send_control(control_output.force, control_output.is_valid);
        
        control_count_++;
        
        // 检查仿真是否结束
        if (sim_state.is_done) {
            std::cout << "仿真结束，重置控制器状态..." << std::endl;
            controller_->reset();
            control_count_ = 0;
        }
    }
    
    /**
     * @brief 打印控制器状态信息
     */
    void print_status() {
        auto stats = interface_.get_stats();
        std::cout << "=== 控制器状态 ===" << std::endl;
        std::cout << "控制步数: " << std::setw(6) << control_count_
                  << " | 仿真时间: " << std::fixed << std::setprecision(3) << last_simulation_time_
                  << std::endl;
        std::cout << "通信: 发送 " << stats.send_rate << " Hz, 接收 " << stats.receive_rate << " Hz"
                  << " | 发送消息: " << stats.messages_sent
                  << " | 接收消息: " << stats.messages_received
                  << std::endl;
        std::cout << "接收数据: 时间=" << std::setprecision(3) << stats.last_received_time
                  << ", x=" << std::setprecision(4) << stats.last_received_x
                  << ", θ=" << std::setprecision(3) << (stats.last_received_theta * 180.0 / M_PI) << "°"
                  << std::endl;
        std::cout << "发送控制: 力=" << std::setprecision(2) << stats.last_sent_force
                  << ", 有效=" << (stats.last_sent_valid ? "是" : "否")
                  << std::endl << std::endl;
    }
    
    // 成员变量
    Interface::ControllerInterface interface_;          ///< 通信接口
    Controller::ControllerPtr controller_;              ///< 控制器实例
    double last_simulation_time_;                       ///< 上次仿真时间
    uint64_t control_count_;                           ///< 控制步数计数
};

/**
 * @brief 解析命令行参数，获取控制器类型
 * @param argc 参数个数
 * @param argv 参数数组
 * @return 控制器类型字符串
 */
std::string parse_controller_type(int argc, char* argv[]) {
    std::map<std::string, std::string> controller_map = {
        {"bangbang", "bangbang"},
        {"bb", "bangbang"},
        {"pid", "pid"},
        {"p", "pid"}
    };
    
    if (argc >= 2) {
        std::string arg = argv[1];
        std::transform(arg.begin(), arg.end(), arg.begin(), ::tolower);
        
        auto it = controller_map.find(arg);
        if (it != controller_map.end()) {
            return it->second;
        }
        
        std::cout << "未知的控制器类型: " << argv[1] << std::endl;
        std::cout << "支持的类型: bangbang(bb), pid(p)" << std::endl;
    }
    
    return "bangbang"; // 默认控制器
}

/**
 * @brief 主函数
 */
int main(int argc, char* argv[]) {
    // 设置信号处理器
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    std::cout << "=== CartPole 控制器 ===" << std::endl;
    
    // 解析控制器类型
    std::string controller_type = parse_controller_type(argc, argv);
    
    // 创建并启动控制器
    CartPoleController controller(controller_type);
    
    if (!controller.start()) {
        return 1;
    }
    
    controller.run();
    controller.stop();
    
    std::cout << "控制器已关闭" << std::endl;
    return 0;
}