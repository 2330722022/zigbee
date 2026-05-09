#ifndef __DNUI_SAMPLEAPP_H__
#define __DNUI_SAMPLEAPP_H__//条件编译

#define DNUI_SAMPLEAPP_ENDDEVICE_PERIODIC_MSG_EVT      0x1//定时器事件

#define DNUI_SAMPLEAPP_ENDPOINT                  30//端点号

#define DNUI_SAMPLEAPP_PROFILE_ID                0x0F09
#define DNUI_SAMPLEAPP_DEVICE_ID                 0x0
#define DNUI_SAMPLEAPP_DEVICE_VER                0x0//简单描述的信息

#define DNUI_SAMPLEAPP_CLUSTER_NUM                    1
#define DNUI_SAMPLEAPP_DATATEST_CLUSTER_ID           0x1//簇ID和簇数目



void DNUI_SampleApp_Init( uint8 task_id );//定义初始化函数和事件处理函数
uint16 DNUI_SampleApp_ProcessEvent( uint8 task_id, uint16 events );

#endif