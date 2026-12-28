/* soft_timer.c/h  3.0 */
  /* USER CODE BEGIN WHILE */


#include "SoftTimer.h"
#include "stdio.h"
// #include "stm32f4xx_hal.h"

#include "usart.h"
static volatile uint32_t tickCnt = 0;   	//Èí¼þ¶¨Ê±Æ÷Ê±ÖÓ½ÚÅÄ

static softTimer timer[TIMER_NUM];        //Èí¼þ¶¨Ê±Æ÷Êý×é

/*****************************************************
* function: ¸üÐÂÊ±ÖÓ½ÚÅÄ
* param:    
* return:   
* note:     ÐèÔÚ¶¨Ê±Æ÷ÖÐ¶ÏÄÚÖ´ÐÐ
******************************************************/
void tickCnt_Update(void)
{

	tickCnt++;



}

/*****************************************************
* function: »ñÈ¡Ê±ÖÓ½ÚÅÄ
* param:    
* return:   Ê±ÖÓ½ÚÅÄ
* note:     
******************************************************/
uint32_t tickCnt_Get(void)
{
  return tickCnt;
}

/*****************************************************
* function: Èí¼þ¶¨Ê±Æ÷³õÊ¼»¯
* param:    
* return:   
* note:     
******************************************************/
void softTimer_Init(void)
{
	uint16_t i;
	
	for(i=0; i<TIMER_NUM; i++) {
		timer[i].state = SOFT_TIMER_STOPPED;
		timer[i].mode = MODE_ONE_SHOT;
		timer[i].match = 0;
		timer[i].period = 0;
		timer[i].cb = NULL;
		timer[i].argv = NULL;
		timer[i].argc = 0;
	}
}

/*****************************************************
* function: »ñÈ¡Èí¼þ¶¨Ê±Æ÷×´Ì¬
* param:    Èí¼þ¶¨Ê±Æ÷ID
* return:   ¶¨Ê±Æ÷×´Ì¬
* note:     
******************************************************/
uint8_t softTimer_GetState(uint16_t id)
{
	return timer[id].state;
}

/*****************************************************
* function: Æô¶¯Èí¼þ¶¨Ê±Æ÷
* param1:   Èí¼þ¶¨Ê±Æ÷ID
* param2:   ¶¨Ê±Æ÷Ä£Ê½
* param3:   ÑÓÊ±Ê±¼ä(¶ÔÖÜÆÚ¶¨Ê±Æ÷£¬ÒàÊÇÖÜÆÚÊ±¼ä)£¬µ¥Î»TIME_BASE_MS
* param4:   »Øµ÷º¯ÊýÖ¸Õë
* param5:   »Øµ÷º¯Êý²ÎÊý£º²ÎÊýÖ¸Õë
* param6:   »Øµ÷º¯Êý²ÎÊý£º²ÎÊý³¤¶È
* return:   
* note:     
******************************************************/
void softTimer_Start(uint16_t id, tmrMode mode, uint32_t delay, callback *cb, void *argv, uint16_t argc)
{
	assert_param(id < TIMER_NUM);
	assert_param(mode == MODE_ONE_SHOT || mode == MODE_PERIODIC);
	
	timer[id].match = tickCnt_Get() + delay;
	timer[id].period = delay;
	timer[id].state = SOFT_TIMER_RUNNING;
	timer[id].mode = mode;
	timer[id].cb = cb;
	timer[id].argv = argv;
	timer[id].argc = argc;
}

/*****************************************************
* function: Í£Ö¹Èí¼þ¶¨Ê±Æ÷
* param:    Èí¼þ¶¨Ê±Æ÷ID
* return:   
* note:     
******************************************************/
void softTimer_Stop(uint16_t id)
{
	assert_param(id < TIMER_NUM);
	timer[id].state = SOFT_TIMER_STOPPED;
}

/*****************************************************
* function: ¸üÐÂÈí¼þ¶¨Ê±Æ÷×´Ì¬
* param:    
* return:   
* note:     
******************************************************/
extern size_t strlen(const char *);

void softTimer_Update(void)
{
	uint16_t i=0;
	for(i=0; i<TIMER_NUM; i++) 
    {                            
	  switch (timer[i].state) 
      {
            case SOFT_TIMER_STOPPED:
                                        // HAL_UART_Transmit(&huart2, "SOFT_TIMER_STOPPED\r\n", strlen("SOFT_TIMER_STOPPED\r\n"), 100);
			    break;
		
            case SOFT_TIMER_RUNNING:
                                        // HAL_UART_Transmit(&huart2, "SOFT_TIMER_RUNNING\r\n", strlen("SOFT_TIMER_RUNNING\r\n"), 100);
                if(timer[i].match <= tickCnt_Get()) {
                    timer[i].state = SOFT_TIMER_TIMEOUT;
                    timer[i].cb(timer[i].argv, timer[i].argc);       //Ö´ÐÐ»Øµ÷º¯Êý
                    }
                break;
			
            case SOFT_TIMER_TIMEOUT:
                                                // HAL_UART_Transmit(&huart2, "SOFT_TIMER_TIMEOUT\r\n", strlen("SOFT_TIMER_TIMEOUT\r\n"), 100);
                    if(timer[i].mode == MODE_ONE_SHOT) {
                        timer[i].state = SOFT_TIMER_STOPPED;
                        } else {
                                timer[i].match = tickCnt_Get() + timer[i].period;
                                timer[i].state = SOFT_TIMER_RUNNING;
                            }
                break;
		
		  default:
              HAL_UART_Transmit(&huart3, "ERROR\r\n", strlen("ERROR\r\n"), 100);
			  break;
	  }
  }

}

    /* USER CODE END WHILE */