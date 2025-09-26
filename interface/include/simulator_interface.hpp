/**
 * @file simulator_interface.hpp
 * @brief 仿真器通信接口
 * 
 * 为仿真器提供简洁的通信接口，封装所有UDP通信细节
 */

#pragma once

#include "data.hpp"
#include "communication_types.hpp"
#include <memory>
#include <functional>

namespace Interface {

/**
 * @brief 仿真器通信接口类
 * 
 * 封装仿真器与控制器之间的所有通信细节，提供简洁的API
 */
class SimulatorInterface {
public:
    /**
     * @brief 构造函数
     * @param listen_port 本地监听端口
     * @param controller_host 控制器主机地址
     * @param controller_port 控制器端口
     */
    SimulatorInterface(int listen_port = 8001, 
                      const std::string& controller_host = "127.0.0.1", 
                      int controller_port = 8002);
    
    /**
     * @brief 析构函数
     */
    ~SimulatorInterface();
    
    /**
     * @brief 启动通信接口
     * @return 成功返回true，失败返回false
     */
    bool start();
    
    /**
     * @brief 停止通信接口
     */
    void stop();
    
    /**
     * @brief 设置控制指令接收回调
     * @param callback 回调函数，参数为(force, is_valid)
     */
    void set_control_callback(std::function<void(double, bool)> callback);
    
    /**
     * @brief 发送仿真状态给控制器
     * @param data 仿真数据指针
     */
    void send_state(std::shared_ptr<const Data::CartPoleData> data);
    
    /**
     * @brief 检查连接状态
     * @return 已连接返回true，否则返回false
     */
    bool is_connected() const;
    
    /**
     * @brief 扩展的统计信息结构
     */
    struct Stats : public Communication::Stats {
        // 最新发送的仿真数据
        double last_sent_time = 0.0;        ///< 最后发送的仿真时间
        double last_sent_x = 0.0;           ///< 最后发送的小车位置
        double last_sent_theta = 0.0;       ///< 最后发送的摆杆角度
        
        // 最新接收的控制数据
        double last_received_force = 0.0;   ///< 最后接收的控制力
        bool last_received_valid = false;   ///< 最后接收的控制指令有效性
    };
    
    /**
     * @brief 获取通信统计信息
     * @return 统计信息结构
     */
    Stats get_stats() const;

private:
    class Impl; ///< 前向声明，使用Pimpl模式隐藏实现细节
    std::unique_ptr<Impl> pimpl_;
};

} // namespace Interface