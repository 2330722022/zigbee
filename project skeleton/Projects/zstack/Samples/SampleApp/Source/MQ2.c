#include "MQ2.h"
#include "ioCC2530.h"
#include "stdio.h"

#define MQ2_ADC_CHANNEL 6
#define MQ2_SENSOR_GET_OK 0
#define MQ2_SENSOR_GET_ERROR 1

// 初始化MQ2传感器
void MQ2_Init(void) {
    // 配置P0_6为ADC输入
    P0SEL |= (1 << MQ2_ADC_CHANNEL);  // P0_6作为外设功能（ADC）
    P0DIR &= ~(1 << MQ2_ADC_CHANNEL); // P0_6为输入
    ADCCON3 = (0x0E << 4) | MQ2_ADC_CHANNEL; // 参考电压AVDD5，12位分辨率，选择通道6
    ADCCON1 |= 0x30;  // 选择ADC的启动模式为手动
}

// 读取MQ2传感器的ADC值
uint16 MQ2_ReadADC(void) {
    uint8 low, high;
    uint16 timeout = 10000;

    // 配置ADC转换
    ADCCON3 = (0x00 << 4) | MQ2_ADC_CHANNEL; // VDD参考电压, 12位, 通道6
    ADCCON1 |= 0x40;  // 启动ADC转换

    // 等待ADC转换完成，最多等待timeout次
    while (!(ADCCON1 & 0x80) && timeout--) {
        // 等待完成
    }
    
    // 如果超时，返回错误值
    if (timeout == 0) {
        return 0xFFFF;  // 超时返回0xFFFF表示错误
    }

    // 读取ADC数据
    low = ADCL;  
    high = ADCH & 0x0F; // 只保留高4位

    // 组合并返回12位的ADC值
    return ((uint16)high << 8) | low;
}

// 获取MQ2传感器的读取值并格式化
uint8 MQ2_GetVal(uint8 *buf, uint8 *buflen) {
    uint16 adcValue;

    // 获取ADC值
    adcValue = MQ2_ReadADC();

    // 如果读取失败，返回错误信息
    if (adcValue == 0xFFFF) {
        *buflen = sprintf((char *)buf, "MQ2:Error");
        return MQ2_SENSOR_GET_ERROR;
    }   

    // 格式化并保存值到buf
    *buflen = sprintf((char *)buf, "mq2:%u", adcValue);
    return MQ2_SENSOR_GET_OK;
}