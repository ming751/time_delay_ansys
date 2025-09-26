#pragma once

#include "data.hpp"
#include <memory>

namespace Interface {

// 仿真数据结构（只读）- 控制器从仿真器读取的数据
struct SimulationData {
    double time;           // 当前仿真时间
    double x;              // 小车位置
    double x_dot;          // 小车速度
    double theta;          // 摆杆角度
    double theta_dot;      // 摆杆角速度
    
    // 从CartPoleData提取仿真数据
    void update_from_sim(std::shared_ptr<const Data::CartPoleData> data) {
        if (!data) return;
        time = data->time;
        x = data->state(0);
        x_dot = data->state(1);
        theta = data->state(2);
        theta_dot = data->state(3);
    }
};

// 控制数据结构 - 控制器输出给仿真器的数据
struct ControlData {
    double force = 0.0;    // 控制力
    bool is_valid = false; // 控制数据是否有效
    
    // 将控制数据应用到仿真数据
    void apply_to_sim(std::shared_ptr<Data::CartPoleData> data) const {
        if (data && is_valid) {
            data->force = force;
        }
    }
};

// 控制器回调函数类型
// 输入: 仿真数据(只读), 用户参数
// 输出: 控制数据
using ControlCallback = ControlData(*)(const SimulationData& sim_data, void* user_context);

// 控制步骤执行函数
inline void control_step(ControlCallback control_cb, std::shared_ptr<Data::CartPoleData> sim_data, void* user_context) {
    if (!control_cb || !sim_data) return;
    
    // 1. 从仿真数据提取信息
    SimulationData sim_info;
    sim_info.update_from_sim(sim_data);
    
    // 2. 调用控制器计算控制输出
    ControlData ctrl_output = control_cb(sim_info, user_context);
    
    // 3. 将控制输出应用到仿真数据
    ctrl_output.apply_to_sim(sim_data);
}

} // namespace Interface

