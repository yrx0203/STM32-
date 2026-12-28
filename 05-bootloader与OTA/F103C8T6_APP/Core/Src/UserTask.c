// #include "UserTask.h"
// #include "usart.h"
// #include "gpio.h"
// #include "RTT_Debug.h"

// void COMMAND_Handler(uint8_t *cmd, uint8_t cmd_len)
// {
//     if(memcmp(cmd, "test1\r\n", 7) == 0)
//     {
//         TEST1();
//     }
//     if(memcmp(cmd, "test2\r\n", 7) == 0)
//     {
//         TEST2();

//     }
//     if(memcmp(cmd, "test3\r\n", 7) == 0)
//     {
//         TEST3();
//     }    
//     if(memcmp(cmd, "test4\r\n", 7) == 0)
//     {
//         TEST4();
//     }
//     if(memcmp(cmd, "NSV\r\n", 7) == 0)
//     {
//     }
//     if(memcmp(cmd, "ERASE\r\n", 7) == 0)
//     {
//         InternalFlash_init_test_APP_flash();
//     }
//     if(memcmp(cmd, "CHECK\r\n", 7) == 0)
//     {
//         void Check_OB_WRP(void);
//         DBG_log("Check_OB_WRP\n");
//         Check_OB_WRP();

//     }
// }
// void UserTask2_GetAPPData(void *argv, uint16_t argc)
// {
//     if(rec3_end_flag)  //判断是否接收到1帧数据
//     {
//         Usart3_Handle();  //前往数据处理函数处理接收到的数据。
//     }		
// }

// /*flash接口封装*/
// /*串口接收并把数据写入flash*/
// /*从boot跳转到APP*/


// //1-flash接口封装

// // #include "flash.h"
// #include <string.h>

// /* ============== 内部工具 ============== */

// /* 解锁 Flash 控制寄存器（KEY1=0x45670123, KEY2=0xCDEF89AB） */
// static void flash_unlock(void)
// {
//     uint8_t ret = 0;
//     ret = HAL_FLASH_Unlock();//HAL解锁flash接口
//     // DBG_log("ret:%x",ret);

// }

// //把 App 区 50KB 全部擦成 0xFF
// //在受到升级指令进入boot后&&开启bin文件传输前，把flash的APP区擦成0xFF
// //每次升级时只执行一次
// int InternalFlash_init_test_APP_flash(void)
// {
//     uint32_t PageError = 0;
//     FLASH_EraseInitTypeDef EraseInitStruct;
//     // DBG_log("InternalFlash_init_test_APP_flash\n");
//     HAL_FLASH_Unlock();
//     EraseInitStruct.TypeErase   = FLASH_TYPEERASE_PAGES;
//     EraseInitStruct.PageAddress = FLASH_USER_START_ADDR;        /* 0x08005000 */
//     EraseInitStruct.NbPages     = FLASH_USER_PAGE_COUNT;        /* 50 */

//     if (HAL_FLASHEx_Erase(&EraseInitStruct, &PageError) != HAL_OK) {
//         // DBG_log("Flash Erase Error! PageError \n");
//         return -1;
//     }

//     HAL_FLASH_Lock();
//     return 0;
// }



// /* 上锁 */
// static void flash_lock(void)
// {
//     // FLASH->CR |= FLASH_CR_LOCK;
//     HAL_FLASH_Lock();//HAL锁flash接口

// }

// /* 等待 BSY 清零 */
// static void flash_wait_bsy(void)
// {
//     while ((FLASH->SR & FLASH_SR_BSY) != 0) { 
//                 // DBG_log("flash_wait_bsy");

//      }
// }

// /* 擦一页（1KB） */
// static uint8_t flash_erase_page(uint32_t page_addr)
// {
//     flash_wait_bsy();
//     FLASH->CR |= FLASH_CR_PER;                       /* 选页擦 */
//     FLASH->AR  = page_addr;                          /* 目标页地址 */
//     FLASH->CR |= FLASH_CR_STRT;                      /* 启动 */
//     flash_wait_bsy();
//     FLASH->CR &= ~FLASH_CR_PER;                      /* 复位 */
//     /* 检查 EOP */
//     if (FLASH->SR & FLASH_SR_EOP) FLASH->SR = FLASH_SR_EOP;
//     return 0;


// }

// /* ============== 接口实现 ============== */

