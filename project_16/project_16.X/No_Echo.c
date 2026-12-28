
#include <xc.h>
#include <stdio.h>

#define _XTAL_FREQ 20000000UL

// Configuration bits
#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config BOREN = ON
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

// HC-SR04
#define TRIG RB1
#define ECHO RB2

// LCD
#define RS RD0
#define EN RD1

#define TIMEOUT_TICKS 50000UL

// LCD functions
void LCD_Nibble(unsigned char data)
{
    PORTD = (PORTD & 0x0F) | (data & 0xF0);

    EN = 1;
    __delay_us(2);
    EN = 0;
    __delay_us(50);
}

void LCD_Command(unsigned char cmd)
{
    RS = 0;

    LCD_Nibble(cmd);
    LCD_Nibble(cmd << 4);

    if(cmd == 0x01 || cmd == 0x02)
        __delay_ms(2);
}

void LCD_Char(unsigned char data)
{
    RS = 1;

    LCD_Nibble(data);
    LCD_Nibble(data << 4);
}

void LCD_String(const char *str)
{
    while(*str)
        LCD_Char(*str++);
}

void LCD_Init(void)
{
    __delay_ms(20);

    RS = 0;
    EN = 0;

    LCD_Nibble(0x30);
    __delay_ms(5);

    LCD_Nibble(0x30);
    __delay_us(150);

    LCD_Nibble(0x30);
    LCD_Nibble(0x20);

    LCD_Command(0x28);
    LCD_Command(0x0C);
    LCD_Command(0x06);
    LCD_Command(0x01);
}

// Timer1 functions
void Timer1_Init(void)
{
    T1CON = 0x00;  // Internal clock, 1:1 prescaler
}

void Timer1_Start(void)
{
    TMR1H = 0;
    TMR1L = 0;
    PIR1bits.TMR1IF = 0;
    T1CONbits.TMR1ON = 1;
}

unsigned int Timer1_Read(void)
{
    return ((unsigned int)TMR1H << 8) | TMR1L;
}

// HC-SR04 with Timer1 timeout
unsigned int Ultrasonic_Read(void)
{
    unsigned int ticks;

    // Trigger pulse
    TRIG = 0;
    __delay_us(2);

    TRIG = 1;
    __delay_us(10);
    TRIG = 0;

    // Wait for ECHO HIGH
    Timer1_Start();

    while(ECHO == 0)
    {
        if(Timer1_Read() >= TIMEOUT_TICKS)
        {
            T1CONbits.TMR1ON = 0;
            return 999;
        }
    }

    // Measure ECHO HIGH duration
    Timer1_Start();

    while(ECHO == 1)
    {
        if(Timer1_Read() >= TIMEOUT_TICKS)
        {
            T1CONbits.TMR1ON = 0;
            return 999;
        }
    }

    T1CONbits.TMR1ON = 0;

    ticks = Timer1_Read();

    // Timer1: 0.2us per tick
    // Distance = echo_us / 58
    return (unsigned int)(((unsigned long)ticks * 10) / 290);
}

// LCD display
void Display_Distance(unsigned int distance)
{
    char buffer[17];

    LCD_Command(0x80);

    if(distance == 999)
        LCD_String("NO ECHO DETECTED");
    else
    {
        sprintf(buffer, "Distance: %3u cm", distance);
        LCD_String(buffer);
    }

    LCD_Command(0xC0);
    LCD_String("System Running  ");
}

void main(void)
{
    unsigned int distance;

    ADCON1 = 0x06;

    TRISB1 = 0;
    TRISB2 = 1;

    TRISD = 0x00;

    PORTB = 0;
    PORTD = 0;

    TRIG = 0;

    Timer1_Init();
    LCD_Init();

    LCD_String("System Starting");
    __delay_ms(1000);
    LCD_Command(0x01);

    while(1)
    {
        distance = Ultrasonic_Read();

        Display_Distance(distance);

        // Allow sensor recovery before next trigger
        __delay_ms(100);
    }
}
