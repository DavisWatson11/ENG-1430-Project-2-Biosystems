#include <Adafruit_MotorShield.h>
#include <Servo.h>
#include <Arduino_APDS9960.h>

// Create the motor shield object with the default I2C address
Adafruit_MotorShield AFMS = Adafruit_MotorShield();
// Or, create it with a different I2C address (say for stacking)
//Adafruit_MotorShield AFMS = Adafruit_MotorShield(0x61);

// Connect a stepper motor with 200 steps per revolution (1.8 degree)
// to motor port #2 (M3 and M4)
Adafruit_StepperMotor *myMotor = AFMS.getStepper(200, 1);
Adafruit_StepperMotor *myMotor2 = AFMS.getStepper(200, 2);

Servo servo1;
bool top = false; // if the elevator is at the top or not  
bool backFourth = false; // which way the solar panel spins

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);           // set up Serial library at 9600 bps
    while (!Serial);
  // Serial.println("Stepper test!");

  randomSeed(analogRead(0));

  if (!AFMS.begin()) {         // create with the default frequency 1.6KHz
    if (!AFMS.begin(1000)) {  // OR with a different frequency, say 1KHz
    Serial.println("Could not find Motor Shield. Check wiring.");
    while (1);
    }
  }
  Serial.println("Motor Shield found.");
  

  myMotor->setSpeed(500);  // 500 rpm
  myMotor2->setSpeed(100); // 100 rpm
  
  //servo1.attach(9);
  //if (servo1.attached()) {
   // Serial.println("Servo Registered");
  //} else {
   // Serial.println("No servo found");
  //}

  if (!APDS.begin()) {
    Serial.println("Error initializing APDS-9960 sensor.");
  }
}

void loop() {
  // put your main code here, to run repeatedly:
  /*myMotor->step(1500, FORWARD, SINGLE);
  delay(4000);
  myMotor->step(1500, BACKWARD, SINGLE);
  delay(4000);
  */
  
  int r, g, b;
  //Serial.println("loop");
  //servo1.writeMicroseconds(1000);

  // working servo code:
  /*
  servo1.write(170);
  delay(1000);
  servo1.write(80);
  delay(1000);
  servo1.write(100);
  delay(1000);
  servo1.write(0);
  delay(1000);
  */

  while (!APDS.colorAvailable()) {    // failsafe system to save memory
    delay(500);
  }

  if (APDS.colorAvailable()) {    // if there is a colour to be read, read it
    processColour(r, g, b);
    Serial.print("Red: ");      // print results for testing purposes
    Serial.println(r);
    Serial.print("Green: ");
    Serial.println(g);
    Serial.print("Blue: ");
    Serial.println(b);
    controlHub(r, g, b);
  }

}

// This method reads in a colour from the APDS colour sensor and updates parameters red, green, and blue accordingly
void processColour(int& r, int& g, int& b) {
  APDS.readColor(r, g, b);
}

// This method controls the logic for the key-card sensor
void controlHub(int r, int g, int b) {
  const int RED_THRESHOLD = 140;
  const int GREEN_THRESHOLD = 140;
  const int BLUE_THRESHOLD = 140;

  // if key card is red
  if (r > RED_THRESHOLD && g < GREEN_THRESHOLD && b < BLUE_THRESHOLD) {
    // control elevators
    if (top) {
      myMotor->step(1500, FORWARD, SINGLE);
    } else {
      myMotor->step(1500, BACKWARD, SINGLE);
    }

    top = !top;
 } else if (r < RED_THRESHOLD && g > GREEN_THRESHOLD && b < BLUE_THRESHOLD){

    int randomNumber = random(100, 1500);
    // if the key card is green  
    if (backFourth) {
      myMotor2->step(randomNumber, FORWARD, SINGLE);
    } else {
      myMotor2->step(randomNumber, BACKWARD, SINGLE);
    }

    backFourth = !backFourth;
 }

 delay(10000);
}

