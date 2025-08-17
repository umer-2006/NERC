#include <Servo.h>
#include <Adafruit_TCS34725.h>

Servo myservo;  // Create a servo object

int angle = 90;  // Set the desired angle (0 to 180)
// Pin definitions for Arduino Mega
#define RIGHT_IR_SENSOR 22
#define LEFT_IR_SENSOR 23
#define COUNTER_IR_SENSOR 24
#define RIGHT_MOTOR_IN1 25
#define RIGHT_MOTOR_IN2 26
#define LEFT_MOTOR_IN1 27
#define LEFT_MOTOR_IN2 28
#define RIGHT_MOTOR_PWM 9  // PWM pins on Mega: 2-13, 44-46
#define LEFT_MOTOR_PWM 10 // PWM pins on Mega: 2-13, 44-46
#define reverse_Right 29
#define reverse_Left 30
#define JUNCTION_SENSOR 44 // New sensor for counting junctions

// Motor speed (50% PWM)
#define MOTOR_SPEED 155 // 127 out of 255
#define TURN_SPEED 130

// Global variables
int duration = 0;
int counter = 0;
int station_counter = 0;
int Turningspeed = 1100;
int stay = 1000;
String detectedColor = "";
int pattern = 20;

int fruit = 2;
// Define sensor pins for pattern detection
const int sensorPins[] = {36, 37, 38, 39, 40, 41, 42, 43};
const int numSensors = 8;

// Define the reference arrays for patterns
const int patterns[20][8] = {
  {0, 1, 0, 1, 0, 1, 0, 0}, // Pattern 1
  {1, 1, 0, 0, 0, 0, 0, 0}, // Pattern 2
  {0, 0, 1, 1, 1, 0, 0, 0}, // Pattern 3
  {0, 0, 0, 1, 1, 0, 0, 0}, // Pattern 4
  {1, 0, 0, 1, 0, 0, 0, 1}, // Pattern 5
  {1, 1, 0, 0, 0, 0, 1, 0}, // Pattern 6
  {0, 0, 0, 0, 0, 1, 0, 1}, // Pattern 7
  {0, 0, 1, 1, 0, 0, 0, 0}, // Pattern 8
  {0, 0, 1, 0, 1, 0, 0, 0}, // Pattern 9
  {0, 0, 0, 1, 0, 1, 0, 1}, // Pattern 10
  {0, 0, 0, 1, 0, 1, 0, 0}, // Pattern 11
  {0, 0, 0, 1, 0, 0, 0, 1}, // Pattern 12
  {1, 0, 0, 0, 0, 1, 0, 1}, // Pattern 13
  {1, 1, 0, 0, 0, 0, 0, 1}, // Pattern 14
  {1, 0, 0, 0, 1, 1, 0, 0}, // Pattern 15
  {0, 1, 1, 0, 0, 0, 0, 1}, // Pattern 16
  {0, 1, 0, 1, 0, 0, 0, 1}, // Pattern 17
  {1, 0, 0, 1, 0, 1, 0, 0}, // Pattern 18
  {1, 0, 0, 1, 0, 0, 1, 0}, // Pattern 19
  {0, 1, 0, 1, 0, 0, 1, 0}  // Pattern 20
};

// Initialize TCS34725 sensor
Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_4X);

void setup() {
  // Set up IR sensors as input
  pinMode(RIGHT_IR_SENSOR, INPUT);
  pinMode(LEFT_IR_SENSOR, INPUT);
  pinMode(COUNTER_IR_SENSOR, INPUT);
  pinMode(reverse_Right, INPUT);
  pinMode(reverse_Left, INPUT);
  pinMode(JUNCTION_SENSOR, INPUT); // Set up junction sensor

  // Set up motor control pins as output
  pinMode(RIGHT_MOTOR_IN1, OUTPUT);
  pinMode(RIGHT_MOTOR_IN2, OUTPUT);
  pinMode(LEFT_MOTOR_IN1, OUTPUT);
  pinMode(LEFT_MOTOR_IN2, OUTPUT);
  pinMode(RIGHT_MOTOR_PWM, OUTPUT);
  pinMode(LEFT_MOTOR_PWM, OUTPUT);

  // Initialize sensor pins as inputs
  for (int i = 0; i < numSensors; i++) {
    pinMode(sensorPins[i], INPUT);
  }

  // Start serial communication
  Serial.begin(9600);
  Serial.println("TCS34725 Color Sensor Monitor");
  Serial.println("---------------------------");

  // Initialize TCS34725 sensor
  if (tcs.begin()) {
    Serial.println("Found sensor");
  } else {
    Serial.println("No TCS34725 found ... check your connections");
    while (1);
  }

  myservo.attach(8);    // Attach the servo to pin 9 (PWM pin)
  myservo.write(90); // Move servo to the specified angle

  // Initialize motors to stop
  stopMotors();
}

