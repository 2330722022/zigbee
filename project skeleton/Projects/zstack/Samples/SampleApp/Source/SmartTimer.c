#include "osal.h"
#include "SmartTimer.h"
#include "OnBoard.h"

#define TIMER_INIT_NO       0x0
#define TIMER_INIT_OK       0x1
uint16   TimerCount  ;       //微秒计数值
uint16   SensorCount = 1 ;          //计数阈值
uint8    TimerInitFlag = TIMER_INIT_NO ;  //timer初始化标志
SmartTimerCB_t  SmartTimerCB = NULL;           //timer回调函数



static void SmartTimer_Init(void)
{
  T3CTL = 0xEA;
  T3CCTL0 |= 0x1<<2;
  T3CC0 = 249;   //每毫秒中断一次
  T3IE = 1;
  T3CTL |= 0x1<<4;
}

void SmartTimer_Start(uint16 TimerPeriosMs,SmartTimerCB_t TimerCB)
{
  SmartTimerCB = TimerCB;
  SensorCount = TimerPeriosMs;
  if(TimerInitFlag == TIMER_INIT_NO)
  {
    SmartTimer_Init();
    TimerInitFlag = TIMER_INIT_OK;
  }
}


HAL_ISR_FUNCTION( SetTimerIsr, T3_VECTOR )
{
  if(TimerCount == SensorCount)
  {
    if(SmartTimerCB)
    {
      SmartTimerCB();
    }
    TimerCount = 0;
  }
  TimerCount++;
}

void Delay_us(uint16 us) //1 us延时
{
    MicroWait(us);   
}

void Delay_10us(void) //10 us延时
{
  MicroWait(10);   
}

void Delay_ms(uint16 Time)//n ms延时
{
  unsigned char i;
  while(Time--)
  {
    for(i=0;i<100;i++)
     Delay_10us();
  }
}

