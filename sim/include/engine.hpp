/**
 * @file engine.hpp
 * @brief 仿真引擎接口声明
 * 
 * 定义CartPole系统的仿真引擎接口
 */

#pragma once

#include "data.hpp"
#include <random>
#include <cmath>
#include <memory>

namespace Engine {

/**
 * @brief 角度规范化函数
 * @param angle 输入角度（弧度）
 * @return 规范化到[-π, π]区间的角度
 */
double normalize_angle(double angle);

/**
 * @brief 计算系统状态导数
 * @param model 系统模型参数
 * @param state 当前状态向量
 * @param force 外部控制力
 * @return 状态导数向量
 */
StateVector get_derivatives(std::shared_ptr<const Data::CartPoleModel> model, const StateVector& state, double force);

// --- 公共引擎接口 ---

/**
 * @brief 仿真步进函数
 * @param data_ptr 仿真数据指针
 */
void step(std::shared_ptr<Data::CartPoleData> data_ptr);

/**
 * @brief 重置仿真状态
 * @param data 仿真数据指针
 */
void reset(std::shared_ptr<Data::CartPoleData> data);

/**
 * @brief 检查终止条件
 * @param data 仿真数据指针
 * @return 是否应该终止仿真
 */
bool is_done(std::shared_ptr<const Data::CartPoleData> data);

} // namespace Engine