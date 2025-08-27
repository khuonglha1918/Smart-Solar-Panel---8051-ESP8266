#include "TIMER.h"
#include <reg52.h>


void Timer0_init()
{
  TMOD = 0x01;        /* Timer0 mode1 */
  TH0 = 0x4C;     /* 50ms timer value */
  TL0 = 0x00;      
  TR0 = 1;            /* Start timer0 */
}

