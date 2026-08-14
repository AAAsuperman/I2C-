#include "m24c02.h"

//初始�?
void M24C02_Init(void)
{
    I2C_Init();
}

//写入一个字�?
void M24C02_Writebyte(uint8_t inneraddr,  uint8_t byte)
{
    I2C_start();
    //发送写地址
    I2C_SendByte(W_ADDR);
    //应答
    uint8_t ack=I2C_wait4ACK();
    if (ack==ACK)
    {
       //写内部地址
       I2C_SendByte(inneraddr);
       //应答
       I2C_wait4ACK();
       //发送数�?
       I2C_SendByte(byte);
       //应答
       I2C_wait4ACK();
       //结束信号
       I2C_stop();
    }
    //写入周期
   Delay_ms(5);
    
}
//读取一个字�?
uint8_t M24C02_Readbyte(uint8_t inneraddr)
{
    I2C_start();
    I2C_SendByte(W_ADDR);//写地址找从设备
    I2C_wait4ACK();
    I2C_SendByte(inneraddr);
    I2C_wait4ACK();
    I2C_start();
    I2C_SendByte(R_ADDR);//写地址找从设备读取数据
    I2C_wait4ACK();
    uint8_t byte=I2C_ReadByte();
    I2C_wait4ACK();
    I2C_NACK();
    I2C_stop();
    return byte;
}
//页写
void M24C02_Writebytes(uint8_t inneraddr,uint8_t *bytes,uint8_t size)//传个地址，字节数组，长度
{
    I2C_start();
    I2C_SendByte(W_ADDR);  
    uint8_t ack=I2C_wait4ACK();
    if (ack==ACK)
    {  
       I2C_SendByte(inneraddr);
       I2C_wait4ACK();
       for (uint8_t i = 0; i < size; i++)//size说明了长度循环次�?
        {
            I2C_SendByte(bytes[i]);
            I2C_wait4ACK();
        }
        I2C_stop();
    }
    
   
    Delay_ms(5);
}
void M24C02_Readbytes(uint8_t inneraddr,uint8_t *buffer,uint8_t size)
{
    I2C_start();
    I2C_SendByte(W_ADDR);
    I2C_wait4ACK();
    I2C_SendByte(inneraddr);
    I2C_wait4ACK();
    I2C_start();
    I2C_SendByte(R_ADDR);
    I2C_wait4ACK();
    for (uint8_t i = 0; i < size; i++)
    {
        buffer[i]=I2C_ReadByte();
        if (i<size-1)
        {
            I2C_ACK(); 
        }
          else  I2C_NACK();
      
    }
    I2C_stop();

}

