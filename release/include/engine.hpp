// Engine.h
#pragma once

#include "data.hpp"
#include <random>
#include <cmath>

using namespace Data;

namespace Engine {

// 内部辅助函数：计算状态导数
// 这是一个纯函数，只依赖于输入
StateVector get_derivatives(const CartPoleModel* model, const StateVector& state, double force);


// --- 公共引擎接口 ---

// 步进函数：将仿真从当前状态推进 dt 时间
void step(CartPoleData* data_ptr);



// 重置函数：将 data 初始化到一个随机的初始状态
void reset(CartPoleData* data);

// 检查终止条件
bool is_done(const CartPoleData* data);

} // namespace Engine