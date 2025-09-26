#pragma once

#include "control_interface.hpp"

namespace Controller {

struct BangBangConfig {
    double force_mag = 10.0;
    double angle_gain = 1.0; // 简易增益，正负决定方向
};

// Bang-Bang 控制器实现
// 输入: 仿真数据（只读），控制器配置
// 输出: 控制数据
inline Interface::ControlData bangbang_callback(const Interface::SimulationData& sim_data, void* user_context) {
    Interface::ControlData ctrl_data;
    
    // 获取控制器配置
    const BangBangConfig* cfg = static_cast<const BangBangConfig*>(user_context);
    const double force_mag = cfg ? cfg->force_mag : 10.0;
    const double angle_gain = cfg ? cfg->angle_gain : 1.0;
    
    // Bang-Bang 控制逻辑：根据摆杆角度决定力的方向
    const double theta = sim_data.theta;
    const double control_signal = angle_gain * theta;
    const double force_sign = (control_signal > 0.0) ? -1.0 : 1.0;
    
    // 设置控制输出
    ctrl_data.force = force_sign * force_mag;
    ctrl_data.is_valid = true;
    
    return ctrl_data;
}

} // namespace Controller

