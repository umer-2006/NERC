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
#define grid 31

int counter = 0;
int Turningspeed = 1100;
int stay = 1000;
// Motor speed (50% PWM)
#define MOTOR_SPEED 120 // 127 out of 255

void setup() {
  // Set up IR sensors as input
  pinMode(RIGHT_IR_SENSOR, INPUT);
  pinMode(LEFT_IR_SENSOR, INPUT);
  pinMode(COUNTER_IR_SENSOR, INPUT);
  pinMode(reverse_Right, INPUT);
  pinMode(reverse_Left, INPUT);
  pinMode(grid, INPUT);
  // Set up motor control pins as output
  pinMode(RIGHT_MOTOR_IN1, OUTPUT);
  pinMode(RIGHT_MOTOR_IN2, OUTPUT);
  pinMode(LEFT_MOTOR_IN1, OUTPUT);
  pinMode(LEFT_MOTOR_IN2, OUTPUT);
  pinMode(RIGHT_MOTOR_PWM, OUTPUT);
  pinMode(LEFT_MOTOR_PWM, OUTPUT);

  // Initialize motors to stop
  stopMotors();
}

void loop() {
  // Read IR sensor values
  int rightIR = digitalRead(RIGHT_IR_SENSOR);
  int leftIR = digitalRead(LEFT_IR_SENSOR);
  int counterIR = digitalRead(COUNTER_IR_SENSOR);
  int gri = digitalRead(grid);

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
      reverse_gear(gri);

    }
  }
}

//// reverse gear
void reverse_gear(int gri) {
  int R_R = digitalRead(reverse_Right);
  int R_L = digitalRead(reverse_Left);
  unsigned long startTime = millis(); // Record the start time
  unsigned long duration = 4000; // 2 seconds (2000 milliseconds)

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

// Function to keep turning left until one or both sensors detect the line
void turnRightUntilLine() {
  runLeftMotor();
  runRightMotorReverse();
  while (true) {
    int leftIR = digitalRead(LEFT_IR_SENSOR);
    int rightIR = digitalRead(RIGHT_IR_SENSOR);

    if (leftIR == HIGH || rightIR == HIGH) { // If either sensor detects the black line
      stopMotors(); // Stop the motors
      delay(100);     // Stabilization delay
      break;         // Exit the loop
    }
  }
}

// Function to keep turning right until one or both sensors detect the line
void turnLeftUntilLine() {
  runRightMotor();
  runLeftMotorReverse();
  while (true) {
    int leftIR = digitalRead(LEFT_IR_SENSOR);
    int rightIR = digitalRead(RIGHT_IR_SENSOR);

    if (leftIR == HIGH || rightIR == HIGH) { // If either sensor detects the black line
      stopMotors(); // Stop the motors
      delay(100);     // Stabilization delay
      break;         // Exit the loop
    }
  }
}