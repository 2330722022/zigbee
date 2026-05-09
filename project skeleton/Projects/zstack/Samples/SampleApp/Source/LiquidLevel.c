#include "LiquidLevel.h"
#include "stdio.h"
#include "OnBoard.h"
#include "hal_adc.h" // 包含ADC头文件

void LiquidLevel_init(void) {
    // 配置P0.0为模拟输入
    P0SEL |= 0x01;  // P0.0设为功能引脚
    P0DIR &= ~0x01; // P0.0设为输入
    
    // ADC配置
    ADCCON1 = 0x30; // 12位模式
    ADCCON2 = 0x00; // 使用通道0 (P0.0)
}

void readLiquidLevel(char *buffer, uint8 *buflen) {
    uint16 adcValue;
    char adcStr[10];

    // 启动ADC转换
    adcValue = HalAdcRead(HAL_ADC_CHANNEL_0, HAL_ADC_RESOLUTION_12); // 读取ADC值
    
    // 将ADC值格式化为字符串
    sprintf(adcStr, "%u", adcValue);
    
    // 格式化输出 "LiquidLevel: 具体ADC值"
    *buflen = sprintf(buffer, "LiquidLevel: %s", adcStr);
}