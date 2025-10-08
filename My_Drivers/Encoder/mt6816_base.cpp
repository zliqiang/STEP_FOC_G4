#include "mt6816_base.h"

// 假设使用SPI1和PA4作为CS引脚
// extern SPI_HandleTypeDef hspi1;

#define MT6816_READ_CMD         0x8000
#define MT6816_ANGLE_REG        0x03
#define MT6816_CS_GPIO_PORT     GPIOA
#define MT6816_CS_PIN           GPIO_PIN_4

MT6816Base::MT6816Base() {
    // 构造函数
}

void MT6816Base::MT6816_Init() {
    // 初始化CS引脚为高电平
    HAL_GPIO_WritePin(MT6816_CS_GPIO_PORT, MT6816_CS_PIN, GPIO_PIN_SET);
}

void MT6816Base::MT6816_CS_Select() {
    HAL_GPIO_WritePin(MT6816_CS_GPIO_PORT, MT6816_CS_PIN, GPIO_PIN_RESET);
    // 短暂延时确保信号稳定
    for(volatile int i=0; i<10; i++);
}

void MT6816Base::MT6816_CS_Deselect() {
    HAL_GPIO_WritePin(MT6816_CS_GPIO_PORT, MT6816_CS_PIN, GPIO_PIN_SET);
}

uint16_t MT6816Base::MT6816_ReadRegister(uint8_t reg_addr) {
    uint16_t tx_data, rx_data;
    
    // 构造读命令
    tx_data = MT6816_READ_CMD | (reg_addr << 8);
    
    MT6816_CS_Select();
    
    // 发送读命令并接收数据
    if(HAL_SPI_TransmitReceive(&hspi1, (uint8_t*)&tx_data, (uint8_t*)&rx_data, 1, 100) != HAL_OK) {
        MT6816_CS_Deselect();
        return 0;
    }
    
    MT6816_CS_Deselect();
    
    return rx_data;
}

uint16_t MT6816Base::SpiTransmitAndRead16Bits(uint16_t _dataTx) {
    // uint16_t angle_data;
    
    // // 读取角度寄存器
    // angle_data = MT6816_ReadRegister(MT6816_ANGLE_REG);
    
    // // 检查数据有效性 (PARITY位和EA位)
    // if((angle_data & 0x4000) && (angle_data & 0x8000)) {
    //     // 提取14位角度值
    //     return (angle_data >> 2) & 0x3FFF;
    // }
    
    // return 0; // 数据无效

    uint16_t dataRx;

    // GPIOA->BRR = GPIO_PIN_4; // Chip select
    HAL_GPIO_WritePin(MT6816_CS_GPIO_PORT, MT6816_CS_PIN, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(&hspi1, (uint8_t*) &_dataTx, (uint8_t*) &dataRx, 1, 200);
    // GPIOA->BSRR = GPIO_PIN_4;
    HAL_GPIO_WritePin(MT6816_CS_GPIO_PORT, MT6816_CS_PIN, GPIO_PIN_SET);

    return dataRx;
}

uint16_t MT6816Base::UpdateAngle()
{
    dataTx[0] = (0x80 | 0x03) << 8;
    dataTx[1] = (0x80 | 0x04) << 8;

    for (uint8_t i = 0; i < 3; i++)
    {
        dataRx[0] = SpiTransmitAndRead16Bits(dataTx[0]);
        dataRx[1] = SpiTransmitAndRead16Bits(dataTx[1]);

        spiRawData.rawData = ((dataRx[0] & 0x00FF) << 8) | (dataRx[1] & 0x00FF);

        //奇偶校验
        hCount = 0;
        for (uint8_t j = 0; j < 16; j++)
        {
            if (spiRawData.rawData & (0x0001 << j))
                hCount++;
        }
        if (hCount & 0x01)
        {
            spiRawData.checksumFlag = false;
        } else
        {
            spiRawData.checksumFlag = true;
            break;
        }
    }

    if (spiRawData.checksumFlag)
    {
        spiRawData.rawAngle = 16384 - (spiRawData.rawData >> 2);
        // spiRawData.rawAngle = (spiRawData.rawData >> 2);
        spiRawData.noMagFlag = (bool) (spiRawData.rawData & (0x0001 << 1));
    }

    angleData.rawAngle = spiRawData.rawAngle;
    angleData.rectifiedAngle = quickCaliDataPtr[angleData.rawAngle];

    // return angleData.rectifiedAngle;
    return angleData.rawAngle;
}