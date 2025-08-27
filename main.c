#include "Lib_8051.h"
#include "LCD_1602.h"
//#include "TIMER.h"
#include "UART.h"
#include "main.h"
#include <stdio.h>

sbit Servo_1 = P2^0;
sbit Servo_2 = P3^3;

/*ADC pinout*/
//sbit ADC_CLK = P3^4;
sbit ADC_A0 = P3^5;
sbit ADC_A1 = P3^6;
sbit ADC_A2 = P3^7;

sbit ADC_OE = P2^4;
sbit ADC_EOC = P2^3;
sbit ADC_Start = P2^2;
sbit ADC_ALE = P2^1;

sbit test = P2^7;
#define ADC_Out P1

//#define PWM_Period 0xC350
#define PWM_Period 0xB7FE

int Invalue_ADC;
char string[16];

unsigned int max_average = 1;

float position_servo_1;
float position_servo_2;
unsigned int value_voltage_LDR_1, value_voltage_LDR_2, value_voltage_LDR_3, value_voltage_LDR_4;
unsigned int value_voltage_max_LDR_1, value_voltage_max_LDR_2, value_voltage_max_LDR_3, value_voltage_max_LDR_4;

unsigned int ON_Period, OFF_Period, DutyCycle;
int Servo_1_On = 0;
int Servo_2_On = 0;

void Timer0_delay_50ms()
{
	TMOD = 0x01;
	TH0 = 0x3C;     /* 50ms timer value */
	TL0 = 0xAF;
	TR0 = 1;
	while(TF0 == 0);
	TR0 = 0;			/* Stop timer0 */
	TF0 = 0;
}

void delay_timer0_500ms()
{
	unsigned int i;
	for(i = 0; i < 10; i++)
	{
		Timer0_delay_50ms();
	}
}

void Timer0_PWM_20ms()
{
	TMOD = 0x01;  /* Timer0 mode1 */
	TH0 = (PWM_Period >> 8);/* 20ms timer value */
	TL0 = PWM_Period;
	TF0 = 0;
	TR0 = 1;  /* Start timer0 */
}

void PWM_20ms() interrupt 1
{
	TF0 = 0;
	if (Servo_1_On) Servo_1 = !Servo_1;
	if (Servo_2_On) Servo_2 = !Servo_2;
//	Servo_2 = !Servo_2;
	if(Servo_1 || Servo_2)
	{
		TH0 = (ON_Period >> 8);
		TL0 = ON_Period;
	} 
	else
	{
		TH0 = (OFF_Period >> 8);
		TL0 = OFF_Period;
	} 
}

void Set_DutyCycle(float duty_cycle)
{
//	unsigned int period = 65535 - PWM_Period;
	float period = 65535 - PWM_Period;
	ON_Period = ((period/100.0) * duty_cycle);
	OFF_Period = (period - ON_Period); 
	ON_Period = 65535 - ON_Period; 
	OFF_Period = 65535 - OFF_Period;
}

void ADC_Init()
{
	ADC_Start = 0;
	ADC_ALE = 0;
	ADC_OE = 0;
}

unsigned int ADC_Read(unsigned int channel)
{
	unsigned int value;
	ADC_A0 = channel & 0x01;
	ADC_A1 = (channel >> 1) & 0x01;
	ADC_A2 = (channel >> 2) & 0x01;
	
	ADC_ALE = 1;
	ADC_Start = 1;
	
	ADC_ALE = 0;
	ADC_Start = 0;
	
	while(ADC_EOC);
	while(!ADC_EOC);
	
	ADC_OE = 1;
	value = ADC_Out;
	ADC_OE = 0; 
	return value;
}

void Transfer_voltage(unsigned int value_adc, unsigned int channel)
{
	unsigned int value_voltage;
	value_voltage = value_adc * 19;
	if(channel == 0) value_voltage_LDR_1 = value_voltage;
	if(channel == 1) value_voltage_LDR_2 = value_voltage;
	if(channel == 2) value_voltage_LDR_3 = value_voltage;
	if(channel == 3) value_voltage_LDR_4 = value_voltage;
	
}

void ADC_LDR()
{
	unsigned int i;
	for(i = 0; i<=3; i++)
	{
		Invalue_ADC = ADC_Read(i);
		Transfer_voltage(Invalue_ADC, i);
		//Delay(20);
	}
}

