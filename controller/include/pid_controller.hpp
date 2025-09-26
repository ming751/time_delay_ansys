#pragma once

#include"base_controller.hpp"

class PidController : public BaseController{
    public:
    PidController(double kp,double ki,double kd,double control_freq=0.01):BaseController("pid",control_freq),_kp(kp),_ki(ki),_kd(kd){}

    Interface::ControlData compute(const Interface::SimulationData& sim_data) override;


    private:
    double _kp,_ki,_kd;
    double last_control = 0.0;


};
