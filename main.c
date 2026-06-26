//Mon Aug 15 10:30:45 2026
#include <LPC21xx.H>
#include <string.h>
#include "rtc.h"
#include "uart.h"
RTC_Time t;
char cmd[100];
int main()
{
    char ret = 0;
    uart0_config();
    RTC_Init();

    uart0str("RTC Ready\r\n");
    while(1)
    {
        if(rtc_minute_flag)
        {
            RTC_Get(&t);

            uart0str("Auto Time: ");
            uart0tx((t.hour/10)+'0');
            uart0tx((t.hour%10)+'0');
            uart0tx(':');
            uart0tx((t.min/10)+'0');
            uart0tx((t.min%10)+'0');
            uart0tx(':');
            uart0tx((t.sec/10)+'0');
            uart0tx((t.sec%10)+'0');
            uart0str("\r\n");

            rtc_minute_flag = 0;
        }
        if(Get_Buff(cmd))
        {
            if(strcmp(cmd,"GET") == 0)
            {
                RTC_Get(&t);

                uart0str("Time: ");
                uart0tx((t.hour/10)+'0');
                uart0tx((t.hour%10)+'0');
                uart0tx(':');
                uart0tx((t.min/10)+'0');
                uart0tx((t.min%10)+'0');
                uart0tx(':');
                uart0tx((t.sec/10)+'0');
                uart0tx((t.sec%10)+'0');
                uart0str("\r\n");

                uart0str("Date: ");
                uart0tx((t.day/10)+'0');
                uart0tx((t.day%10)+'0');
                uart0tx('/');
                uart0tx((t.month/10)+'0');
                uart0tx((t.month%10)+'0');
                uart0tx('/');
                uart0_tx_integer(t.year);
                uart0str("\r\n");
            }

            else if(strcmp(cmd,"SET") == 0)
            {
                uart0str("Enter the string\r\n");

                while(!Get_Buff(cmd));
                ret =  RTC_Time_Set(cmd,&t);
                if(ret)
                {
                    uart0str("RTC Updated\r\n");

                }
                else
                {
                    uart0str("format error \r\n");   
                }
            }
            else
            {
                uart0str("Unknown Command\r\n");
            }
        }

    }
}
