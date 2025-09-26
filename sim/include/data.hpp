/**
 * @file data.hpp
 * @brief CartPole仿真数据结构定义
 * 
 * 定义CartPole系统的模型参数和仿真状态数据结构
 */

#pragma once
#include <Eigen/Dense>
#include <memory>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/**
 * @brief 状态向量类型定义
 * 
 * 4维状态向量 [x, x_dot, theta, theta_dot]
 * - x: 小车位置 (m)
 * - x_dot: 小车速度 (m/s)  
 * - theta: 摆杆角度 (rad)，规范化到 [-π, π]
 * - theta_dot: 摆杆角速度 (rad/s)
 */
using StateVector = Eigen::Vector4d;

namespace Data {

/**
 * @brief CartPole系统模型参数
 */
struct CartPoleModel {
    // 物理参数
    double gravity = 9.8;           ///< 重力加速度 (m/s²)
    double mass_cart = 1.0;         ///< 小车质量 (kg)
    double mass_pole = 0.1;         ///< 摆杆质量 (kg)
    double length_pole = 0.5;       ///< 摆杆半长 (m)

    // 仿真终止条件
    double x_threshold = 2400000.0;       ///< 小车位置阈值 (m)，超出此范围终止
    double theta_threshold_radians = 366.0 * M_PI / 180.0;  ///< 摆杆角度阈值 (rad)，约±12°
};

/**
 * @brief CartPole仿真数据结构
 */
struct CartPoleData {
    std::shared_ptr<const CartPoleModel> model = nullptr;  ///< 系统模型参数

    // 仿真状态
    StateVector state = StateVector::Zero();  ///< 状态向量 [x, x_dot, theta, theta_dot]
    double time = 0.0;                        ///< 当前仿真时间 (s)
    double force = 0.0;                       ///< 当前控制力 (N)
    double time_step = 0.001;                 ///< 仿真时间步长 (s)，1ms
};

} // namespace Data

