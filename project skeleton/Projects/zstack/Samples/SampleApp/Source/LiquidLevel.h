#ifndef LIQUIDLEVEL_H
#define LIQUIDLEVEL_H
#include "OnBoard.h"
#include "ioCC2530.h"

void LiquidLevel_init(void);
void readLiquidLevel(char *buffer, uint8 *buflen);

#endif // SENSOR_H