// New reverse_count function
void reverse_count(int targetCount) {
  int junctionCount = 0;
  int lastState = HIGH; // Assume HIGH is off the junction line

  // Start moving in reverse
  runRightMotorReverse();
  runLeftMotorReverse();

  while (junctionCount < targetCount) {
    int junctionSensor = digitalRead(JUNCTION_SENSOR);

    // Detect falling edge (transition from HIGH to LOW) indicating a junction
    if (lastState == HIGH && junctionSensor == LOW) {
      junctionCount++;
      Serial.print("Junction detected: ");
      Serial.println(junctionCount);
      delay(150); // Debounce delay to avoid multiple counts
    }

    lastState = junctionSensor;

    // Read reverse sensors for line following
    int R_R = digitalRead(reverse_Right);
    int R_L = digitalRead(reverse_Left);

    // Adjust motors based on reverse sensors
    if (R_R == LOW) {
      runLeftMotorReverse();
    } else {
      stopLeftMotor();
    }

    if (R_L == LOW) {
      runRightMotorReverse();
    } else {
      stopRightMotor();
    }

    if (R_R == HIGH && R_L == HIGH) {
      runRightMotorReverse();
      runLeftMotorReverse();
    }

    delay(10); // Small delay for stability
  }

  // Stop motors once target count is reached
  stopMotors();
}

void loop() {
  // Read IR sensor values
  int rightIR = digitalRead(RIGHT_IR_SENSOR);
  int leftIR = digitalRead(LEFT_IR_SENSOR);
  int counterIR = digitalRead(COUNTER_IR_SENSOR);

  // Control motors based on sensor input
  if (rightIR == LOW) {
    runRightMotor();
  } else {
    stopRightMotor();
  }

  if (leftIR == LOW) {
    runLeftMotor();
  } else {
    stopLeftMotor();
  }

  // If both sensors detect white
  if (leftIR == HIGH && rightIR == HIGH) {
    runRightMotor();
    runLeftMotor();
  }

  // Counter logic
  if (leftIR == HIGH && rightIR == HIGH && counterIR == HIGH) {
    counter++;
    delay(150);
    if (counter == 2) {
      turnright();
      straight(1000);
      reverse_gear(2000); 
      delay(2000);
    }
    if (counter == 3) {
      turnleft();
      myservo.write(0);
    }
    if (counter == 5) {
      turnleft();
}
    // pattern 2
if (pattern == 2) {
      if (counter == 8) {
        turnleft();
      }
      if (counter == 9) {
        turnright();
      }
      if (counter == 11) {
        stopMotors();
        myservo.write(90);
        delay(2000);
      }
      if (counter == 12) {
        turnright();
      }
      if (counter == 13) {
        turnright();
      }
      if (counter == 19) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 22) {
        turnleft();
      }
      if (counter == 24) {
        turnright();
      }
      if (counter == 26) {
        stopMotors();
        myservo.write(90);
        delay(2000);
      }
      if (counter == 27) {
        turnright();
      }
      if (counter == 29) {
        turnright();
      }
      if (counter == 35) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 38) {
        turnleft();
      }
      if (counter == 41) {
        turnright();
      }
      if (counter == 43) {
        stopMotors();
        myservo.write(90);
        delay(2000);
      }
      if (counter == 44) {
        turnright();
      }
      if (counter == 47) {
        turnright();
      }
      if (counter == 53) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 59) {
        turnright();
      }
      if (counter == 60) {
        straight(1000);
        stopMotors();
        delay(10000);
      }
}
    // pattern_3
if (pattern == 3) {
      if (counter == 7) {
        turnleft();
      }
      if (counter == 8) {
        turnright();
      }
      if (counter == 10) {
        stopMotors();
        myservo.write(50);
        delay(2000);
      }
      if (counter == 11) {
        turnright();
      }
      if (counter == 12) {
        turnright();
      }
      if (counter == 17) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 19) {
        turnleft();
      }
      if (counter == 21) {
        turnright();
      }
      if (counter == 23) {
        stopMotors();
        myservo.write(50);
        delay(2000);
      }
      if (counter == 24) {
        turnright();
      }
      if (counter == 26) {
        turnright();
      }
      if (counter == 31) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 35) {
        turnleft();
      }
      if (counter == 38) {
        stopMotors();
        myservo.write(50);
        turnleft();
      }
      if (counter == 39) {
        turnleft();
      }
      if (counter == 42) {
        turnright();
      }
      if (counter == 45) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 51) {
        turnright();
      }
      if (counter == 52) {
        turnright();
        straight(1000);
        stopMotors();
        delay(10000);
      }
}
    // pattern_4
