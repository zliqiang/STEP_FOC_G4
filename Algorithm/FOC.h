//
// Created by zliqiang on 25-10-4.
//

#ifndef FOC_H
#define FOC_H
#include <mt6816_base.h>



/*---------------C Scope----------------*/
#ifdef __cplusplus
 extern "C" {
#endif

#include "common_inc.h"
#include "Flash_WR.h"
#include <math.h>
#include "TB67H450_Driver.h"
#include "FastSin.h"

#define SECTOR_TOTAL_NUM 200  //步进电机200个扇区
#define ENCODER_MAX_VALUE 16384
#define SECTOR_DIVISION_RESULT 82



class FOC {
public:
     FOC(MT6816Base* _mt6816,TB67H450* _tb67h450);
    void FOC_Init();
    uint16_t  Secter_traking(void);
    void FOC_Ctrl(int16_t Iq, int16_t Id);
    int scope;
    int16_t elec_angle;
    uint8_t secter;
    // uint16_t FlashDateRead[200];
    uint8_t offset;
    MT6816Base* mt6816;
    TB67H450* tb67h450;
private:
    uint16_t Scope[200];

};




#ifdef __cplusplus
}

/*------------------------------C++ Scope--------------*/




#endif



#endif //FOC_H
