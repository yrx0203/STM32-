#include "IAP.h"
#include "stdint.h"
#include "usart.h"
#include "RTT_Debug.h"
#include "UserTask.h"



//协议对接描述
    //报文格式 帧头[1字节]+功能码[1字节]+数据长度[1字节]+数据帧[0~4字节]+帧尾[1字节]
    
    
    //串口交互把有效bin文件存入一个缓冲区
    //每累计1024字节，就调用IAP函数写入flash
    //每次写入后，清空缓冲区
    //依次类推
    //直到所有bin文件写入完成
    //上位机会发送bin文件的数据累加校验和【4字节】
    //mcu计算并匹配
    //匹配成功，则回复上位机升级完成，开始跳转
    //匹配失败，回复升级失败，清空APP，等待下一次升级


//该函数只对接IAP协议，用于调试
//具体功能为：pbuff是串口3接收到的缓冲区，len是缓冲区长度
//发送接口为     HAL_UART_Transmit(&huart3,tx3_buffer,tx3_len,100);
//依据IAP协议解析pbuff，解析出功能码，数据长度，数据帧，帧尾
//并且回复上位机的指令
//回复的要求：收到发起升级后，回复“成功应答”
//回复的要求：收到bin文件传输指令后，回复“成功应答”
//回复的要求：收到停止升级后，回复“成功应答”
//回复的要求：收到累加校验和后，回复“成功应答”
//
// void IAP_COMMAND_handler(uint8_t *pbuff,uint16_t len)
// {



// }














/*==================================================================
 * 文件: IAP_COMMAND_handler.c
 * 作用: 解析 PC 端 8 字节定长帧, 按协议回 8 字节定长帧
 *
 * 协议格式 (上行/下行统一 8 字节):
 *   位置:  0      1      2      3      4      5      6      7
 *       +------+------+------+------+------+------+------+------+
 *       | HEAD | CMD  | LEN  | ACK  |  D0  |  D1  |  D2  | TAIL |
 *       | 0x55 | 0x4x | 0~1  | 0x06 | 0x00 | 0x00 | 0x00 | 0xAA |
 *       +------+------+------+------+------+------+------+------+
 *
 *   上行帧 (PC->MCU):
 *     - HEAD=0x55, CMD=0x40/0x41/0x42/0x43
 *     - LEN = 上行 DATA 字节数 (0~4)
 *     - D0~D3 = 实际数据 (空位补 0x00)
 *     - TAIL=0xAA
 *
 *   下行帧 (MCU->PC) - 调试阶段:
 *     - HEAD=0x55, CMD = 回显 PC 上行命令
 *     - LEN = 1 (固定, DATA 段只有 1 字节 ACK)
 *     - ACK = 0x06 (调试阶段全回 OK)
 *     - D0~D2 = 0x00 填充 (不用于回显上行 DATA)
 *     - TAIL=0xAA
 *
 *   CMD 定义:
 *     0x40 BEGIN  发起升级
 *     0x41 WRITE  传输 bin 数据
 *     0x42 END    停止升级
 *     0x43 CRC    累加校验和
 *
 *   ACK 定义 (调试阶段全部用 0x06):
 *     0x06 OK           操作成功
 *     0x09 HEAD_ERROR   帧头/帧尾错误
 *     0x0B SUM_ERROR    校验和错误
 *     0x15 WRITE_ERROR  Flash 写失败
 *     0x16 ERASE_ERROR  Flash 擦失败
 *================================================================*/

/*==================================================================
 * 协议常量
 *================================================================*/


/* 串口 3 句柄与发送缓冲 (在 usart.c / main.h 中定义) */
// extern UART_HandleTypeDef huart3;
 uint8_t  tx3_buffer[8];          /* 至少 8 字节, 建议 16 字节   */

/*==================================================================
 * 内部函数: 构造 8 字节定长应答帧
 * 作用: 把 ACK 写入 tx3_buffer, 后面填 0x00, 帧尾 0xAA
 * 入参: cmd    - 回显 PC 上行命令
 *       ack    - 应答码
 *================================================================*/
