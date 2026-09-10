#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// --- Pin Definitions (Updated) ---
const int in1 = 2, in2 = 3; // Left Motors
const int in3 = 4, in4 = 7; // Right Motors
const int trigPin = A0, echoPin = A1; // Ultrasonic

// --- NRF24L01 Setup ---
RF24 radio(9, 10); // CE, CSN
const byte address[6] = "00001"; // Must match Transmitter

// --- Variables ---
char command = 'S'; // Default: Stop
bool autoMode = false;
const int distanceThreshold = 25;
int motorSpeed = 160;

void setup() {
  pinMode(in1, OUTPUT); pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT); pinMode(in4, OUTPUT);
  pinMode(trigPin, OUTPUT); pinMode(echoPin, INPUT);

  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_MIN); // Use MIN for testing close to the router/PC
  radio.startListening();

  Serial.begin(9600);
  if (radio.available()) {
    Serial.println("Receiver working");
  }
}

void loop() {
  // 1. Check for incoming Radio signals
  if (radio.available()) {
    radio.read(&command, sizeof(command));
    if (command == 'A') autoMode = true;
    if (command == 'M') autoMode = false;
  }

  // 2. Control Logic
  if (autoMode) {
    obstacleAvoidance();
  } else {
    manualControl(command);
  }
}

// --- Mode Functions ---

void obstacleAvoidance() {
  long distance = getDistance();
  if (distance <= distanceThreshold) {
    stopMotors(); delay(200);
    moveBackward(); delay(400);
    turnRight(); delay(500);
  } else {
    moveForward();
  }
}

void manualControl(char cmd) {
  switch (cmd) {
    case 'F': moveForward(); break;
    case 'B': moveBackward(); break;
    case 'L': turnLeft(); break;
    case 'R': turnRight(); break;
    case 'S': stopMotors(); break;
  }
}

// --- Movement & Sensor (Same Logic, Updated Pins) ---

long getDistance() {
  digitalWrite(trigPin, LOW); delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  return pulseIn(echoPin, HIGH) * 0.034 / 2;
}

void moveForward() {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
}

void moveBackward() {
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH);
}

void turnRight() {
  digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, HIGH);
}

void turnLeft() {
  digitalWrite(in1, LOW); digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
}

void stopMotors() {
  digitalWrite(in1, LOW); digitalWrite(in2, LOW);
  digitalWrite(in3, LOW); digitalWrite(in4, LOW);
}
