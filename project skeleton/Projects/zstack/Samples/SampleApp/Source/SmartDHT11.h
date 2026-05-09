#ifndef __SmartDHT11_H__
#define __SmartDHT11_H__
#include "iocc2530.h"
extern unsigned char temperature,humidity;
extern int Start_DHT11(void);
void DATA_IO_output_Cfg(void);
unsigned char Read_Byte(void);
void DATA_IO_input_Cfg(void);
#endif
