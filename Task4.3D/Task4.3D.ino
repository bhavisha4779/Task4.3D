#include <Arduino.h>

#define LED1 9
#define LED2 10
#define LED3 11
#define BUTTON 2
#define PIR 3
#define TRIG 6
#define ECHO 7

unsigned long previousMillis = 0;
const long interval = 1000;

bool led1State = LOW;
bool led3State = LOW;
bool pirState = LOW;
bool lastButtonState = HIGH;

long readUltrasonic() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duration = pulseIn(ECHO, HIGH);
  return duration * 0.034 / 2;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(PIR, INPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  Serial.println("System ready. PIR warming up for 30s...");
  delay(30000);
  Serial.println("PIR active.");
}

void loop() {
  bool buttonState = digitalRead(BUTTON);
  if (buttonState == LOW && lastButtonState == HIGH) {
    led1State = !led1State;
    digitalWrite(LED1, led1State);
    Serial.println("Button pressed");
  }
  lastButtonState = buttonState;

  bool pirReading = digitalRead(PIR);
  if (pirReading != pirState) {
    pirState = pirReading;
    if (pirState == HIGH) {
      digitalWrite(LED2, HIGH);
      Serial.println("PIR: Motion detected");
    } else {
      digitalWrite(LED2, LOW);
      Serial.println("PIR: No motion");
    }
  }

  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    led3State = !led3State;
    digitalWrite(LED3, led3State);
    long distance = readUltrasonic();
    Serial.print("Ultrasonic distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }
}
