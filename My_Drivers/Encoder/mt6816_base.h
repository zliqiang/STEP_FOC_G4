#ifndef MT6816_BASE_H
#define MT6816_BASE_H

#include "main.h"
#include "common_inc.h"
class MT6816Base {
public:
    MT6816Base();
    uint16_t SpiTransmitAndRead16Bits(uint16_t _dataTx);
    uint16_t UpdateAngle();
    void MT6816_Init();

    typedef struct
    {
        uint16_t rawAngle;          // raw data
        uint16_t rectifiedAngle;    // calibrated rawAngle data
        bool rectifyValid;
    } AngleData_t;
    AngleData_t angleData{0};

    typedef struct
    {
        uint16_t rawData;       // SPI raw 16bits data
        uint16_t rawAngle;      // 14bits rawAngle in rawData
        bool noMagFlag;
        bool checksumFlag;
    } SpiRawData_t;

    SpiRawData_t spiRawData;
    uint16_t* quickCaliDataPtr;
    uint16_t dataTx[2];
    uint16_t dataRx[2];
    uint8_t hCount;
    
private:
    void MT6816_CS_Select();
    void MT6816_CS_Deselect();
    uint16_t MT6816_ReadRegister(uint8_t reg_addr);
};

#endif