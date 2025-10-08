#ifndef PERSISTENT_DATA_H
#define PERSISTENT_DATA_H

#include <stdint.h>

// 定义持久化数据结构
typedef struct {
    uint32_t magic;         // 魔数用于验证数据结构
    uint32_t boot_count;    // 启动计数器
    uint32_t settings[16];  // 用户设置
    uint8_t reserved[2016]; // 保留空间
    uint32_t checksum;      // 校验和
} PersistentData;

// 声明在Flash中的持久化数据
extern const PersistentData persistent_data __attribute__((section(".persistent_data")));

// 初始化函数
void persistent_data_init(void);

// 更新函数
void persistent_data_update(void);

#endif // PERSISTENT_DATA_H