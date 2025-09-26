#pragma once

#include <string>
#include <sstream>

namespace Protocol {

// 简单的文本协议，用于替代Protobuf进行测试
struct SimulationMessage {
    double time;
    double x, x_dot;
    double theta, theta_dot;
    bool is_done;
    
    // 序列化为字符串
    std::string serialize() const {
        std::ostringstream oss;
        oss << "SIM:" << time << "," << x << "," << x_dot << "," 
            << theta << "," << theta_dot << "," << (is_done ? 1 : 0);
        return oss.str();
    }
    
    // 从字符串反序列化
    bool deserialize(const std::string& data) {
        if (data.substr(0, 4) != "SIM:") return false;
        
        std::istringstream iss(data.substr(4));
        std::string item;
        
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
    }
};

struct ControlMessage {
    double force;
    bool is_valid;
    
    // 序列化为字符串
    std::string serialize() const {
        std::ostringstream oss;
        oss << "CTRL:" << force << "," << (is_valid ? 1 : 0);
        return oss.str();
    }
    
    // 从字符串反序列化
    bool deserialize(const std::string& data) {
        if (data.substr(0, 5) != "CTRL:") return false;
        
        std::istringstream iss(data.substr(5));
        std::string item;
        
        if (!std::getline(iss, item, ',')) return false;
        force = std::stod(item);
        
        if (!std::getline(iss, item)) return false;
        is_valid = (std::stoi(item) != 0);
        
        return true;
    }
};

} // namespace Protocol