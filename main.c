#include <reg52.h>
typedef unsigned char uchar;
typedef unsigned uint;

sbit RELAY1 = P1^0;
sbit RELAY2 = P1^1;
sbit RELAY3 = P1^2;
sbit RELAY4 = P1^3;
sbit IR_IN  = P3^2;

void DelayMs(uint ms)
{
    uint i,j;
    for(i=ms;i>0;i--)
        for(j=110;j>0;j--);
}

// 四路继电器开关控制
void Relay_Set(uchar ch,bit sta)
{
    switch(ch)
    {
        case 1: RELAY1 = sta;break;
        case 2: RELAY2 = sta;break;
        case 3: RELAY3 = sta;break;
        case 4: RELAY4 = sta;break;
    }
}

void UART_Init(void)
{
    TMOD |= 0x20;
    TH1 = 0xF3; //9600波特率
    TL1 = 0xF3;
    TR1 = 1;
    SCON = 0x50;
    ES = 1;
    EA = 1;
}

void UART_Send(uchar dat)
{
    SBUF = dat;
    while(!TI);
    TI=0;
}

void main(void)
{
    UART_Init();
    RELAY1=0;RELAY2=0;RELAY3=0;RELAY4=0;
    while(1)
    {
        // 红外遥控、按键逻辑可扩展
    }
}

// 串口中断，上位机指令控制继电器
void UART_ISR(void) interrupt 4
{
    uchar cmd;
    if(RI)
    {
        RI=0;
        cmd = SBUF;
        switch(cmd)
        {
            case '1':Relay_Set(1,1);UART_Send('O');break;
            case '2':Relay_Set(1,0);UART_Send('X');break;
        }
    }
}