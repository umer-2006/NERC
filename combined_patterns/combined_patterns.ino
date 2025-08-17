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
int duration = 0;
int counter = 0;
int station_counter = 0;
int Turningspeed = 1100;
int stay = 1000;
#define TURN_SPEED 120
// Motor speed (50% PWM)
#define MOTOR_SPEED 120 // 127 out of 255

// Define pins for TCS3200 (Arduino Mega, starting from pin 32)
#define S0 32    // Frequency scaling pins
#define S1 33
#define S2 34    // Filter selection pins
#define S3 35
#define sensorOut 36  // Output frequency pin

// Global variable to store detected color
String detectedColor = "";
// Define sensor pins
const int sensorPins[] = {38, 39, 40, 41, 42, 43};
const int numSensors = 6;

// Define the reference arrays
const int patterns[10][6] = {
  {0, 1, 0, 1, 0, 0}, // Pattern 1
  {0, 0, 0, 0, 0, 0}, // Pattern 2
  {1, 1, 1, 0, 0, 0}, // Pattern 3
  {0, 1, 1, 0, 0, 0}, // Pattern 4
  {0, 1, 0, 0, 0, 1}, // Pattern 5
  {0, 0, 0, 0, 1, 0}, // Pattern 6
  {0, 0, 0, 1, 0, 1}, // Pattern 7
  {1, 1, 0, 0, 0, 0}, // Pattern 8
  {1, 0, 1, 0, 0, 0}, // Pattern 9
  {0, 1, 0, 1, 0, 1}  // Pattern 10
};

// Variable to store the matched pattern number
int pattern = 0;


void setup() {
// Set up IR sensors as input
  pinMode(RIGHT_IR_SENSOR, INPUT);
  pinMode(LEFT_IR_SENSOR, INPUT);
  pinMode(COUNTER_IR_SENSOR, INPUT);
  pinMode(reverse_Right, INPUT);
  pinMode(reverse_Left, INPUT);
  // Set up motor control pins as output
  pinMode(RIGHT_MOTOR_IN1, OUTPUT);
  pinMode(RIGHT_MOTOR_IN2, OUTPUT);
  pinMode(LEFT_MOTOR_IN1, OUTPUT);
  pinMode(LEFT_MOTOR_IN2, OUTPUT);
  pinMode(RIGHT_MOTOR_PWM, OUTPUT);
  pinMode(LEFT_MOTOR_PWM, OUTPUT);


// Set TCS3200 pin modes
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(sensorOut, INPUT);

  // Set frequency scaling to 20%
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  // Start serial communication
  Serial.begin(9600);
  
  // Print startup message
  Serial.println("TCS3200 Color Sensor Monitor");
  Serial.println("---------------------------");

// Initialize sensor pins as inputs
  for (int i = 0; i < numSensors; i++) {
    pinMode(sensorPins[i], INPUT);
  }
  // Start serial communication for debugging
  Serial.begin(9600);

  // Initialize motors to stop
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
      delay(200);
      stopLeftMotor();
      stopRightMotor();
      delay(100);
      digitalWrite(LEFT_MOTOR_IN1, HIGH);
      digitalWrite(LEFT_MOTOR_IN2, LOW);
      analogWrite(LEFT_MOTOR_PWM, MOTOR_SPEED);
      digitalWrite(RIGHT_MOTOR_IN1, LOW);
      digitalWrite(RIGHT_MOTOR_IN2, HIGH);
      analogWrite(RIGHT_MOTOR_PWM, MOTOR_SPEED);
      delay(1000);
      stopLeftMotor();
      stopRightMotor();
      delay(3000);
      reverse_gear(2000);
      delay(500);
      detectPattern();
      pattern = detectPattern();
      Serial.print("Pattern: ");
      Serial.println(pattern);

  delay(500); 

      delay(500);
    }
    if(counter ==3)
    {
      turnleft();
    }
    if(counter == 5)
    {
      turnleft();
    }
// pattern 1
if(pattern == 1 ){
    if(counter == 8 ){
      turnleft();
    }
    if(counter == 9 ){
      // pick fruit
      stopMotors();
      fulldive();
    }
    if( counter == 10 ){
      turnright();
    }
    if( counter == 13 ){
      fulldive();
      stopMotors();
      delay(5000);
      detectColor();
    }
    if (counter == 17 ){
      turnleft();
    }
    if( counter == 19 ){
      /// pick fruit
      stopMotors();
      fulldive();
    }
    if( counter == 21 ){
      turnright();
    }
    if(counter == 25 ){
      fulldive();
      stopMotors();
      delay(5000);
      detectColor();
    }
    if(counter ==30 ){
      turnleft();
    }
    if(counter == 33 ){
      // pick fruit
      stopMotors();
      fulldive();
    }
    if(counter ==36 ){
      turnright();
    }
    if(counter == 41 ){
      fulldive();
      stopMotors();
      delay(5000);
      detectColor();
    }
    if( counter == 47){
      turnright();
    }
    if(counter == 48 ){
      straight(1000);
      stopMotors();
      delay(10000);
    }
    }

 //pattern 3