if (pattern == 8) {
      if (counter == 7) {
        turnleft();
      }
      if (counter == 8) {
        turnright();
      }
      if (counter == 10) {
        stopMotors();
        myservo.write(90);
        delay(2000);
      }
      if (counter == 12) {
        turnright();
      }
      if (counter == 13) {
        turnright();
      }
      if (counter == 19) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 23) {
        turnleft();
      }
      if (counter == 25) {
        stopMotors();
        myservo.write(90);
        delay(2000);
      }
      if (counter == 26) {
        turnleft();
      }
      if (counter == 27) {
        turnleft();
      }
      if (counter == 30) {
        turnright();
      }
      if (counter == 33) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 36) {
        turnleft();
      }
      if (counter == 38) {
        turnright();
      }
      if (counter == 40) {
        stopMotors();
        myservo.write(90);
        delay(2000);
      }
      if (counter == 41) {
        turnright();
      }
      if (counter == 43) {
        turnright();
      }
      if (counter == 49) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 55) {
        turnright();
      }
      if (counter == 56) {
        straight(1000);
        stopMotors();
        delay(10000);
      }
}
    // pattern 5
if (pattern == 5) {
      if (counter == 10) {
        turnleft();
      }
      if (counter == 11) {
        turnleft();
      }
      if (counter == 13) {
        stopMotors();
        myservo.write(90);
        turnleft();
      }
      if (counter == 14) {
        turnright();
      }
      if (counter == 17) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 21) {
        turnleft();
      }
      if (counter == 23) {
        stopMotors();
        myservo.write(90);
        fulldive();
      }
      if (counter == 25) {
        turnright();
      }
      if (counter == 29) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 34) {
        turnleft();
      }
      if (counter == 37) {
        stopMotors();
        myservo.write(90);
        fulldive();
      }
      if (counter == 40) {
        turnright();
      }
      if (counter == 45) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 51) {
        turnright();
      }
      if (counter == 52) {
        straight(1000);
        stopMotors();
        delay(10000);
      }
}
    // pattern 6
if (pattern == 6) { 
      if (counter == 8) {
        turnleft();
      }
      if (counter == 10) {
        stopMotors();
        myservo.write(90);
        delay(2000);
        turnleft();
      }
      if (counter == 11) {
        turnleft();
      }
      if (counter == 13) {
        turnright();
      }
      if (counter == 15) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();  
      }
      if (counter == 17) {
        turnleft();
      }
      if (counter == 18) {
        turnright();
      }
      if (counter == 21) {
        stopMotors();
        myservo.write(90);
        delay(2000);
        turnright();
      }
      if (counter == 22) {
        turnright();
      }
      if (counter == 27) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 30) {
        turnleft();
      }
      if (counter == 33) {
        turnright();
      }
      if (counter == 35) {
        stopMotors();
        myservo.write(90);
        delay(2000);
        turnright();
      }
      if (counter == 38) {
        turnright();
      }
      if (counter == 43) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 49) {
        turnright();
      }
      if (counter == 50) {
        straight(1000);
        stopMotors();
        delay(1000);
      }
}
    // pattern_7
if (pattern == 7) {
      if (counter == 10) {
        turnleft();
      }
      if (counter == 11) {
        turnleft();
      }
      if (counter == 13) {
        stopMotors();
        myservo.write(90);
        delay(3000);
      }
      if (counter == 14) {
        turnleft();
      }
      if (counter == 15) {
        turnright();
      }
      if (counter == 17) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 20) {
        turnleft();
      }
      if (counter == 23) {
        stopMotors();
        myservo.write(90);
        delay(3000);
      }
      if (counter == 24) {
        turnright();
      }
      if (counter == 25) {
        turnright();
      }
      if (counter == 29) {
        turnright();
      }
      if (counter == 33) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 38) {
        turnleft();
      }
      if (counter == 40) {
        stopMotors();
        myservo.write(90);
        delay(3000);
      }
      if (counter == 41) {
        turnleft();
      }
      if (counter == 42) {
        turnleft();
      }
      if (counter == 45) {
        turnright();
      }
      if (counter == 49) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 55) {
        turnright();
      }
      if (counter == 56) {
        straight(1000);
        stopMotors();
        delay(10000);
      }
}
    // pattern_8
if (pattern == 4) {
      if (counter == 10) {
        turnleft();
      }
      if (counter == 12) {
        stopMotors();
        myservo.write(90);
        delay(2000);
      }
      if (counter == 14) {
        turnright();
      }
      if (counter == 15) {
        turnright();
      }
      if (counter == 19) {
        turnright();
      }
      if (counter == 25) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 27) {
        turnleft();
      }
      if (counter == 29) {
        turnright();
      }
      if (counter == 31) {
        stopMotors();
        myservo.write(90);
        delay(2000);
      }
      if (counter == 32) {
        turnright();
      }
      if (counter == 34) {
        turnright();
      }
      if (counter == 39) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 43) {
        turnleft();
      }
      if (counter == 46) {
        stopMotors();
        myservo.write(90);
        delay(2000);
      }
      if (counter == 47) {
        turnleft();
      }
      if (counter == 48) {
        turnleft();
      }
      if (counter == 52) {
        turnright();
      }
      if (counter == 55) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 61) {
        turnright();
      }
      if (counter == 62) {
        straight(1000);
        stopMotors();
        delay(10000);
      }
}
    // pattern_9