static void IAP_BuildAckFrame(uint8_t cmd, uint8_t ack)
{
    tx3_buffer[0] = IAP_FRAME_HEAD;        /* HEAD = 0x55                */
    tx3_buffer[1] = cmd;                   /* CMD  回显                  */
    tx3_buffer[2] = IAP_ACK_LEN_FIELD;     /* LEN  = 1 (固定)            */
    tx3_buffer[3] = ack;                   /* ACK                        */
    tx3_buffer[4] = 0x00;                  /* DATA 填充 0x00             */
    tx3_buffer[5] = 0x00;
    tx3_buffer[6] = 0x00;
    tx3_buffer[7] = IAP_FRAME_TAIL;        /* TAIL = 0xAA                */
}

uint8_t shutter_id  = 6;

 void will_write_bin()
{
    tx3_buffer[0] = IAP_FRAME_HEAD;        /* HEAD = 0x55                */
    tx3_buffer[1] = IAP_CMD_BEGIN;                   /* CMD  回显                  */
    tx3_buffer[2] = IAP_ACK_LEN_FIELD;     /* LEN  = 1 (固定)            */
    tx3_buffer[3] = IAP_ACK_OK;                   /* ACK                        */
    tx3_buffer[4] = 0x00;                  /* DATA 填充 0x00             */
    tx3_buffer[5] = 0x00;
    tx3_buffer[6] = 0x00;
    tx3_buffer[7] = IAP_FRAME_TAIL;        /* TAIL = 0xAA                */
    HAL_UART_Transmit(&huart3, tx3_buffer, IAP_FRAME_FIXED_LEN, 100);



}


/*==================================================================
 * 函数: IAP_COMMAND_handler
 * 作用: 解析 PC 端 8 字节定长帧, 按协议回 8 字节定长应答帧
 * 入参: pbuff - 串口 3 接收缓冲区
 *       len   - 缓冲区长度 (必须等于 8)
 * 返回: 无
 *
 * 约束 (调试阶段):
 *   - 4 条命令全部回 ACK=0x06
 *   - 不做 Flash 擦写, 不跳 APP
 *   - 错帧也回 8 字节定长帧, 不破坏协议结构
 *================================================================*/
uint32_t DATA_COUNT = 0;


// void IAP_COMMAND_handler(uint8_t *pbuff, uint16_t len)
// {
//     uint8_t  cmd, data_len;

//     /* ---------- 1. 长度检查: 必须严格等于 8 ---------- */
//     if (len != IAP_FRAME_FIXED_LEN) {
//         /* 错帧也回 8 字节定长, CMD 占位用 pbuff[1] (越界时用 0x00) */
//         cmd = (len >= 2) ? pbuff[1] : 0x00;
//         IAP_BuildAckFrame(cmd, IAP_ACK_OK);     /* 调试阶段: 统一回 OK */
//         HAL_UART_Transmit(&huart3, tx3_buffer, IAP_FRAME_FIXED_LEN, 100);
//         return;
//     }

//     /* ---------- 2. 帧头 / 帧尾检查 (固定位置 0 和 7) ---------- */
//     if (pbuff[0] != IAP_FRAME_HEAD || pbuff[7] != IAP_FRAME_TAIL) {
//         IAP_BuildAckFrame(pbuff[1], IAP_ACK_OK);  /* 调试阶段: 统一回 OK */
//         HAL_UART_Transmit(&huart3, tx3_buffer, IAP_FRAME_FIXED_LEN, 100);
//         return;
//     }

//     /* ---------- 3. 解析字段 + LEN 越界保护 ---------- */
//     cmd      = pbuff[1];
//     data_len = pbuff[2];
//     if (data_len > IAP_MAX_DATA_LEN) {
//         data_len = IAP_MAX_DATA_LEN;        /* 兜底: 防止越界访问      */
//     }