// /**
//  * @brief  Flash 解锁，使能后续擦/写
//  * @note   上电后默认 LOCK，调用一次即可；重复调用安全
//  */
// void flash_init(void)
// {
//     flash_unlock();
//     /* 清理可能残留的状态标志 */
//     FLASH->SR = (FLASH_SR_EOP | FLASH_SR_WRPRTERR | FLASH_SR_PGERR);
// }

// /**
//  * @brief  读取指定地址的连续 len 字节
//  * @param  add  : 起始地址（任意对齐）
//  * @param  data : 输出缓冲
//  * @param  len  : 长度（8 位，最大 255 字节）
//  */
// void flash_read(uint32_t add, uint8_t *data, uint16_t len)
// {
//     for (uint16_t i = 0; i < len; i++) {        // 循环变量也改
//         data[i] = *(__IO uint8_t *)(add + i);
//     }
// }
// /**
//  * @brief  擦除整个 APP 区（50KB / 50 页）
//  * @note   在"开始升级"前调用一次
//  */
// void Erase_APP(void)
// {
//     flash_init();   /* 确保已解锁 */

//     uint32_t page = FLASH_APP_START;
//     uint32_t end  = FLASH_APP_END;
//     // DBG_log("will erase page");


//     // HAL_FLASH_Unlock();
//     while (page <= end) {
//         flash_erase_page(page);
//         page += FLASH_PAGE_SIZE;
//     }
//     flash_lock();
// }

// /**
//  * @brief  从 add 起写 len 字节（半字编程）
//  * @param  add  : 起始地址（必须 2 字节对齐）
//  * @param  data : 数据源
//  * @param  len  : 长度（16 位，最大 65535 字节）
//  * @note   写入范围必须事先已被擦除为 0xFF
//  */
// void flash_write(uint32_t add, uint8_t *data, uint16_t len)
// {
//     if (len == 0) return;

//     /* 1. 范围检查（限定在 App 区内） */
//     if (add < FLASH_APP_START || (uint32_t)(add + len - 1) > FLASH_APP_END) return;
//     /* 2. 对齐检查 */
//     if (add & 0x1U) return;

//     flash_init();   /* 解锁一次即可（内部已判断 LOCK） */

//     uint8_t  *p    = data;
//     uint32_t cur   = add;
//     uint16_t left  = len;

//     while (left) {
//         /* 当前页剩余字节数 */
//         uint32_t page_end = (cur & ~(FLASH_PAGE_SIZE - 1U)) + FLASH_PAGE_SIZE;
//         uint16_t chunk = (uint16_t)(page_end - cur);
//         if (chunk > left) chunk = left;

//         /* 设置半字编程 */
//         FLASH->CR |= FLASH_CR_PG;

//         for (uint16_t i = 0; i < chunk; i += 2) {
//             uint16_t hw;
//             if (i + 1 < chunk) {
//                 hw = (uint16_t)p[i] | ((uint16_t)p[i + 1] << 8);
//             } else {
//                 /* 最后一字节：高位补 0xFF，保证写不破坏未擦区 */
//                 hw = (uint16_t)p[i] | 0xFF00U;
//             }
//             /* 写半字 */
//             flash_wait_bsy();
//             *(__IO uint16_t *)cur = hw;
//             cur += 2;
//         }

//         /* 关闭 PG 位 */
//         FLASH->CR &= ~FLASH_CR_PG;
//         /* 清 EOP */
//         if (FLASH->SR & FLASH_SR_EOP) FLASH->SR = FLASH_SR_EOP;

//         p    += chunk;
//         left -= chunk;
//     }

//     flash_lock();
// }



// //flash测试
// //擦除APP区
// //向起始地址为0x08005000的APP区写入数据 1字节数据
// //写完之后能读取到数据
// void TEST1(void)
// {
//     uint8_t val_w = 0xA5;        /* 要写的 1 字节数据 */
//     uint8_t val_r = 0;           /* 读回来验证 */
//     char msg[64];

//     /* 1. 擦除 APP 区 */
//     Erase_APP();

//     /* 2. 写 1 字节到 0x08005000
//      *    注意: flash_write 是半字(2字节) 写入
//      *    F103 不能写奇数地址,所以起始必须 2 字节对齐
//      *    0x08005000 是偶地址 ✅
//      *    数据: 低字节 = 0xA5, 高字节补 0xFF (不破坏未擦区)
//      */
//     flash_write(FLASH_USER_START_ADDR, &val_w, 1);

//     /* 3. 读 1 字节验证 */
//     flash_read(FLASH_USER_START_ADDR, &val_r, 1);