if (pattern == 9) {
      if (counter == 7) {
        turnleft();
      }
      if (counter == 8) {
        turnright();
      }
      if (counter == 10) {
        stopMotors();
        myservo.write(90);
        delay(2000);
      }
      if (counter == 11) {
        turnright();
      }
      if (counter == 12) {
        turnright();
      }
      if (counter == 17) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 19) {
        turnleft();
      }
      if (counter == 21) {
        turnright();
      }
      if (counter == 24) {
        stopMotors();
        myservo.write(90);
        delay(2000);
      }
      if (counter == 25) {
        turnright();
      }
      if (counter == 27) {
        turnright();
      }
      if (counter == 33) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 37) {
        turnleft();
      }
      if (counter == 40) {
        stopMotors();
        myservo.write(90);
        delay(2000);
      }
      if (counter == 41) {
        turnleft();
      }
      if (counter == 42) {
        turnleft();
      }
      if (counter == 46) {
        turnright();
      }
      if (counter == 49) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 55) {
        turnright();
      }
      if (counter == 56) {
        straight(1000);
        stopMotors();
        delay(10000);
      }
}
    // pattern_10
if (pattern == 10) {
      if (counter == 10) {
        turnleft();
      }
      if (counter == 11) {
        turnleft();
      }
      if (counter == 13) {
        stopMotors();
        myservo.write(90);
        delay(2000);
      }
      if (counter == 14) {
        turnleft();
      }
      if (counter == 15) {
        turnright();
      }
      if (counter == 17) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 19) {
        turnleft();
      }
      if (counter == 21) {
        turnright();
      }
      if (counter == 23) {
        stopMotors();
        myservo.write(90);
        delay(2000);
      }
      if (counter == 24) {
        turnright();
      }
      if (counter == 26) {
        turnright();
      }
      if (counter == 31) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 34) {
        turnleft();
      }
      if (counter == 37) {
        stopMotors();
        myservo.write(90);
        delay(2000);
      }
      if (counter == 38) {
        turnright();
      }
      if (counter == 39) {
        turnright();
      }
      if (counter == 43) {
        turnright();
      }
      if (counter == 47) {
        fulldive();
        stopMotors();
        delay(5000);
        detectColor();
      }
      if (counter == 53) {
        turnright();
      }
      if (counter == 54) {
        parking();
      }
}
    /// pattern 11
if(pattern == 11 ){
    if( counter == 8){
      turnleft();
    }
    if( counter == 11 ){
      stopMotors();
      myservo.write(90);
      delay(2000);
      fulldive();
    }
    if( counter == 14){
      turnright();
    }
    if( counter == 17 ){
      fulldive();
      stopMotors();
      delay(5000);
      detectColor();
    }
    if ( counter == 21 ){
      turnleft();
    }
    if( counter == 23 ){
      stopMotors();
      myservo.write(90);
      delay(2000);
      fulldive();
    }
    if( counter == 25 ){
      turnright();
    }
    if( counter == 29 ){
      fulldive();
      stopMotors();
      delay(5000);
      detectColor();
    }
    if( counter == 34 ){
      turnleft();
    }
    if ( counter == 36 ){
      stopMotors();
      myservo.write(90);
      delay(2000);
      fulldive();
    }
    if( counter == 38 ){
      turnright();
    }
    if( counter == 43 ){
      fulldive();
      stopMotors();
      delay(5000);
      detectColor();
    }
    if( counter == 49 ){
      turnright();
    }
    if( counter == 50 ) {
      parking();
    }
   }
