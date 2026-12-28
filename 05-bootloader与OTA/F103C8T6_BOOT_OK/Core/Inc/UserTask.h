#ifndef USER_TASK_H
#define USER_TASK_H
#include "stdint.h"
#include "stm32f1xx_hal.h"


/* ============== 分区定义（与之前一致）============== */
#define FLASH_APP_START       0x08005000U
#define FLASH_APP_END         0x0800F7FFU
#define FLASH_APP_SIZE        (FLASH_APP_END - FLASH_APP_START + 1)  /* 46KB */
#define FLASH_PAGE_SIZE       1024U
#define FLASH_FLAG_ADDR       0x0800F800U

#define FLASH_USER_START_ADDR   0x08005000U        /* App 区起始 */
#define FLASH_USER_END_ADDR     0x0800F7FFU        /* App 区结束 */
#define FLASH_USER_SIZE         (FLASH_USER_END_ADDR - FLASH_USER_START_ADDR + 1)  /* 46KB */
#define FLASH_USER_PAGE_COUNT   (FLASH_USER_SIZE / FLASH_PAGE_SIZE)               /* 46 页 */
/* ============== 接口 ============== */

/* 解锁 Flash，使其可被擦/写 */
void    flash_init(void);

/* 读：从 add 起读 len 字节到 data  */
// void    flash_read(uint32_t add, uint8_t *data, uint8_t len);
void flash_read(uint32_t add, uint8_t *data, uint16_t len);


/* 擦：擦除整个 APP 区(50KB / 50 页) */
void    Erase_APP(void);

/* 写：从 add 起写 len 字节，add 必须 2 字节对齐 */
void    flash_write(uint32_t add, uint8_t *data, uint16_t len);

void UserTask2_GetAPPData(void *argv, uint16_t argc);


void TEST1(void);
void TEST2(void);
void TEST3(void);
void TEST4(void);
void TEST5(void);


uint32_t CHECK_CRC_BY_APP_DATA(uint32_t start_add, uint32_t len);
uint8_t get_flag_bootloader(void);
void set_flag_bootloader(uint8_t flag);

#endif