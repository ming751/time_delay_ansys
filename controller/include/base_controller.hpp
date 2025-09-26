/**
 * @file base_controller.hpp
 * @brief 控制器基类定义
 * 
 * 定义控制器的通用接口，方便实现和切换不同的控制算法
 */

#pragma once

#include "control_interface.hpp"
#include <memory>
#include <string>

namespace Controller {

/**
 * @brief 控制器基类
 * 
 * 所有控制器的基类，定义统一的接口
 */
class BaseController {
public:
    /**
     * @brief 虚析构函数
     */
    virtual ~BaseController() = default;
    
    /**
     * @brief 计算控制输出
     * @param sim_data 仿真状态数据
     * @return 控制输出数据
     */
    virtual Interface::ControlData compute_control(const Interface::SimulationData& sim_data) = 0;
    
    /**
     * @brief 重置控制器状态
     */
    virtual void reset() {}
    
    /**
     * @brief 获取控制器名称
     * @return 控制器名称字符串
     */
    virtual std::string get_name() const = 0;
    
    /**
     * @brief 获取控制器描述
     * @return 控制器描述字符串
     */
    virtual std::string get_description() const { return get_name(); }
    
    /**
     * @brief 设置控制器参数
     * @param param_name 参数名
     * @param value 参数值
     * @return 设置成功返回true
     */
    virtual bool set_parameter(const std::string& param_name, double value) { 
        (void)param_name; (void)value; // 避免未使用参数警告
        return false; 
    }
    
    /**
     * @brief 获取控制器参数
     * @param param_name 参数名
     * @return 参数值，如果参数不存在返回0.0
     */
    virtual double get_parameter(const std::string& param_name) const { 
        (void)param_name; // 避免未使用参数警告
        return 0.0; 
    }
};

/**
 * @brief 控制器智能指针类型
 */
using ControllerPtr = std::unique_ptr<BaseController>;

/**
 * @brief 控制器工厂函数类型
 */
using ControllerFactory = std::function<ControllerPtr()>;

} // namespace Controller