//     /* 4. 校验 */
//     if (val_r == val_w) {
//         DBG_log("TEST1 OK: write 0x%02X, read 0x%02X\r\n", val_w, val_r);
//     } else {
//         DBG_log("TEST1 FAIL: write 0x%02X, read 0x%02X\r\n", val_w, val_r);
//     }
    
// }


// //flash测试
// //擦除APP区
// //向起始地址为0x08005000的APP区写入数据 32字节数据
// //写完之后能读取到数据
// void TEST2(void)
// {
//  uint8_t buf_w[32];
//     uint8_t buf_r[32];
//     char msg[64];

//     /* 准备测试数据: 0x00, 0x01, 0x02 ... 0x1F */
//     for (uint8_t i = 0; i < 32; i++) {
//         buf_w[i] = i;
//     }
//     memset(buf_r, 0, sizeof(buf_r));

//     /* 1. 擦除 */
//     Erase_APP();


//     /* 2. 写 32 字节 */
//     flash_write(FLASH_USER_START_ADDR, buf_w, 32);

//     /* 3. 读 32 字节 */
//     flash_read(FLASH_USER_START_ADDR, buf_r, 32);

//     /* 4. 校验 */
//     if (memcmp(buf_w, buf_r, 32) == 0) {
//         DBG_log("TEST2 OK: 32 bytes match\r\n");
//     } else {
//         DBG_log("TEST2 FAIL\r\n");
//         for (uint8_t i = 0; i < 32; i++) {
//             if (buf_w[i] != buf_r[i]) {
//                 DBG_log("  [%d] W=0x%02X R=0x%02X\r\n",
//                         i, buf_w[i], buf_r[i]);
//             }
//         }
//     }    
// }


// //flash测试
// //擦除APP区
// //向起始地址为0x08005000的APP区写入数据 1024字节数据
// //写完之后能读取到数据
// void TEST3(void)
// {
//     static uint8_t buf_w[1024];
//     static uint8_t buf_r[1024];
//     uint32_t err_cnt = 0;
//     uint16_t first_err_idx = 0xFFFF;  /* 记录首错位置 */
//     uint8_t  first_w = 0, first_r = 0;
//     char msg[80];

//     /* 准备数据: 0x00 ~ 0xFF 循环 */
//     for (uint16_t i = 0; i < 1024; i++) {
//         buf_w[i] = (uint8_t)(i & 0xFF);
//     }
//     memset(buf_r, 0, sizeof(buf_r));

//     /* 1. 擦除 */
//     Erase_APP();

//     /* 2. 写 1024 字节 */
//     flash_write(FLASH_USER_START_ADDR, buf_w, 1024);

//     /* 3. 读 1024 字节（前提: flash_read 的 len 必须是 uint16_t）*/
//     flash_read(FLASH_USER_START_ADDR, buf_r, 1024);

//     /* 4. 逐字节对比 + 记录首错 */
//     for (uint16_t i = 0; i < 1024; i++) {
//         if (buf_w[i] != buf_r[i]) {
//             if (first_err_idx == 0xFFFF) {
//                 first_err_idx = i;
//                 first_w = buf_w[i];
//                 first_r = buf_r[i];
//             }
//             err_cnt++;
//         }
//     }

//     if (err_cnt == 0) {
//         DBG_log("TEST3 OK: 1024 bytes match\r\n");
//     } else {
//         DBG_log( "TEST3 FAIL: %lu bytes differ\r\n", err_cnt);
//         DBG_log("  first err @%u: W=0x%02X R=0x%02X\r\n",
//                 first_err_idx, first_w, first_r);

//     }
// }


// //flash测试
// //擦除APP区
// //向起始地址为0x08005000的APP区写入数据 50K字节数据（50字节的数据为0x01~0x0A,每10个一组，写到0x0A后，下一组再写0x01~0x0A）
// //写完之后能读取到数据
// //通过DBG_log接口把地址和数据打印出来
// //DBG_log("addr:%x,value:%x",addr,value);
// #define CHUNK_SIZE   1024   /* 一次只缓冲 1KB */

// void TEST4(void)
// {
//     static uint8_t buf_w[CHUNK_SIZE];
//     static uint8_t buf_r[CHUNK_SIZE];
//     uint32_t err_cnt = 0;
//     char msg[80];

//     /* 1. 准备 1KB 测试数据(前1KB用) */
//     for (uint16_t i = 0; i < CHUNK_SIZE; i++) {
//         buf_w[i] = (uint8_t)((i % 10) + 1);
//     }

//     /* 2. 擦除 */
//     Erase_APP();

