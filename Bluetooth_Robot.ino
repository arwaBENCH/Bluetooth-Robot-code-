#include <SoftwareSerial.h>

// ---------------------------
// Bluetooth Setup (HC-05)
// ---------------------------
SoftwareSerial bluetooth(4, 3); // RX=4, TX=3

// ---------------------------
// BTS7960 Motor Driver Pins
// ---------------------------
// Right Motor
#define R_RPWM 10
#define R_LPWM 5
#define R_EN 11

// Left Motor
#define L_RPWM 9
#define L_LPWM 6
#define L_EN 12

// ---------------------------
// Global Variables
// ---------------------------
int speedValue = 150; // Default speed (0–255)

// ---------------------------
// Setup
// ---------------------------
void setup() {
  Serial.begin(9600);
  bluetooth.begin(9600);

  pinMode(R_RPWM, OUTPUT);
  pinMode(R_LPWM, OUTPUT);
  pinMode(R_EN, OUTPUT);

  pinMode(L_RPWM, OUTPUT);
  pinMode(L_LPWM, OUTPUT);
  pinMode(L_EN, OUTPUT);

  digitalWrite(R_EN, HIGH);
  digitalWrite(L_EN, HIGH);

  stopMotors();

  Serial.println("🚗 Bluetooth BTS7960 Car Ready!");
}

// ---------------------------
// Main Loop
// ---------------------------
void loop() {
  if (bluetooth.available() > 0) {
    char cmd = bluetooth.read();
    Serial.print("Command: ");
    Serial.println(cmd);

    switch (cmd) {
      // Speed Control
      case '1': speedValue = 60; break;
      case '2': speedValue = 100; break;
      case '3': speedValue = 130; break;
      case '4': speedValue = 160; break;
      case '5': speedValue = 180; break;
      case '6': speedValue = 200; break;
      case '7': speedValue = 220; break;
      case '8': speedValue = 240; break;
      case '9': speedValue = 255; break;

      // Movement
      case 'F': forward(); break;
      case 'B': backward(); break;
      case 'L': left(); break;
      case 'R': right(); break;
      case 'G': forwardLeft(); break;
      case 'I': forwardRight(); break;
      case 'H': backwardLeft(); break;
      case 'J': backwardRight(); break;
      default: stopMotors(); break;
    }
  }
}

// ---------------------------
// Movement Functions
// ---------------------------

void forward() {
  analogWrite(R_RPWM, speedValue);
  analogWrite(R_LPWM, 0);
  analogWrite(L_RPWM, speedValue);
  analogWrite(L_LPWM, 0);
  Serial.println("↑ Forward");
}

void backward() {
  analogWrite(R_RPWM, 0);
  analogWrite(R_LPWM, speedValue);
  analogWrite(L_RPWM, 0);
  analogWrite(L_LPWM, speedValue);
  Serial.println("↓ Backward");
}

void left() {
  analogWrite(R_RPWM, speedValue);
  analogWrite(R_LPWM, 0);
  analogWrite(L_RPWM, 0);
  analogWrite(L_LPWM, speedValue);
  Serial.println("← Left");
}

void right() {
  analogWrite(R_RPWM, 0);
  analogWrite(R_LPWM, speedValue);
  analogWrite(L_RPWM, speedValue);
  analogWrite(L_LPWM, 0);
  Serial.println("→ Right");
}

void forwardLeft() {
  analogWrite(R_RPWM, speedValue);
  analogWrite(R_LPWM, 0);
  analogWrite(L_RPWM, speedValue / 2);
  analogWrite(L_LPWM, 0);
  Serial.println("↖ Forward Left");
}

void forwardRight() {
  analogWrite(R_RPWM, speedValue / 2);
  analogWrite(R_LPWM, 0);
  analogWrite(L_RPWM, speedValue);
  analogWrite(L_LPWM, 0);
  Serial.println("↗ Forward Right");
}

void backwardLeft() {
  analogWrite(R_RPWM, 0);
  analogWrite(R_LPWM, speedValue);
  analogWrite(L_RPWM, 0);
  analogWrite(L_LPWM, speedValue / 2);
  Serial.println("↙ Backward Left");
}

void backwardRight() {
  analogWrite(R_RPWM, 0);
  analogWrite(R_LPWM, speedValue / 2);
  analogWrite(L_RPWM, 0);
  analogWrite(L_LPWM, speedValue);
  Serial.println("↘ Backward Right");
}

void stopMotors() {
  analogWrite(R_RPWM, 0);
  analogWrite(R_LPWM, 0);
  analogWrite(L_RPWM, 0);
  analogWrite(L_LPWM, 0);
  Serial.println("■ Stop");
}
