#include "buzzer.h"
#include "iocc2530.h"
void BuzzerInit(void)
{
  P0SEL &=0xFD;
  P0DIR |=0x02;
}
void SetBuzzer(void)
{
  P0 &=0xFD;
}
void ResetBuzzer(void)
{
  P0 |=0x02;
}