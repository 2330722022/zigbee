#include "OnBoard.h"
#include "osal.h"
#include "SmartLightSensitivity.h"
#include "SmartTimer.h"
#include "stdio.h"
#include "hal_adc.h" // 包含ADC头文件

typedef unsigned int uint;
typedef unsigned char uchar;

#define LIGHT P0_0 // 光敏引脚

void LightInit();
uchar LightScan();

// 初始化光敏传感器
void SmartLightSensitivity_Init() {
    P0DIR &= ~(1 << 0); // 设置 P0_0 为输入
    P0INP &= ~(1 << 0); // 打开 P0_0 的上拉电阻
    HalAdcSetReference(HAL_ADC_REF_AVDD); // 设置ADC参考电压
    HalAdcInit(); // 初始化ADC
}

// 获取光敏传感器的ADC值
uint16 SmartLightSensitivity_GetAnalogVal() {
    uint16 adcValue;
    adcValue = HalAdcRead(HAL_ADC_CHANNEL_0, HAL_ADC_RESOLUTION_10); // 读取ADC值
    return adcValue;
}

// 数据采集函数
uint8 SmartLightSensitivity_GetVal(uint8 *buf, uint8 *buflen) {
    uint16 adcValue;
    char adcStr[10];
    adcValue = SmartLightSensitivity_GetAnalogVal(); // 获取ADC值
    
    // 将ADC值格式化为字符串
    sprintf(adcStr, "%u", adcValue);
    
    // 格式化输出 "light: 具体ADC值"
    *buflen = sprintf((char *)buf, "light: %s", adcStr);
    
    return SMART_SENSOR_GET_OK;
}