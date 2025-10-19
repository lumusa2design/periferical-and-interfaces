/* Práctica Lab1: Interfaces paralelos */

#define PRIGHT  30
#define PDOWN   31
#define PLEFT   32
#define PENTER  33
#define PUP     34
#define SPEAKER 37
#define THERMOMETER 54

#define D4   0xFE
#define D3   0xFD
#define D2   0xFB
#define D1   0xF7
#define DOFF 0xFF
#define DON  0xF0

unsigned long time_now=0L,time_old=0L,time_feed=0L,time_back=0L;
char teclado_map[][3]={{'1','2','3'},{'4','5','6'},{'7','8','9'},{'*','0','#'}};
volatile int counter=0;
int cmax=999,cont_value=1;
int digitalNumbers[16]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F,0x77,0x7C,0x39,0x5E,0x79,0x71};
const int SEG_MINUS=0x40;

String keypad_num;
bool input_complete=false,showTemperature=false;
volatile int digit=0,displaydigit=1;
char tecla,result;
unsigned long lastToggleTime=0;
const unsigned long toggleInterval=6000;

volatile int modo=1;
volatile int servo=0;
volatile int angulo[3]={0,0,0};

void timer3_init();
void timer4_init();

void setup(){
  Serial.begin(9600);
  Serial1.begin(9600);

  DDRA=0xFF; PORTA=0xFF;
  DDRL=0x0F; PORTL=0xFF;
  DDRC=B00000001; PORTC=B11111110;

  pinMode(13,1);
  pinMode(3,1);
  pinMode(6,1); pinMode(7,1); pinMode(8,1);

  cli();
  timer3_init();
  timer4_init();
  sei();

  menu();
}

void loop(){
  if(millis()-lastToggleTime>=toggleInterval){ showTemperature=!showTemperature; lastToggleTime=millis(); }
  if(showTemperature){ temperature(); }
  delay(10);

  if(Serial.available()>0){
    int v=Serial.read()-'0';
    if(v>=1 && v<=4){ modo=v; counter=0; }
    Serial.flush(); Serial1.flush();
    if(keypad_num.length()>0){
      result=keypad_num.charAt(keypad_num.length()-1);
      if(result=='#'){ counter=keypad_num.toInt(); keypad_num=""; }
    }
    menu();
  }

  if(modo==4){
    if(digitalRead(PUP)==0){ time_now=millis(); if(time_now-time_old>160){ angulo[servo]+=5; if(angulo[servo]>90) angulo[servo]=90; time_old=time_now; beep(); update_servo_pwm(); } }
    if(digitalRead(PDOWN)==0){ time_now=millis(); if(time_now-time_old>160){ angulo[servo]-=5; if(angulo[servo]<-90) angulo[servo]=-90; time_old=time_now; beep(); update_servo_pwm(); } }
    if(digitalRead(PENTER)==0){ time_now=millis(); if(time_now-time_old>160){ angulo[servo]=0; time_old=time_now; beep(); update_servo_pwm(); } }
    if(digitalRead(PRIGHT)==0){ time_now=millis(); if(time_now-time_old>200){ servo++; if(servo>2) servo=2; time_old=time_now; beep(); } }
    if(digitalRead(PLEFT)==0){ time_now=millis(); if(time_now-time_old>200){ servo--; if(servo<0) servo=0; time_old=time_now; beep(); } }
  }else{
    if(digitalRead(PUP)==0){ time_now=millis(); if(time_now-time_old>600){ counter+=cont_value; time_old=time_now; beep(); } if(counter>=cmax){ counter=-1; } }
    if(digitalRead(PDOWN)==0){ time_now=millis(); if(time_now-time_old>600){ counter-=cont_value; time_old=time_now; beep(); } if(counter<=0){ counter=1000; } }
    if(digitalRead(PENTER)==0){ time_now=millis(); if(time_now-time_old>600){ counter=0; beep(); time_old=time_now; } }
    if(digitalRead(PLEFT)==0){ time_now=millis(); if(time_now-time_old>600){ cont_value=1; time_old=time_now; Serial.println("Vale uno"); } }
    if(digitalRead(PRIGHT)==0){ time_now=millis(); if(time_now-time_old>600){ cont_value=2; time_old=time_now; Serial.println("Vale 2"); } }
  }

  delay(10);
  time_feed=millis();
}

