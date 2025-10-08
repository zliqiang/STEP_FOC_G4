//
// Created by zliqiang on 25-10-4.
//
#include "Flash_WR.h"

FlashStatus simple_flash_write(uint32_t address, uint16_t *myData, uint32_t size) {
    FlashStatus status;

    uint16_t buffer[size];


    status = flash_erase_sector4();
    if (status != FLASH_OK) {
        printf("Erase failed with error: %d\r\n", status);
        return status;
    }

    // 写入数据到 Flash
    status = flash_write_data(DATA_SECTOR_ADDR, myData, size);
    if (status != FLASH_OK) {
        printf("Data written error: %d\r\n", status);
        return status;
    }
    return status;

}

/**
 * @brief 擦除 Sector 4 (专门为数据存储设计的函数)
 * @return FlashStatus: 操作状态
 */
FlashStatus flash_erase_sector4(void) {
    // 解锁 Flash
    HAL_StatusTypeDef unlock_status = HAL_FLASH_Unlock();
    if (unlock_status != HAL_OK) {
        printf("Flash unlock failed: %d\n", unlock_status);
        return FLASH_ERROR_LOCKED;
    }

    FLASH_EraseInitTypeDef eraseInit;
    uint32_t pageError;

    // 配置擦除参数 - Sector 4 对应页 32-63
    eraseInit.TypeErase = FLASH_TYPEERASE_PAGES;
    eraseInit.Banks = FLASH_BANK_1;
    eraseInit.Page = 32;      // Sector 4 起始页
    eraseInit.NbPages = 32;   // Sector 4 包含 32 页

    // 执行擦除
    HAL_StatusTypeDef erase_status = HAL_FLASHEx_Erase(&eraseInit, &pageError);

    // 锁定 Flash
    HAL_FLASH_Lock();

    if (erase_status != HAL_OK) {
        printf("Flash erase failed at page: %lu\n", pageError);
        return FLASH_ERROR_ERASE;
    }

    // printf("Sector 4 erased successfully\n");
    return FLASH_OK;
}

/**
 * @brief 向 Flash 写入数据
 * @param address: 写入起始地址
 * @param data: 要写入的数据指针
 * @param size: 数据大小（以 uint16_t 为单位）
 * @return FlashStatus: 操作状态
 */
/**
 * @brief 向 Flash 写入数据（修正版）
 */
FlashStatus flash_write_data(uint32_t address, const uint16_t *data, uint32_t size) {
    // 参数检查
    if (address < 0x08000000 || address >= 0x08100000) {
        printf("Invalid address: 0x%08lX\n", address);
        return FLASH_ERROR_ADDRESS;
    }

    if (data == NULL || size == 0) {
        printf("Invalid data or size\n");
        return FLASH_ERROR_SIZE;
    }

    // 检查地址对齐（STM32G4 要求双字对齐）
    if ((address & 0x7) != 0) {
        printf("Address not aligned: 0x%08lX\n", address);
        return FLASH_ERROR_ADDRESS;
    }

    // 解锁 Flash
    if (HAL_FLASH_Unlock() != HAL_OK) {
        printf("Flash unlock failed\n");
        return FLASH_ERROR_LOCKED;
    }

    // 计算需要写入的双字数
    uint32_t doublewords_to_write = (size * sizeof(uint16_t) + 7) / 8;

    // 写入数据
    for (uint32_t i = 0; i < doublewords_to_write; i++) {
        uint32_t current_addr = address + i * 8;
        uint64_t data_to_write;

        // 构造双字数据
        if (i * 4 < size) {
            uint32_t first_word = data[i * 4];
            uint32_t second_word = (i * 4 + 1 < size) ? data[i * 4 + 1] : 0xFFFF;
            uint32_t third_word = (i * 4 + 2 < size) ? data[i * 4 + 2] : 0xFFFF;
            uint32_t fourth_word = (i * 4 + 3 < size) ? data[i * 4 + 3] : 0xFFFF;

            data_to_write = ((uint64_t)second_word << 16) | first_word;
            data_to_write |= ((uint64_t)fourth_word << 48) | ((uint64_t)third_word << 32);
        } else {
            data_to_write = 0xFFFFFFFFFFFFFFFF; // 填充
        }

        // 写入双字
        if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, current_addr, data_to_write) != HAL_OK) {
            HAL_FLASH_Lock();
            printf("Write failed at address: 0x%08lX\n", current_addr);
            return FLASH_ERROR_WRITE;
        }

        // 验证写入
        uint64_t *verify_ptr = (uint64_t*)current_addr;
        if (*verify_ptr != data_to_write) {
            HAL_FLASH_Lock();
            printf("Verify failed at 0x%08lX: wrote 0x%016llX, read 0x%016llX\n",
                   current_addr, data_to_write, *verify_ptr);
            return FLASH_ERROR_WRITE;
        }
    }

    // 锁定 Flash
    HAL_FLASH_Lock();

    // printf("Data written successfully to 0x%08lX, size: %lu\n", address, size);
    return FLASH_OK;
}

/**
 * @brief 从 Flash 读取数据
 * @param address: 读取起始地址
 * @param data: 存储读取数据的缓冲区指针
 * @param size: 要读取的数据大小（以 uint16_t 为单位）
 * @return FlashStatus: 操作状态
 */
FlashStatus flash_read_data(uint32_t address, uint16_t *data, uint32_t size) {
    // 检查参数有效性
    if (address < 0x08000000 || address >= 0x08100000) {
        return FLASH_ERROR_ADDRESS;
    }

    if (data == NULL || size == 0) {
        return FLASH_ERROR_SIZE;
    }

    // 直接内存拷贝
    uint16_t *flashPtr = (uint16_t*)address;
    for (uint32_t i = 0; i < size; i++) {
        data[i] = flashPtr[i];
    }

    return FLASH_OK;
}

/**
 * @brief 根据地址获取页号
 * @param address: Flash 地址
 * @return uint32_t: 页号
 */
uint32_t get_page_from_address(uint32_t address) {
    // STM32G4 Flash 结构：每页 2KB
    return (address - 0x08000000) / FLASH_PAGE_SIZE;
}
