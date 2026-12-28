#include "CAN_APP.h"
#include "can.h"
#include "usart.h"





void CAN_tx_test(void)
{
    // uint8_t can_tx[8] = {0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08};
    //     HAL_UART_Transmit(&huart3,"CAN_TX_TEST\r\n",8,100);
    // CAN_send_test();
        HAL_UART_Transmit(&huart3,"CAN_TX_TEST\r\n",8,100);

}