if(pattern == 12){
    if( counter == 8){
      turnleft();
    }
    if( counter == 9 ){
      stopMotors();
      myservo.write(90);
      delay(2000);
      fulldive();
    }
    if( counter == 10){
      turnright();
    }
    if( counter == 13 ){
      fulldive();
      stopMotors();
      delay(5000);
      detectColor();
    }
    if ( counter == 17 ){
      turnleft();
    }
    if( counter == 19 ){
      stopMotors();
      myservo.write(90);
      delay(2000);
      fulldive();
    }
    if( counter == 21 ){
      turnright();
    }
    if( counter == 25 ){
      fulldive();
      stopMotors();
      delay(5000);
      detectColor();
    }
    if( counter == 30 ){
      turnleft();
    }
    if ( counter == 32 ){
      stopMotors();
      myservo.write(90);
      delay(2000);
      fulldive();
    }
    if( counter == 34 ){
      turnright();
    }
    if( counter == 39 ){
      fulldive();
      stopMotors();
      delay(5000);
      detectColor();
    }
    if( counter == 45 ){
      turnright();
    }
    if( counter == 46 ) {
      parking();
    }
}
if(pattern == 13 ){
    if( counter == 8){
      turnleft();
    }
    if( counter == 9 ){
      stopMotors();
      myservo.write(90);
      delay(2000);
      fulldive();
    }
    if( counter == 10){
      turnright();
    }
    if( counter == 13 ){
      fulldive();
      stopMotors();
      delay(5000);
      detectColor();
    }
    if( counter == 16){
      turnleft();
    }
    if( counter == 19 ){
      stopMotors();
      myservo.write(90);
      delay(2000);
      fulldive();
    }
    if( counter == 22){
      turnright();
    }
    if( counter == 25 ){
      fulldive();
      stopMotors();
      delay(5000);
      detectColor();
    }
    if( counter == 30){
      turnleft();
    }
    if(counter == 33){
      stopMotors();
      myservo.write(2000);
      delay(2000);
      fulldive();
    }
    if(counter == 36){
      turnright();
    }
    if( counter == 41){
      fulldive();
      stopMotors();
      delay(5000);
      detectColor();
    }
    if( counter == 47){
      turnright();
    }
    if( counter == 48){
      parking();
    }
}
if( pattern == 14 ){
  if( counter == 8){
      turnleft();
    }
    if( counter == 9 ){
      stopMotors();
      myservo.write(90);
      delay(2000);
      fulldive();
    }
    if( counter == 10){
      turnright();
    }
    if( counter == 13 ){
      fulldive();
      stopMotors();
      delay(5000);
      detectColor();
    }
    if( counter == 18 ){
      turnleft();
    }
    if( counter == 19){
      stopMotors();
      myservo.write(90);
      delay(2000);
      fulldive();
    }
    if(counter== 20){
      turnright();
    }
    if( counter == 25){
      fulldive();
      stopMotors();
      delay(5000);
      detectColor();
    }
    if( counter == 30){
      turnleft();
    }
    if( counter == 33){
      stopMotors();
      myservo.write(90);
      delay(2000);
      fulldive();
    }
    if( counter == 36){
      turnright();
    }
    if( counter == 41){
      fulldive();
      stopMotors();
      delay(5000);
      detectColor();
    }
    if( counter == 47 ){
      turnright();
    }
    if( counter == 48 ){
      parking();
    }
}
if( pattern == 15){
  if( counter == 8){
    turnleft();
  }
  if( counter == 11 ){
    stopMotors();
    myservo.write(90);
    delay(2000);
    fulldive();
  }
  if( counter == 14 ){
    turnright();
  }
  if( counter == 17 ){
    fulldive();
    stopMotors();
    delay(5000);
    detectColor();
  }
  if( counter == 21){
    turnleft();
  }
  if(counter ==22 ){
    stopMotors();
    myservo.write(90);
    delay(2000);
    fulldive();
  }
  if( counter == 23 ){
    turnleft();
  }
  if( counter == 27){
    fulldive();
    stopMotors();
    delay(5000);
    detectColor();
  }
  if( counter == 32 ){
    turnleft();
  }
  if( counter == 35){
    stopMotors();
    myservo.write(90);
    delay(2000);
    fulldive();
  }
  if( counter == 38){
    turnright();
  }
  if( counter == 43){
    fulldive();
    stopMotors();
    delay(5000);
    detectColor();
  }
  if( counter == 49 ){
    turnright();
  }
  if( counter == 50){
    parking();
  }
}
if( pattern == 16 ){
  if( counter == 8){
    turnleft();
  }
  if( counter == 9){
    stopMotors();
    myservo.write(90);
    delay(2000);
    fulldive();
  }
  if( counter == 10){
    turnright();
  }
  if( counter == 13 ){
    fulldive();
    stopMotors();
    delay(5000);
    //detectColor();
  }
  if( counter == 17){
    turnleft();
  }
  if( counter == 20 ){
    stopMotors();
    myservo.write(90);
    delay(2000);
    fulldive();
  }
  if( counter ==23 ){
    turnright();
  }
  if( counter == 27 ){
    fulldive();
    stopMotors();
    delay(5000);
    detectColor();
  }
  if( counter == 32){
    turnleft();
  }
  if( counter == 33 ){
    stopMotors();
    myservo.write(90);
    delay(2000);
    fulldive();
  }
  if(counter == 34 ){
    turnright();
  }
  if( counter == 39 ){
    fulldive();
    stopMotors();
    delay(5000);
    detectColor();
  }
  if(counter == 45){
    turnright();
  }
  if( counter == 46 ){
    parking();
  }
}
if( pattern == 17 ){
  if( counter == 8){
    turnleft();
  }
  if( counter == 9){
    stopMotors();
    myservo.write(90);
    delay(2000);
    fulldive();
  }
  if( counter == 10){
    turnright();
  }
  if( counter == 13 ){
    fulldive();
    stopMotors();
    delay(5000);
    detectColor();
  }
  if( counter == 17){
    turnleft();
  }
  if( counter == 19 ){
    stopMotors();
    myservo.write(90);
    delay(2000);
    fulldive();
  }
  if( counter ==21 ){
    turnright();
  }
  if( counter == 25 ){
    fulldive();
    stopMotors();
    delay(5000);
    detectColor();
  }
  if( counter == 30){
    turnleft();
  }
  if( counter == 31 ){
    stopMotors();
    myservo.write(90);
    delay(2000);
    fulldive();
  }
  if(counter == 32 ){
    turnright();
  }
  if( counter == 37 ){
    fulldive();
    stopMotors();
    delay(5000);
    detectColor();
  }
  if(counter == 43){
    turnright();
  }
  if( counter == 44 ){
    parking();
  }
}
if( pattern == 19){
  if( counter == 8 ){
    turnleft();
  }
  if( counter == 10){
    stopMotors();
    myservo.write(90);
    delay(2000);
    fulldive();
  }
  if( counter ==  12 ){
    turnright();
  }
  if( counter == 15){
    fulldive();
    stopMotors();
    delay(5000);
    detectColor();
  }
  if( counter == 19 ){
    turnleft();
  }
  if( counter == 21 ){
    stopMotors();
    myservo.write(90);
    delay(2000);
    fulldive();
  }
  if( counter == 23 ){
    turnright();
  }
  if( counter == 27){
    fulldive();
    stopMotors();
    delay(5000);
    detectColor();
  }
  if( counter == 32 ){
    turnleft();
  }
  if( counter == 35){
    stopMotors();
    myservo.write(90);
    delay(2000);
    fulldive();
  }
  if(counter == 38){
    turnright();
  }
  if( counter == 43 ){
    fulldive();
    stopMotors();
    delay(5000);
    detectColor();
  }
  if( counter == 49 ){
    turnright();
  }
  if( counter == 50 ){
    parking();
  }
}
if( pattern == 20 ){
  if( counter == 8 ){
    turnleft();
  }
  if( counter == 10){
    stopMotors();
    myservo.write(90);
    delay(2000);
    fulldive();
  }
  if( counter ==  12 ){
    turnright();
  }
  if( counter == 15){
    fulldive();
    stopMotors();
    delay(5000);
    //detectColor();
  }
  if( counter == 19 ){
    turnleft();
  }
  if( counter == 21 ){
    stopMotors();
    myservo.write(90);
    delay(2000);
    fulldive();
  }
  if( counter == 23 ){
    turnright();
  }
  if( counter == 27){
    fulldive();
    stopMotors();
    delay(5000);
    detectColor();
  }
  if( counter == 32 ){
    turnleft();
  }
  if( counter == 33){
    stopMotors();
    myservo.write(90);
    delay(2000);
    fulldive();
  }
  if(counter == 34){
    turnright();
  }
  if( counter == 39 ){
    fulldive();
    stopMotors();
    delay(5000);
    //detectColor();
  }
  if( counter == 45 ){
    turnright();
  }
  if( counter == 46 ){
    parking();
  }
}
if(pattern== 18){
  if (counter == 8)
 {
  turnright();
 }
 if (counter == 11)
 {
  stopMotors();
  myservo.write(90);
  delay(2000);
  fulldive();
 }

 if (counter == 14)
 {
  turnleft();
 }

 if (counter == 17)
 {
  fulldive();
  stopMotors();
  delay(5000);
  detectColor();
 }
 if (counter == 21)
 {
  turnleft();
 }

 if (counter == 23)
 {
  stopMotors();
  myservo.write(90);
  delay(2000);
  fulldive();
 }

 if (counter == 25)
 {
  turnright();
 }

 if (counter == 29)
 {
  fulldive();
  stopMotors();
  delay(5000);
  detectColor();
 }

 if (counter == 34)
 {
  turnright();
 }

 if (counter == 37)
 {
  stopMotors();
  myservo.write(90);
  delay(2000);
  fulldive();
 }

 if (counter == 40)
 {
  turnright();
 }

 if (counter == 45)
 {
  fulldive();
  stopMotors();
  delay(5000);
  detectColor();
 }

 if (counter == 51){
  parking();
 }
}
  }
}

