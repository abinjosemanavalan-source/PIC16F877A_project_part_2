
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

#define MOTOR_EN RC2
#define IN1 RB0
#define IN2 RB1
#define BUTTON RB2

void Motor_Stop(void)
{
    MOTOR_EN = 0;
    IN1 = 0;
    IN2 = 0;
}

void Motor_Forward(void)
{
    MOTOR_EN = 1;
    IN1 = 1;
    IN2 = 0;
}

void Motor_Reverse(void)
{
    MOTOR_EN = 1;
    IN1 = 0;
    IN2 = 1;
}

void main(void)
{
    unsigned char direction = 0;

    // Configure pins
    TRISB0 = 0;
    TRISB1 = 0;
    TRISB2 = 1;
    TRISC2 = 0;

    // Disable internal PORTB pull-ups.
    // External 10k pull-up is used on RB2.
    OPTION_REGbits.nRBPU = 1;

    ADCON1 = 0x06;

    // Initial direction
    Motor_Forward();

    while(1)
    {
        if(BUTTON == 0)
        {
            __delay_ms(40);

            if(BUTTON == 0)
            {
                // Stop motor before reversing
                Motor_Stop();

                __delay_ms(500);

                if(direction == 0)
                {
                    Motor_Reverse();
                    direction = 1;
                }
                else
                {
                    Motor_Forward();
                    direction = 0;
                }

                // Wait for button release
                while(BUTTON == 0);

                __delay_ms(40);
            }
        }
    }
}
