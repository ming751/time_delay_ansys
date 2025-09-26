#include "engine.hpp"
#include <stdexcept>

namespace Engine {

// 内部辅助函数保持不变，但调用它的 step 函数会提供 model
StateVector get_derivatives(std::shared_ptr<const Data::CartPoleModel> model, const StateVector& state, double force) {
    // ... 此函数内部逻辑无需改变 ...
    double x_dot = state(1);
    double theta = state(2);
    double theta_dot = state(3);
    double cos_theta = std::cos(theta);
    double sin_theta = std::sin(theta);
    double total_mass = model->mass_cart + model->mass_pole;
    double pole_mass_length = model->mass_pole * model->length_pole;
    double term1_theta = force + pole_mass_length * theta_dot * theta_dot * sin_theta;
    double theta_ddot_numerator = (model->gravity * sin_theta) - (term1_theta * cos_theta / total_mass);
    double theta_ddot_denominator = model->length_pole * (4.0/3.0 - (model->mass_pole * cos_theta * cos_theta) / total_mass);
    double theta_ddot = theta_ddot_numerator / theta_ddot_denominator;
    double x_ddot = (force + pole_mass_length * (theta_dot * theta_dot * sin_theta - theta_ddot * cos_theta)) / total_mass;
    StateVector derivatives;
    derivatives << x_dot, x_ddot, theta_dot, theta_ddot;
    return derivatives;
}


// --- 公共引擎接口 (最终简化版) ---

// 步进函数：参数只有一个，即仿真世界本身
void step(std::shared_ptr<Data::CartPoleData> data) {
    if (!data || !data->model) {
        throw std::runtime_error("Data or its model is null.");
    }

    // 从 data 结构体中获取所有需要的信息
    auto model = data->model;
    double dt = data->time_step;
    StateVector current_state = data->state;
    double force = data->force;

    // RK4 积分
    StateVector k1 = get_derivatives(model, current_state, force);
    StateVector k2 = get_derivatives(model, current_state + k1 * (dt / 2.0), force);
    StateVector k3 = get_derivatives(model, current_state + k2 * (dt / 2.0), force);
    StateVector k4 = get_derivatives(model, current_state + k3 * dt, force);
    StateVector next_state = current_state + (k1 + k2 * 2.0 + k3 * 2.0 + k4) * (dt / 6.0);

    // 更新 data
    data->state = next_state;
    data->time += dt;
}

// 重置函数
void reset(std::shared_ptr<Data::CartPoleData> data) {
    if (!data) return;
    static std::mt19937 random_generator(std::random_device{}());
    std::uniform_real_distribution<double> dist(-0.05, 0.05);
    
    data->state << dist(random_generator), dist(random_generator),
                   dist(random_generator), dist(random_generator);
    data->time = 0.0;
    data->force = 0.0;
}

// 检查终止条件
bool is_done(std::shared_ptr<const Data::CartPoleData> data) {
    if (!data || !data->model) return true;
    
    // 从 data 中获取 model 和 state
    auto model = data->model;
    const StateVector& state = data->state;
    
    bool x_out_of_bounds = std::abs(state(0)) > model->x_threshold;
    bool theta_out_of_bounds = std::abs(state(2)) > model->theta_threshold_radians;
    return x_out_of_bounds || theta_out_of_bounds;
}

} // namespace Engine