//     /* 3. 分 50 次写 */
//     for (uint32_t page = 0; page < 50; page++) {
//         flash_write(FLASH_USER_START_ADDR + page * CHUNK_SIZE,
//                     buf_w, CHUNK_SIZE);
//         DBG_log("page_%d", (unsigned long)page);
//         //写一个for循环，循环次数为8次，每次打印128个数据，这样可以把buf_w的1024个元素都打印出来
//         for (uint8_t j = 0; j < 64; j++)
//         {
//             uint16_t base = (uint16_t)j * 16;
//             DBG_log("start_addr:%x,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x,%x\r\n", \
//               (FLASH_USER_START_ADDR + page * CHUNK_SIZE + base),  buf_w[base ], buf_w[base + 1], buf_w[base + 2], buf_w[base +  3], buf_w[base +  4], buf_w[base  + 5], buf_w[base  + 6], buf_w[base  + 7],\
//              buf_w[base+8 ], buf_w[base + 1+8], buf_w[base + 2+8], buf_w[base +  3+8], buf_w[base +  4+8], buf_w[base  + 5+8], buf_w[base  + 6+8], buf_w[base  + 7+8]);
            
            

//         }

//     }

//     /* 4. 分 50 次读 + 校验 + 打印 */
//     DBG_log("=== TEST4 dump ===\r\n");
//     for (uint32_t page = 0; page < 50; page++) {
//         flash_read(FLASH_USER_START_ADDR + page * CHUNK_SIZE,
//                    buf_r, CHUNK_SIZE);
//         /* 校验当前 1KB */
//         for (uint16_t i = 0; i < CHUNK_SIZE; i++) {
//             if (buf_w[i] != buf_r[i]) err_cnt++;
//         }
//         /* 每页打 1 行: 页首地址 + 该页 1024 字节全对? */
//         if (memcmp(buf_w, buf_r, CHUNK_SIZE) == 0) {
//             DBG_log("page%lu OK\r\n", (unsigned long)page);
//         } else {
//             DBG_log("page%lu FAIL\r\n", (unsigned long)page);
//         }


//     }
//     DBG_log("TEST4 err=%lu\r\n", err_cnt);
// }



// void Check_OB_WRP(void)
// {
//     /* 读 WRP 寄存器(不需解锁) */
//     DBG_log("FLASH->WRPR = 0x%04X\r\n", FLASH->WRPR);
    
//     /* C8T6 共有 64 页,WRPR 每个 bit 控制 2 页:
//      *   bit 0  -> Page 0, 1
//      *   bit 1  -> Page 2, 3
//      *   ...
//      *   bit 30 -> Page 60, 61
//      *   bit 31 -> Page 62, 63
//      *   0 = 写保护, 1 = 无保护
//      * 
//      * App 区是 Page 12~61, 对应 bit 6~30
//      * 默认 0xFFFF FFFF = 全无保护
//      */
//     if (FLASH->WRPR != 0xFFFFFFFF) {
//         DBG_log("!!! OB WRP DETECTED !!!\r\n");
//         for (int i = 0; i < 32; i++) {
//             if (!(FLASH->WRPR & (1U << i))) {
//                 DBG_log("  Pages %d-%d are protected\r\n", i*2, i*2+1);
//             }
//         }
//     } else {
//         DBG_log("OB WRP: NONE (OK)\r\n");
//     }
// }


// // // ///////////////////////上述部分为flash接口




















// #include "flash.h"
#include <string.h>
#include "UserTask.h"
#include "usart.h"
#include "gpio.h"
#include "RTT_Debug.h"
#include "IAP.h"

uint32_t CHECK_CRC_BY_APP_DATA_test();


void COMMAND_Handler(uint8_t *cmd, uint8_t cmd_len)
{
    // if(memcmp(cmd, "test1\r\n", 7) == 0) { TEST1(); }
    // if(memcmp(cmd, "test2\r\n", 7) == 0) { TEST2(); }
    // if(memcmp(cmd, "test3\r\n", 7) == 0) { TEST3(); }
    // if(memcmp(cmd, "test4\r\n", 7) == 0) { TEST4(); }
    // if(memcmp(cmd, "READ APP\r\n", 10) == 0) { TEST5(); }
    // if(memcmp(cmd, "test6\r\n", 7) == 0) { CHECK_CRC_BY_APP_DATA_test(); }

    if(memcmp(cmd, "RESET\r\n", 7) == 0) { 
        void set_flag_bootloader(uint8_t flag);

        set_flag_bootloader(0x01);
        HAL_NVIC_SystemReset(); 
    }
    // DBG_log("str:%s,len:%d",cmd,cmd_len);
    IAP_COMMAND_handler(cmd, cmd_len);
}