// Motor control functions
void runRightMotor() {
  digitalWrite(RIGHT_MOTOR_IN1, HIGH);
  digitalWrite(RIGHT_MOTOR_IN2, LOW);
  analogWrite(RIGHT_MOTOR_PWM, MOTOR_SPEED);
}

void runRightMotorReverse() {
  digitalWrite(RIGHT_MOTOR_IN1, LOW);
  digitalWrite(RIGHT_MOTOR_IN2, HIGH);
  analogWrite(RIGHT_MOTOR_PWM, MOTOR_SPEED);
}

void stopRightMotor() {
  digitalWrite(RIGHT_MOTOR_IN1, LOW);
  digitalWrite(RIGHT_MOTOR_IN2, LOW);
  analogWrite(RIGHT_MOTOR_PWM, 0);
}

void runLeftMotor() {
  digitalWrite(LEFT_MOTOR_IN1, HIGH);
  digitalWrite(LEFT_MOTOR_IN2, LOW);
  analogWrite(LEFT_MOTOR_PWM, MOTOR_SPEED);
}

void runLeftMotorReverse() {
  digitalWrite(LEFT_MOTOR_IN1, LOW);
  digitalWrite(LEFT_MOTOR_IN2, HIGH);
  analogWrite(LEFT_MOTOR_PWM, MOTOR_SPEED);
}

