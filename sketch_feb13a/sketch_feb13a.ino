// Pin definitions
#define RIGHT_IR_SENSOR 2
#define LEFT_IR_SENSOR 3
#define COUNTER_IR_SENSOR 8
#define RIGHT_MOTOR_IN1 4
#define RIGHT_MOTOR_IN2 5
#define LEFT_MOTOR_IN1 6
#define LEFT_MOTOR_IN2 7
#define RIGHT_MOTOR_PWM 10
#define LEFT_MOTOR_PWM 11

int counter = 0;
int Turningspeed = 550;
int stay = 1000;
// Motor speed (50% PWM)
#define MOTOR_SPEED 120 // 127 out of 255

void setup() {
  // Set up IR sensors as input
  pinMode(RIGHT_IR_SENSOR, INPUT);
  pinMode(LEFT_IR_SENSOR, INPUT);
  pinMode(COUNTER_IR_SENSOR, INPUT);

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
  if (leftIR == HIGH && rightIR == HIGH) 
  {
   runRightMotor(); 
   runLeftMotor(); 
  }

  // Counter logic
   if (leftIR == HIGH && rightIR == HIGH && counterIR == HIGH) 
   {
    counter++;
    delay(150);
    if(counter==4)
    {
    runLeftMotor();
    runRightMotorReverse(); 
    delay(Turningspeed);
    }

    if(counter==9)
    {
    runLeftMotor();
    runRightMotorReverse(); 
    delay(480);
    }

    if(counter==10)
    {
    stopMotors(); // Stop the motors
    delay(stay);   // Stabilization delay
    }
    if(counter==13)
    {
    runLeftMotor();
    runRightMotorReverse(); 
    delay(Turningspeed);
    }
    if(counter==16)
    {
    stopMotors(); // Stop the motors
    delay(stay);
    runLeftMotor();
    runRightMotorReverse(); 
    delay(Turningspeed);  
    }
    if(counter==18)
    {
    runLeftMotor();
    runRightMotorReverse(); 
    delay(450);
    }
    if(counter==19)
    {
    stopMotors(); // Stop the motors
    delay(stay);   // Stabilization delay
    }
    if(counter==24)
    {
    runLeftMotor();
    runRightMotorReverse(); 
    delay(Turningspeed);
    }
    if(counter==26)
    {
    stopMotors(); // Stop the motors
    delay(stay);
    runLeftMotor();
    runRightMotorReverse(); 
    delay(Turningspeed);   // Stabilization delay
    }
    if(counter==30)
    {
    runLeftMotor();
    runRightMotorReverse(); 
    delay(Turningspeed);
    }
    if(counter==31)
    {
    stopMotors(); // Stop the motors
    delay(stay);   // Stabilization delay
    }
    if(counter==33)
    {
    runLeftMotor();
    runRightMotorReverse(); 
    delay(Turningspeed);
    }
    if(counter==37)
    {
    runRightMotor();
    runLeftMotorReverse(); 
    delay(Turningspeed);
    }
    if(counter==38)
    {
    stopMotors(); // Stop the motors
    delay(stay);
    runRightMotor();
    runLeftMotorReverse(); 
    delay(600);  
    }
    if(counter==40)
    {
    runLeftMotor();
    runRightMotorReverse(); 
    delay(Turningspeed);
    }
    if(counter==41)
    {

    delay(550);
    stopMotors();
    delay(5000);

    }
   }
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
      delay(100);   // Stabilization delay
      break;        // Exit the loop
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
      delay(100);   // Stabilization delay
      break;        // Exit the loop
    }
  }
}