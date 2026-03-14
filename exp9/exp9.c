#include <lpc214x.h>
#include <stdio.h>

/* Function Prototypes */
void UART0_Init(void);
void UART0_TxChar(char ch);
void UART0_TxString(char *str);
void ADC_Init(void);
unsigned int ADC_Read(void);
void delay_ms(unsigned int time);

/* ---------------- MAIN ---------------- */

int main(void)
{
    unsigned int adc_value;
    float voltage, temperature;
    char buffer[50];

    UART0_Init();
    ADC_Init();

    while(1)
    {
        adc_value = ADC_Read();

        voltage = (adc_value * 3.3) / 1023.0;
        temperature = voltage * 100;

        sprintf(buffer,"Temp = %.2f C\r\n",temperature);
        UART0_TxString(buffer);

        delay_ms(500);
    }
}

/* ---------------- UART INIT ---------------- */

void UART0_Init(void)
{
    PINSEL0 |= 0x00000005;   
    U0LCR = 0x83;            
    U0DLL = 97;              
    U0DLM = 0;
    U0LCR = 0x03;            
}

/* ---------------- UART CHAR ---------------- */

void UART0_TxChar(char ch)
{
    while(!(U0LSR & 0x20));
    U0THR = ch;
}

/* ---------------- UART STRING ---------------- */

void UART0_TxString(char *str)
{
    while(*str)
    {
        UART0_TxChar(*str++);
    }
}

/* ---------------- ADC INIT ---------------- */

void ADC_Init(void)
{
    PINSEL1 |= (1<<24);      
    AD0CR = (1<<1) |         
            (4<<8) |         
            (1<<21);         
}

/* ---------------- ADC READ (SIMULATION) ---------------- */

unsigned int ADC_Read(void)
{
    static unsigned int sim_value = 200;

    AD0GDR = (sim_value << 6) | (1 << 31);

    sim_value += 20;
    if(sim_value > 800)
        sim_value = 200;

    return ((AD0GDR >> 6) & 0x3FF);
}

/* ---------------- DELAY ---------------- */

void delay_ms(unsigned int time)
{
    unsigned int i,j;
    for(i=0;i<time;i++)
        for(j=0;j<6000;j++);
}