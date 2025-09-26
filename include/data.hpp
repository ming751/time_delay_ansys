#pragma once
#include "engine.hpp"
#include <Eigen/Dense>

using StateVector = Eigen::Vector4d;

namespace mysim{
    class Sim_data{

    };

// StateVector CartPole::get_derivatives(const StateVector& state, double force) const {
//     // 从状态向量中提取可读的变量名
//     // state = [x, x_dot, theta, theta_dot]
//     double x_dot = state(1);
//     double theta = state(2);
//     double theta_dot = state(3);

//     double cos_theta = std::cos(theta);
//     double sin_theta = std::sin(theta);
//     double total_mass = mass_cart_ + mass_pole_;
//     double pole_mass_length = mass_pole_ * length_pole_;

//     // 计算角加速度 theta_ddot
//     double term1_theta = force + pole_mass_length * theta_dot * theta_dot * sin_theta;
//     double theta_ddot_numerator = (gravity_ * sin_theta) - (term1_theta * cos_theta / total_mass);
//     double theta_ddot_denominator = length_pole_ * (4.0/3.0 - (mass_pole_ * cos_theta * cos_theta) / total_mass);
//     double theta_ddot = theta_ddot_numerator / theta_ddot_denominator;

//     // 计算加速度 x_ddot
//     double x_ddot = (force + pole_mass_length * (theta_dot * theta_dot * sin_theta - theta_ddot * cos_theta)) / total_mass;

//     // 返回导数向量 [x_dot, x_ddot, theta_dot, theta_ddot]
//     StateVector derivatives;
//     derivatives << x_dot, x_ddot, theta_dot, theta_ddot;
//     return derivatives;
// }

}

