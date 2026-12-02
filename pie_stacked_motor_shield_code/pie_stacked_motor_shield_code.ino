// Movement test - includes x and z-axis movements and matcha/water dispensers

#include <Adafruit_MotorShield.h>
#include <Servo.h>
#include <Wire.h>

// Create motor shield objects
Adafruit_MotorShield AFMSbot = Adafruit_MotorShield(0x60);  // bottom motor shield
Adafruit_MotorShield AFMStop = Adafruit_MotorShield(0x61);  // top motor shield

Adafruit_StepperMotor *xMotor = AFMStop.getStepper(200, 1);   // stepper motor for x-axis motion, connected to motor port #1 of top motor shield
Adafruit_StepperMotor *zMotor1 = AFMSbot.getStepper(200, 1);  // stepper motor for z-axis motion, connected to motor port #1 of bottom motor shield
Adafruit_StepperMotor *zMotor2 = AFMSbot.getStepper(200, 2);  // stepper motor for z-axis motion, connected to motor port #2 of bottom motor shield

Servo matchaServo;  // servo for matcha dispenser

int solenoidPin = 8;  // solenoid valve will be connected to pin D8

int matchaPos = 0;    // stores matcha dispenser position
int matchaMax = 180;  // stores maximum position that matcha dispenser will reach

int xSteps = 0;             // number of steps that the arm will move in the x-axis
const int xStepsMax = 100;  // maximum number of steps taken in the x-axis
const int zStepsMax = 200;  // maximum number of steps taken in the z-axis
int zSteps = 0;             // number of steps that the arm will move in the z-axis

const int whiskCountMax = 5;  // maximum amount of times the whisk will move back and forth
int whiskCount = 0;           // amount of times the whisk has gone back and forth
const int waterTime = 0;      // amount of time that water will dispense for

void setup() {
  while (!Serial);
  Serial.begin(9600);  // set up Serial library at 9600 bps
  Serial.println("Motor shield connected.");

  AFMSbot.begin();  // start the bottom shield
  AFMStop.begin();  // start the top shield

  xMotor->setSpeed(50);   // sets x-axis motor speed to 50 rpm
  zMotor1->setSpeed(75);  // sets z-axis motor speed to 100 rpm
  zMotor2->setSpeed(75);  // sets z-axis motor speed to 100 rpm

  pinMode(solenoidPin, OUTPUT);    // sets solenoid pin as an output
  digitalWrite(solenoidPin, LOW);  // ensures solenoid valve starts as closed

  matchaServo.attach(9);  // matcha dispenser servo connects to pin D9
}

void loop() {
  // matcha dispenser opens
  for (matchaPos = 0; matchaPos <= matchaMax; matchaPos += 1) {
    matchaServo.write(matchaPos);
    delay(7);
  }

  // matcha dispenser closes
  for (matchaPos = matchaMax; matchaPos >= 0; matchaPos -= 1) {
    matchaServo.write(matchaPos);
    delay(7);
  }

  // waits 2 seconds before water dispenser sequence starts
  delay(2000);

  // water valve opens
  digitalWrite(solenoidPin, HIGH);

  // valve stays open for amount of time we want water to flow for
  delay(waterTime);

  // water valve closes
  digitalWrite(solenoidPin, LOW);

  // waits 2 seconds before arm starts moving
  delay(2000);

  // arm moves down into bowl
  for (zSteps = 0; zSteps <= zStepsMax; zSteps++) {
    zMotor1->step(1, BACKWARD, SINGLE);
    zMotor2->step(1, BACKWARD, SINGLE);
  }

  // reset number of steps we've taken
  zSteps = 0;

  // whisks back and forth a given amount of times
  for (whiskCount = 0; whiskCount <= whiskCountMax; whiskCount++) {
    for (xSteps = 0; xSteps <= xStepsMax; xSteps++) {
      xMotor->step(1, FORWARD, SINGLE);
    }
    for (xSteps = xStepsMax + 1; xSteps >= 1; xSteps--) {
      xMotor->step(1, BACKWARD, SINGLE);
    }
  }

  // reset number of steps we've taken
  xSteps = 0;

  // reset amount of time whisk has moved
  whiskCount = 0;

  // arm moves up out of bowl
  for (zSteps = 0; zSteps <= zStepsMax; zSteps++) {
    zMotor1->step(1, FORWARD, SINGLE);
    zMotor2->step(1, FORWARD, SINGLE);
  }

  // reset number of steps we've taken
  zSteps = 0;

  // wait 5 seconds before redoing the loop
  delay(5000);
}