
#include <xc.h>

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

#define SERVO RC2
#define BUTTON RB2

// Generate one servo control frame
void Servo_Pulse(unsigned char pulse_units)
{
    unsigned char i;

    SERVO = 1;

    // Each loop produces approximately 10us
    for(i = 0; i < pulse_units; i++)
    {
        __delay_us(10);
    }

    SERVO = 0;

    // Complete approximately 20ms frame
    __delay_ms(18);
}

// Hold the servo at a selected position
void Servo_Move(unsigned char pulse_units)
{
    unsigned char i;

    // Repeat signal for approximately 1 second
    for(i = 0; i < 50; i++)
    {
        Servo_Pulse(pulse_units);
    }
}

void main(void)
{
    unsigned char position = 0;

    TRISC2 = 0;  // Servo signal output
    TRISB2 = 1;  // Button input

    ADCON1 = 0x06;  // Digital I/O

    OPTION_REGbits.nRBPU = 1;

    SERVO = 0;

    // Initial position: 0 degrees
    Servo_Move(100);

    while(1)
    {
        if(BUTTON == 0)
        {
            __delay_ms(40);

            if(BUTTON == 0)
            {
                position++;

                if(position > 2)
                    position = 0;

                if(position == 0)
                {
                    Servo_Move(100);  // 0 degrees
                }
                else if(position == 1)
                {
                    Servo_Move(150);  // 90 degrees
                }
                else
                {
                    Servo_Move(200);  // 180 degrees
                }

                // Wait for button release
                while(BUTTON == 0);

                __delay_ms(40);
            }
        }
    }
}
