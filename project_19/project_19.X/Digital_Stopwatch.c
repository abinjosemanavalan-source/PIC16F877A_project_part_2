
#include <xc.h>
#include <stdint.h>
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
#define RS RD0
#define EN RD1

// BUTTON CONNECTIONS
#define START_BUTTON RB0
#define STOP_BUTTON  RB1
#define RESET_BUTTON RB2

// STOPWATCH VARIABLES
volatile uint16_t milliseconds = 0;
volatile uint8_t seconds = 0;
volatile uint8_t minutes = 0;
volatile uint8_t running = 0;

// LCD COMMAND
void LCD_Command(unsigned char cmd)
{
    RS = 0;

    PORTD = (PORTD & 0x0F) | (cmd & 0xF0);
    EN = 1;
    __delay_us(2);
    EN = 0;

    PORTD = (PORTD & 0x0F) | ((cmd << 4) & 0xF0);
    EN = 1;
    __delay_us(2);
    EN = 0;

    __delay_ms(2);
}

// LCD DATA
void LCD_Char(unsigned char data)
{
    RS = 1;

    PORTD = (PORTD & 0x0F) | (data & 0xF0);
    EN = 1;
    __delay_us(2);
    EN = 0;

    PORTD = (PORTD & 0x0F) | ((data << 4) & 0xF0);
    EN = 1;
    __delay_us(2);
    EN = 0;

    __delay_ms(2);
}

// LCD INITIALIZATION
void LCD_Init(void)
{
    __delay_ms(20);

    LCD_Command(0x02);
    LCD_Command(0x28);
    LCD_Command(0x0C);
    LCD_Command(0x06);
    LCD_Command(0x01);
}

// LCD STRING
void LCD_String(const char *str)
{
    while (*str)
    {
        LCD_Char(*str++);
    }
}

// LCD DISPLAY UPDATE
void LCD_Update(void)
{
    char buffer[17];

    uint8_t m, s;
    uint16_t ms;

    // Take a consistent snapshot of the ISR-updated values
    INTCONbits.GIE = 0;

    m = minutes;
    s = seconds;
    ms = milliseconds;

    INTCONbits.GIE = 1;

    sprintf(buffer, "%02u:%02u.%02u",
            (unsigned int)m,
            (unsigned int)s,
            (unsigned int)(ms / 10));

    LCD_Command(0x80);
    LCD_String("DIGITAL STOPWATCH");

    LCD_Command(0xC0);
    LCD_String("                ");
    LCD_Command(0xC0);
    LCD_String(buffer);
}

// TIMER1 INTERRUPT
void __interrupt() ISR(void)
{
    if (PIR1bits.TMR1IF)
    {
        // Reload Timer1
        TMR1H = 0xEC;
        TMR1L = 0x78;

        PIR1bits.TMR1IF = 0;

        if (running)
        {
            milliseconds++;

            if (milliseconds >= 1000)
            {
                milliseconds = 0;
                seconds++;

                if (seconds >= 60)
                {
                    seconds = 0;
                    minutes++;

                    if (minutes >= 100)
                    {
                        minutes = 0;
                    }
                }
            }
        }
    }
}

// TIMER1 INITIALIZATION
void Timer1_Init(void)
{
    T1CON = 0x10;       // Internal clock, prescaler 1:2, initially OFF

    TMR1H = 0xEC;
    TMR1L = 0x78;

    PIR1bits.TMR1IF = 0;
    PIE1bits.TMR1IE = 1;

    INTCONbits.PEIE = 1;
    INTCONbits.GIE = 1;

    T1CONbits.TMR1ON = 1;
}

// BUTTON DEBOUNCE
void Button_Delay(void)
{
    __delay_ms(30);
}

void main(void)
{
    // DIGITAL MODE
    ADCON1 = 0x06;

    // PORT DIRECTIONS
    TRISD = 0x00;
    TRISB = 0x07;

    PORTD = 0x00;

    // Enable PORTB weak pull-ups
    OPTION_REGbits.nRBPU = 0;

    // LCD START
    LCD_Init();

    LCD_Command(0x80);
    LCD_String("DIGITAL STOPWATCH");

    LCD_Command(0xC0);
    LCD_String("00:00.00");

    // START TIMER
    Timer1_Init();

    while (1)
    {
        // START BUTTON
        if (START_BUTTON == 0)
        {
            Button_Delay();

            if (START_BUTTON == 0)
            {
                running = 1;

                while (START_BUTTON == 0);

                Button_Delay();
            }
        }

        // STOP BUTTON
        if (STOP_BUTTON == 0)
        {
            Button_Delay();

            if (STOP_BUTTON == 0)
            {
                running = 0;

                while (STOP_BUTTON == 0);

                Button_Delay();
            }
        }

        // RESET BUTTON
        if (RESET_BUTTON == 0)
        {
            Button_Delay();

            if (RESET_BUTTON == 0)
            {
                INTCONbits.GIE = 0;

                running = 0;
                milliseconds = 0;
                seconds = 0;
                minutes = 0;

                INTCONbits.GIE = 1;

                while (RESET_BUTTON == 0);

                Button_Delay();
            }
        }

        LCD_Update();

        __delay_ms(50);
    }
}
