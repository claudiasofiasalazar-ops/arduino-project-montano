// Define the pins
const int rainSensorPin = A0;   // Pin connected to the rain sensor
const int motorForwardPin = 3;  // Pin connected to the motor for forward rotation
const int motorReversePin = 4;  // Pin connected to the motor for reverse rotation
// Variables to track the state of the sensor and motor
bool previousSensorState = LOW;  // Stores the previous state of the sensor
void setup() {
  pinMode(rainSensorPin, INPUT);
  pinMode(motorForwardPin, OUTPUT);
  pinMode(motorReversePin, OUTPUT);
  // Ensure motor is off at the start
  digitalWrite(motorForwardPin, LOW);
  digitalWrite(motorReversePin, LOW);
}
void loop() {
  int currentSensorState = digitalRead(rainSensorPin);
  if (currentSensorState == HIGH && previousSensorState == LOW) {
    // Rain starts: sensor goes from LOW to HIGH
    digitalWrite(motorForwardPin, HIGH);  // Turn motor forward
    delay(2000);                          // Run motor forward for 2 seconds
    digitalWrite(motorForwardPin, LOW);   // Stop the motor
  } else if (currentSensorState == LOW && previousSensorState == HIGH) {
    // Rain stops: sensor goes from HIGH to LOW
    digitalWrite(motorReversePin, HIGH);  // Turn motor in reverse
    delay(2000);                          // Run motor in reverse for 2 seconds
    digitalWrite(motorReversePin, LOW);   // Stop the motor
  }
  // Update the previous sensor state
  previousSensorState = currentSensorState;
}