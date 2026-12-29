#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <SoftwareSerial.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// HC-05 Bluetooth (RX = D10 -> HC-05 TX, TX = D11 -> HC-05 RX via voltage divider)
SoftwareSerial btSerial(10, 11);

// Pin Definitions (Main Focus: Dual IR Sensors + Auto Loads)
const int IR1_PIN = 2;       // Outer / Entry IR sensor
const int IR2_PIN = 3;       // Inner / Exit IR sensor
const int LDR_PIN = A0;      // Analog LDR pin
const int BTN_PIN = 4;       // Manual override button (INPUT_PULLUP)
const int RELAY_FAN = 7;     // Relay channel 1 (Fan)
const int RELAY_LIGHT = 8;   // Relay channel 2 (Light)
const int BUZZER_PIN = 9;    // Buzzer

// Relay active logic (most 5V optocoupler relays are ACTIVE LOW -> LOW = ON)
const int RELAY_ON = LOW;
const int RELAY_OFF = HIGH;

// Thresholds & Timings
const int LDR_DARK_THRESHOLD = 450;        // Adjust based on room lighting (0-1023)
const unsigned long SEQUENCE_TIMEOUT = 1500; // Max ms between IR1 and IR2 trigger

int occupancyCount = 0;
bool manualOverride = false;
bool manualFanState = false;
bool manualLightState = false;

bool fanState = false;
bool lightState = false;

// Dual IR directional state machine
int seqState = 0; // 0 = idle, 1 = IR1 first (entering), 2 = IR2 first (exiting)
unsigned long seqStartTime = 0;
bool lastIR1 = HIGH;
bool lastIR2 = HIGH;
bool lastBtnState = HIGH;
unsigned long lastDisplayUpdate = 0;

String btBuffer = "";

void beep(int durationMs = 70) {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(durationMs);
  digitalWrite(BUZZER_PIN, LOW);
}

void updateOccupancy() {
  // Active-LOW IR obstacle sensors read LOW when obstacle is detected
  bool curIR1 = digitalRead(IR1_PIN);
  bool curIR2 = digitalRead(IR2_PIN);
  unsigned long now = millis();

  if (seqState != 0 && (now - seqStartTime > SEQUENCE_TIMEOUT)) {
    seqState = 0;
  }

  // IR1 triggered (HIGH -> LOW)
  if (lastIR1 == HIGH && curIR1 == LOW) {
    if (seqState == 0) {
      seqState = 1;
      seqStartTime = now;
    } else if (seqState == 2) {
      // Exit completed: IR2 -> IR1
      if (occupancyCount > 0) {
        occupancyCount--;
      }
      seqState = 0;
      beep(60);
    }
  }

  // IR2 triggered (HIGH -> LOW)
  if (lastIR2 == HIGH && curIR2 == LOW) {
    if (seqState == 0) {
      seqState = 2;
      seqStartTime = now;
    } else if (seqState == 1) {
      // Entry completed: IR1 -> IR2
      occupancyCount++;
      seqState = 0;
      beep(60);
    }
  }

  lastIR1 = curIR1;
  lastIR2 = curIR2;
}

void handleManualButton() {
  bool curBtn = digitalRead(BTN_PIN);
  if (lastBtnState == HIGH && curBtn == LOW) {
    delay(50);
    if (digitalRead(BTN_PIN) == LOW) {
      manualOverride = !manualOverride;
      if (manualOverride) {
        manualFanState = fanState;
        manualLightState = lightState;
      }
      beep(90);
    }
  }
  lastBtnState = curBtn;
}

