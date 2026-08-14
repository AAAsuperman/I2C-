#ifndef __M24C02_H
#define __M24C02_H
#include "I2C.h"
#define W_ADDR 0XA0
#define R_ADDR 0xA1

//初始化
void M24C02_Init(void);

//写入一个字节
void M24C02_Writebyte(uint8_t inneraddr,  uint8_t byte);
//读取一个字节
uint8_t M24C02_Readbyte(uint8_t inneraddr);
//页写
void M24C02_Writebytes(uint8_t inneraddr,uint8_t *bytes,uint8_t size);//传个地址，字节数组，长度
void M24C02_Readbytes(uint8_t inneraddr,uint8_t *buffer,uint8_t size);
#endif
