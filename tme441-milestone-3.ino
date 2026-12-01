/* TME 441
*  Milestone 3 - Object manipulation
*
*  This template includes example code to test your stepper and servo motors.
*  Once you are done testing, you should create your own Arduino sketch and
*  import the rest of your reusable code (motor_control.h and other *.ino files).
* 
*  @author Matthew Ford
*  @version 2026
*/
#include <Stepper.h>
#include <Servo.h>
#include <Encoder.h>
#include "motor_control.h"

const int restAngle = 115; // Bigger numbers go down
const int liftAngle = 0; //smaller numbers go up
const float rotations = 2.35; //Value used to determine how far open and closed the jaws actuate
// Global variables for the stepper motor homing function (see below)
volatile bool swPressed = false;  // Flag to indicate if the limit switch is pressed

// Initialize stepper motor with 2048 steps per revolution
// Replace In1, In2, In3, In4 with the pin numbers connected to the stepper motor driver
Stepper stm(2048, 22, 26, 24, 28);

// Initialize servo motor
Servo svm;

int main(){
init();
initMotors();// Initialize the motors
Serial.begin(115200);  // USB serial for debugging
svm.attach(52, 500, 2500);
  
//Drive Function here
  //driveFunction(); // drive to the block
  servoLower();
  stepperClamp(); // Clamp the block with the stepper
  delay(1000);
  servoLift(); // Lift the block with the servo
  delay(1000);
  servoLower(); // Lower the block with the servo
  stepperOpen(); // Open the stepper to release the block
}
//Drive function that navigates the robot 
void driveFunction() {
  Serial.println("Measuring distance");

  float distance = rangeToFind();

  Serial.println(distance);

  //driveDistance(distance - 1);

  Serial.println("Drive complete");

  delay(1000);
}
//Negative values close the jaws
//Positive values open the jaws
void stepperClamp(){
  int feedRate = rotations * 2048;
  stm.setSpeed(10);  // Set speed to 10 RPM
  stm.step(-feedRate);  // close jaw
    delay(1000);     // Wait for 1 second  
}
void stepperOpen(){
  int feedRate = rotations * 2048;
  stm.setSpeed(10);  // Set speed to 10 RPM
  stm.step(feedRate); // Open Jaw
  delay(1000);     // Wait for 1 second
}
//Lifts the jaws using the servo motor
void servoLift() {
  for (int angle = svm.read(); angle >= liftAngle; angle--) {
    svm.write(angle);
    delay(50);
  }
  delay(1000);
}

void servoLower() {
  for (int angle = svm.read(); angle <= restAngle; angle++) {
    svm.write(angle);
    delay(50);
  }
  delay(1000);
}

/**
 * Take 10 range measurements and return the average without the lowest and highest values.
 * @return Average distance in centimeters
 */
float rangeToFind() {
  float distances[10]; //changed from int to float for accuracy

  for (int i = 0; i < 10; i++) {
    distances[i] = rangeToTarget();
    delay(50);
  }

  // Sort the measurements from smallest to largest
  for (int i = 0; i < 10 - 1; i++) {
    for (int j = i + 1; j < 10; j++) {
      if (distances[j] < distances[i]) {
        float temp = distances[i];
        distances[i] = distances[j];
        distances[j] = temp;
      }
    }
  }

  // Exclude the minimum and maximum values, then average the remaining 8
  float sum = 0;
  for (int i = 1; i < 9; i++) {
    sum += distances[i];
  }

  return sum / 8.0;
}


void loop() {
  // Testing functions. Uncomment the one you want to test.
  // testStepperMotor();
  //testServoMotor();
  // testRangeSensor();
}

/*******************************************************************************
 * Helper functions
 *******************************************************************************/
/**
 * Home a stepper motor by rotating until the limit switch is triggered,
 * then backing off slightly to release the switch and establish a known start position.
 * 
 * @param s1 The stepper motor object to home
 * @param SWITCH_PIN The pin number connected to the limit switch
 */
void findStepperHome(Stepper s1, int SWITCH_PIN) {

  s1.setSpeed(10);  // Set speed to 10 RPM

  // Initialize the limit switch
  pinMode(SWITCH_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(SWITCH_PIN), toggleSwitch, FALLING);

  while (!swPressed) {
    s1.step(5);  // Rotate by a small increment
  }

  s1.step(-10);  // Reverse a small amount to unpress the switch

  // Detach the interrupt to prevent further triggering
  detachInterrupt(digitalPinToInterrupt(SWITCH_PIN));
}

// Interrupt to toggle limit switch
void toggleSwitch() {
  swPressed = true;
}

/**
 * Measure range to target with ultrasonic sensor
 * @return Range to target in centimeters
 */
float rangeToTarget() { //changed to float
  const int TRIG = 47;  // Purple Wire Pin connected to the ultrasonic sensor TRIG
  const int ECHO = 45;  // Pin connected to the ultrasonic sensor ECHO

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  // Send trigger pulse
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(15);
  digitalWrite(TRIG, LOW);

  // Measure echo pulse
  long dt = pulseIn(ECHO, HIGH);

  return dt / 58;  // Estimate range to target
}