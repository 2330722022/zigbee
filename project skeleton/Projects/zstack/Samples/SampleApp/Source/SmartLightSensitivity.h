#ifndef SMART_LIGHT_SENSITIVITY_H
#define SMART_LIGHT_SENSITIVITY_H

#include "hal_types.h" // 确保包含基本类型

// 定义返回值


// 函数声明

/**
 * @brief 初始化光敏传感器
 */
void SmartLightSensitivity_Init(void);

/**
 * @brief 获取光敏传感器的ADC值
 * 
 * @return uint16 返回ADC值
 */
uint16 SmartLightSensitivity_GetAnalogVal(void);

/**
 * @brief 数据采集函数
 * 
 * @param buf 缓冲区用于存储结果字符串
 * @param buflen 缓冲区长度
 * @return uint8 返回操作状态码
 */
uint8 SmartLightSensitivity_GetVal(uint8 *buf, uint8 *buflen);

#endif // SMART_LIGHT_SENSITIVITY_H