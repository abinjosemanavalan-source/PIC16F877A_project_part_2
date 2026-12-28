
#include <xc.h>
#include <stdint.h>

#define _XTAL_FREQ 20000000UL

// CONFIGURATION BITS
#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config BOREN = ON
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

// UART INITIALIZATION
void UART_Init(unsigned long baudrate)
{
    unsigned int spbrg_value;

    // Asynchronous mode, high-speed baud rate
    TXSTAbits.SYNC = 0;
    TXSTAbits.BRGH = 1;

    // 8-bit transmission
    TXSTAbits.TX9 = 0;
    RCSTAbits.RX9 = 0;

    // Calculate SPBRG for BRGH = 1
    spbrg_value = (_XTAL_FREQ / (16UL * baudrate)) - 1;

    SPBRG = spbrg_value;

    // Enable serial port and transmitter
    RCSTAbits.SPEN = 1;
    TXSTAbits.TXEN = 1;

    // Enable receiver
    RCSTAbits.CREN = 1;

    // Configure TX as output and RX as input
    TRISCbits.TRISC6 = 0;
    TRISCbits.TRISC7 = 1;
}

// SEND ONE CHARACTER
void UART_Write(char data)
{
    while (!PIR1bits.TXIF);

    TXREG = data;
}

// SEND STRING
void UART_Write_Text(const char *text)
{
    while (*text)
    {
        UART_Write(*text++);
    }
}

void main(void)
{
    ADCON1 = 0x06;

    TRISCbits.TRISC6 = 0;
    TRISCbits.TRISC7 = 1;

    // TEST 1: CORRECT BAUD RATE
    UART_Init(9600);

    __delay_ms(1000);

    UART_Write_Text("\r\n");
    UART_Write_Text("TEST 1: CORRECT BAUD RATE\r\n");
    UART_Write_Text("HELLO ABIN!\r\n");
    UART_Write_Text("UART COMMUNICATION OK\r\n");

    __delay_ms(3000);

    // TEST 2: INCORRECT BAUD RATE
    UART_Init(4800);

    UART_Write_Text("\r\n");
    UART_Write_Text("TEST 2: WRONG BAUD RATE\r\n");
    UART_Write_Text("THIS TEXT MAY APPEAR CORRUPTED\r\n");

    while (1)
    {
        __delay_ms(1000);
        UART_Write_Text("CHECK BAUD RATE!\r\n");
    }
}
