#include "engine.hpp"
#include"data.hpp"
#include <string>
#include <stdexcept>
#include <iomanip>
#include<iostream>
double to_degrees(double radians) {
    return radians * 180.0 / 3.1415926535;
}

int main(int argc,char* argv[]){
    CartPoleData data;

    data.model = new CartPoleModel();

    Engine::reset(&data);

    int max_steps = 1000;
    if(argc == 2){
        max_steps = std::stoi(argv[1]);
    };
    try{

    for (int i = 0; i < max_steps; ++i) {
            // ... (打印状态)
            std::cout << "Step: " << std::setw(3) << i
                    << " | Time: " << std::setw(6) << data.time
                    << " | x: " << std::setw(8) << data.state(0)
                    << " | theta: " << std::setw(8) << to_degrees(data.state(2)) << " deg"
                    << std::endl;
            // 4. 检查终止条件
            // <<--- 同样，这里传递的是地址（指针）
            if (Engine::is_done(&data)) {
                // ...
                break;
            }

            // 5. 控制器逻辑
            data.force = (data.state(2) > 0) ? -10.0 : 10.0;

            // 6. 步进
            // <<--- 这里也是传递的地址（指针）
            Engine::step(&data); 
        }

        // ... (结束判断)
    } catch (const std::exception& e) {
        // ...
    }
    return 0;
}