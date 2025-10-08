// #ifndef PWM_CONTROLLER_H
// #define PWM_CONTROLLER_H

// #ifdef __cplusplus
// extern "C" {
// #endif
// #include "main.h"
// #include "tim.h"
// #ifdef __cplusplus
// }
// #endif

// class PWMController {
// private:
//     TIM_HandleTypeDef* htim1;
//     TIM_HandleTypeDef* htim8;
//     uint32_t pwmFrequency;
//     uint16_t pwmPeriod;
    
// public:
//     // 构造函数
//     PWMController(TIM_HandleTypeDef* tim1, TIM_HandleTypeDef* tim8);
    
//     // 初始化方法
//     void init(uint32_t frequency);
    
//     // 设置占空比的方法
//     void setDutyCycle_BM(uint16_t duty);  // IN_BM (TIM1_CH1)
//     void setDutyCycle_BP(uint16_t duty);  // IN_BP (TIM1_CH2)
//     void setDutyCycle_AM(uint16_t duty);  // IN_AM (TIM1_CH3)
//     void setDutyCycle_AP(uint16_t duty);  // IN_AP (TIM1_CH4)
//     void setDutyCycle_PWMA(uint16_t duty); // IN_PWMA (TIM8_CH3)
//     void setDutyCycle_PWMB(uint16_t duty); // IN_PWMB (TIM8_CH4)
    
//     // 启动/停止控制
//     void startAll();
//     void stopAll();
    
//     // 设置死区时间（FOC重要功能）
//     void setDeadTime(uint8_t deadTime);
    
//     // 获取当前状态
//     uint32_t getFrequency() const { return pwmFrequency; }
//     uint16_t getPeriod() const { return pwmPeriod; }
// };

// #endif