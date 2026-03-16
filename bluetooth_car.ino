#include <SoftwareSerial.h>
#include <Servo.h>

// Bluetooth on pins 2 (RX), 3 (TX)
SoftwareSerial BT(2, 3); // RX, TX

// Motor driver pins
const int IN1 = 8;   // Left Motor IN1
const int IN2 = 9;   // Left Motor IN2
const int IN3 = 10;  // Right Motor IN3
const int IN4 = 11;  // Right Motor IN4

// Ultrasonic sensor pins
const int trigPin = 6;
const int echoPin = 7;

// Servo motor pin
const int servoPin = 5;
Servo lidServo;

// Timing variables
unsigned long lidOpenTime = 0;
bool lidIsOpen = false;

void setup() {
  // Motor pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Ultrasonic sensor pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Attach servo
  lidServo.attach(servoPin);
  lidServo.write(0); // Ensure lid starts closed

  // Serial for debugging
  Serial.begin(9600);
  BT.begin(9600);

  Serial.println("System Initialized.");
}

void loop() {
  // Handle Bluetooth commands
  if (BT.available()) {
    char command = BT.read();
    Serial.print("Received Bluetooth Command: ");
    Serial.println(command);
    handleCommand(command);
  }

  // Read distance
  long distance = getDistance();
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Open lid if object detected within 20 cm
  if (!lidIsOpen && distance > 0 && distance < 20) {
    lidServo.write(90);          // Open lid
    lidOpenTime = millis();      // Start timer
    lidIsOpen = true;
    Serial.println("Lid Opened");
  }

  // Close lid after 3 seconds
  if (lidIsOpen && millis() - lidOpenTime >= 3000) {
    lidServo.write(0);           // Close lid
    lidIsOpen = false;
    Serial.println("Lid Closed");
  }

  delay(100); // Small delay for stability
}

long getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000); // Timeout: 30ms
  long distance = duration * 0.034 / 2;

  return distance;
}

void handleCommand(char cmd) {
  switch (cmd) {
    case 'F': Serial.println("Move Forward"); moveForward(); break;
    case 'B': Serial.println("Move Backward"); moveBackward(); break;
    case 'R': Serial.println("Turn Right"); turnRight(); break;
    case 'L': Serial.println("Turn Left"); turnLeft(); break;
    case 'S': Serial.println("Stop Motors"); stopMotors(); break;
    case 'G': Serial.println("Forward Right"); forwardRight(); break;
    case 'H': Serial.println("Forward Left"); forwardLeft(); break;
    case 'I': Serial.println("Backward Left"); backwardLeft(); break;
    case 'J': Serial.println("Backward Right"); backwardRight(); break;
    default: Serial.println("Unknown Command"); stopMotors(); break;
  }
}

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void forwardLeft() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void forwardRight() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backwardLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void backwardRight() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