void Test_LDR_Servo_1()
{
	ADC_LDR();
	if (value_voltage_LDR_1 < max_average || value_voltage_LDR_2 < max_average)
	{
		Servo_1_On = 1;
		while (position_servo_1 <= 12.5)
		{
			ADC_LDR();
			if (value_voltage_LDR_1 >= max_average || value_voltage_LDR_2 >= max_average) 
			{
				Servo_1_On = 0;
				break;
			}
			position_servo_1 += 0.25;
			Set_DutyCycle(position_servo_1);
			Delay(50);
		}
	}
	
	if (value_voltage_LDR_3 < max_average || value_voltage_LDR_4 < max_average)
	{
		Servo_1_On = 1;
		while (position_servo_1 >= 2) 
		{
			ADC_LDR();
			if (value_voltage_LDR_3 >= max_average || value_voltage_LDR_4 >= max_average) 
			{
				Servo_1_On = 0;
				break;
			}
			position_servo_1 -= 0.25;
			Set_DutyCycle(position_servo_1);
			Delay(50);
		}
	}
	Servo_1_On = 0;
}

void Test_LDR_Servo_2()
{
	ADC_LDR();
	if (value_voltage_LDR_1 < max_average || value_voltage_LDR_3 < max_average)
	{
		Servo_2_On = 1;
		while (position_servo_2 <= 14)
		{
			ADC_LDR();
			if (value_voltage_LDR_1 >= max_average || value_voltage_LDR_3 >= max_average) 
			{
				Servo_2_On = 0;
				break;
			}
			position_servo_2 += 0.25;
			Set_DutyCycle(position_servo_2);
			Delay(50);
		}
	}
	
	if (value_voltage_LDR_2 < max_average || value_voltage_LDR_4 < max_average)
	{
		Servo_2_On = 1;
		while (position_servo_2 >= 6) 
		{
			ADC_LDR();
			if (value_voltage_LDR_2 >= max_average || value_voltage_LDR_4 >= max_average) 
			{
				Servo_2_On = 0;
				break;
			}
			position_servo_2 -= 0.25;
			Set_DutyCycle(position_servo_2);
			Delay(50);
		}
	}
	Servo_2_On = 0;
}

void GetMax()
{
	float i;
	unsigned int j;

	Servo_2_On = 1;
	for (i = 5; i<=14; i+=0.5)
	{
		Set_DutyCycle(i);
		Delay(100);
		for (j = 0; j<=3; j++)
		{
			Invalue_ADC = ADC_Read(j);
			Transfer_voltage(Invalue_ADC, j);
			if (value_voltage_LDR_1 >= value_voltage_max_LDR_1) value_voltage_max_LDR_1 = value_voltage_LDR_1;
			if (value_voltage_LDR_2 >= value_voltage_max_LDR_2) value_voltage_max_LDR_2 = value_voltage_LDR_2;
			if (value_voltage_LDR_3 >= value_voltage_max_LDR_3) value_voltage_max_LDR_3 = value_voltage_LDR_3;
			if (value_voltage_LDR_4 >= value_voltage_max_LDR_4) value_voltage_max_LDR_4 = value_voltage_LDR_4;
		}
	}
	Set_DutyCycle(5);
	Delay(500);
	max_average = (value_voltage_max_LDR_1 + value_voltage_max_LDR_2 + value_voltage_max_LDR_3 + value_voltage_max_LDR_4)/4;
	max_average = max_average/2;

	LCD_Command (0x01); 
	sprintf(string, "max:%d", max_average);
	LCD_String_xy(0, 4, string);
	Delay(2000); 
	ADC_LDR();
	LCD_Command (0x01); 

	sprintf(string, "L1:%d L2:%d", value_voltage_LDR_1, value_voltage_LDR_2);
	LCD_String_xy(0, 0, string);

	sprintf(string, "L3:%d L4:%d", value_voltage_LDR_3, value_voltage_LDR_4);
	LCD_String_xy(1, 0, string);

	Servo_2_On = 0;
}


void Test_Servo()
{
	float i;
	
	Servo_1_On = 1;

	for (i = 2; i<=14; i+=0.1)
	{
		Set_DutyCycle(i);
		Delay(20);
	}
}

int main()
{
	position_servo_1 = 2; 
	EA  = 1;            
	ET0 = 1;         		
	
	Uart_Init();
	ADC_Init();
	
	LCD_Init();
	LCD_Command (0xC0);	
	LCD_String_xy(0, 1, "Hello Group 2");
	LCD_String_xy(1, 2, "Project HK1");

	Timer0_PWM_20ms();
	Servo_1_On = 1;
	Set_DutyCycle(position_servo_1);
	Delay(500);
	Servo_1_On = 0;
	GetMax();  

	while(1)
	{
		Test_LDR_Servo_1(); 
		Test_LDR_Servo_2();

		ADC_LDR();  
		sprintf(string, "L1:%d L2:%d", value_voltage_LDR_1, value_voltage_LDR_2);
		LCD_String_xy(0, 0, string);
		sprintf(string, "L3:%d L4:%d", value_voltage_LDR_3, value_voltage_LDR_4);
		LCD_String_xy(1, 0, string);
		Delay(1000);  // 
		
	}
	
}