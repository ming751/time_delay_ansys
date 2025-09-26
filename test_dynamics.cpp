/**
 * @file test_dynamics.cpp
 * @brief 测试动力学方程和角度规范化
 */

#include "engine.hpp"
#include "data.hpp"
#include <iostream>
#include <iomanip>

int main() {
    std::cout << "=== CartPole动力学测试 ===" << std::endl;
    
    // 创建模型和数据
    auto model = std::make_shared<Data::CartPoleModel>();
    auto data = std::make_shared<Data::CartPoleData>();
    data->model = model;
    
    std::cout << "模型参数:" << std::endl;
    std::cout << "  小车质量: " << model->mass_cart << " kg" << std::endl;
    std::cout << "  摆杆质量: " << model->mass_pole << " kg" << std::endl;
    std::cout << "  摆杆长度: " << model->length_pole << " m" << std::endl;
    std::cout << "  重力: " << model->gravity << " m/s²" << std::endl;
    std::cout << "  位置阈值: ±" << model->x_threshold << " m" << std::endl;
    std::cout << "  角度阈值: ±" << model->theta_threshold_radians * 180.0 / M_PI << "°" << std::endl;
    
    // 测试角度规范化
    std::cout << "\n=== 角度规范化测试 ===" << std::endl;
    double test_angles[] = {0, M_PI/6, M_PI/2, M_PI, 3*M_PI/2, 2*M_PI, -M_PI/2, -M_PI, -3*M_PI/2, 5*M_PI};
    
    for (double angle : test_angles) {
        double normalized = Engine::normalize_angle(angle);
        std::cout << std::fixed << std::setprecision(2)
                  << "  " << std::setw(6) << (angle * 180.0 / M_PI) << "° -> "
                  << std::setw(6) << (normalized * 180.0 / M_PI) << "°" << std::endl;
    }
    
    // 测试动力学方程
    std::cout << "\n=== 动力学方程测试 ===" << std::endl;
    
    // 测试1: 摆杆垂直向上，无外力
    StateVector state1;
    state1 << 0.0, 0.0, 0.0, 0.0;  // [x, x_dot, theta, theta_dot]
    auto derivatives1 = Engine::get_derivatives(model, state1, 0.0);
    std::cout << "状态1 [0, 0, 0°, 0]: 导数 = [" 
              << derivatives1.transpose() << "]" << std::endl;
    
    // 测试2: 摆杆倾斜10度，无外力
    StateVector state2;
    state2 << 0.0, 0.0, 10.0 * M_PI / 180.0, 0.0;
    auto derivatives2 = Engine::get_derivatives(model, state2, 0.0);
    std::cout << "状态2 [0, 0, 10°, 0]: 导数 = [" 
              << derivatives2.transpose() << "]" << std::endl;
    
    // 测试3: 施加10N向右的力
    StateVector state3;
    state3 << 0.0, 0.0, 0.0, 0.0;
    auto derivatives3 = Engine::get_derivatives(model, state3, 10.0);
    std::cout << "状态3 [0, 0, 0°, 0] + 10N力: 导数 = [" 
              << derivatives3.transpose() << "]" << std::endl;
    
    // 测试仿真步进和角度规范化
    std::cout << "\n=== 仿真步进测试 ===" << std::endl;
    
    // 设置初始状态：摆杆接近180度
    data->state << 0.0, 0.0, 3.1, 0.0;  // 接近π弧度
    data->force = 0.0;
    data->time = 0.0;
    
    std::cout << "初始状态: theta = " << data->state(2) * 180.0 / M_PI << "°" << std::endl;
    
    // 进行几步仿真
    for (int i = 0; i < 5; i++) {
        Engine::step(data);
        std::cout << "步骤 " << (i+1) << ": theta = " 
                  << std::fixed << std::setprecision(2) 
                  << data->state(2) * 180.0 / M_PI << "°" << std::endl;
    }
    
    // 测试终止条件
    std::cout << "\n=== 终止条件测试 ===" << std::endl;
    
    // 测试角度超出阈值
    data->state << 0.0, 0.0, 15.0 * M_PI / 180.0, 0.0;  // 15度，超出12度阈值
    bool done1 = Engine::is_done(data);
    std::cout << "角度15°: 终止 = " << (done1 ? "是" : "否") << std::endl;
    
    // 测试位置超出阈值
    data->state << 3.0, 0.0, 0.0, 0.0;  // 位置3m，超出2.4m阈值
    bool done2 = Engine::is_done(data);
    std::cout << "位置3m: 终止 = " << (done2 ? "是" : "否") << std::endl;
    
    // 测试正常状态
    data->state << 1.0, 0.0, 5.0 * M_PI / 180.0, 0.0;  // 正常状态
    bool done3 = Engine::is_done(data);
    std::cout << "正常状态: 终止 = " << (done3 ? "是" : "否") << std::endl;
    
    std::cout << "\n=== 测试完成 ===" << std::endl;
    return 0;
}