#include <LPC21xx.H>
#include <stdio.h>
#include "uart.h"

char buff[100];
int hb = 0;
char buff_flg = 0;

void uart0rx_irq(void) __irq;

void uart0_config(void)
{
    PINSEL0 |= 0x05;

    U0LCR = 0x83;
    U0DLL = 97;
    U0DLM = 0;
    U0LCR = 0x03;

    VICVectCntl0 = 0x20 | 6;
    VICVectAddr0 = (unsigned int)uart0rx_irq;

    U0IER = 1<<0;
    VICIntEnable |= (1<<6);
}

void uart0rx_irq(void) __irq
{
    if((U0IIR & 0x0E) == 0x04)
    {
        if(hb < 99)
            buff[hb++] = U0RBR;

        if(buff[hb-1]=='\r' || buff[hb-1]=='\n')
        {
            buff[hb-1] = '\0';
            buff_flg = 1;
            hb = 0;
        }
    }
    VICVectAddr = 0;
}

char Get_Buff(char *buf)
{
    if(buff_flg)
    {
        int i=0;
        while(buff[i])
        {
            buf[i] = buff[i];
            i++;
        }
        buf[i] = '\0';
        buff_flg = 0;
        return 1;
    }
    return 0;
}

void uart0tx(char tx)
{
    U0THR = tx;
    while(((U0LSR>>5)&1)==0);
}

void uart0str(char* s)
{
    while(*s) uart0tx(*s++);
}

void uart0_tx_integer( int num)
{
    char buf[10];
    sprintf(buf,"%d",num);
    uart0str(buf);
}
