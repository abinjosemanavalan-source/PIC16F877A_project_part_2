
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

// HC-SR04 pins
#define TRIG RB1
#define ECHO RB2

// LCD pins
#define RS RD0
#define EN RD1

// Function declarations
void LCD_Init(void);
void LCD_Command(unsigned char cmd);
void LCD_Char(unsigned char data);
void LCD_String(const char *str);
void LCD_Clear(void);
void LCD_Nibble(unsigned char nibble);

void Timer1_Init(void);
unsigned int Ultrasonic_Read(void);
void LCD_DisplayDistance(unsigned int distance);

// =====================================
// LCD FUNCTIONS
// =====================================

void LCD_Nibble(unsigned char nibble)
{
    PORTD = (PORTD & 0x0F) | (nibble & 0xF0);

    EN = 1;
    __delay_us(2);
    EN = 0;
    __delay_us(50);
}

void LCD_Command(unsigned char cmd)
{
    RS = 0;

    LCD_Nibble(cmd & 0xF0);
    LCD_Nibble(cmd << 4);

    if(cmd == 0x01 || cmd == 0x02)
        __delay_ms(2);
}

void LCD_Char(unsigned char data)
{
    RS = 1;

    LCD_Nibble(data & 0xF0);
    LCD_Nibble(data << 4);
}

void LCD_String(const char *str)
{
    while(*str)
    {
        LCD_Char(*str++);
    }
}

void LCD_Clear(void)
{
    LCD_Command(0x01);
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
    LCD_Clear();
}

// =====================================
// TIMER1 INITIALIZATION
// =====================================

void Timer1_Init(void)
{
    T1CON = 0x00;
    T1CONbits.T1CKPS = 0b00;  // 1:1 prescaler
    T1CONbits.TMR1CS = 0;     // Internal clock
    T1CONbits.TMR1ON = 0;
}

// =====================================
// ULTRASONIC DISTANCE
// =====================================

unsigned int Ultrasonic_Read(void)
{
    unsigned int timeout;
    unsigned int echo_time;

    // Trigger pulse
    TRIG = 0;
    __delay_us(2);

    TRIG = 1;
    __delay_us(10);
    TRIG = 0;

    // Wait for ECHO to become HIGH
    timeout = 30000;

    while(ECHO == 0 && timeout > 0)
    {
        timeout--;
    }

    if(timeout == 0)
        return 999;

    // Start Timer1
    TMR1H = 0;
    TMR1L = 0;
    T1CONbits.TMR1ON = 1;

    // Wait for ECHO to become LOW
    timeout = 30000;

    while(ECHO == 1 && timeout > 0)
    {
        if(PIR1bits.TMR1IF)
        {
            break;
        }

        timeout--;
    }

    T1CONbits.TMR1ON = 0;

    if(timeout == 0 || PIR1bits.TMR1IF)
    {
        PIR1bits.TMR1IF = 0;
        return 999;
    }

    // Read Timer1
    echo_time = ((unsigned int)TMR1H << 8) | TMR1L;

    // At 20MHz, Timer1 increments every 0.2us.
    // Convert to microseconds and then centimeters.
    return (unsigned int)(((unsigned long)echo_time * 10) / 290);
}

// =====================================
// LCD DISTANCE DISPLAY
// =====================================

void LCD_DisplayDistance(unsigned int distance)
{
    char buffer[17];

    LCD_Command(0x80);

    if(distance == 999)
    {
        LCD_String("No Echo Detected ");
    }
    else
    {
        sprintf(buffer, "Distance: %3u cm", distance);
        LCD_String(buffer);
    }

    LCD_Command(0xC0);
    LCD_String("HC-SR04 Sensor  ");
}

// =====================================
// MAIN PROGRAM
// =====================================

void main(void)
{
    unsigned int distance;

    // Digital I/O configuration
    ADCON1 = 0x06;

    TRISB1 = 0;  // TRIG output
    TRISB2 = 1;  // ECHO input

    TRISD = 0x00; // LCD output

    PORTB = 0;
    PORTD = 0;

    LCD_Init();
    Timer1_Init();

    TRIG = 0;

    LCD_Command(0x80);
    LCD_String("Ultrasonic Ready");
    __delay_ms(1000);

    LCD_Clear();

    while(1)
    {
        distance = Ultrasonic_Read();

        LCD_DisplayDistance(distance);

        __delay_ms(200);
    }
}
