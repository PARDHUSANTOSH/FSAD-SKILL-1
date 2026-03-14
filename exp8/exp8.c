#include <lpc214x.h>

#define LED1 (1 << 10)   // LED1 at P0.10 (Normal state)
#define LED2 (1 << 11)   // LED2 at P0.11 (Interrupt state)

void UART0_Init(void);
void delay_ms(unsigned int ms);
void UART0_ISR(void) __irq;

int main(void)
{
    // Configure LED pins as output
    IODIR0 |= LED1 | LED2;

    // Initial condition
    IOSET0 = LED1;     // LED1 ON continuously
    IOCLR0 = LED2;     // LED2 OFF

    UART0_Init();      // Initialize UART and interrupt

    while(1)
    {
        // Idle state
        // LED1 remains ON until interrupt occurs
    }
}

/* Simple software delay */
void delay_ms(unsigned int ms)
{
    unsigned int i, j;
    for(i = 0; i < ms; i++)
        for(j = 0; j < 6000; j++);
}

/* UART0 Initialization */
void UART0_Init(void)
{
    PINSEL0 |= 0x00000005;   // P0.0 TXD0, P0.1 RXD0

    U0LCR = 0x83;            // 8-bit, 1 stop bit, no parity, DLAB = 1
    U0DLL = 78;              // 9600 baud rate (12 MHz)
    U0DLM = 0x00;
    U0LCR = 0x03;            // DLAB = 0

    U0IER = 0x01;            // Enable Receive interrupt

    VICIntSelect &= ~(1 << 6);       // UART0 as IRQ
    VICVectAddr0 = (unsigned long)UART0_ISR;
    VICVectCntl0 = 0x20 | 6;         // Enable UART0 interrupt
    VICIntEnable |= (1 << 6);
}

/* UART0 Interrupt Service Routine */
void UART0_ISR(void) __irq
{
    unsigned char data;

    data = U0RBR;            // Read received data
    U0THR = data;            // Echo received data

    // Interrupt indication
    IOCLR0 = LED1;           // Turn OFF normal LED
    IOSET0 = LED2;           // Turn ON interrupt LED

    delay_ms(300);           // LED2 ON for some time

    IOCLR0 = LED2;           // Turn OFF interrupt LED
    IOSET0 = LED1;           // Turn ON normal LED again

    VICVectAddr = 0x00;      // Clear interrupt
}