#include <M5CoreS3.h>
#include <Arduino.h>

#define RLED 0
#define GLED 4
#define BLED 5

// ================== SERIAL FUNCTION ==================
void sendHelloToPC() {
  Serial.println("Hello");
}
// =====================================================

// ================== SCREEN CONTROL ===================
uint8_t screenLevel = 255;

void updateScreenLevel(uint8_t level) {
  screenLevel = level;
  uint16_t color = M5.Lcd.color565(level, level, level);
  M5.Lcd.fillScreen(color);
}
// =====================================================

void setup() {
  M5.begin();
  M5.Lcd.fillScreen(WHITE);

  Serial.begin(115200);   // UART over USB

  pinMode(RLED, OUTPUT);
  pinMode(GLED, OUTPUT);
  pinMode(BLED, OUTPUT);

  digitalWrite(RLED, LOW);
  digitalWrite(GLED, LOW);
  digitalWrite(BLED, LOW);

  Serial.println("M5Stack UART Ready");
  Serial.println("Send: LEVEL:0-255");
}

void loop() {
  M5.update();

  // ========= BUTTON =========
  if (M5.BtnA.wasPressed()) {
    sendHelloToPC();
  }
  // ==========================

  // ========= UART RECEIVE =========
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    // Example: LEVEL:128
    if (cmd.startsWith("LEVEL:")) {
      int level = cmd.substring(6).toInt();
      level = constrain(level, 0, 255);
      updateScreenLevel(level);
    }

    // Optional LED UART control
    if (cmd == "RED_ON") {
      digitalWrite(RLED, HIGH);
      M5.Lcd.fillScreen(RED);
    }
    if (cmd == "RED_OFF") {
      digitalWrite(RLED, LOW);
      M5.Lcd.fillScreen(WHITE);
    }
  }
  // ===============================
}