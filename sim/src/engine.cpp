/**
 * @file engine.cpp
 * @brief 仿真引擎实现
 * 
 * 实现CartPole系统的动力学方程和数值积分
 */

#include "engine.hpp"
#include <stdexcept>
#include <random>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace Engine {

/**
 * @brief 将角度规范化到 [-π, π] 区间
 * @param angle 输入角度（弧度）
 * @return 规范化后的角度
 */
double normalize_angle(double angle) {
    // 将角度规范化到 [-π, π] 区间
    while (angle > M_PI) {
        angle -= 2.0 * M_PI;
    }
    while (angle < -M_PI) {
        angle += 2.0 * M_PI;
    }
    return angle;
}

/**
 * @brief 计算CartPole系统的导数（动力学方程）
 * @param model 系统模型参数
 * @param state 当前状态 [x, x_dot, theta, theta_dot]
 * @param force 外部控制力
 * @return 状态导数 [x_dot, x_ddot, theta_dot, theta_ddot]
 */
StateVector get_derivatives(std::shared_ptr<const Data::CartPoleModel> model, const StateVector& state, double force) {
    // 提取状态变量
    double x_dot = state(1);
    double theta = state(2);
    double theta_dot = state(3);
    
    // 三角函数值
    double cos_theta = std::cos(theta);
    double sin_theta = std::sin(theta);
    
    // 系统参数
    double mc = model->mass_cart;      // 小车质量
    double mp = model->mass_pole;      // 摆杆质量
    double l = model->length_pole;     // 摆杆长度
    double g = model->gravity;         // 重力加速度
    
    // 总质量
    double total_mass = mc + mp;
    
    // CartPole动力学方程（基于拉格朗日方程推导）
    // 参考：Barto, Sutton, and Anderson (1983)
    
    // 分母项（共同部分）
    double denominator = l * (4.0/3.0 - mp * cos_theta * cos_theta / total_mass);
    
    // 摆杆角加速度 theta_ddot
    double theta_numerator = g * sin_theta - (force + mp * l * theta_dot * theta_dot * sin_theta) * cos_theta / total_mass;
    double theta_ddot = theta_numerator / denominator;
    
    // 小车加速度 x_ddot  
    double x_ddot = (force + mp * l * (theta_dot * theta_dot * sin_theta - theta_ddot * cos_theta)) / total_mass;
    
    // 返回导数向量
    StateVector derivatives;
    derivatives << x_dot, x_ddot, theta_dot, theta_ddot;
    return derivatives;
}


// --- 公共引擎接口 (最终简化版) ---

/**
 * @brief 仿真步进函数
 * @param data 仿真数据指针，包含状态、模型和控制输入
 */
void step(std::shared_ptr<Data::CartPoleData> data) {
    if (!data || !data->model) {
        throw std::runtime_error("Data or its model is null.");
    }

    // 从 data 结构体中获取所有需要的信息
    auto model = data->model;
    double dt = data->time_step;
    StateVector current_state = data->state;
    double force = data->force;

    // 规范化当前角度到 [-π, π]
    current_state(2) = normalize_angle(current_state(2));

    // RK4 四阶龙格-库塔积分
    StateVector k1 = get_derivatives(model, current_state, force);
    StateVector k2 = get_derivatives(model, current_state + k1 * (dt / 2.0), force);
    StateVector k3 = get_derivatives(model, current_state + k2 * (dt / 2.0), force);
    StateVector k4 = get_derivatives(model, current_state + k3 * dt, force);
    StateVector next_state = current_state + (k1 + k2 * 2.0 + k3 * 2.0 + k4) * (dt / 6.0);

    // 规范化积分后的角度到 [-π, π]
    next_state(2) = normalize_angle(next_state(2));

    // 更新 data
    data->state = next_state;
    data->time += dt;
}

/**
 * @brief 重置仿真状态到初始条件
 * @param data 仿真数据指针
 */
void reset(std::shared_ptr<Data::CartPoleData> data) {
    if (!data) return;
    static std::mt19937 random_generator(std::random_device{}());
    std::uniform_real_distribution<double> dist(-0.05, 0.05);
    
    // 设置随机初始状态（小扰动）
    data->state << dist(random_generator),      // x: 小车位置
                   dist(random_generator),      // x_dot: 小车速度  
                   dist(random_generator),      // theta: 摆杆角度
                   dist(random_generator);      // theta_dot: 摆杆角速度
    
    // 规范化初始角度
    data->state(2) = normalize_angle(data->state(2));
    
    data->time = 0.0;
    data->force = 0.0;
}

/**
 * @brief 检查仿真终止条件
 * @param data 仿真数据指针
 * @return 如果仿真应该结束返回true，否则返回false
 */
bool is_done(std::shared_ptr<const Data::CartPoleData> data) {
    if (!data || !data->model) return true;
    
    // 从 data 中获取 model 和 state
    auto model = data->model;
    const StateVector& state = data->state;
    
    // 检查小车位置是否超出边界
    bool x_out_of_bounds = std::abs(state(0)) > model->x_threshold;
    
    // 检查摆杆角度是否超出边界（注意：state(2)已经被规范化到[-π,π]）
    bool theta_out_of_bounds = std::abs(state(2)) > model->theta_threshold_radians;
    
    return x_out_of_bounds || theta_out_of_bounds;
}

} // namespace Engine
