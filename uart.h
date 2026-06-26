#ifndef __UART_H_
#define __UART_H_

void uart0_config(void);
void uart0tx(char);
void uart0str(char*);
void uart0_tx_integer( int);

 char Get_Buff(char *buf);

#endif