void CAN_COMMAND_Handler(uint8_t *cmd, uint8_t cmd_len)
{
    IAP_COMMAND_handler(cmd, cmd_len);
}



void UserTask2_GetAPPData(void *argv, uint16_t argc)
{
    if(rec3_end_flag)  //判断是否接收到1帧数据
    {
        Usart3_Handle();
    }		
}


void UserTask3_(void *argv, uint16_t argc)
{
//     DBG_log("UserTask3_ is running\r\n");
//     uint8_t send_str[5] = "12345";
//   HAL_UART_Transmit(&huart3,send_str,5,100);

}

/* ============== 内部工具 ============== */

static void flash_unlock(void)
{
    if ((FLASH->CR & FLASH_CR_LOCK) != 0) {
        FLASH->KEYR = 0x45670123U;
        FLASH->KEYR = 0xCDEF89ABU;
    }
}

static void flash_lock(void)
{
    FLASH->CR |= FLASH_CR_LOCK;
}

static void flash_wait_bsy(void)
{
    while ((FLASH->SR & FLASH_SR_BSY) != 0) { /* spin */ }
}

/* ===== 修改 1: 擦页加中断屏蔽 ===== */
static uint8_t flash_erase_page(uint32_t page_addr)
{
    flash_wait_bsy();

    __disable_irq();                       /* 屏蔽 USART1/EXTI 等打断 */

    FLASH->CR |= FLASH_CR_PER;
    FLASH->AR  = page_addr;
    FLASH->CR |= FLASH_CR_STRT;
    flash_wait_bsy();
    FLASH->CR &= ~FLASH_CR_PER;

    __enable_irq();

    if (FLASH->SR & FLASH_SR_EOP) FLASH->SR = FLASH_SR_EOP;
    return 0;
}

/* ============== 接口实现 ============== */

void flash_init(void)
{
    flash_unlock();
    FLASH->SR = (FLASH_SR_EOP | FLASH_SR_WRPRTERR | FLASH_SR_PGERR);
}

// void flash_read(uint32_t add, uint8_t *data, uint8_t len) { ... 旧版 ... }

void flash_read(uint32_t add, uint8_t *data, uint16_t len)
{
    for (uint16_t i = 0; i < len; i++) {
        data[i] = *(__IO uint8_t *)(add + i);
    }
}

/* ===== 修改 3: Erase_APP 末尾加 DSB/ISB ===== */
void Erase_APP(void)
{
    DBG_log("Erasing APP...\r\n");   //调试信息
    flash_init();
    uint32_t page = FLASH_APP_START;
    uint32_t end  = FLASH_APP_END;
    while (page <= end) {
        flash_erase_page(page);
        page += FLASH_PAGE_SIZE;
    }
    flash_lock();

    __DSB();   /* 排空所有待定内存访问 */
    __ISB();   /* 刷新指令流水线 */
    DBG_log("Erasing APP OK\r\n");   //调试信息

}

/* ===== 修改 2: flash_write 半字写加中断屏蔽 ===== */
void flash_write(uint32_t add, uint8_t *data, uint16_t len)
{
    if (len == 0) return;

    if (add < FLASH_APP_START || (uint32_t)(add + len - 1) > FLASH_APP_END) return;
    if (add & 0x1U) return;

    flash_init();

    uint8_t  *p    = data;
    uint32_t cur   = add;
    uint16_t left  = len;

    while (left) {
        uint32_t page_end = (cur & ~(FLASH_PAGE_SIZE - 1U)) + FLASH_PAGE_SIZE;
        uint16_t chunk = (uint16_t)(page_end - cur);
        if (chunk > left) chunk = left;

        FLASH->CR |= FLASH_CR_PG;

        for (uint16_t i = 0; i < chunk; i += 2) {
            uint16_t hw;
            if (i + 1 < chunk) {
                hw = (uint16_t)p[i] | ((uint16_t)p[i + 1] << 8);
            } else {
                hw = (uint16_t)p[i] | 0xFF00U;
            }

            __disable_irq();                 /* 屏蔽中断 */
            flash_wait_bsy();
            *(__IO uint16_t *)cur = hw;
            flash_wait_bsy();                /* 写完成才能开中断 */
            __enable_irq();
            cur += 2;
        }

        FLASH->CR &= ~FLASH_CR_PG;
        if (FLASH->SR & FLASH_SR_EOP) FLASH->SR = FLASH_SR_EOP;

        p    += chunk;
        left -= chunk;
    }

    flash_lock();
}