void stopLeftMotor() {
  digitalWrite(LEFT_MOTOR_IN1, LOW);
  digitalWrite(LEFT_MOTOR_IN2, LOW);
  analogWrite(LEFT_MOTOR_PWM, 0);
}

void stopMotors() {
  stopRightMotor();
  stopLeftMotor();
}

void reverse_gear(int duration) {
  int R_R = digitalRead(reverse_Right);
  int R_L = digitalRead(reverse_Left);
  unsigned long startTime = millis();
  while (millis() - startTime < duration) {
    R_R = digitalRead(reverse_Right);
    R_L = digitalRead(reverse_Left);
    if (R_R == LOW) {
      runLeftMotorReverse();
    } else {
      stopLeftMotor();
    }
    if (R_L == LOW) {
      runRightMotorReverse();
    } else {
      stopRightMotor();
    }
    if (R_R == HIGH && R_L == HIGH) {
      runRightMotorReverse();
      runLeftMotorReverse();
    }
  }
  stopMotors();
}

void turnleft() {
  digitalWrite(LEFT_MOTOR_IN1, LOW);
  digitalWrite(LEFT_MOTOR_IN2, HIGH);
  analogWrite(LEFT_MOTOR_PWM, TURN_SPEED);
  digitalWrite(RIGHT_MOTOR_IN1, HIGH);
  digitalWrite(RIGHT_MOTOR_IN2, LOW);
  analogWrite(RIGHT_MOTOR_PWM, TURN_SPEED);
  delay(100);
  unsigned long startTime = millis();
  bool offLine = false;
  int confirmCount = 0;
  while (millis() - startTime < 4000) {
    int leftIR = digitalRead(LEFT_IR_SENSOR);
    if (!offLine && leftIR == HIGH) {
      offLine = true;
    }
    if (offLine && leftIR == LOW) {
      confirmCount++;
      if (confirmCount >= 5) {
        break;
      }
    } else {
      confirmCount = 0;
    }
    delay(10);
  }
  stopMotors();
}

void turnright() {
  digitalWrite(LEFT_MOTOR_IN1, HIGH);
  digitalWrite(LEFT_MOTOR_IN2, LOW);
  analogWrite(LEFT_MOTOR_PWM, TURN_SPEED);
  digitalWrite(RIGHT_MOTOR_IN1, LOW);
  digitalWrite(RIGHT_MOTOR_IN2, HIGH);
  analogWrite(RIGHT_MOTOR_PWM, TURN_SPEED);
  delay(300);
  unsigned long startTime = millis();
  bool offLine = false;
  int confirmCount = 0;
  while (millis() - startTime < 4000) {
    int rightIR = digitalRead(RIGHT_IR_SENSOR);
    if (!offLine && rightIR == HIGH) {
      offLine = true;
    }
    if (offLine && rightIR == LOW) {
      confirmCount++;
      if (confirmCount >= 5) {
        break;
      }
    } else {
      confirmCount = 0;
    }
    delay(10);
  }
  stopMotors();
}

void fulldive() {
  stopMotors();
  delay(100);
  digitalWrite(LEFT_MOTOR_IN1, HIGH);
  digitalWrite(LEFT_MOTOR_IN2, LOW);
  analogWrite(LEFT_MOTOR_PWM, TURN_SPEED);
  digitalWrite(RIGHT_MOTOR_IN1, LOW);
  digitalWrite(RIGHT_MOTOR_IN2, HIGH);
  analogWrite(RIGHT_MOTOR_PWM, TURN_SPEED);
  delay(900);
  unsigned long startTime = millis();
  bool offLine = false;
  int confirmCount = 0;
  while (millis() - startTime < 4000) {
    int rightIR = digitalRead(RIGHT_IR_SENSOR);
    if (!offLine && rightIR == HIGH) {
      offLine = true;
    }
    if (offLine && rightIR == LOW) {
      confirmCount++;
      if (confirmCount >= 3) {
        break;
      }
    } else {
      confirmCount = 0;
    }
    delay(10);
  }
  stopMotors();
}

void station_1() {
  while (station_counter <= 27) {
    int rightIR = digitalRead(RIGHT_IR_SENSOR);
    int leftIR = digitalRead(LEFT_IR_SENSOR);
    int counterIR = digitalRead(COUNTER_IR_SENSOR);
    if (rightIR == LOW) {
      runRightMotor();
    } else {
      stopRightMotor();
    }
    if (leftIR == LOW) {
      runLeftMotor();
    } else {
      stopLeftMotor();
    }
    if (leftIR == HIGH && rightIR == HIGH) {
      runRightMotor();
      runLeftMotor();
    }
    if (leftIR == HIGH && rightIR == HIGH && counterIR == HIGH) {
      station_counter++;
      delay(150);
      if (station_counter == 7) {
        turnleft();
      }
      if (station_counter == 11) {
        turnleft();
      }
      if (station_counter == 14) {
        myservo.write(0);
      }
      if (station_counter == 16) {
        stopMotors();
        reverse_count(6);
      }
      if (station_counter == 17) {
        turnleft();
      }
      if (station_counter == 21) {
        turnright();
      }
      if (station_counter == 27) {
        fulldive();
        station_counter++;
      }
    }
  }
  myservo.write(0);
  station_counter = 0;
}

