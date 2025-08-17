#define RIGHT_IR_SENSOR 22
#define LEFT_IR_SENSOR 23
#define COUNTER_IR_SENSOR 24
#define RIGHT_MOTOR_IN1 25
#define RIGHT_MOTOR_IN2 26
#define LEFT_MOTOR_IN1 27
#define LEFT_MOTOR_IN2 28
#define RIGHT_MOTOR_PWM 9
#define LEFT_MOTOR_PWM 10
#define BACK_RIGHT_SENSOR 20
#define BACK_LEFT_SENSOR 30
#define BACK_COUNTER_SENSOR 31

int back_counter = 0;
int counter = 0;
int Turningspeed = 550;
int stay = 1000;
#define MOTOR_SPEED 120

void setup() {
  pinMode(BACK_RIGHT_SENSOR, INPUT);
  pinMode(BACK_LEFT_SENSOR, INPUT);
  pinMode(RIGHT_IR_SENSOR, INPUT);
  pinMode(LEFT_IR_SENSOR, INPUT);
  pinMode(COUNTER_IR_SENSOR, INPUT);
  pinMode(RIGHT_MOTOR_IN1, OUTPUT);
  pinMode(RIGHT_MOTOR_IN2, OUTPUT);
  pinMode(LEFT_MOTOR_IN1, OUTPUT);
  pinMode(LEFT_MOTOR_IN2, OUTPUT);
  pinMode(RIGHT_MOTOR_PWM, OUTPUT);
  pinMode(LEFT_MOTOR_PWM, OUTPUT);
  stopMotors();
}

void loop() {
  
  // Read IR sensor values
  int rightIR = digitalRead(RIGHT_IR_SENSOR);
  int leftIR = digitalRead(LEFT_IR_SENSOR);
  int counterIR = digitalRead(COUNTER_IR_SENSOR);
 
  if (back_counter<3){
    reverse_line_follower();
  }
  if(back_counter==3)
  {
    forwad_line_follower();
  }

}

void reverse_line_follower()
{ 
  // Read IR sensor values
  int b_r_ir= digitalRead(BACK_RIGHT_SENSOR);
  int b_l_ir= digitalRead(BACK_LEFT_SENSOR);
if (b_r_ir == LOW) {
    runRightMotorReverse();
  } else {
    stopRightMotor();
  }

  if (b_l_ir == LOW) {
    runLeftMotorReverse();
  } else {
    stopLeftMotor();
  }

  // If both sensors detect white
  if (b_l_ir == HIGH && b_r_ir == HIGH)
  {
    runRightMotorReverse();
    runLeftMotorReverse();
  }
  
}

void forwad_line_follower()
{

}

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

void turnRightUntilLine() {
  runLeftMotor();
  runRightMotorReverse();
  while (true) {
    int leftIR = digitalRead(LEFT_IR_SENSOR);
    int rightIR = digitalRead(RIGHT_IR_SENSOR);

    if (leftIR == HIGH || rightIR == HIGH) {
      stopMotors();
      delay(100);
      break;
    }
  }
}

void turnLeftUntilLine() {
  runRightMotor();
  runLeftMotorReverse();
  while (true) {
    int leftIR = digitalRead(LEFT_IR_SENSOR);
    int rightIR = digitalRead(RIGHT_IR_SENSOR);

    if (leftIR == HIGH || rightIR == HIGH) {
      stopMotors();
      delay(100);
      break;
    }
  }
}