/* ============== 测试函数（保持原样） ============== */

void TEST1(void)
{
    uint8_t val_w = 0xA5;
    uint8_t val_r = 0;

    Erase_APP();
    flash_write(FLASH_USER_START_ADDR, &val_w, 1);
    flash_read(FLASH_USER_START_ADDR, &val_r, 1);

    if (val_r == val_w) {
        DBG_log("TEST1 OK: write 0x%02X, read 0x%02X\r\n", val_w, val_r);
    } else {
        DBG_log("TEST1 FAIL: write 0x%02X, read 0x%02X\r\n", val_w, val_r);
    }
}

void TEST2(void)
{
    uint8_t buf_w[32];
    uint8_t buf_r[32];

    for (uint8_t i = 0; i < 32; i++) buf_w[i] = i;
    memset(buf_r, 0, sizeof(buf_r));

    Erase_APP();
    flash_write(FLASH_USER_START_ADDR, buf_w, 32);
    flash_read(FLASH_USER_START_ADDR, buf_r, 32);

    if (memcmp(buf_w, buf_r, 32) == 0) {
        DBG_log("TEST2 OK: 32 bytes match\r\n");
    } else {
        DBG_log("TEST2 FAIL\r\n");
        for (uint8_t i = 0; i < 32; i++) {
            if (buf_w[i] != buf_r[i]) {
                DBG_log("  [%d] W=0x%02X R=0x%02X\r\n", i, buf_w[i], buf_r[i]);
            }
        }
    }
}

void TEST3(void)
{
    static uint8_t buf_w[1024];
    static uint8_t buf_r[1024];
    uint32_t err_cnt = 0;
    uint16_t first_err_idx = 0xFFFF;
    uint8_t  first_w = 0, first_r = 0;

    for (uint16_t i = 0; i < 1024; i++) buf_w[i] = (uint8_t)(i & 0xFF);
    memset(buf_r, 0, sizeof(buf_r));

    Erase_APP();
    flash_write(FLASH_USER_START_ADDR, buf_w, 1024);
    flash_read(FLASH_USER_START_ADDR, buf_r, 1024);

    for (uint16_t i = 0; i < 1024; i++) {
        if (buf_w[i] != buf_r[i]) {
            if (first_err_idx == 0xFFFF) {
                first_err_idx = i;
                first_w = buf_w[i];
                first_r = buf_r[i];
            }
            err_cnt++;
        }
    }

    if (err_cnt == 0) {
        DBG_log("TEST3 OK: 1024 bytes match\r\n");
    } else {
        DBG_log("TEST3 FAIL: %lu bytes differ\r\n", err_cnt);
        DBG_log("  first err @%u: W=0x%02X R=0x%02X\r\n",
                first_err_idx, first_w, first_r);
    }
}

#define CHUNK_SIZE   1024

void TEST4(void)
{
    static uint8_t buf_w[CHUNK_SIZE];
    static uint8_t buf_r[CHUNK_SIZE];
    uint32_t err_cnt = 0;

    for (uint16_t i = 0; i < CHUNK_SIZE; i++) {
        buf_w[i] = (uint8_t)((i % 10) + 1);
    }

    Erase_APP();

    for (uint32_t page = 0; page < 50; page++) {
        flash_write(FLASH_USER_START_ADDR + page * CHUNK_SIZE, buf_w, CHUNK_SIZE);
        DBG_log("page_%lu\r\n", (unsigned long)page);


        //写一个for循环，循环次数为1024/8=128次，每次打印8个数据，这样可以把buf_w的1024个元素都打印出来
        {
            for (uint16_t j = 0; j < 1024/8; j++)
            {
                DBG_log("%x,%x,%x,%x,%x,%x,%x,%x\r\n",buf_w[j*8+0],buf_w[j*8+1],buf_w[j*8+2],buf_w[j*8+3],buf_w[j*8+4],buf_w[j*8+5],buf_w[j*8+6],buf_w[j*8+7]);
            }

            
        }
    }

    DBG_log("=== TEST4 dump ===\r\n");
    for (uint32_t page = 0; page < 50; page++) {
        flash_read(FLASH_USER_START_ADDR + page * CHUNK_SIZE, buf_r, CHUNK_SIZE);
        for (uint16_t i = 0; i < CHUNK_SIZE; i++) {
            if (buf_w[i] != buf_r[i]) err_cnt++;
        }
        if (memcmp(buf_w, buf_r, CHUNK_SIZE) == 0) {
            DBG_log("page%lu OK\r\n", (unsigned long)page);
        } else {
            DBG_log("page%lu FAIL\r\n", (unsigned long)page);
        }
    }
    DBG_log("TEST4 err=%lu\r\n", err_cnt);
}


