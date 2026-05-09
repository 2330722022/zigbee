#ifndef MQ2_H
#define MQ2_H

#include "hal_types.h"  // 确保 hal_types.h 中已定义 uint16 和 uint8

// 定义 MQ2 传感器的 ADC 通道
#define MQ2_ADC_CHANNEL 6  // A0 连接到 P0_6（ADC 通道 6）

// 返回值定义
#define MQ2_SENSOR_GET_OK     0  // 读取成功
#define MQ2_SENSOR_GET_ERROR  1  // 读取失败

#ifdef __cplusplus
extern "C" {
#endif

// 初始化 MQ2 传感器，配置 ADC 相关参数
void MQ2_Init(void);

// 读取 MQ2 传感器的 ADC 值
// 返回 12 位 ADC 采样值（0-4095）
uint16 MQ2_ReadADC(void);

// 获取 MQ2 数据并格式化
// 参数: buf - 存放格式化后的数据; buflen - 存放字符串长度
// 返回: MQ2_SENSOR_GET_OK（成功）或 MQ2_SENSOR_GET_ERROR（失败）
uint8 MQ2_GetVal(uint8 *buf, uint8 *buflen);

#ifdef __cplusplus
}
#endif

#endif // MQ2_H