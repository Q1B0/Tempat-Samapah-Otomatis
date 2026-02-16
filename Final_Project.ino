#include <Servo.h>
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

#define BLYNK_AUTH_TOKEN  "pBLRhuwuP0_fH-_4zZrPtP7M7XyOzt6h"
#define BLYNK_PRINT Serial
#define DEFAULT_MIN_PULSE_WIDTH 500
#define DEFAULT_MAX_PULSE_WIDTH 2500
#define DEFAULT_NEUTRAL_PULSE_WIDTH 1500
#define BLYNK_MAX_SENDBYTES 256

WidgetLCD lcd(V0);
Servo servo;
int pinValue;
int lastMillis = 0;

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "Brokenhome";
char pass[] = "yttaygy505";

BLYNK_WRITE(V2) {
  pinValue = param.asInt();
}

long Jarak (int triggerPin, int echoPin) {
  pinMode(triggerPin, OUTPUT);
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);
  digitalWrite(triggerPin, HIGH); 
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);
  pinMode(echoPin, INPUT);
  return pulseIn(echoPin, HIGH);
}

long Sampah (int TrigPin, int EchoPin) {
  pinMode(TrigPin, OUTPUT);
  digitalWrite(TrigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(TrigPin, HIGH); 
  delayMicroseconds(10);
  digitalWrite(TrigPin, LOW);
  pinMode(EchoPin, INPUT);
  return pulseIn(EchoPin, HIGH);
}

void Sensor1() {
  int jaraknya = 0;
  jaraknya = (0.03446 * Jarak(D7,D8))/2;
  if (millis() - lastMillis > 1000) {
    Blynk.virtualWrite(V0, jaraknya);
    Blynk.virtualWrite(V4, servo.read());
    lastMillis = millis();
  }
  Serial.print("Sensor 1 ");
  Serial.print(jaraknya);
  Serial.println(" CM");
  if(pinValue == HIGH) { 
    digitalWrite(5,HIGH);
    if (jaraknya < 30) {
      servo.write(180);
    }
    else {
      servo.write(0);
    }
  }
  else{
    digitalWrite(5,LOW);
  }
  delay(100);
}

void Sensor2() {
  int distance = 0;
  distance = (0.03446 * Sampah(D1,D2))/2;
  if (millis() - lastMillis > 1000) {
    Blynk.virtualWrite(V1, distance);
    Blynk.virtualWrite(V3, distance);
    lastMillis = millis();
  }
  Serial.print("Sensor 2 ");
  Serial.print(distance);
  Serial.println(" CM");
  lcd.clear();
  if (distance < 5) {
    Blynk.notify("Tempat Sampah Penuh COKK...!");
    lcd.print(0,0,"Sampah Penuh");
    lcd.print(0,1,"Harap Buang");
  }
  else {
    lcd.print(0,0,"Sampah Kosong");
    lcd.print(0,1,"Santai Dulu");
  }
  delay(300);
}

void setup() {
  servo.attach(D4,DEFAULT_MIN_PULSE_WIDTH,DEFAULT_MAX_PULSE_WIDTH,DEFAULT_NEUTRAL_PULSE_WIDTH);
  Serial.begin(115200);
  Blynk.begin(auth, ssid, pass, "iot.amikom.ac.id", 8080);
}

void loop() {
  Blynk.run();
  Sensor1();
  Sensor2();
}
