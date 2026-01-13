#include <M5Unified.h>

int rVal = 255;
int gVal = 255;
int bVal = 255;

String rxLine = "";

// ================= DRAW TOUCH BUTTON =================
void drawButton() {
  M5.Display.fillRect(80, 180, 160, 50, TFT_BLUE);
  M5.Display.setTextColor(TFT_WHITE);
  M5.Display.setTextSize(2);
  M5.Display.setCursor(120, 195);
  M5.Display.print("HELLO");
}

// ================= UPDATE SCREEN =====================
void updateScreen() {
  uint16_t color = M5.Display.color565(rVal, gVal, bVal);
  M5.Display.fillScreen(color);
  drawButton();
}

// ================= SETUP =============================
void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);

  Serial.begin(115200);
  updateScreen(); // initial white
}

// ================= LOOP ==============================
void loop() {
  M5.update();

  // ===== UART RECEIVE (RGB) =====
  while (Serial.available()) {
    char c = Serial.read();

    if (c == '\n') {
      int r, g, b;

      // Parse "R,G,B"
      if (sscanf(rxLine.c_str(), "%d,%d,%d", &r, &g, &b) == 3) {
        rVal = constrain(r, 0, 255);
        gVal = constrain(g, 0, 255);
        bVal = constrain(b, 0, 255);
        updateScreen();
      }

      rxLine = "";
    } else {
      rxLine += c;
    }
  }

  // ===== TOUCH BUTTON SEND HELLO =====
  if (M5.Touch.getCount()) {
    auto t = M5.Touch.getDetail();

    if (t.x > 80 && t.x < 240 && t.y > 180 && t.y < 230) {
      Serial.println("HELLO");
      delay(400); // debounce
    }
  }
}