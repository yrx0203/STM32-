#include "test.h"
#include "usart.h"
#include "stdint.h"
#include "string.h"
#include "usart.h"




void usart3_send_string_test(void)
{
    char test_string[] = "Hello, USART3!\r\n";
    HAL_UART_Transmit(&huart3, (uint8_t*)test_string, strlen(test_string), HAL_MAX_DELAY); 
    HAL_Delay(1000);
}


//串口3回显测试

void usart3_receive_and_echo_test(void)
{
    if(rec3_end_flag)  //判断是否接收到1帧数据
    {
        Usart3_Handle();  //前往数据处理函数处理接收到的数据。
    }		



}

void TASK0_SEND_String_1S(void)
{

   DMA_Usart3_Send("12345\r\n", 7);  //将接收到的数据回发给发送端



}