// #define APP_PAGE_COUNT  ((FLASH_APP_END - FLASH_APP_START + 1) / 1024)  // = 46

// //读取APP区的数据并打印出来
// void TEST5(void)
// {

//     static uint8_t buf_r[CHUNK_SIZE];
//     uint32_t err_cnt = 0;
//     DBG_log("=== TEST4 dump ===\r\n");
//     for (uint32_t page = 0; page < FLASH_USER_SIZE; page++) {
//         flash_read(FLASH_USER_START_ADDR + page * CHUNK_SIZE, buf_r, CHUNK_SIZE);
//         uint8_t str[100] = 0;
//         for (uint16_t j = 0; j < 1024/16; j++)
//         {
//             sprintf(str,"addr:%04X:%02X,%02X,%02X,%02X,%02X,%02X,%02X,%02X,  %02X,%02X,%02X,%02X,%02X,%02X,%02X,%02X\r\n", (FLASH_USER_START_ADDR + page * CHUNK_SIZE + j*16+0),buf_r[j*16+0],buf_r[j*16+1],buf_r[j*16+2],buf_r[j*16+3],buf_r[j*16+4],buf_r[j*16+5],buf_r[j*16+6],buf_r[j*16+7]\
//            ,  buf_r[j*16+8],buf_r[j*16+9],buf_r[j*16+10],buf_r[j*16+11],buf_r[j*16+12],buf_r[j*16+13],buf_r[j*16+14],buf_r[j*16+15]);
//             HAL_UART_Transmit(&huart3, str, 38+23+2, 100);
//             HAL_Delay(1);
            
//         }

//     }
// }


#define APP_PAGE_COUNT  ((FLASH_APP_END - FLASH_APP_START + 1) / CHUNK_SIZE)

void TEST5(void)
{
    static uint8_t buf_r[CHUNK_SIZE];
    uint8_t str[100] = {0};

    DBG_log("=== TEST5 dump FLASH APP, %u pages ===\r\n", APP_PAGE_COUNT);

    for (uint32_t page = 0; page < APP_PAGE_COUNT; page++)
    {
        uint32_t addr = FLASH_APP_START + page * CHUNK_SIZE;

        flash_read(addr, buf_r, CHUNK_SIZE);

        for (uint16_t j = 0; j < CHUNK_SIZE / 16; j++)
        {

            int len = snprintf((char *)str, sizeof(str),
                               "addr:%04lX: %02X %02X %02X %02X %02X %02X %02X %02X  "
                               "%02X %02X %02X %02X %02X %02X %02X %02X\r\n",
                               (unsigned long)(addr + j * 16),
                               buf_r[j * 16 + 0],  buf_r[j * 16 + 1],
                               buf_r[j * 16 + 2],  buf_r[j * 16 + 3],
                               buf_r[j * 16 + 4],  buf_r[j * 16 + 5],
                               buf_r[j * 16 + 6],  buf_r[j * 16 + 7],
                               buf_r[j * 16 + 8],  buf_r[j * 16 + 9],
                               buf_r[j * 16 + 10], buf_r[j * 16 + 11],
                               buf_r[j * 16 + 12], buf_r[j * 16 + 13],
                               buf_r[j * 16 + 14], buf_r[j * 16 + 15]);

            if (len > 0 && len < (int)sizeof(str))
            {
                HAL_UART_Transmit(&huart3, (uint8_t *)str, (uint16_t)len, 100);
            }
            HAL_Delay(1);
        }
    }
}



/**
 * @brief  从 Flash 指定地址逐字节读取数据并计算累加校验和
 * @param  start_add  起始地址（默认 0x08005000，即 APP 分区首地址）
 * @param  len        要读取的字节数
 * @return uint32_t   32位累加校验和
 */
uint32_t CHECK_CRC_BY_APP_DATA(uint32_t start_add, uint32_t len)
{
    uint32_t ret = 0;   /* 累加和 */
    for (uint32_t i = 0; i < len; i++)
    {
        uint8_t byte_val = *(volatile uint8_t *)(start_add + i);
        ret += byte_val;

    }

    return ret;
}


