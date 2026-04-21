/*
 * Line Following and Object Detection Car
 * 
 * Wiring Connections (Based on your PDF):
 * - L298N Motor Driver: IN1->2, IN2->3, IN3->4, IN4->5, ENA->9, ENB->10
 * - IR Line Sensors: Left->11, Right->8
 * - HC-SR04 Ultrasonic: Trig->6, Echo->7
 * - Servo Motor: Signal->12
 */

#include <Servo.h>

// Motor Pins
const int IN1 = 2;
const int IN2 = 3;
const int IN3 = 4;
const int IN4 = 5;
const int ENA = 9;
const int ENB = 10;

// IR Sensor Pins
const int LEFT_IR = 11;
const int RIGHT_IR = 8;

// Ultrasonic Sensor Pins
const int TRIG_PIN = 6;
const int ECHO_PIN = 7;

// Servo Pin
const int SERVO_PIN = 12;

Servo myServo;

// Settings
const int SPEED = 150;        // Default speed (0-255)
const int TURN_SPEED = 180;   // Speed during turns
const int DISTANCE_THRESHOLD = 20; // Distance in cm to stop for objects

void setup() {
  // Motor pins as outputs
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Sensor pins
  pinMode(LEFT_IR, INPUT);
  pinMode(RIGHT_IR, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  myServo.attach(SERVO_PIN);
  myServo.write(90); // Look straight ahead

  Serial.begin(9600);
}

void loop() {
  int distance = getDistance();

  // Object Detection Logic
  if (distance > 0 && distance < DISTANCE_THRESHOLD) {
    stopCar();
    Serial.println("Object Detected! Stopping.");
    delay(500);
  } else {
    // Line Following Logic
    int leftVal = digitalRead(LEFT_IR);
    int rightVal = digitalRead(RIGHT_IR);

    // Note: Logic depends on whether sensor returns HIGH or LOW on the line.
    // Usually: LOW = Line detected (Black), HIGH = No line (White)
    
    if (leftVal == LOW && rightVal == LOW) {
      moveForward();
    } else if (leftVal == LOW && rightVal == HIGH) {
      turnLeft();
    } else if (leftVal == HIGH && rightVal == LOW) {
      turnRight();
    } else {
      stopCar();
    }
  }
}

long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);
  long cm = duration * 0.034 / 2;
  return cm;
}

void moveForward() {
  analogWrite(ENA, SPEED);
  analogWrite(ENB, SPEED);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnLeft() {
  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SPEED);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SPEED);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopCar() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
