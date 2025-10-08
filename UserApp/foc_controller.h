#ifndef FOC_CONTROLLER_HPP
#define FOC_CONTROLLER_HPP

#include "pwm_controller.h"

class FOCController {
private:
    PWMController& pwm;
    float electricalAngle;
    float mechanicalAngle;
    float targetTorque;
    
public:
    FOCController(PWMController& pwmCtrl);
    
    // FOC核心算法
    void setTorque(float torque);
    void setAngle(float angle);
    void updateFOC(float angle, float torque);
    
    // 状态控制
    void enable();
    void disable();
    
    // 状态获取
    float getElectricalAngle() const { return electricalAngle; }
    float getMechanicalAngle() const { return mechanicalAngle; }
};

#endif