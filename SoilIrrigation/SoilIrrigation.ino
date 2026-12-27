// Sivasahoo | Arduino Uno | low-voltage irrigation prototype
#include <Arduino.h>
const byte SOIL=A0, RELAY=7, LEVEL=4, MANUAL=2;
const int DRY=650,WET=580;
const unsigned long MAX_RUN=30000UL, REST=60000UL;
bool running=false, manual=false, lastButton=false;
unsigned long started=0, stopped=0, sampled=0;
void pump(bool on){
 if(on==running)return;
 running=on;
 digitalWrite(RELAY,on?LOW:HIGH);
 if(on)started=millis();else stopped=millis();
}
void setup(){
 digitalWrite(RELAY,HIGH);pinMode(RELAY,OUTPUT);
 pinMode(LEVEL,INPUT_PULLUP);pinMode(MANUAL,INPUT_PULLUP);
 Serial.begin(9600);stopped=millis();
}
void loop(){
 unsigned long now=millis();
 bool waterOK=digitalRead(LEVEL)==LOW;
 bool pressed=digitalRead(MANUAL)==LOW;
 if(pressed&&!lastButton){manual=!manual;delay(40);}
 lastButton=pressed;
 if(!waterOK || (running && now-started>=MAX_RUN)){
 pump(false);manual=false;
 }
 if(now-sampled<1000)return;
 sampled=now;
 long sum=0;
 for(byte i=0;i<10;i++)sum+=analogRead(SOIL);
 int raw=sum/10;
 bool plausible=raw>5&&raw<1018;
 if(!waterOK||!plausible){pump(false);manual=false;}
 else if(running&&!manual&&raw<=WET)pump(false);
 else if(!running&&now-stopped>=REST&&(manual||raw>=DRY))pump(true);
 Serial.print("Raw: ");Serial.print(raw);
 Serial.print(" Water available: ");Serial.print(waterOK);
 Serial.print(" Manual request: ");Serial.print(manual);
 Serial.print(" Pump: ");Serial.println(running);
}
