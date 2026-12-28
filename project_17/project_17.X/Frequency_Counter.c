
#include <xc.h>
#include <stdio.h>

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

// LCD CONNECTIONS
#define LCD_RS PORTDbits.RD0
#define LCD_EN PORTDbits.RD1

// CCP1 CAPTURE VARIABLES
volatile unsigned int last_capture = 0;
volatile unsigned int measured_ticks = 0;
volatile unsigned char first_capture = 0;
volatile unsigned char new_measurement = 0;

// LCD FUNCTIONS
void LCD_Enable(void)
{
    LCD_EN = 1;
    __delay_us(2);
    LCD_EN = 0;
    __delay_us(100);
}

void LCD_WriteNibble(unsigned char value)
{
    PORTDbits.RD4 = (value >> 0) & 1;
    PORTDbits.RD5 = (value >> 1) & 1;
    PORTDbits.RD6 = (value >> 2) & 1;
    PORTDbits.RD7 = (value >> 3) & 1;

    LCD_Enable();
}

void LCD_Command(unsigned char cmd)
{
    LCD_RS = 0;

    LCD_WriteNibble(cmd >> 4);
    LCD_WriteNibble(cmd & 0x0F);

    if(cmd == 0x01 || cmd == 0x02)
        __delay_ms(2);
}

void LCD_Char(unsigned char data)
{
    LCD_RS = 1;

    LCD_WriteNibble(data >> 4);
    LCD_WriteNibble(data & 0x0F);
}

void LCD_String(const char *text)
{
    while(*text)
    {
        LCD_Char(*text++);
    }
}

void LCD_SetCursor(unsigned char row, unsigned char column)
{
    unsigned char address;

    address = (row == 1) ? 0x80 : 0xC0;
    address += column - 1;

    LCD_Command(address);
}

void LCD_Init(void)
{
    __delay_ms(20);

    LCD_RS = 0;
    LCD_EN = 0;

    LCD_WriteNibble(0x03);
    __delay_ms(5);

    LCD_WriteNibble(0x03);
    __delay_us(150);

    LCD_WriteNibble(0x03);
    LCD_WriteNibble(0x02);

    LCD_Command(0x28);
    LCD_Command(0x0C);
    LCD_Command(0x06);
    LCD_Command(0x01);
}

// CCP1 CAPTURE INTERRUPT
void __interrupt() ISR(void)
{
    unsigned int current_capture;

    if(PIR1bits.CCP1IF)
    {
        current_capture =
            ((unsigned int)CCPR1H << 8) | CCPR1L;

        if(first_capture == 0)
        {
            last_capture = current_capture;
            first_capture = 1;
        }
        else
        {
            measured_ticks =
                current_capture - last_capture;

            last_capture = current_capture;

            if(measured_ticks > 0)
                new_measurement = 1;
        }

        PIR1bits.CCP1IF = 0;
    }
}

// MAIN PROGRAM
void main(void)
{
    unsigned int ticks;
    unsigned long frequency;
    char display[17];
    unsigned char i;

    // DIGITAL I/O CONFIGURATION
    ADCON1 = 0x06;

    TRISD = 0x00;
    PORTD = 0x00;

    // RC2 / CCP1 INPUT
    TRISCbits.TRISC2 = 1;

    // TIMER1 CONFIGURATION
    T1CON = 0x30;
    TMR1H = 0;
    TMR1L = 0;
    T1CONbits.TMR1ON = 1;

    // CCP1 CAPTURE ON EVERY RISING EDGE
    CCP1CON = 0x05;

    // INTERRUPT CONFIGURATION
    PIR1bits.CCP1IF = 0;
    PIE1bits.CCP1IE = 1;

    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;

    // LCD INITIALIZATION
    LCD_Init();

    LCD_SetCursor(1, 1);
    LCD_String("FREQUENCY METER");

    LCD_SetCursor(2, 1);
    LCD_String("Waiting signal");

    while(1)
    {
        if(new_measurement)
        {
            // Safely copy the ISR measurement
            INTCONbits.GIE = 0;

            ticks = measured_ticks;
            new_measurement = 0;

            INTCONbits.GIE = 1;

            if(ticks > 0)
            {
                // Timer1 prescaler = 1:8
                // Fosc = 20 MHz
                // Frequency = 625000 / ticks

                frequency = 625000UL / ticks;

                sprintf(display, "FREQ: %lu Hz", frequency);

                // Pad the remaining LCD characters
                for(i = 0; display[i] != '\0' && i < 16; i++);

                while(i < 16)
                {
                    display[i++] = ' ';
                }

                display[16] = '\0';

                LCD_SetCursor(2, 1);
                LCD_String(display);
            }
        }
    }
}