//     /* ---------- 4. 调试阶段: 4 条命令全部回 OK ----------
//      *    实际协议分支:
//      *      IAP_CMD_BEGIN: iap_state = IAP_STATE_RECEIVING;  erase_app();
//      *      IAP_CMD_WRITE: 累计到 1024 字节再 flash_write_page();
//      *      IAP_CMD_END:   检查 iap_state, 准备跳转;
//      *      IAP_CMD_CRC:   4 字节累加和对比, 失败则 erase_app();
//      *    当前阶段全部走 IAP_ACK_OK, 不触发任何 Flash 操作
//      */
//     switch (cmd) {
//         case IAP_CMD_BEGIN:
//             DBG_log("IAP_CMD_BEGIN,%d",HAL_GetTick());
//             IAP_BuildAckFrame(cmd, IAP_ACK_OK);
//             HAL_UART_Transmit(&huart3, tx3_buffer, IAP_FRAME_FIXED_LEN, 100);
//             break;
//         case IAP_CMD_WRITE:
//             DATA_COUNT++;
//             DBG_log("IAP_CMD_WRITE,%x,%x,%x,%x",pbuff[3],pbuff[4],pbuff[5],pbuff[6]);
//             IAP_BuildAckFrame(cmd, IAP_ACK_OK);
//             HAL_UART_Transmit(&huart3, tx3_buffer, IAP_FRAME_FIXED_LEN, 100);
//             break;

//         case IAP_CMD_END:
//             DBG_log("IAP_CMD_END,%d",HAL_GetTick());
//             IAP_BuildAckFrame(cmd, IAP_ACK_OK);
//             HAL_UART_Transmit(&huart3, tx3_buffer, IAP_FRAME_FIXED_LEN, 100);
//             break;

//         case IAP_CMD_CRC:
//             DBG_log("IAP_CMD_CRC,%d",HAL_GetTick());
//             int ret = DATA_COUNT*4;
//             DBG_log("len:%x",ret);

//             IAP_BuildAckFrame(cmd, IAP_ACK_OK);
//             HAL_UART_Transmit(&huart3, tx3_buffer, IAP_FRAME_FIXED_LEN, 100);
//             break;

//         default:
//             /* 调试阶段: 不分错误/正常, 全部回 OK */
//             // IAP_BuildAckFrame(cmd, IAP_ACK_OK);
//             // HAL_UART_Transmit(&huart3, tx3_buffer, IAP_FRAME_FIXED_LEN, 100);
//             break;
//     }

//     /* data_len 此处不使用, 保留供后续 Flash 写入逻辑使用 */
//     (void)data_len;
// }








#define FLASH_SECTOR_SIZE   1024U     /* 按你芯片实际值，1KB 或 2KB */
#define IAP_WINDOW_SIZE  1024U
static uint8_t  s_iap_buf[IAP_WINDOW_SIZE];//临时缓冲区，每接收4字节就向该缓冲区存入4字节；存满1024字节就向flash写入
static uint16_t s_iap_buf_len    = 0;
static uint32_t s_iap_offset     = 0;      /* 已写入 flash 的字节数 */
static uint32_t s_iap_flash_base = FLASH_APP_START;      /* BEGIN 时记录 */ //这是APP区域的起始地址
static uint8_t  s_iap_state      = 0;      /* 0=IDLE, 1=RECEIVING */
 uint32_t CRC_ALL_BIN = 0;  /* 32位累加和 */
uint32_t ALL_len = 0;    /* 累计接收的 bin 文件总字节数 */

// void IAP_begin_handler(uint8_t *pbuff, uint16_t len);
void IAP_begin_handler();

void IAP_write_bin_handler(uint8_t *pbuff, uint16_t len);
void IAP_end_handler(uint8_t *pbuff, uint16_t len);



