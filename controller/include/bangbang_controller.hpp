/**
 * @file bangbang_controller.hpp
 * @brief Bang-Bang控制器实现
 * 
 * 实现简单的Bang-Bang控制算法，根据摆杆角度输出固定大小的控制力
 */

#pragma once

#include "base_controller.hpp"
#include <cmath>

namespace Controller {

/**
 * @brief Bang-Bang控制器类
 * 
 * 根据摆杆角度的符号输出固定大小的控制力
 */
class BangBangController : public BaseController {
public:
    /**
     * @brief 构造函数
     * @param force_magnitude 控制力大小，默认10.0N
     * @param angle_gain 角度增益，默认1.0
     */
    explicit BangBangController(double force_magnitude = 10.0, double angle_gain = 1.0)
        : force_magnitude_(force_magnitude), angle_gain_(angle_gain) {}
    
    /**
     * @brief 计算控制输出
     * @param sim_data 仿真状态数据
     * @return 控制输出数据
     */
    Interface::ControlData compute_control(const Interface::SimulationData& sim_data) override {
        Interface::ControlData ctrl_data;
        
        // Bang-Bang控制逻辑：根据摆杆角度决定力的方向
        const double theta = sim_data.theta;
        const double control_signal = angle_gain_ * theta;
        const double force_sign = (control_signal > 0.0) ? -1.0 : 1.0;
        
        // 设置控制输出
        ctrl_data.force = force_sign * force_magnitude_;
        ctrl_data.is_valid = true;
        
        return ctrl_data;
    }
    
    /**
     * @brief 获取控制器名称
     * @return 控制器名称
     */
    std::string get_name() const override {
        return "Bang-Bang Controller";
    }
    
    /**
     * @brief 获取控制器描述
     * @return 控制器描述
     */
    std::string get_description() const override {
        return "Bang-Bang controller with force magnitude " + 
               std::to_string(force_magnitude_) + "N";
    }
    
    /**
     * @brief 设置控制器参数
     * @param param_name 参数名（"force_magnitude" 或 "angle_gain"）
     * @param value 参数值
     * @return 设置成功返回true
     */
    bool set_parameter(const std::string& param_name, double value) override {
        if (param_name == "force_magnitude") {
            force_magnitude_ = std::abs(value); // 确保为正值
            return true;
        } else if (param_name == "angle_gain") {
            angle_gain_ = value;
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
        if (param_name == "force_magnitude") {
            return force_magnitude_;
        } else if (param_name == "angle_gain") {
            return angle_gain_;
        }
        return 0.0;
    }

private:
    double force_magnitude_; ///< 控制力大小
    double angle_gain_;      ///< 角度增益
};

/**
 * @brief 创建Bang-Bang控制器的工厂函数
 * @param force_magnitude 控制力大小
 * @param angle_gain 角度增益
 * @return 控制器智能指针
 */
inline ControllerPtr create_bangbang_controller(double force_magnitude = 10.0, double angle_gain = 1.0) {
    return std::make_unique<BangBangController>(force_magnitude, angle_gain);
}

// 为了保持向后兼容，提供原来的回调函数接口
struct BangBangConfig {
    double force_mag = 10.0;
    double angle_gain = 1.0;
};

/**
 * @brief Bang-Bang控制器回调函数（兼容性接口）
 * @param sim_data 仿真数据
 * @param user_context 用户配置指针
 * @return 控制数据
 * @deprecated 建议使用BangBangController类
 */
inline Interface::ControlData bangbang_callback(const Interface::SimulationData& sim_data, void* user_context) {
    const BangBangConfig* cfg = static_cast<const BangBangConfig*>(user_context);
    const double force_mag = cfg ? cfg->force_mag : 10.0;
    const double angle_gain = cfg ? cfg->angle_gain : 1.0;
    
    BangBangController controller(force_mag, angle_gain);
    return controller.compute_control(sim_data);
}

} // namespace Controller

