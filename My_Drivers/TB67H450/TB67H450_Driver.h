#ifndef TB67H450_DRIVERS_H
#define TB67H450_DRIVERS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

class TB67H450 
{
public:
    void InitGpio();

    void InitPwm();

    void DacOutputVoltage(uint16_t _voltageA_3300mVIn12bits, uint16_t _voltageB_3300mVIn12bits);

    void SetIN_PWMA(uint16_t Compare);

    void SetIN_PWMB(uint16_t Compare);

    void SetInputA(bool _statusAp, bool _statusAm);

    void SetInputB(bool _statusBp, bool _statusBm);

    void Sleep();

    void Break();

    void HalfStepCtrl(uint8_t step);//八步

    void FullStepCtrl(uint8_t step);//四步

    void Set_Output_Current(int Ia,int Ib);//设定输出电流

private:
    
};

#ifdef __cplusplus
}
#endif

#endif
