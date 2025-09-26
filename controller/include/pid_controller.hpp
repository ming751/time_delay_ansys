/**
 * @file pid_controller.hpp
 * @brief PID控制器实现
 * 
 * 实现经典的PID控制算法，用于倒立摆控制
 */

#pragma once

#include "base_controller.hpp"
#include <algorithm>
#include <cmath>

namespace Controller {

/**
 * @brief PID控制器类
 * 
 * 实现经典的比例-积分-微分控制算法
 */
class PIDController : public BaseController {
public:
    /**
     * @brief 构造函数
     * @param kp 比例增益
     * @param ki 积分增益
     * @param kd 微分增益
     * @param max_force 最大控制力限制
     */
    explicit PIDController(double kp = 1000.0, double ki = 20, double kd = 100.0, double max_force = 20.0)
        : kp_(kp), ki_(ki), kd_(kd), max_force_(max_force),
          previous_error_(0.0), integral_(0.0), previous_time_(0.0), first_call_(true) {}
    
    /**
     * @brief 计算控制输出
     * @param sim_data 仿真状态数据
     * @return 控制输出数据
     */
    Interface::ControlData compute_control(const Interface::SimulationData& sim_data) override {
        Interface::ControlData ctrl_data;
        
        // 控制目标：摆杆垂直向上（theta = 0）
        const double error = sim_data.theta - 15 * M_PI / 180.0; // 角度误差
        const double current_time = sim_data.time;
        
        // 首次调用时初始化
        if (first_call_) {
            previous_error_ = error;
            previous_time_ = current_time;
            first_call_ = false;
            integral_ = 0.0;
        }
        
        // 计算时间间隔
        const double dt = current_time - previous_time_;
        if (dt <= 0.0) {
            // 时间间隔无效，返回上次的控制输出
            ctrl_data.force = 0.0;
            ctrl_data.is_valid = false;
            return ctrl_data;
        }
        
        // PID计算
        // 比例项
        const double proportional = kp_ * error;
        
        // 积分项
        integral_ += error * dt;
        const double integral_term = ki_ * integral_;
        
        // 微分项
        const double derivative = (error - previous_error_) / dt;
        const double derivative_term = kd_ * derivative;
        
        // 总控制输出
        double control_force = proportional + integral_term + derivative_term;
        
        // 限制控制力大小
        control_force = std::clamp(control_force, -max_force_, max_force_);
        
        // 更新历史值
        previous_error_ = error;
        previous_time_ = current_time;
        
        // 设置控制输出
        ctrl_data.force = control_force;
        ctrl_data.is_valid = true;
        
        return ctrl_data;
    }
    
    /**
     * @brief 重置控制器状态
     */
    void reset() override {
        previous_error_ = 0.0;
        integral_ = 0.0;
        previous_time_ = 0.0;
        first_call_ = true;
    }
    
    /**
     * @brief 获取控制器名称
     * @return 控制器名称
     */
    std::string get_name() const override {
        return "PID Controller";
    }
    
    /**
     * @brief 获取控制器描述
     * @return 控制器描述
     */
    std::string get_description() const override {
        return "PID controller (Kp=" + std::to_string(kp_) + 
               ", Ki=" + std::to_string(ki_) + 
               ", Kd=" + std::to_string(kd_) + ")";
    }
    
    /**
     * @brief 设置控制器参数
     * @param param_name 参数名（"kp", "ki", "kd", "max_force"）
     * @param value 参数值
     * @return 设置成功返回true
     */
    bool set_parameter(const std::string& param_name, double value) override {
        if (param_name == "kp") {
            kp_ = value;
            return true;
        } else if (param_name == "ki") {
            ki_ = value;
            return true;
        } else if (param_name == "kd") {
            kd_ = value;
            return true;
        } else if (param_name == "max_force") {
            max_force_ = std::abs(value);
            return true;
        }
        return false;
    }
    
    /**
     * @brief 获取控制器参数
     * @param param_name 参数名
     * @return 参数值
     */
    double get_parameter(const std::string& param_name) const override {
        if (param_name == "kp") {
            return kp_;
        } else if (param_name == "ki") {
            return ki_;
        } else if (param_name == "kd") {
            return kd_;
        } else if (param_name == "max_force") {
            return max_force_;
        }
        return 0.0;
    }

private:
    // PID参数
    double kp_;              ///< 比例增益
    double ki_;              ///< 积分增益
    double kd_;              ///< 微分增益
    double max_force_;       ///< 最大控制力
    
    // 内部状态
    double previous_error_;  ///< 上次误差
    double integral_;        ///< 积分累积
    double previous_time_;   ///< 上次时间
    bool first_call_;        ///< 是否首次调用
};

/**
 * @brief 创建PID控制器的工厂函数
 * @param kp 比例增益
 * @param ki 积分增益
 * @param kd 微分增益
 * @param max_force 最大控制力
 * @return 控制器智能指针
 */
inline ControllerPtr create_pid_controller(double kp = 50.0, double ki = 0.1, double kd = 10.0, double max_force = 20.0) {
    return std::make_unique<PIDController>(kp, ki, kd, max_force);
}

} // namespace Controller