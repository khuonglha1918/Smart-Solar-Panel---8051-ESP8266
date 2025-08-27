#include "Lib_8051.h"
#include <intrins.h>
#include "main"

#if (FREQ_OSC == 12000000)
	void Delay (unsigned int TIME_DELAY)
	{
		unsigned int x, y;
		for (x = 0; x < TIME_DELAY; x++)
		{		
			for (y = 0; y < 123; y++);
		} 
	}
	void Delay_us (unsigned int TIME_DELAY)
	{
		while (TIME_DELAY--)
		{
			_nop_();
		}
	}

#elif (FREQ_OSC == 11059200)
	void Delay (unsigned int TIME_DELAY)
	{
		unsigned int x, y;
		for (x = 0; x < TIME_DELAY; x++)
		{		
			for (y = 0; y < 113; y++);
		} 
	}

#elif (FREQ_OSC == 8000000)
	void Delay (unsigned int TIME_DELAY)
	{
		unsigned int x, y;
		for (x = 0; x < TIME_DELAY; x++)
		{		
			for (y = 0; y < 218; y++);
		} 
	}

#elif (FREQ_OSC == 4000000)
	void Delay (unsigned int TIME_DELAY)
	{
		unsigned int x, y;
		for (x = 0; x < TIME_DELAY; x++)
		{		
			for (y = 0; y < 106; y++);
		} 
	}

#endif 
	