ISR(TIMER3_COMPC_vect){
  if(modo==4){
    PORTL=DOFF;
    switch(digit){
      case 0: PORTA=digitalNumbers[servo%10]; PORTL=D1; digit++; break;
      case 1: { int a=angulo[servo]; int absA=a<0?-a:a; int h=absA/100; PORTA=(a<0)?SEG_MINUS:(h?digitalNumbers[h]:0); PORTL=D2; digit++; } break;
      case 2: { int a=angulo[servo]; int absA=a<0?-a:a; PORTA=digitalNumbers[(absA/10)%10]; PORTL=D3; digit++; } break;
      case 3: { int a=angulo[servo]; int absA=a<0?-a:a; PORTA=digitalNumbers[absA%10]; PORTL=D4; digit=0; } break;
    }
  }else{
    switch(displaydigit){
      case 1: handleCase1(); break;
      case 2: handleCase2(); break;
      case 3: handleCase3(); break;
      default: break;
    }
  }
}

void handleCase1(){
  PORTL=DOFF;
  switch(digit){
    case 0: PORTA=digitalNumbers[counter%10]; PORTL=D4; lectura_teclado(digit); digit++; break;
    case 1: PORTA=digitalNumbers[(counter/10)%10]; PORTL=D3; lectura_teclado(digit); digit++; break;
    case 2: PORTA=digitalNumbers[(counter/100)%10]; PORTL=D2; lectura_teclado(digit); digit=0; break;
    case 3: PORTA=digitalNumbers[(counter/1000)%10]; PORTL=D1; digit++; break;
    default: digit=0; break;
  }
}
void handleCase2(){
  PORTL=DOFF;
  switch(digit){
    case 0: PORTA=digitalNumbers[counter%10]; PORTL=D4; digit++; break;
    case 1: PORTA=digitalNumbers[(counter/10)%10]; PORTL=D3; digit++; break;
    default: digit=0; break;
  }
}
void handleCase3(){
  PORTL=DOFF;
  switch(digit){
    case 0: PORTA=digitalNumbers[counter%10]; PORTL=D2; digit++; break;
    case 1: PORTA=digitalNumbers[(counter/10)%10]; PORTL=D1; digit++; break;
    default: digit=0; break;
  }
}

float dato; int centigrades; int old_value;
void temperature(){ old_value=counter; dato=analogRead(0); centigrades=(dato*500)/1024; counter=centigrades; delay(3000); counter=old_value; }

void menu(){
  Serial.println("------------------------MENU----------------------------");
		Serial.println("1.- Modo normal de visualización (tres dígitos)");
		Serial.println("2.- Modo reducido-inferior de visualización (dos dígitos a la derecha)");
		Serial.println("3.- Modo reducido-superior de visualización (dos dígitos a la izquierda)");
		Serial.println("4.- Modo domotica");
  Serial.println("----------------------------------------------------------------");
}

void beep(){ tone(SPEAKER,200,200); tone(SPEAKER,500,100); }

void lectura_teclado(int fila){
  int pin=(PINL>>4),col=-1; time_now=millis();
  if(pin!=0x0F && (time_now-time_old)>400){
    switch(pin){ case 0x07: col=0; break; case 0x0B: col=1; break; case 0x0D: col=2; break; case 0x0E: col=3; break; }
    if(col!=-1){
      tecla=teclado_map[fila][col];
      if(tecla>='0' && tecla<='9'){ keypad_num+=tecla; }
      else if(tecla=='#'){ if(keypad_num.length()>0){ counter=keypad_num.toInt(); Serial.print("Nuevo valor ingresado: "); Serial.println(counter); menu(); keypad_num=""; } }
      time_old=time_now;
    }
  }
}

void process_keypad_input(){
  if(input_complete){
    if(keypad_num.length()>0){
      int new_value=keypad_num.toInt();
      if(new_value>=0 && new_value<=999){ counter=new_value; Serial.print("Nuevo valor del contador: "); Serial.println(counter); beep(); }
      else{ Serial.println("Error: Número fuera de rango"); }
    }else{ Serial.println("Error: Entrada vacía"); }
    keypad_num=""; input_complete=false;
  }
}

inline int deg_to_counts(int deg){ return 375 + (deg*25)/9; } // N=64, ICR4=999

void update_servo_pwm(){
  int c0=deg_to_counts(angulo[0]);
  int c1=deg_to_counts(angulo[1]);
  int c2=deg_to_counts(angulo[2]);
  if(c0<125) c0=125; if(c0>625) c0=625;
  if(c1<125) c1=125; if(c1>625) c1=625;
  if(c2<125) c2=125; if(c2>625) c2=625;
  OCR4A=c0; OCR4B=c1; OCR4C=c2;
}
