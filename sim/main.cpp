#include "engine.hpp"
#include "data.hpp"
#include "control_interface.hpp"
#include "bangbang_controller.hpp"
#include <string>
#include <iomanip>
#include <iostream>
#include <chrono>
#include <thread>
#include <memory>
double to_degrees(double radians) {
    return radians * 180.0 / 3.1415926535;
}

int main(int argc,char* argv[]){
    auto data = std::make_shared<Data::CartPoleData>();

    data->model = std::make_shared<Data::CartPoleModel>();

    Engine::reset(data);

    int max_steps = 1000;
    if(argc == 2){
        max_steps = std::stoi(std::string(argv[1]));
    };
    try{

        using clock = std::chrono::steady_clock;
        const auto tick = std::chrono::duration_cast<clock::duration>(
            std::chrono::duration<double>(data->time_step));
        const auto t0 = clock::now();
        std::size_t step_idx = 0;

        // 配置控制回调与上下文（可替换为任意控制器）
        Interface::ControlCallback control_cb = &Controller::bangbang_callback;
        Controller::BangBangConfig control_cfg; // 可自定义参数

        while (static_cast<int>(step_idx) < max_steps) {
            // 对齐到真实时间的下一个节拍
            const auto target = t0 + tick * step_idx;
            std::this_thread::sleep_until(target);

            // 现实时间（从 t0 起算）的流逝
            const auto now = clock::now();
            const double t_real = std::chrono::duration<double>(now - t0).count();

            // 打印当前状态（对应节拍时刻的状态）
            std::cout << "Step: " << std::setw(5) << step_idx
                      << " | Time: " << std::setw(8) << std::fixed << std::setprecision(3) << data->time
                      << " | Real: " << std::setw(8) << std::setprecision(3) << t_real
                      << " | x: " << std::setw(10) << std::setprecision(6) << data->state(0)
                      << " | theta: " << std::setw(9) << std::setprecision(3) << to_degrees(data->state(2)) << " deg"
                      << std::endl;

            // 终止条件
            if (Engine::is_done(data)) {
                break;
            }

            // 控制器逻辑（通过接口回调，与控制器/仿真解耦）
            Interface::control_step(control_cb, data, &control_cfg);

            // 步进一次（固定步长）
            Engine::step(data);

            ++step_idx;
        }

        // ... (结束判断)
    } catch (const std::exception& e) {
        // ...
    }
    return 0;
}
