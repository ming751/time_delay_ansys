/**
 * @file communication_types.hpp
 * @brief 通信数据类型定义
 * 
 * 定义仿真器和控制器之间通信的数据结构和协议
 */

#pragma once

#include <string>
#include <sstream>
#include <cstdint>

namespace Communication {

/**
 * @brief 仿真状态消息
 * 
 * 从仿真器发送给控制器的状态信息
 */
struct SimulationMessage {
    double time;        ///< 仿真时间
    double x;           ///< 小车位置
    double x_dot;       ///< 小车速度
    double theta;       ///< 摆杆角度 (弧度)
    double theta_dot;   ///< 摆杆角速度
    bool is_done;       ///< 仿真是否结束
    
    /**
     * @brief 序列化为字符串
     * @return 序列化后的字符串
     */
    std::string serialize() const {
        std::ostringstream oss;
        oss << "SIM:" << time << "," << x << "," << x_dot << "," 
            << theta << "," << theta_dot << "," << (is_done ? 1 : 0);
        return oss.str();
    }
    
    /**
     * @brief 从字符串反序列化
     * @param data 要反序列化的字符串
     * @return 成功返回true，失败返回false
     */
    bool deserialize(const std::string& data) {
        if (data.substr(0, 4) != "SIM:") return false;
        
        std::istringstream iss(data.substr(4));
        std::string item;
        
        try {
            if (!std::getline(iss, item, ',')) return false;
            time = std::stod(item);
            
            if (!std::getline(iss, item, ',')) return false;
            x = std::stod(item);
            
            if (!std::getline(iss, item, ',')) return false;
            x_dot = std::stod(item);
            
            if (!std::getline(iss, item, ',')) return false;
            theta = std::stod(item);
            
            if (!std::getline(iss, item, ',')) return false;
            theta_dot = std::stod(item);
            
            if (!std::getline(iss, item)) return false;
            is_done = (std::stoi(item) != 0);
            
            return true;
        } catch (...) {
            return false;
        }
    }
};

/**
 * @brief 控制指令消息
 * 
 * 从控制器发送给仿真器的控制指令
 */
struct ControlMessage {
    double force;       ///< 控制力
    bool is_valid;      ///< 指令是否有效
    
    /**
     * @brief 序列化为字符串
     * @return 序列化后的字符串
     */
    std::string serialize() const {
        std::ostringstream oss;
        oss << "CTRL:" << force << "," << (is_valid ? 1 : 0);
        return oss.str();
    }
    
    /**
     * @brief 从字符串反序列化
     * @param data 要反序列化的字符串
     * @return 成功返回true，失败返回false
     */
    bool deserialize(const std::string& data) {
        if (data.substr(0, 5) != "CTRL:") return false;
        
        std::istringstream iss(data.substr(5));
        std::string item;
        
        try {
            if (!std::getline(iss, item, ',')) return false;
            force = std::stod(item);
            
            if (!std::getline(iss, item)) return false;
            is_valid = (std::stoi(item) != 0);
            
            return true;
        } catch (...) {
            return false;
        }
    }
};

/**
 * @brief 通信统计信息
 */
struct Stats {
    uint64_t messages_sent = 0;      ///< 发送消息数
    uint64_t messages_received = 0;  ///< 接收消息数
    uint64_t bytes_sent = 0;         ///< 发送字节数
    uint64_t bytes_received = 0;     ///< 接收字节数
    double send_rate = 0.0;          ///< 发送频率 (Hz)
    double receive_rate = 0.0;       ///< 接收频率 (Hz)
};

} // namespace Communication