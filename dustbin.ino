#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID "TMPL3vAqoyUt"
#define BLYNK_TEMPLATE_NAME "smartdustbin"
#define BLYNK_AUTH_TOKEN "RTqGaJTuqEmsbnbLfOtmRECEwsYi5GHy"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>

char ssid[] = "Tecno Camon 20 Pro";
char pass[] = "1234567890";

// L298N
#define IN1 26
#define IN2 27
#define IN3 32
#define IN4 33
#define ENA 14
#define ENB 25

// Ultrasonic
#define trigPin 5
#define echoPin 18

// Servo
#define servoPin 13

Servo lidServo;

long duration;
int distance;

// ---------------- MOTOR FUNCTIONS ----------------

void forward() {
 digitalWrite(IN1,HIGH); digitalWrite(IN2,LOW);
 digitalWrite(IN3,HIGH); digitalWrite(IN4,LOW);
}

void backward() {
 digitalWrite(IN1,LOW); digitalWrite(IN2,HIGH);
 digitalWrite(IN3,LOW); digitalWrite(IN4,HIGH);
}

void left() {
 digitalWrite(IN1,LOW); digitalWrite(IN2,HIGH);
 digitalWrite(IN3,HIGH); digitalWrite(IN4,LOW);
}

void right() {
 digitalWrite(IN1,HIGH); digitalWrite(IN2,LOW);
 digitalWrite(IN3,LOW); digitalWrite(IN4,HIGH);
}

void stopMotor() {
 digitalWrite(IN1,LOW); digitalWrite(IN2,LOW);
 digitalWrite(IN3,LOW); digitalWrite(IN4,LOW);
}

// ---------------- BLYNK BUTTONS ----------------

BLYNK_WRITE(V5){ if(param.asInt()) forward(); else stopMotor(); }
BLYNK_WRITE(V6){ if(param.asInt()) backward(); else stopMotor(); }
BLYNK_WRITE(V7){ if(param.asInt()) left(); else stopMotor(); }
BLYNK_WRITE(V8){ if(param.asInt()) right(); else stopMotor(); }
BLYNK_WRITE(V9){ if(param.asInt()) stopMotor(); }

// ---------------- SETUP ----------------

void setup() {

 Serial.begin(9600);

 pinMode(IN1,OUTPUT);
 pinMode(IN2,OUTPUT);
 pinMode(IN3,OUTPUT);
 pinMode(IN4,OUTPUT);

 pinMode(ENA,OUTPUT);
 pinMode(ENB,OUTPUT);

 analogWrite(ENA,150);
 analogWrite(ENB,150);

 pinMode(trigPin, OUTPUT);
 pinMode(echoPin, INPUT);

 lidServo.attach(servoPin);
 lidServo.write(0);   // closed

 Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

// ---------------- LOOP ----------------

void loop() {

 Blynk.run();

 // Ultrasonic distance
 digitalWrite(trigPin, LOW);
 delayMicroseconds(2);
 digitalWrite(trigPin, HIGH);
 delayMicroseconds(10);
 digitalWrite(trigPin, LOW);

 duration = pulseIn(echoPin, HIGH);
 distance = duration * 0.034 / 2;

 Serial.print("Distance: ");
 Serial.println(distance);

 // Servo logic
 if(distance > 0 && distance < 5){
    lidServo.write(90);   // OPEN
 }
 else{
    lidServo.write(0);    // CLOSE
 }

 delay(200);
}
