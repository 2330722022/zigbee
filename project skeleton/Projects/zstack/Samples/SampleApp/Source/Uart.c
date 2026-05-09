#include <ioCC2530.h>
#include <string.h>
#define uint unsigned int
#define uchar unsigned char
//定义控制LED灯的端口
#define LED1 P1_0    //定义LED1为P10口控制
#define LED2 P1_1    //定义LED1为P11口控制
//函数声明
void Delayms(uint xms);    //延时函数
void InitLed(void);        //初始化P1口
void InitUart(void);           //初始化串口
void Uart_Send_String(char *Data,int len);
char Rxdata[50];
uchar RXTXflag = 1; 
char temp; 
uchar  datanumber = 0;

void Delayms(uint xms)   
{
  uint i,j;
  for(i=xms;i>0;i--)
    for(j=587;j>0;j--);
}  

void InitLed(void)
{
  P1DIR |= 0x03; //P10、P11定义为输出
  LED1 = 0;     //关LED1
  LED2 = 0;     //关LD2
}
 
void InitUart(void)
{
    CLKCONCMD &= ~0x40;      // 设置系统时钟源为 32MHZ晶振
    while(CLKCONSTA & 0x40);    // 等待晶振稳定 
    CLKCONCMD &= ~0x47;      // 设置系统主时钟频率为 32MHZ
    SLEEPCMD|=0x04;        //关闭不用的RC振荡器
     
    PERCFG = 0x00;           //使用串口1的备用位置1 P0口 
    P0SEL  = 0x3c;           //P0_2,P0_3,P0_4,P0_5用作串口,第二功能 
    P2DIR &= ~0XC0;         //P0优先作为UART0 ，优先级
     
    U0CSR |= 0x80;           //UART 方式 
    U0GCR |= 8;              //U0GCR与U0BAUD配合     
    U0BAUD = 216;            //波特率设为9600
    UTX0IF = 1;              //UART0 TX 中断标志初始置位1  （收发时候）
    U0CSR |= 0X40;           //允许接收 
    IEN0 |= 0x84;             //开总中断，接收中断    
}

void Uart_Send_String(char *Data,int len) 
{ 
    int j; 
    for(j=0;j<len;j++) 
    { 
        U0DBUF = *Data++; 
        while(UTX0IF == 0);      //发送完成标志位
        UTX0IF = 0;    //UART0 TX中断标志清0
    } 
}
