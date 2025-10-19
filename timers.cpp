#include <arduino.h>

void timer3_init(){
  TCCR3A=0; TCCR3B=0;
  TCCR3A|=(1<<COM3C0);
  TCCR3B|=(1<<WGM32);
  OCR3A=9999; OCR3C=9999;
  TIMSK3|=(1<<OCIE3C);
  TIFR3|=(1<<OCF3C);
  TCCR3B|=(1<<CS31);
}

void timer4_init(){
  TCCR4A=0; TCCR4B=0;
  ICR4=999;                          
  TCCR4A|=(1<<COM4A1)|(1<<COM4B1)|(1<<COM4C1);
  TCCR4B|=(1<<WGM43)|(1<<WGM42);
  TCCR4A|=(1<<WGM41);                // modo 14
  OCR4A=375; OCR4B=375; OCR4C=375;   // 1.5 ms
  TCCR4B|=(1<<CS41)|(1<<CS40);       // N=64
}


