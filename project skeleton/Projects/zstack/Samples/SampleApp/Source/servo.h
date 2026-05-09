#ifndef __SERVO_H__
#define __SERVO_H__

#include <ioCC2530.h>

typedef unsigned char uchar;
typedef unsigned int  uint;
typedef unsigned char  uint8_t;   // 8位无符号整数
typedef unsigned int   uint16_t;  // 16位无符号整数
void DelayMS(uint msec);
void servo(int angle);
void InitT1(void);

#endif
