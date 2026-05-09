#include "iocc2530.h"
#include "AF.h"
#include "DNUI_SampleApp.h"
#include "OnBoard.h"
#include "string.h"
#include "hal_uart.h"
#include "OSAL.h"
#include "ZGlobals.h"
#include "aps_groups.h"
#include "ZDApp.h"
#include "OnBoard.h"
/* HAL */
#include "hal_lcd.h"
#include "hal_led.h"
#include "hal_key.h"
#include "stdio.h"
#include "SmartDHT11.h"
#include "SmartUltra.h"
#include "SmartLightSensitivity.h"
#include "MQ2.h"
#include "servo.h"
#define BUFFER_SIZE 50
#define DATA_LENGTH 88
#define HR_INDEX 65
#define SPO2_INDEX 66

cId_t DNUI_SampleApp_ClusterIDS[DNUI_SAMPLEAPP_CLUSTER_NUM] = 
{
  DNUI_SAMPLEAPP_DATATEST_CLUSTER_ID
};
SimpleDescriptionFormat_t  DNUI_Sample_SimpleDesc = 
{
  DNUI_SAMPLEAPP_ENDPOINT,
  DNUI_SAMPLEAPP_PROFILE_ID,
  DNUI_SAMPLEAPP_DEVICE_ID,
  DNUI_SAMPLEAPP_DEVICE_VER,
  0,
  DNUI_SAMPLEAPP_CLUSTER_NUM,
  (cId_t*)DNUI_SampleApp_ClusterIDS,
  DNUI_SAMPLEAPP_CLUSTER_NUM,
  (cId_t*)DNUI_SampleApp_ClusterIDS
};

uint8 DNUI_SampleAppTaskID;
devStates_t DNUI_SampleApp_NwkState;  //保存网络状态
uint8 DNUI_SampleApp_TransID;            //保存消息ID
afAddrType_t Broadcast_Addr,Coor_Addr;  //下行数据地址
endPointDesc_t DNUI_SampleApp_epDesc;     //端点描述符
uint8 len,buf[10],ret;
uint8 DHT11DataBuf[32];  // 预留足够的缓冲区
uint8 DHT11BufLen = 0;
uint8 cmd = 0x8A;
uint8 dataReceivedFlag = 0; 
uint8 hr = 0;
uint8 spo2 = 0;
char buffer[BUFFER_SIZE];
void UARTRx(uint8 port, uint8 event);
void DNUI_SampleApp_Init( uint8 task_id );//初始化函数
void UARTRx_Health(uint8 port, uint8 event);
uint16 DNUI_SampleApp_ProcessEvent( uint8 task_id, uint16 events );//事件处理函数
void DNUI_SampleApp_Init( uint8 task_id )
{
  //--start--给三个重要的变量赋初值---不需要修改
  DNUI_SampleAppTaskID = task_id;
  DNUI_SampleApp_NwkState = DEV_INIT;
  DNUI_SampleApp_TransID = 0;  
  //--end--给三个重要的变量赋初值---不需要修改
  
  //--start--构造端点描述符，并注册端点--需要修改
  DNUI_SampleApp_epDesc.endPoint = DNUI_SAMPLEAPP_ENDPOINT;   
  DNUI_SampleApp_epDesc.task_id = &DNUI_SampleAppTaskID;
  DNUI_SampleApp_epDesc.latencyReq = noLatencyReqs;
  DNUI_SampleApp_epDesc.simpleDesc = (SimpleDescriptionFormat_t*)&DNUI_Sample_SimpleDesc;
  afRegister(&DNUI_SampleApp_epDesc); 
  //--end--构造端点描述符，并注册端点--需要修改
  Broadcast_Addr.addrMode = (afAddrMode_t)AddrBroadcast;
  Broadcast_Addr.endPoint = DNUI_SAMPLEAPP_ENDPOINT;
  Broadcast_Addr.addr.shortAddr = NWK_BROADCAST_SHORTADDR_DEVALL; // 广播地址
  //--start--做应用相关的初始化工作--需要根据应用进行添加
  Coor_Addr.addrMode = (afAddrMode_t) Addr16Bit;
  Coor_Addr.endPoint = DNUI_SAMPLEAPP_ENDPOINT;
  Coor_Addr.addr.shortAddr = 0xFFFF;// 定义协调器的短地址  
  UartInit(UARTRx);
  //Start_DHT11();
  //InitT1();
  //MQ2_Init();
}


