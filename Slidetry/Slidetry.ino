#include <M5Unified.h>

int intensity = 255;      // default WHITE
bool newData = false;     // flag for new serial input

void drawButton() {
  M5.Display.fillRect(80, 180, 160, 50, TFT_BLUE);
  M5.Display.setTextColor(TFT_WHITE);
  M5.Display.setTextSize(2);
  M5.Display.setCursor(120, 195);
  M5.Display.print("HELLO");
}

void updateScreen() {
  uint16_t color = M5.Display.color565(
    intensity,
    intensity,
    intensity
  );
  M5.Display.fillScreen(color);
  drawButton();
}

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);
  Serial.begin(115200);

  // Initial state: WHITE
  updateScreen();
}

void loop() {
  M5.update();

  // ===== Read serial ONLY when valid data exists =====
  if (Serial.available() > 0) {
    int val = Serial.parseInt();

    // Accept only valid range
    if (val >= 0 && val <= 255) {
      intensity = val;
      updateScreen();   // update ONLY when new value arrives
    }

    // Clear any leftover characters
    while (Serial.available()) {
      Serial.read();
    }
  }

  // ===== Touch button on screen =====
  if (M5.Touch.getCount()) {
    auto t = M5.Touch.getDetail();

    if (t.x > 80 && t.x < 240 && t.y > 180 && t.y < 230) {
      Serial.println("HELLO");
      delay(500); // debounce
    }
  }
}