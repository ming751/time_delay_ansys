#pragma once

#include "control_interface.hpp"
#include<iostream>
#include<string>


class BaseController{
    public:
    
    BaseController(std::string name,double control_freq):_name(name),control_freq(control_freq){}

    virtual Interface::ControlData compute(const Interface::SimulationData& sim_data) = 0;

    virtual ~BaseController() = default;

    void print_name(){
        std::cout << "controller is :"<< _name << std::endl;
    }

    std::string _name;

    double control_freq = 0.01;  // 0.01s调用一次

};