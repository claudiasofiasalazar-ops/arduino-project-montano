#include <Servo.h>
// Define the pins
const int rainSensorPin = A0;   // Pin connected to the rain sensor
const int motorForwardPin = 3;  // Pin connected to the motor for forward rotation
const int motorReversePin = 4;  // Pin connected to the motor for reverse rotation
// Variables to track the state of the sensor and motor
bool previousSensorState = LOW;  // Stores the previous state of the sensor

Servo miServo;

void setup() {
  pinMode(rainSensorPin, INPUT);
  pinMode(motorForwardPin, OUTPUT);
  pinMode(motorReversePin, OUTPUT);
  // Ensure motor is off at the start
  digitalWrite(motorForwardPin, LOW);
  digitalWrite(motorReversePin, LOW);
  // Servo motor setup 
  miServo.attach(7);    // Conecta el servo al pin digital 7
  miServo.write(0);     // Posición inicial en 0 grados
  //delay(1000);          //TDOO: verify if this it's necesary 
}
void porton(){

 miServo.write(90);    // Gira a 90 grados
  delay(5000);          // Espera 5 segundos

  miServo.write(0);     // Vuelve a 0 grados
  delay(5000);          // Espera 5 segundos antes de repetir
}

void loop() {
  porton();
  int currentSensorState = digitalRead(rainSensorPin);
  if (currentSensorState == HIGH && previousSensorState == LOW) {
    // Rain starts: sensor goes from LOW to HIGH
    digitalWrite(motorForwardPin, HIGH);  // Turn motor forward
    delay(5000);                          // Run motor forward for 5 seconds
    digitalWrite(motorForwardPin, LOW);   // Stop the motor
  } else if (currentSensorState == LOW && previousSensorState == HIGH) {
    // Rain stops: sensor goes from HIGH to LOW
    digitalWrite(motorReversePin, HIGH);  // Turn motor in reverse
    delay(5000);                          // Run motor in reverse for 5 seconds
    digitalWrite(motorReversePin, LOW);   // Stop the motor
  }
  // Update the previous sensor state
  previousSensorState = currentSensorState;
}