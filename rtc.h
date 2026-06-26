#ifndef __RTC_H_
#define __RTC_H_

typedef struct
{
     char hour;
     char min;
     char sec;
     char day;
     char month;
     int year;
     char dow;
} RTC_Time;
void RTC_Init(void);
void RTC_Get(RTC_Time *t);
char RTC_Time_Set( char * cmd,RTC_Time *t);

// helpers
 char RTC_GetMonth(char *mon);
 char RTC_GetDay(char *day);

// interrupt flag
extern  char rtc_minute_flag;

#endif

