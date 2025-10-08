//
// Created by zliqiang on 25-10-3.
//
#include "persistent_data.h"
#include "stm32g4xx_hal.h"

// 定义在Flash中的持久化数据
__attribute__((section(".persistent_data")))
__attribute__((aligned(4)))
const PersistentData persistent_data = {
    .magic = 0xDEADBEEF,
    .boot_count = 0,
    .settings = {0},
    .reserved = {0},
    .checksum = 0
};

// 初始化持久化数据
void persistent_data_init(void)
{
    // 检查魔数是否有效
    if(persistent_data.magic != 0xDEADBEEF) {
        // 无效数据，执行初始化逻辑
        // 注意：不能直接修改const变量，需要Flash编程
    }

    // 可以在这里增加启动计数器的逻辑
}

// 更新持久化数据（需要Flash编程）
void persistent_data_update(void)
{
    // 实际实现需要解锁Flash、擦除页、编程等操作
    // 注意：这个函数会擦除整个数据页并重新写入
}