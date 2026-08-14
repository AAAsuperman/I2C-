/*
 * @Author: wushengran
 * @Date: 2024-05-23 15:14:48
 * @Description: 
 * 
 * Copyright (c) 2024 by atguigu, All Rights Reserved. 
 */
#include "usart.h"
#include "m24c02.h"
#include <string.h>
int main(void)
{
	//初始化
	USART_Init();
	M24C02_Init();
	//
	printf("好好学习\n");
	M24C02_Writebyte(0x00,'a');
	M24C02_Writebyte(0x01,'b');
	M24C02_Writebyte(0x02,'c');
	uint8_t byte1=M24C02_Readbyte(0x00);
	uint8_t byte2=M24C02_Readbyte(0x01);
	uint8_t byte3=M24C02_Readbyte(0x02);
	printf("byte1=%c\tbyte2=%c\tbyte3=%c\n",byte1,byte2,byte3);

	
	M24C02_Writebytes(0x00,"123456",6);
	uint8_t buffer[100]={0};
	M24C02_Readbytes(0x00,buffer,6);
	printf("buffer=%s\n",buffer);
	memset(buffer,0,sizeof(buffer));
	M24C02_Writebytes(0X00,"12345678901234567",17);
	M24C02_Readbytes(0x00,buffer,17);
	printf("buffer=%s\n",buffer);
	while(1)
	{
		
	}
}

