#include <ESP32Servo.h>

Servo myServo;
Servo myServo1;
//Servo myServo2;
//Servo myServo3;


void setup() {
  myServo.attach(33);
  myServo1.attach(32);
  //myServo2.attach(8);
  //myServo3.attach(9);
  delay(1000);
  //myServo.write(50);
  //myServo1.write(20);
  //myServo2.write(20);
  //myServo3.write(20);
}

void loop() {
}