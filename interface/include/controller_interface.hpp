/**
 * @file controller_interface.hpp
 * @brief 控制器通信接口
 * 
 * 为控制器提供简洁的通信接口，封装所有UDP通信细节
 */

#pragma once

#include "control_interface.hpp"
#include "communication_types.hpp"
#include <memory>
#include <functional>

namespace Interface {

/**
 * @brief 仿真状态数据（扩展版）
 * 
 * 在原有SimulationData基础上添加仿真结束标志
 */
struct SimState {
    double time;        ///< 仿真时间
    double x, x_dot;    ///< 小车位置和速度
    double theta, theta_dot; ///< 摆杆角度和角速度
    bool is_done;       ///< 仿真是否结束
    
    /**
     * @brief 从SimulationData转换
     * @param sim_data 原始仿真数据
     * @param done 是否结束标志
     * @return 转换后的SimState
     */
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
    
    /**
     * @brief 转换为SimulationData
     * @return 转换后的SimulationData
     */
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

/**
 * @brief 控制器通信接口类
 * 
 * 封装控制器与仿真器之间的所有通信细节，提供简洁的API
 */
class ControllerInterface {
public:
    /**
     * @brief 构造函数
     * @param listen_port 本地监听端口
     * @param simulator_host 仿真器主机地址
     * @param simulator_port 仿真器端口
     */
    ControllerInterface(int listen_port = 8002, 
                       const std::string& simulator_host = "127.0.0.1", 
                       int simulator_port = 8001);
    
    /**
     * @brief 析构函数
     */
    ~ControllerInterface();
    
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
     * @brief 设置仿真状态接收回调
     * @param callback 回调函数，参数为SimState引用
     * @note 在回调函数中应该调用send_control发送控制指令
     */
    void set_simulation_callback(std::function<void(const SimState&)> callback);
    
    /**
     * @brief 发送控制指令给仿真器
     * @param force 控制力
     * @param is_valid 指令是否有效，默认为true
     */
    void send_control(double force, bool is_valid = true);
    
    /**
     * @brief 检查连接状态
     * @return 已连接返回true，否则返回false
     */
    bool is_connected() const;
    
    /**
     * @brief 扩展的统计信息结构
     */
    struct Stats : public Communication::Stats {
        // 最新接收的仿真数据
        double last_received_time = 0.0;     ///< 最后接收的仿真时间
        double last_received_x = 0.0;        ///< 最后接收的小车位置
        double last_received_theta = 0.0;    ///< 最后接收的摆杆角度
        
        // 最新发送的控制数据
        double last_sent_force = 0.0;        ///< 最后发送的控制力
        bool last_sent_valid = false;        ///< 最后发送的控制指令有效性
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