uint16 DNUI_SampleApp_ProcessEvent( uint8 task_id, uint16 events )
{
  afIncomingMSGPacket_t *MSGpkt;  
  
  if ( events & SYS_EVENT_MSG )
  {
    MSGpkt = (afIncomingMSGPacket_t *)osal_msg_receive( task_id );
    while ( MSGpkt )
    {
      switch ( MSGpkt->hdr.event )
      {
      case AF_INCOMING_MSG_CMD:
        HalLedSet(HAL_LED_1, HAL_LED_MODE_TOGGLE);
        if(DNUI_SampleApp_NwkState == DEV_ZB_COORD)
        { 
           if (MSGpkt->cmd.Data[0] == 0xA1 || MSGpkt->cmd.Data[0] == 0xA2 || MSGpkt->cmd.Data[0] == 0xA3)
          {
            // 发送剩下的数据
            uint8 remainingDataLength = MSGpkt->cmd.DataLength - 1;
            uint8 *remainingData = &MSGpkt->cmd.Data[1];
            HalUARTWrite(0, remainingData, remainingDataLength);
            if(MSGpkt->cmd.Data[0] == 0xA1 || MSGpkt->cmd.Data[0] == 0xA3)
            {
              HalUARTWrite(0,",", 1);
            }
            else{
            HalUARTWrite(0, "\r\n", 2);
            }
          }
        }
        else if(DNUI_SampleApp_NwkState == DEV_END_DEVICE)
        {//--start--终端设备接收数据的处理逻辑  
          // 调试输出，检查接收到的数据                 
          uint8 speed = MSGpkt->cmd.Data[0];  // 假设命令的第一个字节控制舵机
          // 控制舵机
          if(speed ==0x31){
            servo(180);}
          else if(speed==0x30){
            servo(0);}
          else if(speed==0x32){
            servo(90);}
        
        }
          
          //--end--终端设备接收数据的处理逻辑          
        else if(DNUI_SampleApp_NwkState == DEV_ROUTER)
        {
          //--start--路由器接收数据的处理逻辑  
          
          //--end--路由器接收数据的处理逻辑          
        }
        break;
      case ZDO_STATE_CHANGE:
        DNUI_SampleApp_NwkState = (devStates_t)(MSGpkt->hdr.status);  // 更新状态
        HalUARTWrite(HAL_UART_PORT_0, "Updated Network State: ", 22);
        // 转换状态为字符串
        char state_str[16];
        sprintf(state_str, "%d", (uint8)DNUI_SampleApp_NwkState);
        HalUARTWrite(HAL_UART_PORT_0, (uint8 *)state_str, strlen(state_str));
        HalUARTWrite(HAL_UART_PORT_0, (uint8 *)"\r\n", 2);
        if(DNUI_SampleApp_NwkState == DEV_END_DEVICE)
        {//--start--终端设备接收数据的处理逻辑
         HalUARTWrite(0, &cmd, 1);
         osal_start_timerEx(task_id,DNUI_SAMPLEAPP_ENDDEVICE_PERIODIC_MSG_EVT,5000);
         HalLedSet(HAL_LED_1,HAL_LED_MODE_ON);
        }
        break;
      default:
        break;
      }      
      osal_msg_deallocate( (uint8 *)MSGpkt );      
      MSGpkt = (afIncomingMSGPacket_t *)osal_msg_receive( DNUI_SampleAppTaskID);
    }   
    return (events ^ SYS_EVENT_MSG);
  } 
  if ( events & DNUI_SAMPLEAPP_ENDDEVICE_PERIODIC_MSG_EVT )
  {
     if(dataReceivedFlag == 1){
    uint8 hrData = hr;       // 心率数据
    uint8 spo2Data = spo2;   // 血氧数据

    // 创建一个缓冲区：1字节头 + 格式化字符串最大长度
    char healthDataStr[51];  // 50 + 1（预留前缀0xA3）

    // 格式化数据为 "hr=xx,spo2=xx"
    sprintf(&healthDataStr[1], "hr=%d,spo2=%d", hrData, spo2Data);

    // 添加起始标志位
    healthDataStr[0] = 0xA3;

    // 通过 Zigbee 发送格式化后的心率和血氧数据
    AF_DataRequest(&Coor_Addr,
                   &DNUI_SampleApp_epDesc,
                   DNUI_SAMPLEAPP_DATATEST_CLUSTER_ID,
                   strlen(&healthDataStr[1]) + 1,  // 总长度 = 字符串长度 + 头字节
                   (uint8 *)healthDataStr,
                   &DNUI_SampleApp_TransID,
                   AF_DISCV_ROUTE,
                   AF_DEFAULT_RADIUS);
     }
    //DHT11
    if(Start_DHT11()) { // Start_DHT11成功返回1
    // 格式化要发送的数据
    DHT11BufLen = sprintf((char *)DHT11DataBuf, "%ctem:%d, hum:%d", 0xA1, temperature, humidity);
  
    // 通过 Zigbee 发送数据
    AF_DataRequest(&Coor_Addr,
                   &DNUI_SampleApp_epDesc,
                   DNUI_SAMPLEAPP_DATATEST_CLUSTER_ID,
                   DHT11BufLen,
                   DHT11DataBuf,
                   &DNUI_SampleApp_TransID,
                   AF_DISCV_ROUTE,
                   AF_DEFAULT_RADIUS);
  } else {
    // 读取数据失败，进行错误处理
    HalUARTWrite(0, "DHT11读取失败\r\n", 17);
  }
     uint8 dataA1 = 0xa2;
     ret=MQ2_GetVal(buffer, &len);
     uint8 combinedData[BUFFER_SIZE + 1];  // 额外空间用于存放0xA2
     combinedData[0] = dataA1;  // 将0xA2放到数据的开头
     memcpy(&combinedData[1], buffer, len);  // 将MQ2数据拷贝到后面
     AF_DataRequest(&Coor_Addr,
                   &DNUI_SampleApp_epDesc,
                   DNUI_SAMPLEAPP_DATATEST_CLUSTER_ID,
                   len+1,
                   combinedData,
                   &DNUI_SampleApp_TransID,
                   AF_DISCV_ROUTE,
                   AF_DEFAULT_RADIUS);
    
    osal_start_timerEx(task_id,DNUI_SAMPLEAPP_ENDDEVICE_PERIODIC_MSG_EVT,5000);
    return (events ^ DNUI_SAMPLEAPP_ENDDEVICE_PERIODIC_MSG_EVT);
  }
  return 0;
}
void UARTRx(uint8 port,uint8 event)
{
  uint8 msg[20], len = 0, finish = 0;
  osal_memset(msg, 0, 20);
  for(len=0; len<20; ++len)
  {
    if (HalUARTRead(0, &msg[len], 1) > 0)
    {
      if (msg[len] == '\r' || msg[len] == '\n')
      {
        finish = 1;
        break;
      }
    }
    else
    {
      break; // 没有数据可读，退出
    }
  }

  if (len > 0)
  {
    HalUARTWrite(HAL_UART_PORT_0, "Sending Data: ", 14);
    HalUARTWrite(HAL_UART_PORT_0, msg, len);
    HalUARTWrite(HAL_UART_PORT_0, "\r\n", 2);
    uint8 sendStatus = AF_DataRequest(&Broadcast_Addr,
                                      &DNUI_SampleApp_epDesc,
                                      DNUI_SAMPLEAPP_DATATEST_CLUSTER_ID,
                                      len,
                                      msg,
                                      &DNUI_SampleApp_TransID,
                                      AF_DISCV_ROUTE,
                                      AF_DEFAULT_RADIUS); 
    if (sendStatus == ZSuccess)
    {
      HalUARTWrite(HAL_UART_PORT_0, "Send Success\r\n", 13);
    }
    else
    {
      HalUARTWrite(HAL_UART_PORT_0, "Send Fail\r\n", 11);
    }
   }
}

/*
void UARTRx_Health(uint8 port, uint8 event)
{
  static uint8 recvBuf[88];  // 接收缓冲区
  static uint8 len = 0;      // 当前接收字节数
  static uint8 startFlag = 0;  // 起始字节标志

  uint8 byte;
  if (HalUARTRead(port, &byte, 1) > 0)
  {
    if (startFlag == 0)
    {
      if (byte == 0xFF)
      {
        startFlag = 1;
        recvBuf[0] = byte;
        len = 1;
      }
    }
    else
    {
      recvBuf[len++] = byte;

      if (len >= 88)
      {
        // 数据接收完成，开始处理
        hr = recvBuf[65];
        spo2 = recvBuf[66];
        dataReceivedFlag = 1;
        // 复位接收状态
        len = 0;
        startFlag = 0;
      }
    }
  }
}*/