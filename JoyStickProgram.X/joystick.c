//JOYSTICK
#include <xc.h>
#include "joyheader.h"
#define _XTAL_FREQ 16000000
#pragma config FOSC = INTOSC    // ??????
#pragma config WDTE = OFF       // ?????????
#pragma config PWRTE = OFF
#pragma config MCLRE = ON
#pragma config CP = OFF
#pragma config BOREN = ON
#pragma config CLKOUTEN = OFF
#pragma config IESO = OFF
#pragma config FCMEN = OFF

void init(){
    ANSELA = 0x03; //RA0??????????
    TRISA =  0x03;
    ADCON1 = 0x80;
    TRISB = 0x00;
    ADCON0bits.ADON = 1;
}

unsigned int readx(){
    ADCON0bits.CHS = 1;
    __delay_ms(3);
    ADCON0bits.GO_nDONE = 1;
    while(ADCON0bits.GO_nDONE);
    return ((ADRESH << 8) + ADRESL);
}
unsigned int ready(){
    ADCON0bits.CHS = 0;
    __delay_ms(3);
    ADCON0bits.GO_nDONE = 1;
    while(ADCON0bits.GO_nDONE);
    return ((ADRESH << 8) + ADRESL);
}
void main(void) {
    init();
    
    while(1){
        
        unsigned int valuey = ready();
        unsigned int valuex = readx();
        RB0=RB1=RB2=RB3=0;
       
        if(valuey < 400){
            RB0 =1;
        }
        else if(valuey > 600){
            RB1 = 1;
        }
        
        else if(valuex < 400){
            RB2 = 1;
        }
        else if(valuex > 600){
            RB3 = 1;
        }
        
        __delay_ms(1);
    }
    
}
