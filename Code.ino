#include <Servo.h>

Servo myServo;

const int servoPin = 2;
const int trigPin = 9;
const int echoPin = 8;

long duration;
int distance;

const int threshold = 15; // threshold distance till until where if object is detected should trigger the gate

void setup() {
  myServo.attach(servoPin);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  myServo.write(90);  // Close Gate
  delay(500);
}

void loop() {

  distance = getDistance();

  if (distance <= threshold) {
    // Object detected open the gate
    myServo.write(0);
  } 
  else {
    // When object is not detected(After it has moved) wait for 2 sec and close the gate (change angle to 90)
    delay(500);
    myServo.write(90);
  }

  delay(50); 
}

int getDistance() {

  // Send ultrasonic waves
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read return time
  duration = pulseIn(echoPin, HIGH);

  // Convert to distance in centimeters
  int dist = duration * 0.034 / 2;
  return dist;
}