void processBluetoothCommand(String rawCmd) {
  rawCmd.trim();
  rawCmd.toUpperCase();
  if (rawCmd.length() == 0) return;

  if (rawCmd == "LIGHT ON" || rawCmd == "LIGHT_ON" || rawCmd == "L1") {
    manualOverride = true;
    manualLightState = true;
    btSerial.println("OK: LIGHT ON");
  } else if (rawCmd == "LIGHT OFF" || rawCmd == "LIGHT_OFF" || rawCmd == "L0") {
    manualOverride = true;
    manualLightState = false;
    btSerial.println("OK: LIGHT OFF");
  } else if (rawCmd == "FAN ON" || rawCmd == "FAN_ON" || rawCmd == "F1") {
    manualOverride = true;
    manualFanState = true;
    btSerial.println("OK: FAN ON");
  } else if (rawCmd == "FAN OFF" || rawCmd == "FAN_OFF" || rawCmd == "F0") {
    manualOverride = true;
    manualFanState = false;
    btSerial.println("OK: FAN OFF");
  } else if (rawCmd == "AUTO MODE" || rawCmd == "AUTO_MODE" || rawCmd == "AUTO" || rawCmd == "A") {
    manualOverride = false;
    btSerial.println("OK: AUTO MODE");
  } else if (rawCmd == "STATUS" || rawCmd == "S") {
    btSerial.print("COUNT:");
    btSerial.print(occupancyCount);
    btSerial.print(" | FAN:");
    btSerial.print(fanState ? "ON" : "OFF");
    btSerial.print(" | LIGHT:");
    btSerial.print(lightState ? "ON" : "OFF");
    btSerial.print(" | MODE:");
    btSerial.println(manualOverride ? "MANUAL" : "AUTO");
  }
}

void handleBluetooth() {
  while (btSerial.available()) {
    char c = btSerial.read();
    if (c == '\n' || c == '\r') {
      if (btBuffer.length() > 0) {
        processBluetoothCommand(btBuffer);
        btBuffer = "";
      }
    } else {
      btBuffer += c;
    }
  }
}

void updateLoads() {
  int ldrVal = analogRead(LDR_PIN);
  bool isDark = (ldrVal < LDR_DARK_THRESHOLD);

  if (manualOverride) {
    fanState = manualFanState;
    lightState = manualLightState;
  } else {
    // Primary automation logic based on occupancy count + LDR
    if (occupancyCount > 0) {
      fanState = true;
      lightState = isDark;
    } else {
      fanState = false;
      lightState = false;
    }
  }

  digitalWrite(RELAY_FAN, fanState ? RELAY_ON : RELAY_OFF);
  digitalWrite(RELAY_LIGHT, lightState ? RELAY_ON : RELAY_OFF);
}

void updateOLED() {
  if (millis() - lastDisplayUpdate < 200) return;
  lastDisplayUpdate = millis();

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.print("SMART CLASSROOM");

  display.setCursor(0, 14);
  display.print("Count: ");
  display.setTextSize(2);
  display.print(occupancyCount);

  display.setTextSize(1);
  display.setCursor(0, 38);
  display.print("Fan: ");
  display.print(fanState ? "ON " : "OFF");
  display.print("  Light: ");
  display.print(lightState ? "ON" : "OFF");

  display.setCursor(0, 52);
  display.print("Mode: ");
  display.print(manualOverride ? "MANUAL" : "AUTO");

  display.display();
}

void setup() {
  Serial.begin(9600);
  btSerial.begin(9600);

  pinMode(IR1_PIN, INPUT_PULLUP);
  pinMode(IR2_PIN, INPUT_PULLUP);
  pinMode(BTN_PIN, INPUT_PULLUP);
  pinMode(LDR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  pinMode(RELAY_FAN, OUTPUT);
  pinMode(RELAY_LIGHT, OUTPUT);
  digitalWrite(RELAY_FAN, RELAY_OFF);
  digitalWrite(RELAY_LIGHT, RELAY_OFF);
  digitalWrite(BUZZER_PIN, LOW);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    display.begin(SSD1306_SWITCHCAPVCC, 0x3D);
  }
  display.clearDisplay();
  display.display();
}

void loop() {
  updateOccupancy();
  handleManualButton();
  handleBluetooth();
  updateLoads();
  updateOLED();
}