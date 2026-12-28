
#include <xc.h>

#define _XTAL_FREQ 20000000UL

#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config BOREN = ON
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

void PWM_Init(void);
void PWM_SetDuty(unsigned int duty);
void Motor_SoftStart(void);

void main(void)
{
    TRISC2 = 0;
    TRISB0 = 0;
    TRISB1 = 0;

    RB0 = 1;
    RB1 = 0;

    PWM_Init();

    while(1)
    {
        Motor_SoftStart();

        // Keep motor running at full commanded speed
        PWM_SetDuty(500);

        __delay_ms(3000);

        // Gradual stop
        for(unsigned int duty = 500; duty > 0; duty -= 5)
        {
            PWM_SetDuty(duty);
            __delay_ms(50);
        }

        PWM_SetDuty(0);
        __delay_ms(2000);
    }
}

void PWM_Init(void)
{
    PR2 = 124;
    CCP1CON = 0x0C;
    T2CON = 0x05;

    PWM_SetDuty(0);
}

void PWM_SetDuty(unsigned int duty)
{
    if(duty > 500)
        duty = 500;

    CCPR1L = duty >> 2;
    CCP1CON = 0x0C | ((duty & 0x03) << 4);
}

void Motor_SoftStart(void)
{
    for(unsigned int duty = 0; duty <= 500; duty += 5)
    {
        PWM_SetDuty(duty);
        __delay_ms(50);
    }
}