else if( pattern == 3){
  if(counter == 9 ){
      turnleft();
    }
    if(counter == 10 ){
      stopMotors();
      turnright();
    }
    if(counter ==11 ){
      turnright();
    }
    if(counter ==15 ){
      fulldive();
      stopMotors();
      delay(5000);
      detectColor(); 
    }
    if(counter == 19 ){
      turnleft();
    }
    if(counter == 21 ){
      stopMotors();
      fulldive();
    }
    if(counter == 23){
      turnright();
    }
    if(counter == 27 ){
      fulldive();
      stopMotors();
      delay(5000);
      detectColor(); 
    }
    if(counter == 31 ){
      turnleft();
    }
    if(counter == 34 ){
      stopMotors();
      fulldive();
    }
    if( counter == 37 ){
      turnright();
    }
    if( counter == 41 ){
      fulldive();
      stopMotors();
      delay(5000);
      detectColor(); 
    }
    if( counter == 47 ){
      turnright();
    }
    if( counter == 48){
      delay(500);
      stopMotors();
      delay(5000);
    }
 }

}
}


//reverse gear
void reverse_gear(int duration) {
  int R_R = digitalRead(reverse_Right);
  int R_L = digitalRead(reverse_Left);
  unsigned long startTime = millis(); // Record the start time

  while (millis() - startTime < duration) { // Loop for 2 seconds
    // Control motors based on sensor input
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

    // If both sensors detect white
    if (R_R == HIGH && R_L == HIGH) {
      runRightMotorReverse();
      runLeftMotorReverse();
    }
  }
  stopMotors(); //stop motors at the end of the 2 seconds
}
// Function to run the right motor forward
void runRightMotor() {
  digitalWrite(RIGHT_MOTOR_IN1, HIGH);
  digitalWrite(RIGHT_MOTOR_IN2, LOW);
  analogWrite(RIGHT_MOTOR_PWM, MOTOR_SPEED);
}
// Function to run the right motor in reverse
void runRightMotorReverse() {
  digitalWrite(RIGHT_MOTOR_IN1, LOW);
  digitalWrite(RIGHT_MOTOR_IN2, HIGH);
  analogWrite(RIGHT_MOTOR_PWM, MOTOR_SPEED);
}
// Function to stop the right motor
void stopRightMotor() {
  digitalWrite(RIGHT_MOTOR_IN1, LOW);
  digitalWrite(RIGHT_MOTOR_IN2, LOW);
  analogWrite(RIGHT_MOTOR_PWM, 0);
}
// Function to run the left motor forward
void runLeftMotor() {
  digitalWrite(LEFT_MOTOR_IN1, HIGH);
  digitalWrite(LEFT_MOTOR_IN2, LOW);
  analogWrite(LEFT_MOTOR_PWM, MOTOR_SPEED);
}
// Function to run the left motor in reverse
void runLeftMotorReverse() {
  digitalWrite(LEFT_MOTOR_IN1, LOW);
  digitalWrite(LEFT_MOTOR_IN2, HIGH);
  analogWrite(LEFT_MOTOR_PWM, MOTOR_SPEED);
}
// Function to stop the left motor
void stopLeftMotor() {
  digitalWrite(LEFT_MOTOR_IN1, LOW);
  digitalWrite(LEFT_MOTOR_IN2, LOW);
  analogWrite(LEFT_MOTOR_PWM, 0);
}
// Function to stop both motors
void stopMotors() {
  stopRightMotor();
  stopLeftMotor();
}
// take left turn
void turnleft() {
  // Start turning left: left motor reverse, right motor forward
  digitalWrite(LEFT_MOTOR_IN1, LOW);
  digitalWrite(LEFT_MOTOR_IN2, HIGH);
  analogWrite(LEFT_MOTOR_PWM, TURN_SPEED);
  digitalWrite(RIGHT_MOTOR_IN1, HIGH);
  digitalWrite(RIGHT_MOTOR_IN2, LOW);
  analogWrite(RIGHT_MOTOR_PWM, TURN_SPEED);

  delay(100);  // Initial delay to start turning (adjust as needed)

  unsigned long startTime = millis();
  bool offLine = false;
  int confirmCount = 0;

  while (millis() - startTime < 4000) {  // 4-second timeout to prevent infinite loop
    int leftIR = digitalRead(LEFT_IR_SENSOR);
    
    // Wait for sensor to go off the line (HIGH)
    if (!offLine && leftIR == HIGH) {
      offLine = true;
    }
    // Once off the line, wait for it to detect the line again (LOW)
    if (offLine && leftIR == LOW) {
      confirmCount++;
      if (confirmCount >= 5) {  // Confirm line detection 5 times (50ms total)
        break;
      }
    } else {
      confirmCount = 0;  // Reset if not stable
    }
    delay(10);  // Small delay between readings
  }

  // Stop both motors
  stopMotors();
}
//take right turn
void turnright() {
  // Start turning right: left motor forward, right motor reverse
  digitalWrite(LEFT_MOTOR_IN1, HIGH);
  digitalWrite(LEFT_MOTOR_IN2, LOW);
  analogWrite(LEFT_MOTOR_PWM, TURN_SPEED);
  digitalWrite(RIGHT_MOTOR_IN1, LOW);
  digitalWrite(RIGHT_MOTOR_IN2, HIGH);
  analogWrite(RIGHT_MOTOR_PWM, TURN_SPEED);

  delay(100);  // Initial delay to start turning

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

  // Stop both motors
  stopMotors();
}
//fulldive
void fulldive(){
 turnright();
 delay(100);
 turnright();
}
//station_1
void station_1(){
 while(station_counter <= 31 ){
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
    station_counter++;
    delay(150);
    if(station_counter == 7){
      turnleft();
    }
    if(station_counter == 11){
      turnleft();
    }
    if(station_counter == 16){
      stopMotors();
      reverse_gear(900); 
      fulldive();
    }
    if(station_counter == 20){
      turnright();
    }
    if(station_counter == 24){
      turnright();
    }
    if(station_counter == 31){
      fulldive();
      station_counter++;
    }
  }
}
station_counter=0;
return;
}
////
void station_3(){
 while(station_counter <= 15 ){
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
    station_counter++;
    delay(150);
    if(station_counter == 7 ){
      stopMotors();
      delay(1000);
      fulldive();
    }
    if(station_counter == 15 ){
      fulldive();
      station_counter++;
    }
   }
}
station_counter=0;
return;
}
//////
void station_2(){
  while(station_counter <= 22 ){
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
    station_counter++;
    delay(150);
    if(station_counter == 6 ){
      turnleft();
    }
    if(station_counter == 10 ){
      turnright();
    }
    if(station_counter == 11 ){
      ///drop fruit
      fulldive();
    }
    if(station_counter == 12 ){
      turnleft();
    }
    if(station_counter == 16 ){
      turnright();
    }
    if(station_counter == 22 ){
      fulldive();
      station_counter++;
    }
   }
}
station_counter=0;
return;
}
// Function to detect color and assign to global variable
void detectColor() {
  int redFrequency = 0;
  int greenFrequency = 0;
  int blueFrequency = 0;

  // Read red component
  digitalWrite(S2, LOW);
  digitalWrite(S3, LOW);
  delay(100);
  redFrequency = pulseIn(sensorOut, LOW);

  // Read green component
  digitalWrite(S2, HIGH);
  digitalWrite(S3, HIGH);
  delay(100);
  greenFrequency = pulseIn(sensorOut, LOW);

  // Read blue component
  digitalWrite(S2, LOW);
  digitalWrite(S3, HIGH);
  delay(100);
  blueFrequency = pulseIn(sensorOut, LOW);

  // Determine dominant color and assign to global variable
  if (redFrequency < greenFrequency && redFrequency < blueFrequency) {
    detectedColor = "red";
    station_1();
    return;
  }
  else if (greenFrequency < redFrequency && greenFrequency < blueFrequency) {
    detectedColor = "green";
    station_3();
    return;
  }
  else if (blueFrequency < redFrequency && blueFrequency < greenFrequency) {
    detectedColor = "blue";
    station_2();
  }
  else {
    detectedColor = "unknown";
  }

}
//
void straight( int duration )
{
  // Read IR sensor values
  int rightIR = digitalRead(RIGHT_IR_SENSOR);
  int leftIR = digitalRead(LEFT_IR_SENSOR);
  int counterIR = digitalRead(COUNTER_IR_SENSOR);

 unsigned long startTime = millis(); // Record the start time

  while(millis() - startTime < duration){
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
}
}
// Function to detect pattern
int detectPattern() {
  // Array to store sensor readings
  int sensorReadings[numSensors];
  
  // Read sensor values (HIGH for white, LOW for black)
  for (int i = 0; i < numSensors; i++) {
    sensorReadings[i] = digitalRead(sensorPins[i]) == HIGH ? 1 : 0;
  }

  // Compare sensor readings with predefined patterns
  int matchedPattern = 0; // Default to 0 if no match
  for (int i = 0; i < 10; i++) {
    bool match = true;
    for (int j = 0; j < numSensors; j++) {
      if (sensorReadings[j] != patterns[i][j]) {
        match = false;
        break;
      }
    }
    if (match) {
      matchedPattern = i + 1; // Assign pattern number (1 to 10)
      break;
    }
  }

  // Optional: Print sensor readings for debugging
  Serial.print("Sensor Readings: ");
  for (int i = 0; i < numSensors; i++) {
    Serial.print(sensorReadings[i]);
    Serial.print(" ");
  }
  Serial.println();

  return matchedPattern;
}
