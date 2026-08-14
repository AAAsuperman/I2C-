#ifndef __I2C_H
#define __I2C_H
#include "stm32f10x.h"
#include "delay.h"
//宏定义
#define ACK 0
#define NACK 1
//控制SCL,SDA输出高低电平
#define SCL_HIGH (GPIOB->ODR|=GPIO_ODR_ODR10)
#define SCL_LOW  (GPIOB->ODR&=~GPIO_ODR_ODR10)
#define SDA_HIGH (GPIOB->ODR|=GPIO_ODR_ODR11)
#define SDA_LOW  (GPIOB->ODR&=~GPIO_ODR_ODR11)
 //读取操作
#define READ_SDA (GPIOB->IDR&GPIO_IDR_IDR11)
//定义操作的基本延迟

#define I2C_DELAY  Delay_us(10)

//初始化
void I2C_Init(void);

//发出起始信号
void I2C_start(void);

//发出停止信号
void I2C_stop(void);
//主机发出应答信号
void I2C_ACK(void);
//主机发出非应答信号
void I2C_NACK(void);
//主机等待从设备发来的应答响应
uint8_t I2C_wait4ACK(void);
//主机发送一个字节写入
void I2C_SendByte(uint8_t byte);
//主机从EEPROM接受一个字节的长度读取
uint8_t I2C_ReadByte(void);

#endif
