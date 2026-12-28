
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

// Function declarations
void ADC_Init(void);
unsigned int ADC_Read(void);
void PWM_Init(void);
void PWM_SetDuty(unsigned int duty);

void main(void)
{
    unsigned int adc_value;
    unsigned int pwm_value;

    // Configure pins
    TRISA0 = 1;       // AN0 input
    TRISC2 = 0;       // CCP1 PWM output

    TRISB0 = 0;       // Motor IN1
    TRISB1 = 0;       // Motor IN2

    // Motor forward direction
    RB0 = 1;
    RB1 = 0;

    ADC_Init();
    PWM_Init();

    while(1)
    {
        // Read potentiometer
        adc_value = ADC_Read();

        // Convert ADC (0-1023) to PWM (0-500)
        pwm_value = (unsigned long)adc_value * 500 / 1023;

        // Set motor speed
        PWM_SetDuty(pwm_value);

        __delay_ms(20);
    }
}

void ADC_Init(void)
{
    ADCON1 = 0x8E;  // AN0 analog, right justified
    ADCON0 = 0x81;  // ADC enabled, Fosc/32
}

unsigned int ADC_Read(void)
{
    __delay_us(25);

    GO_nDONE = 1;

    while(GO_nDONE);

    return ((unsigned int)ADRESH << 8) | ADRESL;
}

void PWM_Init(void)
{
    PR2 = 124;

    CCP1CON = 0x0C;  // PWM mode

    T2CON = 0x05;    // Timer2 ON, prescaler 1:4

    PWM_SetDuty(0);
}

void PWM_SetDuty(unsigned int duty)
{
    if(duty > 500)
        duty = 500;

    CCPR1L = duty >> 2;

    CCP1CON = 0x0C | ((duty & 0x03) << 4);
}
