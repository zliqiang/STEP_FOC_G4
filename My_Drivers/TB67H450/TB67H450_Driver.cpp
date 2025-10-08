/****
 * TB67H450_Driver.cpp  
 * REF ZHIHUIJUN
 */


#include "TB67H450_Driver.h"
#include "tim.h"


void TB67H450::InitGpio()
{
    HAL_GPIO_WritePin(GPIOA,IN_AM_Pin | IN_AP_Pin | IN_BM_Pin | IN_BP_Pin, GPIO_PIN_RESET);
}


void TB67H450::InitPwm()
{
    HAL_TIM_PWM_Start(&htim8,TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim8,TIM_CHANNEL_4);
    __HAL_TIM_SET_COMPARE(&htim8,TIM_CHANNEL_3, 0);
    __HAL_TIM_SET_COMPARE(&htim8,TIM_CHANNEL_4, 0);
}


void TB67H450::DacOutputVoltage(uint16_t _voltageA_3300mVIn12bits, uint16_t _voltageB_3300mVIn12bits)
{
    __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_3, _voltageA_3300mVIn12bits >> 2);
    __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_4, _voltageB_3300mVIn12bits >> 2);
}

void TB67H450::SetIN_PWMA(uint16_t Compare)//I = duty * 3.3;
{
    __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_3, Compare);
}

void TB67H450::SetIN_PWMB(uint16_t Compare)
{
    __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_4, Compare);
}


void TB67H450::SetInputA(bool _statusAp, bool _statusAm)
{
    _statusAp ? (GPIOA->BSRR = IN_AP_Pin) : (GPIOA->BRR = IN_AP_Pin);//1  高   0  低
    _statusAm ? (GPIOA->BSRR = IN_AM_Pin) : (GPIOA->BRR = IN_AM_Pin);
}


void TB67H450::SetInputB(bool _statusBp, bool _statusBm)
{
    _statusBp ? (GPIOA->BSRR = IN_BP_Pin) : (GPIOA->BRR = IN_BP_Pin);
    _statusBm ? (GPIOA->BSRR = IN_BM_Pin) : (GPIOA->BRR = IN_BM_Pin);
}


void TB67H450::Sleep()
{
    SetIN_PWMA(0);
    SetIN_PWMB(0);
    SetInputA(false, false);
    SetInputB(false, false);
}

void TB67H450::Break()
{
    SetIN_PWMA(0);
    SetIN_PWMB(0);
    SetInputA(true, true);
    SetInputB(true, true);
}

void TB67H450::HalfStepCtrl(uint8_t step)//Half Step Drive
{
    
    switch(step)
    {
        case 0://A+ H  A- L  B+ OFF  B- OFF
            SetInputA(true, false);
            SetInputB(false, false);
            break;
        case 1://A+ H  A- L  B+ H  B- L
            SetInputA(true, false);
            SetInputB(true, false);
            break;
        case 2://A+ OFF  A- OFF  B+ H  B- L
            SetInputA(false, false);
            SetInputB(true, false);
            break;
        case 3://A+ L  A- H  B+ H  B- L
            SetInputA(false, true);
            SetInputB(true, false);
            break;
        case 4://A+ L  A- H  B+ OFF  B- OFF
            SetInputA(false, true);
            SetInputB(false, false);
            break;
        case 5://A+ L  A- H  B+ L  B- H
            SetInputA(false, true);
            SetInputB(false, true);
            break;
        case 6://A+ OFF  A- OFF  B+ L  B- H
            SetInputA(false, false);
            SetInputB(false, true);
            break;
        case 7://A+ H  A- L  B+ L  B- H
            SetInputA(true, false);
            SetInputB(false, true);
            break;
        default:
            Sleep();
            break;
    }
}

void TB67H450::FullStepCtrl(uint8_t step)//Full Step Drive
{
    
    switch(step)
    {
        case 0://A+ H  A- L  B+ OFF  B- OFF
            SetInputA(true, false);
            SetInputB(false, false);
            break;
        case 1://A+ OFF  A- OFF  B+ H  B- L
            SetInputA(false, false);
            SetInputB(true, false);
            break;
        case 2://A+ L  A- H  B+ OFF  B- OFF
            SetInputA(false, true);
            SetInputB(false, false);
            break;
        case 3://A+ OFF  A- OFF  B+ L  B- H
            SetInputA(false, false);
            SetInputB(false, true);
            break;
        default:
            Sleep();
            break;
    }
}

void TB67H450::Set_Output_Current(int Ia,int Ib)//设定输出电流
{
    if(Ia > 0){
        SetInputA(true, false);
    }else{
        Ia = -Ia;
        SetInputA(false, true);
    }
    if(Ib > 0){
        SetInputB(true, false);
    }else{
        Ib = -Ib;
        SetInputB(false, true);
    }
    SetIN_PWMA(Ia);
    SetIN_PWMB(Ib);
}