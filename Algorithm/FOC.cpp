//
// Created by zliqiang on 25-10-4.
//

#include "FOC.h"
#include <math.h>

extern uint16_t FlashDateRead[201];

FOC::FOC(MT6816Base* _mt6816,TB67H450* _tb67h450) {
    // FlashStatus status;
    // status = flash_read_data(DATA_SECTOR_ADDR, FlashDateRead, 200);
    // for(int m = 0; m < 200; m++) {
    //     printf("Flash Read Data[%d]: %d\r\n", m, FlashDateRead[m]);
    // }
    mt6816 = _mt6816;
    tb67h450 = _tb67h450;
}


void FOC::FOC_Init() {
    elec_angle = 0;
    scope = 0;
    secter = 0;
    for (uint8_t i = 0; i < SECTOR_TOTAL_NUM-1; i++) {
        Scope[i] = FlashDateRead[i+1] - FlashDateRead[i];
        if (Scope[i] > SECTOR_TOTAL_NUM) {
            Scope[i] += ENCODER_MAX_VALUE;
            offset = i;
        }
        // printf("Scope[%d]: %d\r\n", i, Scope[i]);
    }
    Scope[199] = FlashDateRead[0] - FlashDateRead[199];
    if (Scope[199] > SECTOR_TOTAL_NUM) {
        Scope[199] += ENCODER_MAX_VALUE;
        offset = 199;
    }
    // printf("offset: %d\r\n", offset);
}

uint16_t FOC::Secter_traking() {
    uint16_t temp = (mt6816->angleData.rawAngle / SECTOR_DIVISION_RESULT + offset) % SECTOR_TOTAL_NUM;//获取大致位置

    for (int i = temp -1; i <= temp + 1; i++) {
        if (FlashDateRead[(i+1)==200?0:(i+1)]>FlashDateRead[i]) {
            if (mt6816->angleData.rawAngle > FlashDateRead[i] && mt6816->angleData.rawAngle < FlashDateRead[(i+1)==200?0:(i+1)]) {//在这两个角度之间
                secter = (i + SECTOR_TOTAL_NUM) % SECTOR_TOTAL_NUM;
                break;
            }

        }else if (FlashDateRead[(i+1)==200?0:(i+1)] < FlashDateRead[i]) { //跨越零点
            if (mt6816->angleData.rawAngle >= FlashDateRead[i] && mt6816->angleData.rawAngle <= FlashDateRead[(i+1)==200?0:(i+1)]+ENCODER_MAX_VALUE) {
                secter = (i + SECTOR_TOTAL_NUM) % SECTOR_TOTAL_NUM;
                break;
            }
        }
    }


    scope = Scope[secter];
    if (FlashDateRead[(secter+1)==200?0:(secter+1)] > FlashDateRead[secter]) {
        elec_angle = (mt6816->angleData.rawAngle - FlashDateRead[secter])*256/scope + (secter%4)*256 ;
    }else {
        if (mt6816->angleData.rawAngle > 16200) {
            elec_angle = (mt6816->angleData.rawAngle - FlashDateRead[secter])*256/scope + (secter%4)*256;
        }else {
            elec_angle = (16384 - FlashDateRead[secter] + mt6816->angleData.rawAngle)*256/scope + (secter%4)*256;
        }
    }
    elec_angle = elec_angle & (0x000003FF);//电角度最大1024
    return  elec_angle;


}

void FOC::FOC_Ctrl(int16_t Iq, int16_t Id) {
    int cost, sint;
    int Ia, Ib;
    int Ia_out, Ib_out;
    // sint = sin((elec_angle/1024.0)*2*3.1415926);
    // cost = cos((elec_angle/1024.0)*2*3.1415926);
    // Ia = (Id * cost - Iq * sint); // park反变换
    // Ib = (Iq * cost + Id * sint);
    // Ia_out = Ia * 1000;
    // Ib_out = Ib * 1000;
    // if (Ia_out >=200) Ia_out = 200;
    // if (Ib_out >=200) Ib_out = 200;

    sint = sin_mp[elec_angle & (0x000003FF)];
    cost = sin_mp[(elec_angle+256) & (0x000003FF)];

    Ia = ((int)Id * cost - (int)Iq * sint) >>12; // park反变换
    Ib = ((int)Iq * cost + (int)Id * sint) >>12;

    // printf("Id: %d, Iq : %d \r\n", Id,Iq);
    // printf("%d,%d\r\n",Ia,Ib);
    tb67h450->Set_Output_Current(Ia,Ib);
}