void IAP_COMMAND_handler(uint8_t *pbuff, uint16_t len)
{
    uint8_t  cmd, data_len;

    /* ---------- 1. 长度检查: 必须严格等于 8 ---------- */
    if (len != IAP_FRAME_FIXED_LEN) {
        /* 错帧也回 8 字节定长, CMD 占位用 pbuff[1] (越界时用 0x00) */
        cmd = (len >= 2) ? pbuff[1] : 0x00;
        IAP_BuildAckFrame(cmd, IAP_ACK_OK);     /* 调试阶段: 统一回 OK */
        HAL_UART_Transmit(&huart3, tx3_buffer, IAP_FRAME_FIXED_LEN, 100);

        DBG_log("ERR");
        return;
    }

    /* ---------- 2. 帧头 / 帧尾检查 (固定位置 0 和 7) ---------- */
    if (pbuff[0] != IAP_FRAME_HEAD || pbuff[7] != IAP_FRAME_TAIL) {
        IAP_BuildAckFrame(pbuff[1], IAP_ACK_OK);  /* 调试阶段: 统一回 OK */
        HAL_UART_Transmit(&huart3, tx3_buffer, IAP_FRAME_FIXED_LEN, 100);

        DBG_log("ERR");

        return;
    }

    /* ---------- 3. 解析字段 + LEN 越界保护 ---------- */
    cmd      = pbuff[1];
    data_len = pbuff[2];
    if (data_len > IAP_MAX_DATA_LEN) {
        data_len = IAP_MAX_DATA_LEN;        /* 兜底: 防止越界访问      */
    }

    /* ---------- 4. 调试阶段: 4 条命令全部回 OK ----------
     *    实际协议分支:
     *      IAP_CMD_BEGIN: iap_state = IAP_STATE_RECEIVING;  erase_app();
     *      IAP_CMD_WRITE: 累计到 1024 字节再 flash_write_page();
     *      IAP_CMD_END:   检查 iap_state, 准备跳转;
     *      IAP_CMD_CRC:   4 字节累加和对比, 失败则 erase_app();
     *    当前阶段全部走 IAP_ACK_OK, 不触发任何 Flash 操作
     */
    switch (cmd) {
        case IAP_CMD_BEGIN:
            DBG_log("IAP_CMD_BEGIN,%d",HAL_GetTick());

            IAP_begin_handler();
            /* 3) 擦完再回 ACK，保证上位机发 WRITE 时 flash 已就绪 */
            IAP_BuildAckFrame(cmd, IAP_ACK_OK);
            HAL_UART_Transmit(&huart3, tx3_buffer, IAP_FRAME_FIXED_LEN, 100);
            
            break;
        case IAP_CMD_WRITE:
            DATA_COUNT++;
            ALL_len += 4;   /* 每帧固定4字节有效数据 */
            DBG_log("DATA_COUNT:%d",DATA_COUNT);
            IAP_write_bin_handler(pbuff, len);
            /* ③ 无论是否写 flash，都回 OK（写过的也回） */
            IAP_BuildAckFrame(cmd, IAP_ACK_OK);
            HAL_UART_Transmit(&huart3, tx3_buffer, IAP_FRAME_FIXED_LEN, 100);

            break;


        case IAP_CMD_END:
            DBG_log("IAP_CMD_END,%d",HAL_GetTick());

            IAP_end_handler(pbuff, len);
            IAP_BuildAckFrame(cmd, IAP_ACK_OK);
            HAL_UART_Transmit(&huart3, tx3_buffer, IAP_FRAME_FIXED_LEN, 100);
            break;

        case IAP_CMD_CRC:

            uint32_t pc_checksum = ((uint32_t)pbuff[3] << 0)  |   // LSB
                                    ((uint32_t)pbuff[4] << 8)  |
                                    ((uint32_t)pbuff[5] << 16) |
                                    ((uint32_t)pbuff[6] << 24);    // MSB
            DBG_log("pc_checksum:%x;pbuff[3]:%x,pbuff[4]:%x,pbuff[5]:%x,pbuff[6]:%x\r\n",pc_checksum,pbuff[3],pbuff[4],pbuff[5],pbuff[6]);

            DBG_log("ALL_len:%d",ALL_len);
            
            CRC_ALL_BIN = CHECK_CRC_BY_APP_DATA(FLASH_APP_START, ALL_len);
            DBG_log("CRC_ALL_BIN:%x,",CRC_ALL_BIN);
            // IAP_BuildAckFrame(cmd, IAP_ACK_OK);

                    if (pc_checksum == CRC_ALL_BIN) {
                                DBG_log("CRC match OK\r\n");
                                IAP_BuildAckFrame(cmd, IAP_ACK_OK);  /* 校验成功 */
                            } else {
                                DBG_log("CRC mismatch!\r\n");
                                IAP_BuildAckFrame(cmd, IAP_ACK_SUM_ERROR);  /* 校验失败 */
                            }           
            HAL_UART_Transmit(&huart3, tx3_buffer, IAP_FRAME_FIXED_LEN, 100);

             set_flag_bootloader(0xFF);//CRC 验证通过，标志位清空为FF，跳转到APP；只有下次APP里把标志位设置为1，才会进行升级流程
            
            if(pc_checksum == CRC_ALL_BIN)
            {
             void Jump_to_APP(void);
                Jump_to_APP();
            }


            break;

        default:
            /* 调试阶段: 不分错误/正常, 全部回 OK */
            // IAP_BuildAckFrame(cmd, IAP_ACK_OK);
            // HAL_UART_Transmit(&huart3, tx3_buffer, IAP_FRAME_FIXED_LEN, 100);
            break;
    }

    /* data_len 此处不使用, 保留供后续 Flash 写入逻辑使用 */
    (void)data_len;
}





