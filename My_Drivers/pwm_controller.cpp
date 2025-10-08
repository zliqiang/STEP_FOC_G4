// #include "pwm_controller.h"
// #include <cmath>

// PWMController::PWMController(TIM_HandleTypeDef* tim1, TIM_HandleTypeDef* tim8) 
//     : htim1(tim1), htim8(tim8), pwmFrequency(0), pwmPeriod(0) {
// }

// void PWMController::init(uint32_t frequency) {
//     pwmFrequency = frequency;
    
//     // 计算PWM周期（基于您的时钟配置调整）
//     uint32_t timerClock = 170000000; // 170MHz
//     pwmPeriod = (timerClock / frequency) - 1;
    
//     // 配置定时器参数
//     htim1->Init.Prescaler = 0;
//     htim1->Init.Period = pwmPeriod;
//     htim1->Init.CounterMode = TIM_COUNTERMODE_UP;
//     htim1->Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
//     htim1->Init.RepetitionCounter = 0;
//     htim1->Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    
//     // 同样的配置应用到TIM8
//     htim8->Init.Prescaler = 0;
//     htim8->Init.Period = pwmPeriod;
//     htim8->Init.CounterMode = TIM_COUNTERMODE_UP;
//     htim8->Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
//     htim8->Init.RepetitionCounter = 0;
//     htim8->Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    
//     // 重新初始化定时器
//     HAL_TIM_PWM_Init(htim1);
//     HAL_TIM_PWM_Init(htim8);
// }

// void PWMController::setDutyCycle_BP(uint16_t duty) {
//     uint32_t pulse = (duty * pwmPeriod) / 1000;
//     __HAL_TIM_SET_COMPARE(htim1, TIM_CHANNEL_1, pulse);
// }

// // 实现其他setDutyCycle方法...
// void PWMController::setDutyCycle_BM(uint16_t duty) {
//     uint32_t pulse = (duty * pwmPeriod) / 1000;
//     __HAL_TIM_SET_COMPARE(htim1, TIM_CHANNEL_2, pulse);
// }

// void PWMController::setDutyCycle_AM(uint16_t duty) {
//     uint32_t pulse = (duty * pwmPeriod) / 1000;
//     __HAL_TIM_SET_COMPARE(htim1, TIM_CHANNEL_3, pulse);
// }

// void PWMController::setDutyCycle_AP(uint16_t duty) {
//     uint32_t pulse = (duty * pwmPeriod) / 1000;
//     __HAL_TIM_SET_COMPARE(htim1, TIM_CHANNEL_4, pulse);
// }

// void PWMController::setDutyCycle_PWMA(uint16_t duty) {
//     uint32_t pulse = (duty * pwmPeriod) / 1000;
//     __HAL_TIM_SET_COMPARE(htim8, TIM_CHANNEL_3, pulse);
// }

// void PWMController::setDutyCycle_PWMB(uint16_t duty) {
//     uint32_t pulse = (duty * pwmPeriod) / 1000;
//     __HAL_TIM_SET_COMPARE(htim8, TIM_CHANNEL_4, pulse);
// }

// void PWMController::startAll() {
//     // 启动TIM1的所有通道
//     HAL_TIM_PWM_Start(htim1, TIM_CHANNEL_1);
//     HAL_TIM_PWM_Start(htim1, TIM_CHANNEL_2);
//     HAL_TIM_PWM_Start(htim1, TIM_CHANNEL_3);
//     HAL_TIM_PWM_Start(htim1, TIM_CHANNEL_4);
    
//     // 启动TIM8的通道
//     HAL_TIM_PWM_Start(htim8, TIM_CHANNEL_3);
//     HAL_TIM_PWM_Start(htim8, TIM_CHANNEL_4);
    
//     // 使能高级定时器的主输出
//     __HAL_TIM_MOE_ENABLE(htim1);
//     __HAL_TIM_MOE_ENABLE(htim8);
// }

// void PWMController::stopAll() {
//     HAL_TIM_PWM_Stop(htim1, TIM_CHANNEL_1);
//     HAL_TIM_PWM_Stop(htim1, TIM_CHANNEL_2);
//     HAL_TIM_PWM_Stop(htim1, TIM_CHANNEL_3);
//     HAL_TIM_PWM_Stop(htim1, TIM_CHANNEL_4);
//     HAL_TIM_PWM_Stop(htim8, TIM_CHANNEL_3);
//     HAL_TIM_PWM_Stop(htim8, TIM_CHANNEL_4);
// }