void station_3() {
  while (station_counter <= 7) {
    int rightIR = digitalRead(RIGHT_IR_SENSOR);
    int leftIR = digitalRead(LEFT_IR_SENSOR);
    int counterIR = digitalRead(COUNTER_IR_SENSOR);
    if (rightIR == LOW) {
      runRightMotor();
    } else {
      stopRightMotor();
    }
    if (leftIR == LOW) {
      runLeftMotor();
    } else {
      stopLeftMotor();
    }
    if (leftIR == HIGH && rightIR == HIGH) {
      runRightMotor();
      runLeftMotor();
    }
    if (leftIR == HIGH && rightIR == HIGH && counterIR == HIGH) {
      station_counter++;
      delay(150);
      if (station_counter == 7) {
        straight(500);
        stopMotors();
        delay(500);
        myservo.write(0);
        reverse_count(9);
        station_counter++;
      }
    }
  }
  station_counter = 0;
}

void station_2() {
  while (station_counter <= 22) {
    int rightIR = digitalRead(RIGHT_IR_SENSOR);
    int leftIR = digitalRead(LEFT_IR_SENSOR);
    int counterIR = digitalRead(COUNTER_IR_SENSOR);
    if (rightIR == LOW) {
      runRightMotor();
    } else {
      stopRightMotor();
    }
    if (leftIR == LOW) {
      runLeftMotor();
    } else {
      stopLeftMotor();
    }
    if (leftIR == HIGH && rightIR == HIGH) {
      runRightMotor();
      runLeftMotor();
    }
    if (leftIR == HIGH && rightIR == HIGH && counterIR == HIGH) {
      station_counter++;
      delay(150);
      if (station_counter == 6) {
        turnleft();
      }
      if (station_counter == 10) {
        turnright();
      }
      if (station_counter == 11) {
        straight(1000);
        stopMotors();
        myservo.write(0);
        delay(500);
        reverse_count(4);
      }
      if (station_counter == 12) {
        turnright();
      }
      if (station_counter == 16) {
        turnright();
      }
      if (station_counter == 22) {
        fulldive();
        station_counter++;
      }
    }
  }
  station_counter = 0;
}

void detectColor() {
  uint16_t r, g, b, c;
  tcs.getRawData(&r, &g, &b, &c);
  
  if (r > g && r > b) {
    detectedColor = "red";
    station_1();
  } else if (g > r && g > b) {
    detectedColor = "green";
    station_3();
  } else if (b > r && b > g) {
    detectedColor = "blue";
    station_2();
  } else {
    detectedColor = "unknown";
  }
}

void straight(int duration) {
  int rightIR = digitalRead(RIGHT_IR_SENSOR);
  int leftIR = digitalRead(LEFT_IR_SENSOR);
  unsigned long startTime = millis();
  while (millis() - startTime < duration) {
    rightIR = digitalRead(RIGHT_IR_SENSOR);
    leftIR = digitalRead(LEFT_IR_SENSOR);
    if (rightIR == LOW) {
      runRightMotor();
    } else {
      stopRightMotor();
    }
    if (leftIR == LOW) {
      runLeftMotor();
    } else {
      stopLeftMotor();
    }
    if (leftIR == HIGH && rightIR == HIGH) {
      runRightMotor();
      runLeftMotor();
    }
  }
}

int detectPattern() {
  int sensorReadings[numSensors];
  for (int i = 0; i < numSensors; i++) {
    sensorReadings[i] = digitalRead(sensorPins[i]) == HIGH ? 1 : 0;
  }
  int matchedPattern = 0;
  for (int i = 0; i < 20; i++) {
    bool match = true;
    for (int j = 0; j < numSensors; j++) {
      if (sensorReadings[j] != patterns[i][j]) {
        match = false;
        break;
      }
    }
    if (match) {
      matchedPattern = i + 1;
      pattern = matchedPattern; // Update global pattern variable
      break;
    }
  }
  Serial.print("Sensor Readings: ");
  for (int i = 0; i < numSensors; i++) {
    Serial.print(sensorReadings[i]);
    Serial.print(" ");
  }
  Serial.println();
  Serial.print("Detected Pattern: ");
  Serial.println(matchedPattern);
  return matchedPattern;
}
  Serial.print("Sensor Readings: ");
  for (int i = 0; i < numSensors; i++) {
    Serial.print(sensorReadings[i]);
    Serial.print(" ");
  }
  Serial.println();
  return matchedPattern;
}

void parking() {
  straight(1000);
  stopMotors();
  delay(10000);
}






