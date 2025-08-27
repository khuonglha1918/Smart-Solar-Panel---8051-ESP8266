#ifndef _UART_H_
#define _UART_H_

void Uart_Init();
void Uart_Write_Char(char c);
void Uart_Write_String(char * str);
char Uart_Data_Ready();
char Uart_Read();

#endif