//MCU接收到上位机的升级指令后，
//把APP区擦除掉，
//然后回复成功应答
//并初始化接下来的flash写入逻辑

void IAP_begin_handler()
{
  /* 1) 一次擦除整个 APP 区（每次升级只擦 1 次） */
    Erase_APP();
    CRC_ALL_BIN = 0;
    ALL_len = 0;

    /* 2) 复位上下文 */
    s_iap_flash_base = FLASH_APP_START;   /* 如需从帧里取基地址，覆盖这一行 */
    s_iap_offset     = 0;
    s_iap_buf_len    = 0;
    DATA_COUNT       = 0;

}



void IAP_write_bin_handler(uint8_t *pbuff, uint16_t len)
{
        // DBG_log("IAP_CMD_WRITE,%x,%x,%x,%x",
        //         pbuff[3], pbuff[4], pbuff[5], pbuff[6]);


        // pbuff[3], pbuff[4], pbuff[5], pbuff[6是解析后得到的WRITE_bin指令里的4字节数据
        /* ① 追加 4 字节到累计缓冲 */
        for (uint8_t i = 0; i < 4; i++) {
            s_iap_buf[s_iap_buf_len++] = pbuff[3 + i];


        }//通过循环和自增，实现把4字节一次放入s_iap_buf中，

        /* ② 累计满 1024 字节 → 写 flash（先写后答） */
    /* 2) 累计满 1024 字节 → 写 flash */
        if (s_iap_buf_len >= IAP_WINDOW_SIZE) {
            uint32_t write_addr = s_iap_flash_base + s_iap_offset;
            flash_write(write_addr, s_iap_buf, IAP_WINDOW_SIZE);

            s_iap_offset  += IAP_WINDOW_SIZE;
            s_iap_buf_len  = 0;
        }


}



void IAP_end_handler(uint8_t *pbuff, uint16_t len)
{
 DBG_log("IAP_CMD_END,%d", HAL_GetTick());

    if (s_iap_buf_len > 0) {
        uint32_t write_addr = s_iap_flash_base + s_iap_offset;
        flash_write(write_addr, s_iap_buf, s_iap_buf_len);
        s_iap_offset  += s_iap_buf_len;
        s_iap_buf_len = 0;
    }


}



void Jump_to_APP(void)
{
    uint32_t app_stack;
    uint32_t app_reset;
    void (*app_entry)(void);
    DBG_log("will jump to APP\r\n");
    /* ① 读取 APP 起始地址的栈顶和复位向量 */
    app_stack = *(volatile uint32_t *)FLASH_APP_START;          /* 0x08005000 */
    app_reset = *(volatile uint32_t *)(FLASH_APP_START + 4);    /* 0x08004004 */

    /* ② 校验栈顶是否在合法 RAM 范围内 (F103C8: 0x20000000 ~ 0x20005000) */
    if ((app_stack & 0x2FFE0000) != 0x20000000) {
        /* APP 无效或不存在，不回跳 */
        return;
    }

    /* ③ 关全局中断 */
    __disable_irq();

    /* ④ 关闭 SysTick（APP 会重新初始化） */
    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL  = 0;

    /* ⑤ 关闭所有外设中断 + 清除挂起 */
    for (uint8_t i = 0; i < 8; i++) {
        NVIC->ICER[i] = 0xFFFFFFFF;
        NVIC->ICPR[i] = 0xFFFFFFFF;
    }
    huart3.gState = HAL_UART_STATE_RESET;

    /* ⑥ HAL 库去初始化，释放已配置的外设 */
    HAL_DeInit();

    /* ⑦ 设置中断向量表偏移到 APP 起始地址 */
    SCB->VTOR = FLASH_APP_START;
    __DSB();
    __ISB();

    /* ⑧ 设置主堆栈指针为 APP 的初始 SP */
    __set_MSP(app_stack);
    __set_PSP(app_stack);

    /* ⑨ 跳转到 APP 复位向量 */
    app_entry = (void (*)(void))app_reset;
    app_entry();

    /* 永远不会运行到这里 */
    while (1);
}


