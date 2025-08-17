#include <Servo.h>

Servo myservo;  // Create a servo object

int angle = 90;  // Set the desired angle (0 to 180)

void setup() {
  myservo.attach(8);    // Attach the servo to pin 9 (PWM pin)
  myservo.write(0); // Move servo to the specified angle
}

void loop() {
  // Empty loop; servo stays at the set position
}