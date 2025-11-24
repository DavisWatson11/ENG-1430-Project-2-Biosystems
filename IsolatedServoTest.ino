#include <Adafruit_MotorShield.h>
#include <Servo.h>
#include <Arduino_APDS9960.h>

Adafruit_MotorShield AFMS = Adafruit_MotorShield();
Servo servo1;

void setup() {
  // put your setup code here, to run once:
  servo1.attach(10);
  if (servo1.attached()) {
   Serial.println("Servo Registered");
  } else {
   Serial.println("No servo found");
  }

}

void loop() {
  // put your main code here, to run repeatedly:
  servo1.write(170);
}
