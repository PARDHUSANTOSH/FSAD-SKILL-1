#include<lpc214x.h>
void main()
{  
PINSEL0=0X00000005; //Enable P0.0 and P0.1as txd and rxd
  U0LCR=0X83; //8 bit, no parity , dlab enable  
U0DLL=0X61;// baud rate  
U0LCR=0X03; //disable dlab
while(1)  
{while((U0LSR!=0X60));    
U0THR=0X41;
}