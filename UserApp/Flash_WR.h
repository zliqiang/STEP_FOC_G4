//
// Created by zliqiang on 25-10-4.
//

#ifndef FLASH_WR_H
#define FLASH_WR_H




/*---------------C Scope----------------*/
#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include "common_inc.h"
#include "main.h"

    // Flash 配置
#define DATA_SECTOR_ADDR  0x08010000  // Sector 4 起始地址


    // Flash 操作状态定义
    typedef enum {
        FLASH_OK = 0,
        FLASH_ERROR_ERASE,
        FLASH_ERROR_WRITE,
        FLASH_ERROR_ADDRESS,
        FLASH_ERROR_SIZE,
        FLASH_ERROR_LOCKED
    } FlashStatus;

    // 函数声明
    FlashStatus simple_flash_write(uint32_t address, uint16_t *myData, uint32_t size);
    FlashStatus flash_erase_sector4(void);
    FlashStatus flash_write_data(uint32_t address, const uint16_t *data, uint32_t size);
    FlashStatus flash_read_data(uint32_t address, uint16_t *data, uint32_t size);
    uint32_t get_page_from_address(uint32_t address);


#ifdef __cplusplus
}

/*------------------------------C++ Scope--------------*/




#endif


#endif //FLASH_WR_H
