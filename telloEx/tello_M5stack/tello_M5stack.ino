#include <M5CoreS3.h>
#include <WiFi.h>
#include <WiFiUdp.h>

/* 1. Set WiFi of Tello */
const char* ssid = "TELLO-56CC84";
const char* pwd = "";  // Tello ปกติไม่มีรหัสผ่าน

/* 2. Set addres UDP of Tello (UDP = User Datagram Protocol) */
const char* telloIP = "192.168.10.1";
const int telloPort = 8889;

WiFiUDP udp;

/* ---------- Function for sending commands to the Tello ---------- */
void sendTelloCommand(const char* cmd) {
  udp.beginPacket(telloIP, telloPort);
  udp.write((const uint8_t*)cmd, strlen(cmd));
  udp.endPacket();

  Serial.print("Sent command: ");
  Serial.println(cmd);
}

void setup() {
  /* ---------- start ---------- */
  M5.begin();
  Serial.begin(921600);

  M5.Lcd.setTextSize(2);
  M5.Lcd.println("Connecting to Tello...");

  /* ---------- connect WiFi ---------- */
  WiFi.begin(ssid, pwd);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  /* ---------- succes to connect ---------- */
  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setCursor(0, 0);
  M5.Lcd.println("Tello Connected!");
  M5.Lcd.println("IP: " + WiFi.localIP().toString());

  /* ---------- button to control ---------- */

  // Button 1: Take Off
  M5.Lcd.fillRect(20, 50, 140, 80, RED);
  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setCursor(45, 90);
  M5.Lcd.print("TAKE OFF");

  // Button 2: Forward
  M5.Lcd.fillRect(160, 50, 140, 80, ORANGE);
  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setCursor(185, 90);
  M5.Lcd.print("FORWARD");

  // Button 3: Land
  M5.Lcd.fillRect(20, 150, 140, 80, YELLOW);
  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setCursor(65, 180);
  M5.Lcd.print("LAND");

  // Button 4: Flip (Blue)
  M5.Lcd.fillRect(160, 150, 140, 80, GREEN);
  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setCursor(200, 180);
  M5.Lcd.print("FLIP");


  /* ---------- start UDP ---------- */
  udp.begin(9000);  // port ฝั่ง M5

  /* ---------- Send command to enter SDK Mode ---------- */
  delay(1000);
  sendTelloCommand("command");

  M5.Lcd.setCursor(0, 290);  // can you change 290 to 210
  M5.Lcd.print("SDK Mode ON");
}

void loop() {
  M5.update();

  if (M5.Touch.getCount() > 0) {
    auto t = M5.Touch.getDetail(0);

    if (t.wasPressed()) {
      int x = t.x;
      int y = t.y;

      /* ---------- Take Off ---------- */
      if (x >= 20 && x <= 160 && y >= 50 && y <= 130) {
        sendTelloCommand("takeoff");
        M5.Lcd.fillRect(0, 260, 320, 20, BLACK);
        M5.Lcd.setCursor(0, 260);
        M5.Lcd.print("Status: Taking Off");
      }

      /* ---------- Forward ---------- */
      else if (x >= 160 && x <= 300 && y >= 50 && y <= 130) {
        sendTelloCommand("forward 30");
        M5.Lcd.fillRect(0, 260, 320, 20, BLACK);
        M5.Lcd.setCursor(0, 260);
        M5.Lcd.print("Status: Moving Forward");
      }

      /* ---------- Land ---------- */
      else if (x >= 20 && x <= 160 && y >= 150 && y <= 230) {
        sendTelloCommand("land");
        M5.Lcd.fillRect(0, 260, 320, 20, BLACK);
        M5.Lcd.setCursor(0, 260);
        M5.Lcd.print("Status: Landing");
      }

      /* ---------- Flip Forward ---------- */
      else if (x >= 160 && x <= 300 && y >= 150 && y <= 230) {
        sendTelloCommand("flip f");
        M5.Lcd.fillRect(0, 260, 320, 20, BLACK);
        M5.Lcd.setCursor(0, 260);
        M5.Lcd.print("Status: Flip Forward");
      }
    }
  }

  delay(100);
}