// void Jump_to_APP(void)
// {
//     typedef void (*app_func_t)(void);
//     uint32_t app_addr = FLASH_APP_START;
//     uint32_t stk_addr = *((__IO uint32_t *)app_addr);
//     app_func_t app_func = (app_func_t)(*((__IO uint32_t *)(app_addr + 4)));
//     if ((((uint32_t)app_func & 0xff000000) != 0x08000000) || ((stk_addr & 0x2ff00000) != 0x20000000))
//         {
//             // USER_printf("bin error\r\n");
//             return;//验证bin文件格式，不正确则退出
//         }
//         HAL_FLASH_Lock();
//     __disable_irq(); /*关闭总中断*/
//     HAL_DeInit(); /*函数通过写复位寄存器，将所有模块复位。*/
//     for(int i = 0; i < 128; i++)
//         {
//             HAL_NVIC_DisableIRQ(i); /*失能中断*/
//             HAL_NVIC_ClearPendingIRQ(i);/*清除中断标志位*/
//         }

//     /* 关闭滴答定时器，复位到默认值 */
//     SysTick->CTRL = 0;
//     SysTick->LOAD = 0;
//     SysTick->VAL = 0;
//     HAL_SuspendTick();        //挂起滴答定时器
//     HAL_RCC_DeInit(); /*将RCC时钟配置重置为默认重置状态。*/
//     __set_CONTROL(0); /*设置CONTROL寄存器的值。在RTOS工程，这条语句很重要，设置为特权级模式，使用MSP指针*/
//     __set_MSP(stk_addr); /* 设置MSP跳转的地址；设置主堆栈指针 */
//     {

//     }
//     app_func(); /* Jump to application running */
//     while(1)
//     {
//         //跳转失败的话。会执行到这里
//         //  USER_printf("Jump_to_APP_failed\n");
//     }
 
// }

// void Jump_to_APP(void)
// {
//     uint32_t app_stack;
//     uint32_t app_reset;
//     void (*app_entry)(void);

//     DBG_log("will jump to APP\r\n");

//     /* ① 读取 APP 向量表 */
//     app_stack = *(volatile uint32_t *)FLASH_APP_START;
//     app_reset = *(volatile uint32_t *)(FLASH_APP_START + 4);

//     /* ② 校验栈顶合法性 */
//     if ((app_stack & 0x2FFE0000) != 0x20000000) {
//         DBG_log("APP invalid, stack check fail\r\n");
//         return;
//     }

//     /* ③ 关全局中断 */
//     __disable_irq();

//     /* ④ 关 SysTick */
//     SysTick->CTRL = 0;
//     SysTick->LOAD = 0;
//     SysTick->VAL  = 0;

//     /* ⑤ 关所有外设中断 + 清挂起 */
//     for (uint8_t i = 0; i < 8; i++) {
//         NVIC->ICER[i] = 0xFFFFFFFF;
//         NVIC->ICPR[i] = 0xFFFFFFFF;
//     }

//     /* ⑥ 清 UART 句柄状态（必须在 HAL_DeInit 之前） */
//     huart3.gState   = HAL_UART_STATE_RESET;
//     huart3.RxState  = HAL_UART_STATE_RESET;

//     /* ⑦ 复位所有外设 */
//     HAL_DeInit();

//     /* ⑧ HAL_DeInit 内部重新开了 SysTick，再关一次 */
//     SysTick->CTRL = 0;
//     SysTick->LOAD = 0;
//     SysTick->VAL  = 0;

//     /* ⑨ 设 APP 向量表 + 刷新流水线 */
//     SCB->VTOR = FLASH_APP_START;
//     __DSB();
//     __ISB();

//     /* ⑩ 强制用 MSP，清 CONTROL 寄存器 */
//     __set_CONTROL(0);
//     __ISB();

//     /* ⑪ 设 MSP（只设 MSP，不设 PSP） */
//     __set_MSP(app_stack);

//     /* ⑫ 跳转 */
//     app_entry = (void (*)(void))app_reset;
//     app_entry();

//     while (1);
// }