// uint32_t CHECK_CRC_BY_APP_DATA_test()
// {
//     uint32_t ret = 0;   /* 累加和 */
//     uint8_t str[40] = 0;
//     extern uint32_t CRC_ALL_BIN;
//     for (uint32_t i = 0; i < CRC_ALL_BIN; i++)
//     {
//         uint8_t byte_val = *(volatile uint8_t *)(FLASH_APP_START + i);
//         ret += byte_val;



//     }
//         sprintf(str,"CRC:%x\r\n",  ret);
//         HAL_UART_Transmit(&huart3, (uint8_t *)str, 20, 100);
//         // HAL_Delay(1);
//     return ret;
// }
// uint32_t CHECK_CRC_BY_APP_DATA_test()
// {
//     extern uint32_t CRC_ALL_BIN;

//     //从起始地址FLASH_APP_START开始读取数据，每次读取4字节放到buf_r[4]数组中
//     //累计读取CRC_ALL_BIN个数据



// }
uint32_t CHECK_CRC_BY_APP_DATA_test()
{
    extern uint32_t ALL_len;

    uint8_t  buf_r[4];
    uint32_t ret = 0;
    uint8_t str[100] = {0};

        sprintf(str,"CRC_ALL_BIN:%d\r\n",  ALL_len );
        HAL_UART_Transmit(&huart3, (uint8_t *)str, 13, 100);
            HAL_Delay(1);
    /* 从 FLASH_APP_START 读取，每次 4 字节，共 ALL_len 字节 */
    memset(str,0,sizeof(str));
    for (uint32_t i = 0; i < ALL_len; i += 4)
    {
        uint32_t word = *(volatile uint32_t *)(FLASH_APP_START + i);

        buf_r[0] = (uint8_t)(word & 0xFF);
        buf_r[1] = (uint8_t)((word >>  8) & 0xFF);
        buf_r[2] = (uint8_t)((word >> 16) & 0xFF);
        buf_r[3] = (uint8_t)((word >> 24) & 0xFF);

        ret += buf_r[0] + buf_r[1] + buf_r[2] + buf_r[3];

        sprintf(str,"i:%d,%02X,%02X,%02X,%02X\r\n",  i,buf_r[0], buf_r[1], buf_r[2], buf_r[3] );
        HAL_UART_Transmit(&huart3, (uint8_t *)str, 20, 100);
            HAL_Delay(1);

    }
        sprintf(str,"CRC:%04x\r\n", ret );
        HAL_UART_Transmit(&huart3, (uint8_t *)str, 20, 100);
            HAL_Delay(1);
    return ret;
}












/* ============== Bootloader 标志位（参数区 0x0800F800）============== */

#define FLASH_FLAG_PAGE_ADDR   (FLASH_FLAG_ADDR & ~(FLASH_PAGE_SIZE - 1U))
#define BOOT_FLAG_MAGIC        0xA5      /* 自定义标志值 */

/**
 * @brief  设置 bootloader 标志位（1 字节）
 * @note   需要擦除所在页（1KB），然后写入半字
 */
void set_flag_bootloader(uint8_t flag)
{
    //flag: 0x01 → 进入升级流程
    //flag: 0xFF → 进入APP（等价于擦除后默认值）
        // HAL_UART_Transmit(&huart3, "set_flag\r\n", 20, 100);
    
    /* 1. 擦除参数页 */
    flash_unlock();
    flash_erase_page(FLASH_FLAG_ADDR & ~(FLASH_PAGE_SIZE - 1U));

    /* 2. 写半字：低字节 = flag, 高字节补 0xFF */
    {
        uint16_t hw = flag | 0xFF00U;

        __disable_irq();
        flash_wait_bsy();
        FLASH->CR |= FLASH_CR_PG;
        *(__IO uint16_t *)FLASH_FLAG_ADDR = hw;
        flash_wait_bsy();
        FLASH->CR &= ~FLASH_CR_PG;
        if (FLASH->SR & FLASH_SR_EOP) FLASH->SR = FLASH_SR_EOP;
        __enable_irq();
    }

    flash_lock();
}


/**
 * @brief  读取 bootloader 标志位
 * @return uint8_t  标志值
 */
uint8_t get_flag_bootloader(void)
{
    // 读取参数页低字节
        HAL_UART_Transmit(&huart3, "get_flag\r\n", 20, 100);

    DBG_log("get_flag_bootloader, %x",*(volatile uint8_t *)FLASH_FLAG_ADDR);
    return *(volatile uint8_t *)FLASH_FLAG_ADDR;
}
