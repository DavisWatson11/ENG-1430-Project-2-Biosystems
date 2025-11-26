#include <Adafruit_MotorShield.h>
#include <Servo.h>
#include <Arduino_APDS9960.h>

// Create the motor shield object with the default I2C address
Adafruit_MotorShield AFMS = Adafruit_MotorShield();

// Connector a stepper motor to port 1 with default 200 steps per rotation (1.8 degrees)
Adafruit_StepperMotor *myMotor1 = AFMS.getStepper(200, 1);
// Connect the second stepper motor to port 2, with same defaulted values
Adafruit_StepperMotor *myMotor2 = AFMS.getStepper(200, 2);  
Servo servo1;   // initialize servo motors
Servo servo2;

bool top = false; // true if the elevator is at the top of the shaft
bool turbineOn = false; // true if the wind turbine is active 
bool backForth = false;  


void setup() {
  Serial.begin(9600);   // set default BAUD rate to 9600 bps
    while (!Serial);

  randomSeed(analogRead(0));
  
  if (!AFMS.begin()) {
    Serial.println("Could not find Motor Shield, check wiring");
    while (1);
  }
  Serial.println("Motor Shield found!");

  myMotor1->setSpeed(100);    // in units of rpm
  myMotor2->setSpeed(200);      // elevator

  servo1.attach(9);   // pins 9 and 10 for the servo
  servo2.attach(10);

  if (!servo1.attached() || !servo2.attached()) {     // attach servo motors
    Serial.println("No servo found");
  } else {
    Serial.println("Both servos have been registered and attached!");
  }

  if (!APDS.begin()) {          // initialize colour sensor
    Serial.println("Error initializing APDS-9960 sensor.");
  }else{
    Serial.println("All motors are good");
  }
}

// this method runs continuously while the arduino has power 
void loop() {
  int r, g, b;    // colour sensor primary colour values

  while (!APDS.colorAvailable()) {    // failsafe system to save memory
    delay(500);
  }

  if (APDS.colorAvailable()) {    // if colour can be read
    processColour(r, g, b);
    controlHub(r, g, b);
  }
}

// void processColour() method reads in the colour from the colour sensor and updates parameters
// r (red value), g (green value), and b (blue value) accordingly before returning to the calling method
void processColour(int& r, int& g, int& b) {
  APDS.readColor(r, g, b);
}

// This method controls the logic for the key-card sensor
// Parameters int r, g, b are the values for each colour
void controlHub(int r, int g, int b) {
  const int RED_THRESHOLD = 140;    // set the threshold for a colour to be activated 
  const int GREEN_THRESHOLD = 140;
  const int BLUE_THRESHOLD = 140;

  // if key card is red
  if (r > RED_THRESHOLD && g < GREEN_THRESHOLD && b < BLUE_THRESHOLD) {
    Serial.println("RED!!!");
    // control elevators
    if (top) {
      myMotor2->step(1100, BACKWARD, SINGLE);
    } else {
      myMotor2->step(1100, FORWARD, SINGLE);
    }

    top = !top;
    delay(500);
 } else { 
  if (r < RED_THRESHOLD && g > GREEN_THRESHOLD && b < BLUE_THRESHOLD){
    int randomNumber = random(50, 200);
    // if the key card is green     
    Serial.println("GREEN" + randomNumber);
    if(backForth){
      myMotor1->step(randomNumber, FORWARD, SINGLE);
    } else {
      myMotor1->step(randomNumber, BACKWARD, SINGLE);
    }

    backForth = !backForth;
    delay(500);

 } else {
      if (r < RED_THRESHOLD && g < GREEN_THRESHOLD && b > BLUE_THRESHOLD) {
        // if the key card is blue
        // control wind turbine
        Serial.println("BLUE!!!");

        turbineOn = !turbineOn;
        if (turbineOn) {    // start turbine spin
          servo1.write(160);
        } else 
        {
          servo1.write(90);   // sets speed to 0
        }
        delay(500);
      }
  }
}

   // delay to stop input overload
}

