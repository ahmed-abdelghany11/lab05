#include "lab05.h"

#include <xc.h>
//do not change the order of the following 2 definitions
#define FCY 12800000UL
#include <libpic30.h>
#include "math.h"
#include "types.h"
#include "lcd.h"
#include "led.h"

#define TCKPS_1   0x00
#define TCKPS_8   0x01
#define TCKPS_64  0x02
#define TCKPS_256 0x03

#define PWM_MIN_US 1000
#define PWM_MID_US 1500
#define PWM_MAX_US 2000
#define PWM_CYC_US 20000

void servo_initialize(void){
    //configure timer 2 for pwm (20ms period)
    CLEARBIT(T2CONbits.TON);
    CLEARBIT(T2CONbits.TCS);
    CLEARBIT(T2CONbits.TGATE);
    T2CONbits.TCKPS = TCKPS_64;
     TMR2=0;
     PR2 = 4000;
     //configure output compare 7 (servo y)and  8(servo X)
     CLEARBIT(TRISDbits.TRISD6);
     CLEARBIT(TRISDbits.TRISD7);
     //SET INITIAL DUTY CYCLE (SAFE MIDDLE POSITION)
    OC7R = 180;
    OC7RS = 180;
    OC8R= 180;
    OC8RS=180;
    //SET MODE:PWM WITHOUT FAULT PROTECTION (MODE6)
    OC7CON= 0x0006;
    OC8CON= 0x0006;
    //SELECT TIMER 2 AS THE CLOCK SOURCE 
    // SET TIMER 2
    SETBIT(T2CONbits.TON);
}
void touchscreen_initialize(void){
//CONFIGURATION CONTROL PINS (E1,E2,E3) as outputs
    CLEARBIT(TRISEbits.TRISE1);
    CLEARBIT(TRISEbits.TRISE2);
    CLEARBIT(TRISEbits.TRISE3);
//configuration ADC1
    CLEARBIT(AD1CON1bits.ADON);
//Setup AN15 (X read)and An9 (Y read)as analog inputs
     CLEARBIT(AD1PCFGLbits.PCFG15); //AN15 analog
    CLEARBIT(AD1PCFGLbits.PCFG9);  //AN9 Analog
//Basic ADC CONFIG
    CLEARBIT(AD1CON1bits.AD12B);
    AD1CON1bits.FORM=0;
    AD1CON1bits.SSRC=7;
    AD1CON2=0;
    AD1CON3bits.ADRC= 0;
    AD1CON3bits.SAMC =0x1F;
    AD1CON3bits.ADCS =2;
    SETBIT(AD1CON1bits.ADON); //enable adc
    
}


/*
 * main loop
 */


    
void main_loop()
{
    // print assignment information
    lcd_printf("Lab05: Touchscreen &\r\n");
    lcd_printf("       Servos");
    lcd_locate(0, 2);
    lcd_printf("Group: GroupName");
    
   
    // initialize touchscreen
  
  servo_initialize();
    // initialize servos
    
    while(TRUE) {
        
    }
}
