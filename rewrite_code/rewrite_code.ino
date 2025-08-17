// Define sensor pins (Digital)
const int frontSensor1 = 2;
const int frontSensor2 = 3;
const int frontSensor3 = 4;
const int backSensor1 = 5;
const int backSensor2 = 6;
const int backSensor3 = 7;
const int irSensor = 8; // IR sensor for reverse stop

// Define L293D motor control pins (adjust as needed)
const int motorRightEnable = 9;
const int motorRightPin1 = 10;
const int motorRightPin2 = 11;
const int motorLeftEnable = 12;
const int motorLeftPin1 = 13;
const int motorLeftPin2 = 14;

// Speed settings
const int fullSpeed = 255;
const int halfSpeed = 127;
const int reverseSpeed = 150; // Adjust as needed

// Counter variable
int counter = 0;

void setup() {
  // Initialize sensor pins as inputs
  pinMode(frontSensor1, INPUT_PULLUP);
  pinMode(frontSensor2, INPUT_PULLUP);
  pinMode(frontSensor3, INPUT_PULLUP);
  pinMode(backSensor1, INPUT_PULLUP);
  pinMode(backSensor2, INPUT_PULLUP);
  pinMode(backSensor3, INPUT_PULLUP);
  pinMode(irSensor, INPUT_PULLUP);

  // Initialize L293D motor control pins as outputs
  pinMode(motorRightEnable, OUTPUT);
  pinMode(motorRightPin1, OUTPUT);
  pinMode(motorRightPin2, OUTPUT);
  pinMode(motorLeftEnable, OUTPUT);
  pinMode(motorLeftPin1, OUTPUT);
  pinMode(motorLeftPin2, OUTPUT);

  Serial.begin(9600); // For debugging
}

void loop() {
  // Read sensor values (Digital)
  int f1 = digitalRead(frontSensor1);
  int f2 = digitalRead(frontSensor2);
  int f3 = digitalRead(frontSensor3);
  int b1 = digitalRead(backSensor1);
  int b2 = digitalRead(backSensor2);
  int b3 = digitalRead(backSensor3);
  int irVal = digitalRead(irSensor);

  // Check if all front sensors detect the line (digital 0 = line, 1=off line with pullup)
  if (f1 == 0 && f2 == 0 && f3 == 0) {
    counter++;
    delay(150); // Debounce delay
  }

  // Check counter value
  if (counter == 2||counter==3) {
    // Turn right until back right sensor detects the line
    turnRightUntilLine(backSensor3);

    
    // Reverse until IR sensor detects something
    reverseUntilIR(irVal);
   
    // Follow line at full speed again
    followLine(fullSpeed);

    counter = 0; // Reset counter
  } else {
    // Follow line at full speed
    followLine(fullSpeed);
  }

  
  delay(50); // Small delay for stability
}

void followLine(int speed) {
  int f1 = digitalRead(frontSensor1);
  int f2 = digitalRead(frontSensor2);
  int f3 = digitalRead(frontSensor3);

  if (f1 == 0 && f2 == 0 && f3 == 0) {
    //All sensors on line, move straight
    analogWrite(motorRightEnable, speed);
    digitalWrite(motorRightPin1, HIGH);
    digitalWrite(motorRightPin2, LOW);
    analogWrite(motorLeftEnable, speed);
    digitalWrite(motorLeftPin1, HIGH);
    digitalWrite(motorLeftPin2, LOW);
  } else if (f1 == 0) {
    // Turn right
    analogWrite(motorRightEnable, speed / 2);
    digitalWrite(motorRightPin1, HIGH);
    digitalWrite(motorRightPin2, LOW);
    analogWrite(motorLeftEnable, speed);
    digitalWrite(motorLeftPin1, HIGH);
    digitalWrite(motorLeftPin2, LOW);
  } else if (f3 == 0) {
    // Turn left
    analogWrite(motorRightEnable, speed);
    digitalWrite(motorRightPin1, HIGH);
    digitalWrite(motorRightPin2, LOW);
    analogWrite(motorLeftEnable, speed / 2);
    digitalWrite(motorLeftPin1, HIGH);
    digitalWrite(motorLeftPin2, LOW);
  } else {
    // Correct if off line
    analogWrite(motorRightEnable, speed);
    digitalWrite(motorRightPin1, HIGH);
    digitalWrite(motorRightPin2, LOW);
    analogWrite(motorLeftEnable, speed);
    digitalWrite(motorLeftPin1, HIGH);
    digitalWrite(motorLeftPin2, LOW);
  }
}

void turnRightUntilLine(int sensorPin) {
  while (digitalRead(sensorPin) == 1) {
    analogWrite(motorRightEnable, 0);
    digitalWrite(motorRightPin1, LOW);
    digitalWrite(motorRightPin2, LOW);
    analogWrite(motorLeftEnable, fullSpeed);
    digitalWrite(motorLeftPin1, HIGH);
    digitalWrite(motorLeftPin2, LOW);
    delay(100);
    break;
  }
  analogWrite(motorRightEnable, 0);
  digitalWrite(motorRightPin1, LOW);
  digitalWrite(motorRightPin2, LOW);
  analogWrite(motorLeftEnable, 0);
  digitalWrite(motorLeftPin1, LOW);
  digitalWrite(motorLeftPin2, LOW);
}

void reverseUntilIR(int irVal) {
    while(digitalRead(irSensor) == 1){
        analogWrite(motorRightEnable, reverseSpeed);
        digitalWrite(motorRightPin1, LOW);
        digitalWrite(motorRightPin2, HIGH);
        analogWrite(motorLeftEnable, reverseSpeed);
        digitalWrite(motorLeftPin1, LOW);
        digitalWrite(motorLeftPin2, HIGH);
    }
    analogWrite(motorRightEnable, 0);
    digitalWrite(motorRightPin1, LOW);
    digitalWrite(motorRightPin2, LOW);
    analogWrite(motorLeftEnable, 0);
    digitalWrite(motorLeftPin1, LOW);
    digitalWrite(motorLeftPin2, LOW);
    delay(200);
}