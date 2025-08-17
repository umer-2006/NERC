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
  // Initialize sensor pins as inputs
  for (int i = 0; i < numSensors; i++) {
    pinMode(sensorPins[i], INPUT);
  }
  // Start serial communication for debugging
  Serial.begin(9600);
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

void loop() {
  // Call the function to detect pattern and update the global pattern variable
  pattern = detectPattern();

  // Output the pattern number
  Serial.print("Pattern: ");
  Serial.println(pattern);

  delay(500); // Delay for readability
}