/* TME 441
*  Milestone 3 - Object manipulation
*
*  This template includes example code to test your stepper and servo motors.
*  Once you are done testing, you should create your own Arduino sketch and
*  import the rest of your reusable code (motor_control.h and other *.ino files).
* 
*  @author Noah Humphrey, Sarah Lord and Nick French
*  @version 2026
*/
#include <Stepper.h>
#include <Servo.h>
#include <Encoder.h>
#include <Wire.h>
#include "HUSKYLENS.h"
#include "motor_control.h"
HUSKYLENS cam;

const int restAngle = 125; // Bigger numbers go down
const int liftAngle = 35; //smaller raise the lift height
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
delay(2000);
svm.attach(52, 500, 2500);
Serial3.begin(9600);  // HuskyLens

 // Configure HuskyLens camera
  while (!cam.begin(Serial3)) {
    Serial.println(F("Begin failed!"));
    Serial.println(F("1.Please recheck the \"Protocol Type\" in HUSKYLENS (General Settings>>Protocol Type>>Serial 9600)"));
    Serial.println(F("2.Please recheck the connection."));
    delay(100);
  }
  Serial.println("HuskyLens Connected!");
  // Set the HuskyLens to tag recognition mode
  cam.writeAlgorithm(ALGORITHM_TAG_RECOGNITION);
  delay(1000);


  
//Drive Function here
  driveFunction(); // drive to the block using ultrasonic sensor
  servoLift(restAngle);
  stepperMove(-rotations); // Clamp the block with the stepper
  delay(500);
  servoLift(liftAngle); // Lift the block with the servo
  delay(500);
  driveDistance(20);// Drive to the drop-off location
  stepperMove(rotations); // Open the stepper to release the block
  servoLift(restAngle); // Lower the block with the servo
  
}
