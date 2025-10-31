#include <Adafruit_MotorShield.h>
#include "Adafruit_seesaw.h"

const int stepsPerRotation = 200; 
const int port = 1;
const int frequency = 1600;   // Hz
const int speed = 10;   // rpm

Adafruit_MotorShield AFMS = Adafruit_MotorShield();   // importing library
Adafruit_StepperMotor *stepper1 = AFMS.getStepper(stepsPerRotation, port);    // assigning stepper (200 steps per rotation)


void setup() {
  Serial.begin(9600);
  while(!Serial);
  Serial.println("====> Starting Program <====");

  if (!AFMS.begin(frequency)) {
    Serial.println("MotorShield not found");
    while (1);
  }

  Serial.println("MotorShield found");
  stepper1->setSpeed(speed * 10);

  stepper1->step(100, FORWARD, SINGLE);

  stepper1->setSpeed(speed);
  stepper1->step(100, BACKWARD, SINGLE);
  delay(1000);

  stepper1->setSpeed(speed);
 }

void loop() {
  //stepper1->step(25, FORWARD, SINGLE);
  //delay(1000);
}
