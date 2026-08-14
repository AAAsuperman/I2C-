#include "I2C.h"
//初始化
void I2C_Init(void)
{
    //时钟
    RCC->APB2ENR|=RCC_APB2ENR_IOPBEN;
    //端子模式配置 通用开漏输出 输入scl sda
     GPIOB->CRH|=(GPIO_CRH_CNF10_1|GPIO_CRH_CNF11_1);
    GPIOB->CRH&=~(GPIO_CRH_CNF10_1|GPIO_CRH_CNF11_1);
    //输出
    GPIOB->CRH|=(GPIO_CRH_MODE10|GPIO_CRH_MODE11);
    //没中断没别的模块
    
  
}
//发出起始信号
void I2C_start(void)
{
    SCL_HIGH;
    SDA_HIGH;
    I2C_DELAY;
    SDA_LOW;
    I2C_DELAY;
}

//发出停止信号
void I2C_stop(void)
{
    SCL_HIGH;
    SDA_LOW;
    I2C_DELAY;
    SDA_HIGH;
    I2C_DELAY;
}
//主机发出应答信号
void I2C_ACK(void)
{
    SCL_LOW;
    SDA_HIGH;
    I2C_DELAY;
    SDA_LOW;
    I2C_DELAY;
    SCL_HIGH;
    I2C_DELAY;
    SCL_LOW;
    I2C_DELAY;
    SDA_HIGH;
    I2C_DELAY;

}
//主机发出非应答信号
void I2C_NACK(void)
{
    SCL_LOW;
    SDA_HIGH;
    I2C_DELAY;
    SCL_HIGH;
    I2C_DELAY;
    SCL_LOW;
    I2C_DELAY;
}
//主机等待从设备发来的应答响应
uint8_t I2C_wait4ACK(void)
{
   //先把SDA拉高 释放SDK
   SDA_HIGH;
   SCL_LOW;
   I2C_DELAY;
   SCL_HIGH;
   I2C_DELAY;
   //读取数据
   uint16_t ack=READ_SDA;
   SCL_LOW;
   I2C_DELAY;
   return ack?NACK:ACK;
}
//主机发送一个字节写入
void I2C_SendByte(uint8_t byte)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        SCL_LOW;
        SDA_LOW;
        I2C_DELAY;
        //取字节的的最高位读取知道他是0还是1，然后再写发送先读取是啥吧先要
        if (byte&0x80)
        {
            SDA_HIGH;
        }
        else 
        {
            SDA_LOW;
        }
        I2C_DELAY;
        SCL_HIGH;
        I2C_DELAY;
        SCL_LOW;
        I2C_DELAY;
        byte<<=1;
    }
    
}
//主机从EEPROM接受一个字节的长度读取
uint8_t I2C_ReadByte(void)
{
    //定义一个变量用来存储发来字节数据
    uint8_t data=0;
    //循环处理每一位
    for (uint8_t i = 0; i < 8; i++)
    {
        SCL_LOW;
        I2C_DELAY;
        SCL_HIGH;
        I2C_DELAY;
        //先左移，每次先进来的在最低位
        data<<=1;
        if (READ_SDA)
        {
            data|=0x01;
        }
        else
        {
            data&=~0x01;
        }
        I2C_DELAY;
        SCL_LOW;
        I2C_DELAY;
    }
    return data;
    
}
