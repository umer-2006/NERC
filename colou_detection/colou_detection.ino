// Define pins for TCS3200 (Arduino Mega, starting from pin 32)
#define S0 32    // Frequency scaling pins
#define S1 33
#define S2 34    // Filter selection pins
#define S3 35
#define sensorOut 36  // Output frequency pin

// Global variable to store detected color
String detectedColor = "";

void setup() {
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
}

void loop() {
  // Call the color detection function
  detectColor();

  // Print a separator for readability
  Serial.println("---------------------------");
  
  delay(1000); // Wait 1 second before next reading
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
  }
  else if (greenFrequency < redFrequency && greenFrequency < blueFrequency) {
    detectedColor = "green";
  }
  else if (blueFrequency < redFrequency && blueFrequency < greenFrequency) {
    detectedColor = "blue";
  }
  else {
    detectedColor = "unknown";
  }

}