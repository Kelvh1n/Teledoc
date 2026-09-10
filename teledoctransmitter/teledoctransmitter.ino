#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// --- Pin Definitions ---
const int CE_PIN = 4;
const int CSN_PIN = 5;
const int JOY_X = 34;
const int JOY_Y = 35;
const int JOY_SW = 32;

// --- NRF24L01 Setup ---
RF24 radio(CE_PIN, CSN_PIN);
const byte address[6] = "00001"; // Must match Receiver

// --- Variables ---
bool autoMode = false;
bool lastButtonState = HIGH;
char currentCommand = 'S';

void setup() {
  Serial.begin(115200);
  
  pinMode(JOY_SW, INPUT_PULLUP);

  if (!radio.begin()) {
    Serial.println("nRF24L01 hardware not responding!");
    while (1); // Halt if radio fails
  }
  
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_HIGH);
  radio.stopListening(); // Set as Transmitter
  
  Serial.println("Transmitter Initialized.");
}

void loop() {
  // 1. Handle Auto/Manual Toggle (Joystick Click)
  bool buttonState = digitalRead(JOY_SW);
  if (buttonState == LOW && lastButtonState == HIGH) {
    autoMode = !autoMode;
    char modeCmd = autoMode ? 'A' : 'M';
    radio.write(&modeCmd, sizeof(modeCmd));
    Serial.print("Mode Switched to: ");
    Serial.println(autoMode ? "AUTO" : "MANUAL");
    delay(200); // Debounce
  }
  lastButtonState = buttonState;

  // 2. If in Manual Mode, Read Joystick and Send Commands
  if (!autoMode) {
    int xVal = analogRead(JOY_X);
    int yVal = analogRead(JOY_Y);

    char newCommand = 'S'; // Default Stop

    // Logic based on ESP32 12-bit ADC (0-4095)
    // Adjust thresholds if your joystick is off-center
    if (yVal < 1000) {
      newCommand = 'F'; // Forward
    } else if (yVal > 3000) {
      newCommand = 'B'; // Backward
    } else if (xVal < 1000) {
      newCommand = 'L'; // Left
    } else if (xVal > 3000) {
      newCommand = 'R'; // Right
    } else {
      newCommand = 'S'; // Stop
    }

    // Only send if the command has changed to save bandwidth
    if (newCommand != currentCommand) {
      currentCommand = newCommand;
      radio.write(&currentCommand, sizeof(currentCommand));
      Serial.print("Sent Command: ");
      Serial.println(currentCommand);
    }
  }

  delay(50); // Small delay for stability
}
