#include <LPC21xx.H>
#include <string.h>
#include <stdio.h>
#include "rtc.h"

char *months[] = {
    "Jan","Feb","Mar","Apr",
    "May","Jun","Jul","Aug",
    "Sep","Oct","Nov","Dec"
};

char *days[] = {
    "Sun","Mon","Tue","Wed",
    "Thu","Fri","Sat"
};

char rtc_minute_flag = 0;

void rtc_irq(void) __irq
{
    if(ILR & 1)
    {
        rtc_minute_flag = 1;  // trigger print
        ILR = 1;              // clear interrupt
    }
    VICVectAddr = 0;
}

void RTC_Init(void)
{
    CCR = (1<<1);
    PREINT = 456;
    PREFRAC = 25024;
    CCR = 1;

    CIIR = (1<<1);   // interrupt every minute

    VICVectAddr1 = (unsigned int)rtc_irq;
    VICVectCntl1 = 0x20 | 13;
    VICIntEnable |= (1<<13);
}

void RTC_Get(RTC_Time *t)
{
    t->hour  = HOUR;
    t->min   = MIN;
    t->sec   = SEC;
    t->day   = DOM;
    t->month = MONTH;
    t->year  = YEAR;
    t->dow   = DOW;
}
char RTC_GetMonth(char *mon)
{
    int i;
    for(i=0;i<12;i++)
        if(strcmp(mon, months[i]) == 0)
            return i+1;
    return 0;   // invalid
}

char RTC_GetDay(char *day)
{
    int i;
    for(i=0;i<7;i++)
        if(strcmp(day, days[i]) == 0)
            return i;
    return 0xFF;   // invalid
}
char RTC_Time_Set( char * cmd,RTC_Time *t)
{
    char day[5], mon[5];
    int d,h,m,s,y;


    if(sscanf((const char*)cmd,"%s %s %d %d:%d:%d %d",day, mon, &d, &h, &m, &s, &y) == 7)
    {
        t->day = d;
        t->hour = h;
        t->min = m;
        t->sec = s;
        t->year = y;

        t->month = RTC_GetMonth(mon);
        t->dow   = RTC_GetDay(day);
        if((t->month != 0)&&(t->dow != 0xFF))
        {
            HOUR  = t->hour;
            MIN   = t->min;
            SEC   = t->sec;
            DOM   = t->day;
            MONTH = t->month;
            YEAR  = t->year;
            DOW   = t->dow;
            return 1;
        }
        else
        {
            return 0;   
        }
    }
    else
        return 0;

}
