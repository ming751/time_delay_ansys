#pragma once
#include "engine.hpp"
#include <Eigen/Dense>
#include <memory>

using StateVector = Eigen::Vector4d;
// 定义状态向量为一个 4x1 的双精度浮点数向量
// 索引对应关系:
// 0: x (小车位置)
// 1: x_dot (小车速度)
// 2: theta (摆杆角度)
// 3: theta_dot (摆杆角速度)

namespace Data{

    struct CartPoleModel{
    // 物理属性
    double gravity = 9.8;
    double mass_cart = 10.0;
    double mass_pole = 0.1;
    double length_pole = 0.2; // 半杆长

    // 仿真终止条件
    double x_threshold = 100;
    double theta_threshold_radians = 7500.0 * 3.1415926535 / 180.0;

    };
    struct  CartPoleData{
    
    std::shared_ptr<const CartPoleModel> model = nullptr; 

   // 核心状态向量 [x, x_dot, theta, theta_dot]
    StateVector state;
    
    // 当前仿真时间
    double time = 0.0;
    
    // 在当前时间步施加的控制力 (由控制器设置)
    double force = 0.0;

    double time_step = 0.001;

    };

}

